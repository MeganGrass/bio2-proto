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
        @OUT@\...              the output directory (the argument, OBJ\PSX): game objects and the .bss stand-ins
        tools\custom-sdk\...  what "make sdklib" (setup.bat) builds from the SDK
        @PSYQ_3_5@/...         the PSY-Q 3.5 installation of tools\sdkroot.ini
    PSY-Q 3.5's PSYLINK 2.37 runs under DOSBox, which sees each of the three as a drive of its own (sdkroot.h,
    tools\doslink.c) and knows only 8.3 names. So this tool does not edit makefile.link in place: it writes the
    script, with those DOS paths and without comments, as OUTDIR\PSX.LNK. The checked-in file never changes,
    nothing is added to or taken from the script's lines, and no file is copied.

    An overlay group writes its own file, file("@OUT@\NAME.BIN"), whose path becomes one on the output directory's
    drive.

    Every source (Bio2\prog and Bio2\def, .C and .S) must be reached:
      - by an include line "@OUT@\NAME.OBJ", or
      - by an #include "NAME.C" of a source that is reached (an overlay's unit includes the sources of its enemies), or
      - by -x, which names the enemy sources that no overlay includes yet (and what those #include).

    It stops if the script and the sources disagree:
      - an include or inclib line names a file outside those three directories, or one twice;
      - a source is not reached: it would not be linked;
      - an include line "@OUT@\NAME.OBJ" has no source (apart from the overlays' ID objects), or names a source that
        another #includes or that -x reaches;
      - a source that another #includes has an object of its own in OUTDIR: it must have no compile line (the build
        deletes every object first, so an object there was made by this build);
      - a source named by -x is #included by another, or has no object in OUTDIR: it must have a compile line;
      - a .C is #included inside a conditional, or by a source that is not part of an overlay, or there is no such
        source;
      - an overlay group NAME does not begin with the section .id_NAME and the include of "@OUT@\NAMEID.OBJ" (the
        file's ID word, tools\gen_overlay_id.exe), or does not include "@OUT@\NAME.OBJ"; or an ID object is
        included anywhere else;
      - a file(...) is not "@OUT@\NAME.BIN", or two groups write one file;
      - a named file does not exist (an output apart), or its path below its directory is not 8.3.

    usage (from the project root):  gen_linkscript OUTDIR [-x UNIT...]
*/
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include "sdkroot.h"

#define SCRIPT          "makefile.link"
#define CUSTOM_SDK      "tools\\custom-sdk"
#define OUT_PREFIX      "@OUT@\\"                   /* how the script names a file of the output directory */
#define OUT_PREFIX_LEN  (sizeof OUT_PREFIX - 1)
#define FILE_OPEN       "file(\""                   /* what stands ahead of the name of a group's file */
#define MAX_FILES       600
#define MAX_INCLUDED    64

typedef struct
{
    char file[MAX_PATH];            /* the file that the group writes, with its placeholder */
    char name[64];                  /* the group's name, NAME of that file */
    int begins_with_id_section;     /* its first section line is .id_NAME */
    int includes;                   /* its include lines so far */
    int sections;                   /* its section lines so far */
    int has_unit;                   /* it includes @OUT@\NAME.OBJ */
} GROUP;

static char g_listed[MAX_FILES][MAX_PATH];     /* every file the script names, with its placeholder */
static int g_nlisted;
static int g_listed_group[MAX_FILES];           /* the overlay group of each (an index of g_groups), or -1 */
static GROUP g_groups[MAX_FILES];               /* the overlay groups, in script order */
static int g_ngroups;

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
    int named_by_x;                 /* -x names it */
    int linked;                     /* reached from an include line */
    int overlay;                    /* part of an overlay: reached from an overlay group or from -x */
    int reached_by_x;               /* -x names it, or a source that #includes it, directly or not */
} SOURCE;

static SOURCE g_sources[MAX_FILES];
static int g_nsources;

static void die(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "gen_linkscript: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    exit(1);
}

/* every component: 1-8 characters, then at most one dot and 1-3 characters, none of them blank */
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

/*
    name = a file as the script names it, with backslashes only. Checks that the file is there and returns its DOS
    path.
*/
static void resolve_file(const char* name, const char* outdir, int line, char* dos, size_t dossize)
{
    static SDKROOTS roots;
    if (!roots.psyq_3_5[0])
    {
        sdkroot_load(&roots);
    }
    const struct
    {
        const char* prefix;
        const char* folder;
        const char* drive;
    } dirs[] =
    {
        { OUT_PREFIX, outdir, DOS_OUT_DRIVE },
        { CUSTOM_SDK "\\", CUSTOM_SDK, DOS_CUSTOM_DRIVE },
        { "@PSYQ_3_5@\\", roots.psyq_3_5, DOS_PSYQ_3_5_DRIVE },
    };
    int d = 0;
    while (d < 3 && strncmp(name, dirs[d].prefix, strlen(dirs[d].prefix)) != 0)
    {
        d++;
    }
    if (d == 3)
    {
        die(SCRIPT ":%d: \"%s\" does not start with @OUT@\\, " CUSTOM_SDK "\\ or @PSYQ_3_5@\\", line, name);
    }
    const char* rest = name + strlen(dirs[d].prefix);
    for (int i = 0; i < g_nlisted; i++)
    {
        if (_stricmp(g_listed[i], name) == 0)
        {
            die(SCRIPT ":%d: \"%s\" is listed twice", line, name);
        }
    }
    if (g_nlisted == MAX_FILES)
    {
        die(SCRIPT " names too many files");
    }
    snprintf(g_listed[g_nlisted++], MAX_PATH, "%s", name);

    if (!is_8_3(rest))
    {
        die(SCRIPT ":%d: %s is not an 8.3 path, which the DOS linker needs", line, rest);
    }
    char host[2 * MAX_PATH];
    snprintf(host, sizeof host, "%s\\%s", dirs[d].folder, rest);
    if (GetFileAttributesA(host) == INVALID_FILE_ATTRIBUTES)
    {
        die(SCRIPT ":%d: there is no %s (not built, or check tools\\sdkroot.ini)", line, host);
    }
    snprintf(dos, dossize, "%s:\\%s", dirs[d].drive, rest);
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
    int in_outdir = strncmp(name, OUT_PREFIX, OUT_PREFIX_LEN) == 0;
    const char* rest = in_outdir ? name + OUT_PREFIX_LEN : name;
    const char* dot = strrchr(name, '.');
    if (!in_outdir || strchr(rest, '\\') || !dot || _stricmp(dot, ".BIN") != 0)
    {
        die(SCRIPT ":%d: \"%s\" is not @OUT@\\NAME.BIN", number, name);
    }
    if (!is_8_3(rest))
    {
        die(SCRIPT ":%d: %s is not an 8.3 name, which the DOS linker needs", number, rest);
    }
    for (int i = 0; i < g_ngroups; i++)
    {
        if (_stricmp(g_groups[i].file, name) == 0)
        {
            die(SCRIPT ":%d: two groups write \"%s\"", number, name);
        }
    }
    if (g_ngroups == MAX_FILES)
    {
        die(SCRIPT " writes too many files");
    }
    GROUP* group = &g_groups[g_ngroups++];
    snprintf(group->file, sizeof group->file, "%s", name);
    snprintf(group->name, sizeof group->name, "%.*s", (int)(dot - rest), rest);
    if (memchr(line, '@', (size_t)(open - line)) || strchr(close, '@'))
    {
        die(SCRIPT ":%d: a placeholder outside the quoted file name", number);
    }
    fprintf(out, "%.*s" DOS_OUT_DRIVE ":\\%s%s\r\n", (int)(open - line), line, rest, close);
}

static int find_listed(const char* name)
{
    for (int i = 0; i < g_nlisted; i++)
    {
        if (_stricmp(g_listed[i], name) == 0)
        {
            return i;
        }
    }
    return -1;
}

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

/* the whole file, ending in a zero, with every comment replaced by blanks; line ends stay */
static char* read_without_comments(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        die("cannot open %s", path);
    }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* text = (char*)malloc((size_t)n + 1);
    if (!text || fread(text, 1, (size_t)n, f) != (size_t)n)
    {
        die("cannot read %s", path);
    }
    fclose(f);
    text[n] = 0;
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
    return text;
}

