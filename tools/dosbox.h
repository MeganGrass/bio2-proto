/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\dosbox.h
 */

/*
    Shared helper: runs DOS commands under DOSBox 0.74 (DOSBOX in tools\sdkroot.ini), for the two tools that run a
    DOS program of PSY-Q 3.5: tools\doslink.c (PSYLINK) and tools\sdklibbuild.c (PSYLIB).

    The tool gives a folder and the lines to run, "mount" lines first. DOSBox runs them with no window (SDL's "dummy"
    video and audio drivers) and no console, from a configuration of its own, BOX.CFG, which is written into the
    folder. With -conf, DOSBox 0.74 does not read or change the user's configuration file.

    DOSBox's exit code says nothing about the commands: the caller must check what they were to make.
*/
#ifndef DOSBOX_H
#define DOSBOX_H
#include <stdarg.h>
#include "sdkroot.h"

#define DOSBOX_TIMEOUT_MS   (5 * 60 * 1000)

/* DOSBOX of sdkroot.ini; false if no file is there */
static int dosbox_locate(char* out, size_t outsz)
{
    char exe_dir[MAX_PATH];
    char ini[MAX_PATH + 32];
    sdkroot_exe_dir(exe_dir, sizeof exe_dir);
    snprintf(ini, sizeof ini, "%s\\sdkroot.ini", exe_dir);
    sdkroot_ini_require(ini, "DOSBOX", out, outsz);
    return GetFileAttributesA(out) != INVALID_FILE_ATTRIBUTES;
}

/* the full path of a directory, without a trailing backslash, for a mount line; false if it cannot be made */
static int dosbox_full_dir(const char* dir, char* out, size_t outsz)
{
    DWORD n = GetFullPathNameA(dir, (DWORD)outsz, out, NULL);
    if (!n || n >= outsz)
    {
        return 0;
    }
    while (n > 3 && (out[n - 1] == '\\' || out[n - 1] == '/'))
    {
        out[--n] = 0;
    }
    return 1;
}

/* deletes the configuration and the files that DOSBox itself writes into its folder */
static void dosbox_delete_scratch(const char* folder)
{
    static const char* const SCRATCH[] = { "BOX.CFG", "stdout.txt", "stderr.txt" };
    for (int i = 0; i < 3; i++)
    {
        char path[2 * MAX_PATH];
        snprintf(path, sizeof path, "%s\\%s", folder, SCRATCH[i]);
        DeleteFileA(path);
    }
}

/*
    Runs the lines of the format string under DOSBox, in folder, and then "exit". Returns NULL when DOSBox has ended,
    or else what went wrong. DOSBox 0.74 does not end by itself if something in it waits for input, so the process
    is watched.
*/
static const char* dosbox_run(const char* dosbox, const char* folder, const char* format, ...)
{
    static char error[2 * MAX_PATH];
    char path[2 * MAX_PATH];
    snprintf(path, sizeof path, "%s\\BOX.CFG", folder);
    FILE* f = fopen(path, "w");
    if (!f)
    {
        snprintf(error, sizeof error, "cannot write %s", path);
        return error;
    }
    fprintf(f,
            "[sdl]\noutput=surface\n"
            "[dosbox]\nmemsize=32\n"
            "[cpu]\ncore=dynamic\ncycles=max\n"
            "[mixer]\nnosound=true\n"
            "[midi]\nmididevice=none\n"
            "[sblaster]\nsbtype=none\n"
            "[gus]\ngus=false\n"
            "[speaker]\npcspeaker=false\ntandy=off\ndisney=false\n"
            "[autoexec]\n");
    va_list ap;
    va_start(ap, format);
    vfprintf(f, format, ap);
    va_end(ap);
    fprintf(f, "exit\n");
    if (fclose(f) != 0)
    {
        snprintf(error, sizeof error, "cannot write %s", path);
        return error;
    }

    char cmd[2 * MAX_PATH];
    snprintf(cmd, sizeof cmd, "\"%s\" -conf BOX.CFG -noconsole", dosbox);
    SetEnvironmentVariableA("SDL_VIDEODRIVER", "dummy");
    SetEnvironmentVariableA("SDL_AUDIODRIVER", "dummy");

    /* a job object: DOSBox ends with the tool, so a stopped build leaves no emulator running */
    HANDLE job = CreateJobObjectA(NULL, NULL);
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limit;
    memset(&limit, 0, sizeof limit);
    limit.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
    if (job)
    {
        SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limit, sizeof limit);
    }

    STARTUPINFOA si;
    PROCESS_INFORMATION pi;
    memset(&si, 0, sizeof si);
    si.cb = sizeof si;
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    if (!CreateProcessA(dosbox, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW | CREATE_SUSPENDED, NULL, folder, &si, &pi))
    {
        snprintf(error, sizeof error, "cannot run DOSBox \"%s\" (check DOSBOX in tools\\sdkroot.ini)", dosbox);
        return error;
    }
    if (job)
    {
        AssignProcessToJobObject(job, pi.hProcess);
    }
    ResumeThread(pi.hThread);
    DWORD ended = WaitForSingleObject(pi.hProcess, DOSBOX_TIMEOUT_MS);
    if (ended != WAIT_OBJECT_0)
    {
        TerminateProcess(pi.hProcess, 1);
        WaitForSingleObject(pi.hProcess, 10000);
    }
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);
    if (ended != WAIT_OBJECT_0)
    {
        snprintf(error, sizeof error, "DOSBox did not end within %d seconds", DOSBOX_TIMEOUT_MS / 1000);
        return error;
    }
    return NULL;
}

#endif
