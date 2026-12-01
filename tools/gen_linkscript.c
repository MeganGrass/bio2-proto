/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\gen_linkscript.c
 */

/*
    Resolves the paths of makefile.link for a DOS linker. A file the script names lies in one of three directories:
        @OUT@\...              the output directory (the argument, OBJ\PSX): the game objects
        tools\custom-sdk\...  what "make sdklib" (setup.bat) builds from the SDK
        @PSYQ_3_5@/...         the PSY-Q 3.5 installation of tools\sdkroot.ini
    PSY-Q 3.5's PSYLINK 2.37 runs under DOSBox, which sees each of the three as a drive of its own (sdkroot.h,
    tools\doslink.c) and knows only 8.3 names. So this tool does not edit makefile.link in place: it writes the
    script, with those DOS paths and without its comment lines and empty lines, as OUTDIR\PSX.LNK. The checked-in
    file never changes, no line of the script is added or dropped apart from those, and no file is copied.

    An overlay group writes its own file, file("@OUT@\NAME.BIN"), whose path becomes one on the output directory's
    drive.

    Every source (Bio2\prog and Bio2\def, .C and .S) must be reached:
      - by an include line "@OUT@\NAME.OBJ", or
      - by an #include "NAME.C" of a source that is reached (an overlay's unit includes the sources of its enemies).

    It stops if the script, the files that it names and the sources do not agree:
      - an include or inclib line does not end with one quoted file name, or names a file outside those three
        directories, or one that is already listed;
      - a placeholder ('@') stands anywhere but in the file name of an include, inclib or file(...);
      - two sources have one name apart from the extension;
      - a line includes a file directly in OUTDIR that is not an .OBJ;
      - a source is not reached: it would not be linked;
      - an include line "@OUT@\NAME.OBJ" has no source (apart from the overlays' ID objects), or names a source that
        another #includes;
      - a source that another #includes has an object of its own in OUTDIR: it must have no compile line (the build
        deletes every object first, so an object there was made by this build);
      - a .C is #included inside a conditional, or by a source that is not part of an overlay, or there is no such
        source;
      - an overlay group NAME does not begin with the section .id_NAME and the include of "@OUT@\NAMEID.OBJ" (the
        file's ID word, tools\gen_overlay_id.exe), or does not include "@OUT@\NAME.OBJ". So an ID object can be
        included nowhere else: that would be a file listed twice;
      - a line does not hold exactly one file("name") where it has a file(, the name is not "@OUT@\NAME.BIN", or two
        groups write one file;
      - a named file does not exist (an output apart), or its path below its directory is not 8.3.

    usage (from the project root):  gen_linkscript OUTDIR
*/
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define TOOL_NAME "gen_linkscript"
#include "toolutil.h"
#include "sdkroot.h"

#define SCRIPT          "makefile.link"
#define CUSTOM_SDK      "tools\\custom-sdk"
#define OUT_PREFIX      "@OUT@\\"                   /* how the script names a file of the output directory */
#define OUT_PREFIX_LEN  (sizeof OUT_PREFIX - 1)
#define FILE_OPEN       "file(\""                   /* what stands ahead of the name of a group's file */
#define MAX_LISTED      600
#define MAX_GROUPS      600
#define MAX_SOURCES     600
#define MAX_INCLUDED    64

/* a file that an include or inclib line names */
typedef struct
{
    char name[MAX_PATH];            /* as the script names it, with its placeholder and with backslashes */
    int group;                      /* the overlay group of the line (an index of g_groups), or -1 */
} LISTED;

/* an overlay group */
typedef struct
{
    char file[MAX_PATH];            /* the file that the group writes, with its placeholder */
    char name[64];                  /* the group's name, NAME of that file */
    int begins_with_id_section;     /* its first section line is .id_NAME */
    int includes;                   /* its include lines so far */
    int sections;                   /* its section lines so far */
    int has_unit;                   /* it includes @OUT@\NAME.OBJ */
} GROUP;

/* a .C or .S of Bio2\prog or Bio2\def */
typedef struct
{
    char file[64];                  /* NAME.C or NAME.S */
    char stem[64];
    char path[MAX_PATH];
    int is_c;
    int included[MAX_INCLUDED];     /* the sources that it #includes */
    int nincluded;
    int includer;                   /* a source that #includes it, or -1 */
    int listed;                     /* it has an include line */
    int in_main;                    /* that line is not in an overlay group */
    int linked;                     /* reached from an include line */
    int overlay;                    /* part of an overlay: reached from an overlay group */
} SOURCE;

