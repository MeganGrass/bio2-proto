/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\sdkroot.h
 */

/*
    Shared helper: loads each PSY-Q SDK install root from tools\sdkroot.ini, read next to the
    executable, and any other key of that file that a tool asks for (tools\dosbox.h: DOSBOX).
    sdkroot.ini is the only place these paths live for the tools; a missing ini or a missing key
    is an error, with no built-in default. Also here: the DOS drive letters that the tools which
    use DOSBox agree on.
*/
#ifndef SDKROOT_H
#define SDKROOT_H
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
    The drives that DOSBox gets. For the link (tools\doslink.c mounts them, tools\gen_linkscript.c writes paths on
    them): the output directory, the PSY-Q 3.5 installation and tools\custom-sdk, the last two read-only. For PSYLIB
    (tools\sdklibbuild.c) the output drive is tools\custom-sdk, which it writes, and the PSY-Q 3.5 installation is
    read-only.
*/
#define DOS_OUT_DRIVE       "C"
#define DOS_PSYQ_3_5_DRIVE  "S"
#define DOS_CUSTOM_DRIVE    "T"

typedef struct
{
    char psyq_4_0[MAX_PATH];        /* PSYQ_4_0: preprocessor and assembler */
    char psyq_3_5[MAX_PATH];        /* PSYQ_3_5: headers, libraries, linker and librarian */
} SDKROOTS;

/* the folder of this executable, without a trailing backslash; "." if it cannot be found */
static void sdkroot_exe_dir(char* out, size_t outsz)
{
    char path[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, path, sizeof path);
    if (n == 0 || n >= sizeof path)
    {
        strncpy(out, ".", outsz);
        return;
    }
    char* slash = strrchr(path, '\\');
    if (slash)
    {
        *slash = 0;
    }
    else
    {
        strcpy(path, ".");
    }
    strncpy(out, path, outsz - 1);
    out[outsz - 1] = 0;
}

/*
    Gets the value of key from the ini at ini_path. A line reads KEY=value: blanks and tabs may stand ahead of KEY, none
    between it and '=', those at the end of the value are dropped, and '#' starts a comment anywhere in a line (so a
    value cannot hold one). The first line of the key counts. Exits with a clear message if the ini or the key is
    missing, or the key's value is empty -- no hardcoded fallback path.
*/
static void sdkroot_ini_require(const char* ini_path, const char* key, char* out, size_t outsz)
{
    FILE* f = fopen(ini_path, "rb");
    if (!f)
    {
        fprintf(stderr, "sdkroot: %s not found. Create it with one line per PSY-Q revision, e.g.\n"
                         "  %s=C:\\path\\to\\your\\PSY-Q_4_0\n", ini_path, key);
        exit(1);
    }
    size_t keylen = strlen(key);
    char line[512];
    while (fgets(line, sizeof line, f))
    {
        char* h = strchr(line, '#');
        if (h)
        {
            *h = 0;
        }
        char* s = line;
        while (*s == ' ' || *s == '\t')
        {
            s++;
        }
        if (strncmp(s, key, keylen) == 0 && s[keylen] == '=')
        {
            char* val = s + keylen + 1;
            size_t vl = strlen(val);
            while (vl > 0 && (val[vl - 1] == '\n' || val[vl - 1] == '\r' || val[vl - 1] == ' ' || val[vl - 1] == '\t'))
            {
                val[--vl] = 0;
            }
            if (vl > 0)
            {
                strncpy(out, val, outsz - 1);
                out[outsz - 1] = 0;
                fclose(f);
                return;
            }
            break;
        }
    }
    fclose(f);
    fprintf(stderr, "sdkroot: %s has no %s= line. Add one, e.g.\n"
                     "  %s=C:\\path\\to\\your\\%s\n", ini_path, key, key, key);
    exit(1);
}

/* the path of sdkroot.ini, which lies next to this executable */
static void sdkroot_ini_path(char* out, size_t outsz)
{
    char exe_dir[MAX_PATH];
    sdkroot_exe_dir(exe_dir, sizeof exe_dir);
    snprintf(out, outsz, "%s\\sdkroot.ini", exe_dir);
}

/*
    Fills every field of r from tools\sdkroot.ini next to this executable. Exits with a clear
    message if the ini or either key is missing.
*/
static void sdkroot_load(SDKROOTS* r)
{
    char ini_path[MAX_PATH + 32];
    sdkroot_ini_path(ini_path, sizeof ini_path);
    sdkroot_ini_require(ini_path, "PSYQ_4_0", r->psyq_4_0, sizeof r->psyq_4_0);
    sdkroot_ini_require(ini_path, "PSYQ_3_5", r->psyq_3_5, sizeof r->psyq_3_5);
}

/*
    Returns a heap copy of s with every '\' turned into '/'. ccps builds its paths into the SDK from
    such copies, the preprocessor's -I folders among them. The result is the caller's to free.
*/
static char* sdkroot_to_fwd(const char* s)
{
    char* r = (char*)malloc(strlen(s) + 1);
    size_t i = 0;
    for (; s[i]; i++)
    {
        r[i] = (s[i] == '\\') ? '/' : s[i];
    }
    r[i] = 0;
    return r;
}

#endif