/* notes the .C files that the source s #includes */
static void read_includes(int s)
{
    char* text = read_without_comments(g_sources[s].path);
    int depth = 0;
    int number = 0;
    for (char* line = text; line; )
    {
        char* next = strchr(line, '\n');
        if (next)
        {
            *next++ = 0;
        }
        number++;
        const char* p = line + strspn(line, " \t");
        line = next;
        if (*p != '#')
        {
            continue;
        }
        p++;
        p += strspn(p, " \t");
        if (strncmp(p, "if", 2) == 0)
        {
            depth++;
        }
        else if (strncmp(p, "endif", 5) == 0)
        {
            depth--;
        }
        else if (strncmp(p, "include", 7) == 0)
        {
            p += 7;
            p += strspn(p, " \t");
            if (*p != '"' && *p != '<')
            {
                continue;
            }
            const char* open = p + 1;
            const char* close = strchr(open, *p == '"' ? '"' : '>');
            if (!close || close - open < 2 || _strnicmp(close - 2, ".C", 2) != 0)
            {
                continue;
            }
            const char* base = close;
            while (base > open && base[-1] != '\\' && base[-1] != '/')
            {
                base--;
            }
            char file[64];
            snprintf(file, sizeof file, "%.*s", (int)(close - base), base);
            if (depth != 0)
            {
                die("%s:%d: #include of %s inside a conditional", g_sources[s].path, number, file);
            }
            int t = find_source(file);
            if (t < 0)
            {
                die("%s:%d: there is no source %s", g_sources[s].path, number, file);
            }
            if (g_sources[s].nincluded == MAX_INCLUDED)
            {
                die("%s includes too many sources", g_sources[s].path);
            }
            g_sources[s].included[g_sources[s].nincluded++] = t;
            g_sources[t].includer = s;
        }
    }
    free(text);
}