static LISTED g_listed[MAX_LISTED];             /* in script order */
static int g_nlisted;
static GROUP g_groups[MAX_GROUPS];              /* in script order */
static int g_ngroups;
static SOURCE g_sources[MAX_SOURCES];
static int g_nsources;

/* ---------------------------------------------------------------------------------------- the script's files */

/*
    true if every component of path is 8.3: 1-8 characters, then optionally a dot and 1-3 more, all of them letters,
    digits or _ - $ ~
*/
static int is_8_3(const char* path)
{
    const char* p = path;
    while (*p)
    {
        int base = 0;
        int ext = -1;
        for (; *p && *p != '\\'; p++)
        {
            if (*p == '.')
            {
                if (ext >= 0)
                {
                    return 0;
                }
                ext = 0;
            }
            else if (!isalnum((unsigned char)*p) && !strchr("_-$~", *p))
            {
                return 0;
            }
            else if (ext >= 0)
            {
                ext++;
            }
            else
            {
                base++;
            }
        }
        if (base < 1 || base > 8 || ext == 0 || ext > 3)
        {
            return 0;
        }
        if (*p)
        {
            p++;
        }
    }
    return 1;
}

static int find_listed(const char* name)
{
    for (int i = 0; i < g_nlisted; i++)
    {
        if (_stricmp(g_listed[i].name, name) == 0)
        {
            return i;
        }
    }
    return -1;
}

static void add_listed(const char* name, int group, int line)
{
    if (find_listed(name) >= 0)
    {
        die(SCRIPT ":%d: \"%s\" is listed twice", line, name);
    }
    if (g_nlisted == MAX_LISTED)
    {
        die(SCRIPT " names too many files");
    }
    LISTED* listed = &g_listed[g_nlisted++];
    snprintf(listed->name, sizeof listed->name, "%s", name);
    listed->group = group;
}

/* one of the three directories that the script names files in */
typedef struct
{
    const char* prefix;             /* what such a name starts with */
    const char* folder;             /* the directory here */
    const char* drive;              /* and the drive that DOSBox gives it */
} DIRECTORY;

/* the directory of a file as the script names it; ends the run if it is in none of the three */
static DIRECTORY directory_of(const char* name, const char* outdir, int line)
{
    static SDKROOTS roots;
    if (!roots.psyq_3_5[0])
    {
        sdkroot_load(&roots);
    }
    const DIRECTORY directories[] =
    {
        { OUT_PREFIX, outdir, DOS_OUT_DRIVE },
        { CUSTOM_SDK "\\", CUSTOM_SDK, DOS_CUSTOM_DRIVE },
        { "@PSYQ_3_5@\\", roots.psyq_3_5, DOS_PSYQ_3_5_DRIVE },
    };
    for (size_t d = 0; d < _countof(directories); d++)
    {
        if (strncmp(name, directories[d].prefix, strlen(directories[d].prefix)) == 0)
        {
            return directories[d];
        }
    }
    die(SCRIPT ":%d: \"%s\" does not start with @OUT@\\, " CUSTOM_SDK "\\ or @PSYQ_3_5@\\", line, name);
}

/* checks that the file name of the directory is there and writes its DOS path to dos */
static void make_dos_path(const char* name, const DIRECTORY* directory, int line, char* dos, size_t dossize)
{
    const char* rest = name + strlen(directory->prefix);
    if (!is_8_3(rest))
    {
        die(SCRIPT ":%d: %s is not an 8.3 path, which the DOS linker needs", line, rest);
    }
    char host[2 * MAX_PATH];
    snprintf(host, sizeof host, "%s\\%s", directory->folder, rest);
    if (!file_exists(host))
    {
        die(SCRIPT ":%d: there is no %s (not built, or check tools\\sdkroot.ini)", line, host);
    }
    snprintf(dos, dossize, "%s:\\%s", directory->drive, rest);
}

/* ---------------------------------------------------------------------------------------- the overlay groups */

/* true if stem is NAMEID for the overlay group NAME */
static int is_id_object(const char* stem, const GROUP* group)
{
    char want[80];
    snprintf(want, sizeof want, "%sID", group->name);
    return _stricmp(stem, want) == 0;
}

