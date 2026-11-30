/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\doslink.c
 */

/*
    Links the main executable and the overlays with PSY-Q 3.5's PSYLINK 2.37, a DOS program, under DOSBox (DOSBOX in
    tools\sdkroot.ini).

    OUTDIR holds PSX.LNK (tools\gen_linkscript.exe) and the game objects it names. tools\dosbox.h runs DOSBox there,
    with no window and a configuration of its own. DOSBox sees three drives (sdkroot.h): OUTDIR, which the linker
    writes to; the PSY-Q 3.5 installation of tools\sdkroot.ini, from which the linker itself (PSYQ\PSYLINK.EXE) and
    the SDK files that the script names are read where they are installed; and tools\custom-sdk. The last two are
    mounted as CD-ROM drives, on which DOSBox refuses every write.

    DOSBox's exit code says nothing about the link. The link counts as done only if the linker's log says it
    completed with "0 error(s)" and has no error line, and PSX.CPE, PSX.MAP, PSX.SYM and the file of every overlay
    group (the file("...") names of PSX.LNK) were written. They are deleted before the link starts. On any failure,
    and when DOSBox does not end in time, the tool exits nonzero and leaves no PSX.CPE, PSX.MAP, PSX.SYM, PSX.EXE or
    .BIN in OUTDIR.

    usage (from the project root):  doslink OUTDIR
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "sdkroot.h"
#include "dosbox.h"

#define LINKER          "PSYQ\\PSYLINK.EXE"
#define CUSTOM_SDK      "tools\\custom-sdk"
/* /n: PSYLINK's default limit on the number of modules is too low for this link */
#define OPTIONS         "/c /m /n 1024"
#define MAX_OVERLAYS    256

static const char* const OUTPUTS[] = { "PSX.CPE", "PSX.MAP", "PSX.SYM" };

static const char* g_outdir;
static char g_overlays[MAX_OVERLAYS][MAX_PATH];     /* the files the overlay groups write, relative to OUTDIR */
static int g_noverlays;

static void delete_output(const char* name)
{
    char path[MAX_PATH];
    snprintf(path, sizeof path, "%s\\%s", g_outdir, name);
    if (!DeleteFileA(path) && GetLastError() != ERROR_FILE_NOT_FOUND && GetLastError() != ERROR_PATH_NOT_FOUND)
    {
        fprintf(stderr, "doslink: cannot delete %s: it is NOT the result of this build\n", path);
        exit(1);
    }
}

static void discard_outputs(void)
{
    static const char* const ALL[] = { "PSX.CPE", "PSX.MAP", "PSX.SYM", "PSX.EXE" };
    for (int i = 0; i < 4; i++)
    {
        delete_output(ALL[i]);
    }
    char pattern[MAX_PATH];
    snprintf(pattern, sizeof pattern, "%s\\*.BIN", g_outdir);
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        return;
    }
    do
    {
        delete_output(fd.cFileName);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

static void die(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "doslink: LINK FAILED: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    discard_outputs();
    exit(1);
}

static long file_size(const char* path)
{
    WIN32_FILE_ATTRIBUTE_DATA d;
    if (!GetFileAttributesExA(path, GetFileExInfoStandard, &d))
    {
        return -1;
    }
    return (long)d.nFileSizeLow;
}

/* reads the names of the files that the script's overlay groups write */
static void read_overlay_names(const char* script)
{
    FILE* f = fopen(script, "rb");
    if (!f)
    {
        die("cannot read %s (tools\\gen_linkscript.exe writes it)", script);
    }
    char line[1024];
    while (fgets(line, sizeof line, f))
    {
        const char* open = strstr(line, "file(\"");
        if (!open)
        {
            continue;
        }
        open += 6;
        const char* close = strchr(open, '"');
        if (!close || strncmp(open, DOS_OUT_DRIVE ":\\", 3) != 0 || g_noverlays == MAX_OVERLAYS)
        {
            die("%s: a bad or one too many file(...) names", script);
        }
        snprintf(g_overlays[g_noverlays++], MAX_PATH, "%.*s", (int)(close - open - 3), open + 3);
    }
    fclose(f);
}

/* the linker must have written the file, in the directory folder, with at least minsize bytes */
static void check_output(const char* folder, const char* name, long minsize)
{
    char path[2 * MAX_PATH];
    snprintf(path, sizeof path, "%s\\%s", folder, name);
    if (file_size(path) < minsize)
    {
        die("the linker did not write %s", path);
    }
}

/* the full path of a directory, without a trailing backslash, for a DOSBox mount line */
static void full_dir(const char* dir, char* out, size_t outsz)
{
    if (!dosbox_full_dir(dir, out, outsz))
    {
        die("bad directory %s", dir);
    }
}

static int contains_nocase(const char* line, const char* word)
{
    size_t n = strlen(word);
    for (; *line; line++)
    {
        if (_strnicmp(line, word, n) == 0)
        {
            return 1;
        }
    }
    return 0;
}

/* prints the linker's log; true if it reports a complete link without errors */
static int read_log(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        die("the linker wrote no log (%s): it did not run", path);
    }
    int completed = 0;
    int no_errors = 0;
    int error_lines = 0;
    char line[1024];
    while (fgets(line, sizeof line, f))
    {
        line[strcspn(line, "\r\n")] = 0;
        if (line[0] == 0)
        {
            continue;
        }
        printf("%s\n", line);
        if (strcmp(line, "Linking completed.") == 0)
        {
            completed = 1;
        }
        else if (strncmp(line, "0 error(s)", 10) == 0)
        {
            no_errors = 1;
        }
        else if (contains_nocase(line, "error") || contains_nocase(line, "Too many")
                 || contains_nocase(line, "Unknown option"))
        {
            error_lines++;
        }
    }
    fclose(f);
    fflush(stdout);
    return completed && no_errors && !error_lines;
}