static void find_sources(void)
{
    static const char* const DIRS[] = { "Bio2\\prog", "Bio2\\def" };
    static const char* const EXTENSIONS[] = { "C", "S" };
    for (int e = 0; e < 2; e++)
    {
        for (int d = 0; d < 2; d++)
        {
            char pattern[MAX_PATH];
            snprintf(pattern, sizeof pattern, "%s\\*.%s", DIRS[d], EXTENSIONS[e]);
            WIN32_FIND_DATAA fd;
            HANDLE h = FindFirstFileA(pattern, &fd);
            if (h == INVALID_HANDLE_VALUE)
            {
                continue;
            }
            do
            {
                if (g_nsources == MAX_FILES)
                {
                    die("too many sources");
                }
                SOURCE* src = &g_sources[g_nsources];
                snprintf(src->file, sizeof src->file, "%s", fd.cFileName);
                snprintf(src->path, sizeof src->path, "%s\\%s", DIRS[d], fd.cFileName);
                snprintf(src->stem, sizeof src->stem, "%s", fd.cFileName);
                char* dot = strrchr(src->stem, '.');
                if (dot)
                {
                    *dot = 0;
                }
                src->is_c = e == 0;
                src->includer = -1;
                for (int i = 0; i < g_nsources; i++)
                {
                    if (_stricmp(g_sources[i].stem, src->stem) == 0)
                    {
                        die("two sources are named %s", src->stem);
                    }
                }
                g_nsources++;
            } while (FindNextFileA(h, &fd));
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

enum { REACH_LINKED, REACH_OVERLAY, REACH_BY_X };

/* marks the source s and everything that it #includes, directly or not */
static void reach(int s, int what)
{
    int* mark = what == REACH_LINKED ? &g_sources[s].linked
                : what == REACH_OVERLAY ? &g_sources[s].overlay : &g_sources[s].reached_by_x;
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

static int has_object(const char* outdir, const char* stem)
{
    char path[2 * MAX_PATH];
    snprintf(path, sizeof path, "%s\\%s.OBJ", outdir, stem);
    return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES;
}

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

/* the sources: every one must be reached, and every game object linked must have one */
static void check_sources(const char* outdir, char** x_names, int nx_names)
{
    int bad = 0;
    find_sources();
    for (int k = 0; k < nx_names; k++)
    {
        char file[80];
        snprintf(file, sizeof file, "%s.C", x_names[k]);
        int s = find_source(file);
        if (s < 0)
        {
            die("-x names %s, and there is no %s", x_names[k], file);
        }
        g_sources[s].named_by_x = 1;
    }

    /* the include lines of game objects */
    for (int i = 0; i < g_nlisted; i++)
    {
        if (_strnicmp(g_listed[i], OUT_PREFIX, OUT_PREFIX_LEN) != 0)
        {
            continue;
        }
        const char* rest = g_listed[i] + OUT_PREFIX_LEN;
        if (strchr(rest, '\\'))
        {
            continue;
        }
        char stem[MAX_PATH];
        snprintf(stem, sizeof stem, "%s", rest);
        char* dot = strrchr(stem, '.');
        if (!dot || _stricmp(dot, ".OBJ") != 0)
        {
            die(SCRIPT " names %s, which is not an object", g_listed[i]);
        }
        *dot = 0;
        int group = g_listed_group[i];
        if (group >= 0 && is_id_object(stem, &g_groups[group]))
        {
            continue;
        }
        for (int g = 0; g < g_ngroups; g++)
        {
            if (is_id_object(stem, &g_groups[g]))
            {
                die(SCRIPT " includes %s, the ID object of the group %s, outside that group", g_listed[i],
                    g_groups[g].name);
            }
        }
        int s = 0;
        while (s < g_nsources && _stricmp(g_sources[s].stem, stem) != 0)
        {
            s++;
        }
        if (s == g_nsources)
        {
            fprintf(stderr, "gen_linkscript: " SCRIPT " links %s, which has no source (deleted or renamed): its "
                            "object may be stale\n", g_listed[i]);
            bad++;
            continue;
        }
        g_sources[s].listed = 1;
        g_sources[s].in_main = group < 0;
    }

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
        if (g_sources[i].named_by_x)
        {
            reach(i, REACH_BY_X);
            reach(i, REACH_OVERLAY);
        }
    }

    for (int i = 0; i < g_nsources; i++)
    {
        const SOURCE* src = &g_sources[i];
        const char* includer_name = src->includer >= 0 ? g_sources[src->includer].file : "";
        if (!src->linked && !src->reached_by_x)
        {
            fprintf(stderr, "gen_linkscript: the source %s would not be linked: " SCRIPT " has no include of "
                            "\"@OUT@\\%s.OBJ\", no linked source #includes it, and -x (OVL_NAMES) does not name it\n",
                    src->file, src->stem);
            bad++;
        }
        if (src->nincluded && !src->overlay)
        {
            fprintf(stderr, "gen_linkscript: %s #includes a .C: only the source of an overlay may\n", src->file);
            bad++;
        }
        if (src->listed && src->includer >= 0)
        {
            fprintf(stderr, "gen_linkscript: %s #includes %s, which " SCRIPT " includes as well\n", includer_name,
                    src->file);
            bad++;
        }
        if (src->listed && src->reached_by_x)
        {
            fprintf(stderr, "gen_linkscript: %s is linked, but -x (OVL_NAMES) names it or a source that #includes "
                            "it\n", src->file);
            bad++;
        }
        if (src->includer >= 0 && has_object(outdir, src->stem))
        {
            fprintf(stderr, "gen_linkscript: %s #includes %s, which also has its own compile line (%s\\%s.OBJ "
                            "exists): remove that line\n", includer_name, src->file, outdir, src->stem);
            bad++;
        }
        if (src->named_by_x && src->includer >= 0)
        {
            fprintf(stderr, "gen_linkscript: -x (OVL_NAMES) names %s, which %s #includes: take it off the list\n",
                    src->file, includer_name);
            bad++;
        }
        if (src->named_by_x && src->includer < 0 && !has_object(outdir, src->stem))
        {
            fprintf(stderr, "gen_linkscript: -x (OVL_NAMES) names %s, which has no compile line (there is no "
                            "%s\\%s.OBJ)\n", src->file, outdir, src->stem);
            bad++;
        }
    }
    if (bad)
    {
        die("%d disagreements between " SCRIPT " and the sources", bad);
    }
}

int main(int argc, char** argv)
{
    if (argc < 2 || (argc > 2 && strcmp(argv[2], "-x") != 0))
    {
        fprintf(stderr, "usage: gen_linkscript OUTDIR [-x UNIT...]\n");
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
    char line[1024];
    int number = 0;
    int group = -1;             /* the overlay group that the lines belong to, or -1 for the main executable */
    while (fgets(line, sizeof line, in))
    {
        number++;
        size_t n = strlen(line);
        while (n && (line[n - 1] == '\n' || line[n - 1] == '\r' || line[n - 1] == ' ' || line[n - 1] == '\t'))
        {
            line[--n] = 0;
        }
        const char* s = line + strspn(line, " \t");
        if (*s == 0 || *s == ';')
        {
            continue;
        }
        if ((_strnicmp(s, "include", 7) == 0 || _strnicmp(s, "inclib", 6) == 0)
            && (s[7] == ' ' || s[7] == '\t' || s[6] == ' ' || s[6] == '\t'))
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
            char dos[2 * MAX_PATH];
            resolve_file(name, outdir, number, dos, sizeof dos);
            g_listed_group[g_nlisted - 1] = group;
            if (group >= 0 && _strnicmp(s, "include", 7) == 0)
            {
                note_group_include(&g_groups[group], name, number);
            }
            fprintf(out, "\t%.*s\t\"%s\"\r\n", (int)strcspn(s, " \t"), s, dos);
        }
        else if (strstr(s, FILE_OPEN))
        {
            write_group_line(line, number, out);
            group = g_ngroups - 1;
        }
        else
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
    }
    fclose(in);
    if (fclose(out) != 0)
    {
        die("cannot write %s", scriptpath);
    }
    check_groups();
    check_sources(outdir, argv + 3, argc > 3 ? argc - 3 : 0);
    printf("gen_linkscript: %s written from " SCRIPT ", %d files, %d overlay files to write\n",
           scriptpath, g_nlisted, g_ngroups);
    return 0;
}