/* an include line of the overlay group 'group' names the object 'name' (with its placeholder) */
static void note_group_include(GROUP* group, const char* name, int line)
{
    char want[MAX_PATH];
    if (group->includes++ == 0)
    {
        snprintf(want, sizeof want, OUT_PREFIX "%sID.OBJ", group->name);
        if (_stricmp(name, want) != 0 || !group->begins_with_id_section)
        {
            die(SCRIPT ":%d: the group %s must begin with \"section .id_%s,%s\" and then include \"%s\", its ID word",
                line, group->name, group->name, group->name, want);
        }
        return;
    }
    snprintf(want, sizeof want, OUT_PREFIX "%s.OBJ", group->name);
    group->has_unit |= _stricmp(name, want) == 0;
}

/* s = a section line of the overlay group 'group': notes whether the group's first one places .id_NAME */
static void note_group_section(GROUP* group, const char* s)
{
    if (group->sections++ == 0)
    {
        char want[160];
        snprintf(want, sizeof want, ".id_%s,%s", group->name, group->name);
        const char* arg = s + strlen("section");
        arg += strspn(arg, " \t");
        group->begins_with_id_section = strcmp(arg, want) == 0;
    }
}

/* adds the group that writes the file name, "@OUT@\NAME.BIN" */
static void add_group(const char* name, int line)
{
    int in_outdir = strncmp(name, OUT_PREFIX, OUT_PREFIX_LEN) == 0;
    const char* rest = in_outdir ? name + OUT_PREFIX_LEN : name;
    const char* dot = strrchr(name, '.');
    if (!in_outdir || strchr(rest, '\\') || !dot || _stricmp(dot, ".BIN") != 0)
    {
        die(SCRIPT ":%d: \"%s\" is not @OUT@\\NAME.BIN", line, name);
    }
    if (!is_8_3(rest))
    {
        die(SCRIPT ":%d: %s is not an 8.3 name, which the DOS linker needs", line, rest);
    }
    for (int i = 0; i < g_ngroups; i++)
    {
        if (_stricmp(g_groups[i].file, name) == 0)
        {
            die(SCRIPT ":%d: two groups write \"%s\"", line, name);
        }
    }
    if (g_ngroups == MAX_GROUPS)
    {
        die(SCRIPT " writes too many files");
    }
    GROUP* group = &g_groups[g_ngroups++];
    snprintf(group->file, sizeof group->file, "%s", name);
    snprintf(group->name, sizeof group->name, "%.*s", (int)(dot - rest), rest);
}

static void check_groups(void)
{
    for (int g = 0; g < g_ngroups; g++)
    {
        const GROUP* group = &g_groups[g];
        if (!group->includes || !group->has_unit)
        {
            die(SCRIPT ": the group %s does not include its ID object and \"@OUT@\\%s.OBJ\"", group->name,
                group->name);
        }
    }
}

/* ---------------------------------------------------------------------------------------- writing the script */

static int is_blank(char c)
{
    return c == ' ' || c == '\t';
}

/* true for an include or inclib line; s is a script line without its indent */
static int is_file_line(const char* s)
{
    /*
        A blank must follow the keyword: s[6] after "inclib", s[7] after "include". Looking at s[7] is not tied to
        "include", so a longer word that starts with "inclib" and has a blank there passes too.
    */
    return (_strnicmp(s, "include", 7) == 0 || _strnicmp(s, "inclib", 6) == 0)
        && (is_blank(s[6]) || (s[6] && is_blank(s[7])));
}

/* an include or inclib line of the group 'group' (-1: of the main executable): writes it with the DOS path */
static void write_file_line(const char* s, int number, int group, const char* outdir, FILE* out)
{
    const char* open = strchr(s, '"');
    const char* close = open ? strchr(open + 1, '"') : NULL;
    if (!open || !close || close[1] != 0)
    {
        die(SCRIPT ":%d: expected one quoted file name and nothing after it", number);
    }
    char name[MAX_PATH];
    snprintf(name, sizeof name, "%.*s", (int)(close - open - 1), open + 1);
    for (char* p = name; *p; p++)
    {
        if (*p == '/')
        {
            *p = '\\';
        }
    }
    DIRECTORY directory = directory_of(name, outdir, number);
    add_listed(name, group, number);
    char dos[2 * MAX_PATH];
    make_dos_path(name, &directory, number, dos, sizeof dos);
    if (group >= 0 && _strnicmp(s, "include", 7) == 0)
    {
        note_group_include(&g_groups[group], name, number);
    }
    fprintf(out, "\t%.*s\t\"%s\"\r\n", (int)strcspn(s, " \t"), s, dos);
}