int main(int argc, char** argv)
{
    if (argc != 2)
    {
        fprintf(stderr, "usage: doslink OUTDIR\n");
        return 2;
    }
    g_outdir = argv[1];
    discard_outputs();

    char dosbox[MAX_PATH];
    if (!dosbox_locate(dosbox, sizeof dosbox))
    {
        die("there is no DOSBox at \"%s\" (DOSBOX in tools\\sdkroot.ini)", dosbox);
    }

    SDKROOTS roots;
    sdkroot_load(&roots);
    char folder[MAX_PATH];
    char psyq35[MAX_PATH];
    char custom[MAX_PATH];
    full_dir(g_outdir, folder, sizeof folder);
    full_dir(roots.psyq_3_5, psyq35, sizeof psyq35);
    full_dir(CUSTOM_SDK, custom, sizeof custom);

    char path[2 * MAX_PATH];
    snprintf(path, sizeof path, "%s\\" LINKER, psyq35);
    if (file_size(path) <= 0)
    {
        die("there is no %s (PSYQ_3_5 in tools\\sdkroot.ini)", path);
    }
    snprintf(path, sizeof path, "%s\\PSX.LNK", folder);
    if (file_size(path) <= 0)
    {
        die("%s does not exist (tools\\gen_linkscript.exe writes it)", path);
    }
    read_overlay_names(path);
    for (int i = 0; i < g_noverlays; i++)
    {
        snprintf(path, sizeof path, "%s\\%s", folder, g_overlays[i]);
        DeleteFileA(path);
        if (file_size(path) >= 0)
        {
            die("cannot delete %s", path);
        }
    }
    snprintf(path, sizeof path, "%s\\LINK.LOG", folder);
    DeleteFileA(path);
    if (file_size(path) >= 0)
    {
        die("cannot delete %s", path);
    }

    printf("doslink: PSYLINK 2.37 " OPTIONS " @PSX.LNK under DOSBox, in %s\n", g_outdir);
    fflush(stdout);
    const char* error = dosbox_run(dosbox, folder,
                                   "mount " DOS_OUT_DRIVE " \"%s\"\n"
                                   "mount " DOS_PSYQ_3_5_DRIVE " \"%s\" -t cdrom\n"
                                   "mount " DOS_CUSTOM_DRIVE " \"%s\" -t cdrom\n"
                                   DOS_OUT_DRIVE ":\n"
                                   DOS_PSYQ_3_5_DRIVE ":\\" LINKER " " OPTIONS
                                   " @PSX.LNK,PSX.CPE,PSX.SYM,PSX.MAP > LINK.LOG\n",
                                   folder, psyq35, custom);
    if (error)
    {
        die("%s", error);
    }

    snprintf(path, sizeof path, "%s\\LINK.LOG", folder);
    if (!read_log(path))
    {
        die("the linker's log (%s) does not report a complete link with 0 errors", path);
    }
    for (int i = 0; i < 3; i++)
    {
        check_output(folder, OUTPUTS[i], 65);
    }
    for (int i = 0; i < g_noverlays; i++)
    {
        check_output(folder, g_overlays[i], 1);
    }
    /* the configuration and the files that DOSBox itself writes are of no use after a good link */
    dosbox_delete_scratch(folder);
    return 0;
}
