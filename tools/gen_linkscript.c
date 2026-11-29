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

    It stops if the script and the sources disagree:
      - an include or inclib line names a file outside those three directories, or one twice;
      - a source (Bio2\prog and Bio2\def, .C and .S, but not the overlay units named by -x) has no
        include line "@OUT@\NAME.OBJ": it would be built and not linked;
      - an include line "@OUT@\NAME.OBJ" has no source, or names a unit named by -x: such a unit is in no group
        yet;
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

#define SCRIPT      "makefile.link"
#define CUSTOM_SDK  "tools\\custom-sdk"
#define MAX_FILES   600

static char g_listed[MAX_FILES][MAX_PATH];     /* every file the script names, with its placeholder */
static int g_nlisted;
static char g_written[MAX_FILES][MAX_PATH];    /* every file an overlay group writes, with its placeholder */
static int g_nwritten;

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
        { "@OUT@\\", outdir, DOS_OUT_DRIVE },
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
    line = a script line whose file("...") names the file an overlay group writes; writes the line to out with the
    DOS path
*/
static void write_group_line(const char* line, int number, FILE* out)
{
    const char* open = strstr(line, "file(\"") + 6;
    const char* close = strchr(open, '"');
    if (!close || close[1] != ')' || strstr(close, "file("))
    {
        die(SCRIPT ":%d: expected one file(\"name\")", number);
    }
    char name[MAX_PATH];
    snprintf(name, sizeof name, "%.*s", (int)(close - open), open);
    const char* rest = name + 6;
    const char* dot = strrchr(name, '.');
    if (strncmp(name, "@OUT@\\", 6) != 0 || strchr(rest, '\\') || !dot || _stricmp(dot, ".BIN") != 0)
    {
        die(SCRIPT ":%d: \"%s\" is not @OUT@\\NAME.BIN", number, name);
    }
    if (!is_8_3(rest))
    {
        die(SCRIPT ":%d: %s is not an 8.3 name, which the DOS linker needs", number, rest);
    }
    for (int i = 0; i < g_nwritten; i++)
    {
        if (_stricmp(g_written[i], name) == 0)
        {
            die(SCRIPT ":%d: two groups write \"%s\"", number, name);
        }
    }
    if (g_nwritten == MAX_FILES)
    {
        die(SCRIPT " writes too many files");
    }
    snprintf(g_written[g_nwritten++], MAX_PATH, "%s", name);
    if (memchr(line, '@', (size_t)(open - line)) || strchr(close, '@'))
    {
        die(SCRIPT ":%d: a placeholder outside the quoted file name", number);
    }
    fprintf(out, "%.*s" DOS_OUT_DRIVE ":\\%s%s\r\n", (int)(open - line), line, rest, close);
}

static int listed(const char* name)
{
    for (int i = 0; i < g_nlisted; i++)
    {
        if (_stricmp(g_listed[i], name) == 0)
        {
            return 1;
        }
    }
    return 0;
}

static int is_overlay(const char* stem, char** overlays, int count)
{
    for (int i = 0; i < count; i++)
    {
        if (_stricmp(overlays[i], stem) == 0)
        {
            return 1;
        }
    }
    return 0;
}

/* the sources: every one must be linked, and every game object linked must have one */
static void check_sources(char** overlays, int noverlays)
{
    static const char* const PATTERNS[] = { "Bio2\\prog\\*.C", "Bio2\\def\\*.C", "Bio2\\prog\\*.S", "Bio2\\def\\*.S" };
    static char stems[MAX_FILES][64];
    int nstems = 0;
    for (int p = 0; p < 4; p++)
    {
        WIN32_FIND_DATAA fd;
        HANDLE h = FindFirstFileA(PATTERNS[p], &fd);
        if (h == INVALID_HANDLE_VALUE)
        {
            continue;
        }
        do
        {
            char stem[64];
            snprintf(stem, sizeof stem, "%s", fd.cFileName);
            char* dot = strrchr(stem, '.');
            if (dot)
            {
                *dot = 0;
            }
            if (is_overlay(stem, overlays, noverlays))
            {
                continue;
            }
            for (int i = 0; i < nstems; i++)
            {
                if (_stricmp(stems[i], stem) == 0)
                {
                    die("two sources are named %s", stem);
                }
            }
            if (nstems == MAX_FILES)
            {
                die("too many sources");
            }
            strcpy(stems[nstems++], stem);
        } while (FindNextFileA(h, &fd));
        FindClose(h);
    }
    int bad = 0;
    for (int i = 0; i < nstems; i++)
    {
        char name[MAX_PATH];
        snprintf(name, sizeof name, "@OUT@\\%s.OBJ", stems[i]);
        if (!listed(name))
        {
            fprintf(stderr, "gen_linkscript: the source %s would not be linked: " SCRIPT " has no include of \"%s\"\n",
                    stems[i], name);
            bad++;
        }
    }
    for (int i = 0; i < g_nlisted; i++)
    {
        const char* rest = g_listed[i] + 6;
        if (_strnicmp(g_listed[i], "@OUT@\\", 6) != 0 || strchr(rest, '\\'))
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
        int found = 0;
        for (int k = 0; k < nstems; k++)
        {
            found |= _stricmp(stems[k], stem) == 0;
        }
        if (!found)
        {
            fprintf(stderr, "gen_linkscript: " SCRIPT " links %s, which has no source to link (deleted, renamed or "
                            "named by -x): its object may be stale\n", g_listed[i]);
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
            fprintf(out, "\t%.*s\t\"%s\"\r\n", (int)strcspn(s, " \t"), s, dos);
        }
        else if (strstr(s, "file(\""))
        {
            write_group_line(line, number, out);
        }
        else
        {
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
    check_sources(argv + 3, argc > 3 ? argc - 3 : 0);
    printf("gen_linkscript: %s written from " SCRIPT ", %d files, %d overlay files to write\n",
           scriptpath, g_nlisted, g_nwritten);
    return 0;
}