/*
    line = a script line whose file("...") names the file an overlay group writes: adds the group and writes the line
    to out with the DOS path
*/
static void write_group_line(const char* line, int number, FILE* out)
{
    const char* open = strstr(line, FILE_OPEN) + strlen(FILE_OPEN);
    const char* close = strchr(open, '"');
    if (!close || close[1] != ')' || strstr(close, "file("))
    {
        die(SCRIPT ":%d: expected one file(\"name\")", number);
    }
    char name[MAX_PATH];
    snprintf(name, sizeof name, "%.*s", (int)(close - open), open);
    add_group(name, number);
    if (memchr(line, '@', (size_t)(open - line)) || strchr(close, '@'))
    {
        die(SCRIPT ":%d: a placeholder outside the quoted file name", number);
    }
    fprintf(out, "%.*s" DOS_OUT_DRIVE ":\\%s%s\r\n", (int)(open - line), line, name + OUT_PREFIX_LEN, close);
}

/* any other line of the group 'group' (-1: of the main executable) stays as it is */
static void write_plain_line(const char* line, const char* s, int number, int group, FILE* out)
{
    if (group >= 0 && _strnicmp(s, "section", 7) == 0)
    {
        note_group_section(&g_groups[group], s);
    }
    if (strchr(s, '@'))
    {
        die(SCRIPT ":%d: a placeholder outside an include, inclib or file(...)", number);
    }
    fprintf(out, "%s\r\n", line);
}

/* reads the script from in and writes it to out with the DOS paths, without its empty and comment lines */
static void resolve_script(FILE* in, const char* outdir, FILE* out)
{
    char line[1024];
    int number = 0;
    int group = -1;             /* the overlay group that the lines belong to, or -1 for the main executable */
    while (fgets(line, sizeof line, in))
    {
        number++;
        size_t n = strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r' || is_blank(line[n - 1])))
        {
            line[--n] = 0;
        }
        const char* s = line + strspn(line, " \t");
        if (*s == 0 || *s == ';')
        {
            continue;
        }
        if (is_file_line(s))
        {
            write_file_line(s, number, group, outdir, out);
        }
        else if (strstr(s, FILE_OPEN))
        {
            write_group_line(line, number, out);
            group = g_ngroups - 1;
        }
        else
        {
            write_plain_line(line, s, number, group, out);
        }
    }
}

/* ---------------------------------------------------------------------------------------- the sources */

static int find_source(const char* file)
{
    for (int i = 0; i < g_nsources; i++)
    {
        if (_stricmp(g_sources[i].file, file) == 0)
        {
            return i;
        }
    }
    return -1;
}

static int find_source_by_stem(const char* stem)
{
    for (int i = 0; i < g_nsources; i++)
    {
        if (_stricmp(g_sources[i].stem, stem) == 0)
        {
            return i;
        }
    }
    return -1;
}

/* removes the comments of a C source: every character of them becomes a blank; line ends stay */
static void blank_comments(char* text)
{
    char quote = 0;
    for (char* p = text; *p; p++)
    {
        if (quote)
        {
            if (*p == '\\' && p[1])
            {
                p++;
            }
            else if (*p == quote || *p == '\n')
            {
                quote = 0;
            }
        }
        else if (*p == '"' || *p == '\'')
        {
            quote = *p;
        }
        else if (p[0] == '/' && p[1] == '/')
        {
            while (*p && *p != '\n')
            {
                *p++ = ' ';
            }
            p--;
        }
        else if (p[0] == '/' && p[1] == '*')
        {
            *p++ = ' ';
            *p++ = ' ';
            while (*p && !(p[0] == '*' && p[1] == '/'))
            {
                if (*p != '\n')
                {
                    *p = ' ';
                }
                p++;
            }
            if (!*p)
            {
                break;
            }
            *p++ = ' ';
            *p = ' ';
        }
    }
}

static char* read_without_comments(const char* path)
{
    char* text = NULL;
    size_t len;
    LOADRESULT result = load_file(path, &text, &len);
    if (result == FILE_NOT_OPENED)
    {
        die("cannot open %s", path);
    }
    if (result == FILE_NOT_READ)
    {
        die("cannot read %s", path);
    }
    blank_comments(text);
    return text;
}

/*
    directive = what follows the '#' of a line. If it includes a file whose name ends in .C, gives file that name,
    without its folders, and returns true.
*/
static int included_c_file(const char* directive, char* file, size_t size)
{
    if (strncmp(directive, "include", 7) != 0)
    {
        return 0;
    }
    const char* p = directive + 7;
    p += strspn(p, " \t");
    if (*p != '"' && *p != '<')
    {
        return 0;
    }
    const char* open = p + 1;
    const char* close = strchr(open, *p == '"' ? '"' : '>');
    if (!close || close - open < 2 || _strnicmp(close - 2, ".C", 2) != 0)
    {
        return 0;
    }
    const char* base = close;
    while (base > open && base[-1] != '\\' && base[-1] != '/')
    {
        base--;
    }
    snprintf(file, size, "%.*s", (int)(close - base), base);
    return 1;
}

static void add_inclusion(int includer, const char* file, int line)
{
    SOURCE* source = &g_sources[includer];
    int included = find_source(file);
    if (included < 0)
    {
        die("%s:%d: there is no source %s", source->path, line, file);
    }
    if (source->nincluded == MAX_INCLUDED)
    {
        die("%s includes too many sources", source->path);
    }
    source->included[source->nincluded++] = included;
    g_sources[included].includer = includer;
}

/* notes the .C files that the source s #includes */
static void read_includes(int s)
{
    char* text = read_without_comments(g_sources[s].path);
    int depth = 0;                  /* how many conditionals are open */
    int number = 0;
    for (char* rest = text; rest;)
    {
        const char* line = split_line(&rest);
        number++;
        const char* p = line + strspn(line, " \t");
        if (*p != '#')
        {
            continue;
        }
        p++;
        p += strspn(p, " \t");
        char file[64];
        if (strncmp(p, "if", 2) == 0)
        {
            depth++;
        }
        else if (strncmp(p, "endif", 5) == 0)
        {
            depth--;
        }
        else if (included_c_file(p, file, sizeof file))
        {
            if (depth != 0)
            {
                die("%s:%d: #include of %s inside a conditional", g_sources[s].path, number, file);
            }
            add_inclusion(s, file, number);
        }
    }
    free(text);
}

static void add_source(const char* folder, const char* file, int is_c)
{
    if (g_nsources == MAX_SOURCES)
    {
        die("too many sources");
    }
    SOURCE* source = &g_sources[g_nsources];
    snprintf(source->file, sizeof source->file, "%s", file);
    snprintf(source->path, sizeof source->path, "%s\\%s", folder, file);
    snprintf(source->stem, sizeof source->stem, "%s", file);
    char* dot = strrchr(source->stem, '.');
    if (dot)
    {
        *dot = 0;
    }
    source->is_c = is_c;
    source->includer = -1;
    if (find_source_by_stem(source->stem) >= 0)
    {
        die("two sources are named %s", source->stem);
    }
    g_nsources++;
}

/* every source of Bio2\prog and Bio2\def, with the .C files that each .C #includes */
static void find_sources(void)
{
    static const char* const FOLDERS[] = { "Bio2\\prog", "Bio2\\def" };
    static const char* const EXTENSIONS[] = { "C", "S" };
    for (size_t e = 0; e < _countof(EXTENSIONS); e++)
    {
        for (size_t d = 0; d < _countof(FOLDERS); d++)
        {
            char pattern[MAX_PATH];
            snprintf(pattern, sizeof pattern, "%s\\*.%s", FOLDERS[d], EXTENSIONS[e]);
            WIN32_FIND_DATAA found;
            HANDLE h = FindFirstFileA(pattern, &found);
            if (h == INVALID_HANDLE_VALUE)
            {
                continue;
            }
            do
            {
                add_source(FOLDERS[d], found.cFileName, e == 0);
            } while (FindNextFileA(h, &found));
            FindClose(h);
        }
    }
    for (int i = 0; i < g_nsources; i++)
    {
        if (g_sources[i].is_c)
        {
            read_includes(i);
        }
    }
}

/* ---------------------------------------------------------------------------------------- script and sources */

enum { REACH_LINKED, REACH_OVERLAY };

/* marks the source s and everything that it #includes, directly or not */
static void reach(int s, int what)
{
    int* mark = what == REACH_LINKED ? &g_sources[s].linked : &g_sources[s].overlay;
    if (*mark)
    {
        return;
    }
    *mark = 1;
    for (int i = 0; i < g_sources[s].nincluded; i++)
    {
        reach(g_sources[s].included[i], what);
    }
}

/*
    Marks the sources that have an include line (an object directly in the output directory; a group's own ID object
    apart). Returns the number of such objects that have no source, each of them reported. No line met here names the
    ID object of another group: check_groups() has seen that every group includes its own, and a file is listed once.
*/
static int mark_listed_sources(void)
{
    int bad = 0;
    for (int i = 0; i < g_nlisted; i++)
    {
        const LISTED* listed = &g_listed[i];
        if (_strnicmp(listed->name, OUT_PREFIX, OUT_PREFIX_LEN) != 0 || strchr(listed->name + OUT_PREFIX_LEN, '\\'))
        {
            continue;
        }
        char stem[MAX_PATH];
        snprintf(stem, sizeof stem, "%s", listed->name + OUT_PREFIX_LEN);
        char* dot = strrchr(stem, '.');
        if (!dot || _stricmp(dot, ".OBJ") != 0)
        {
            die(SCRIPT " names %s, which is not an object", listed->name);
        }
        *dot = 0;
        if (listed->group >= 0 && is_id_object(stem, &g_groups[listed->group]))
        {
            continue;
        }
        int s = find_source_by_stem(stem);
        if (s < 0)
        {
            fprintf(stderr, "gen_linkscript: " SCRIPT " links %s, which has no source (deleted or renamed): its "
                            "object may be stale\n", listed->name);
            bad++;
            continue;
        }
        g_sources[s].listed = 1;
        g_sources[s].in_main = listed->group < 0;
    }
    return bad;
}

static int has_object(const char* outdir, const char* stem)
{
    char path[2 * MAX_PATH];
    snprintf(path, sizeof path, "%s\\%s.OBJ", outdir, stem);
    return file_exists(path);
}

/* reports what is wrong with how a source is linked and returns the number of problems */
static int report_source_problems(const SOURCE* source, const char* outdir)
{
    int bad = 0;
    const char* includer = source->includer >= 0 ? g_sources[source->includer].file : "";
    if (!source->linked)
    {
        fprintf(stderr, "gen_linkscript: the source %s would not be linked: " SCRIPT " has no include of "
                        "\"@OUT@\\%s.OBJ\" and no linked source #includes it\n",
                source->file, source->stem);
        bad++;
    }
    if (source->nincluded && !source->overlay)
    {
        fprintf(stderr, "gen_linkscript: %s #includes a .C: only the source of an overlay may\n", source->file);
        bad++;
    }
    if (source->listed && source->includer >= 0)
    {
        fprintf(stderr, "gen_linkscript: %s #includes %s, which " SCRIPT " includes as well\n", includer,
                source->file);
        bad++;
    }
    if (source->includer >= 0 && has_object(outdir, source->stem))
    {
        fprintf(stderr, "gen_linkscript: %s #includes %s, which also has its own compile line (%s\\%s.OBJ "
                        "exists): remove that line\n", includer, source->file, outdir, source->stem);
        bad++;
    }
    return bad;
}

/* the sources: every one must be reached, and every game object linked must have one */
static void check_sources(const char* outdir)
{
    find_sources();
    int bad = mark_listed_sources();
    for (int i = 0; i < g_nsources; i++)
    {
        if (g_sources[i].listed)
        {
            reach(i, REACH_LINKED);
            if (!g_sources[i].in_main)
            {
                reach(i, REACH_OVERLAY);
            }
        }
    }
    for (int i = 0; i < g_nsources; i++)
    {
        bad += report_source_problems(&g_sources[i], outdir);
    }
    if (bad)
    {
        die("%d disagreements between " SCRIPT " and the sources", bad);
    }
}

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "usage: gen_linkscript OUTDIR\n");
        return 2;
    }
    const char* outdir = argv[1];

    FILE* in = fopen(SCRIPT, "rb");
    if (!in)
    {
        die("cannot open " SCRIPT);
    }
    char scriptpath[MAX_PATH + 16];
    snprintf(scriptpath, sizeof scriptpath, "%s\\PSX.LNK", outdir);
    FILE* out = fopen(scriptpath, "wb");
    if (!out)
    {
        die("cannot write %s", scriptpath);
    }
    resolve_script(in, outdir, out);
    fclose(in);
    if (fclose(out) != 0)
    {
        die("cannot write %s", scriptpath);
    }
    check_groups();
    check_sources(outdir);
    printf("gen_linkscript: %s written from " SCRIPT ", %d files, %d overlay files to write\n",
           scriptpath, g_nlisted, g_ngroups);
    return 0;
}
