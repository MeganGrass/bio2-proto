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
#include "toolutil.h"
#include "sdkroot.h"

#define DOSBOX_TIMEOUT_MS   (5 * 60 * 1000)

/* the configuration, up to the lines to run */
#define DOSBOX_CONFIG   "[sdl]\noutput=surface\n" \
                        "[dosbox]\nmemsize=32\n" \
                        "[cpu]\ncore=dynamic\ncycles=max\n" \
                        "[mixer]\nnosound=true\n" \
                        "[midi]\nmididevice=none\n" \
                        "[sblaster]\nsbtype=none\n" \
                        "[gus]\ngus=false\n" \
                        "[speaker]\npcspeaker=false\ntandy=off\ndisney=false\n" \
                        "[autoexec]\n"

/*
    Gets DOSBOX of sdkroot.ini into out; false if nothing is at that path. Exits if the ini or the line is missing.
*/
static int dosbox_locate(char* out, size_t outsz)
{
    char ini[MAX_PATH + 32];
    sdkroot_ini_path(ini, sizeof ini);
    sdkroot_ini_require(ini, "DOSBOX", out, outsz);
    return file_exists(out);
}

/*
    the full path of a directory, for a mount line, without a trailing backslash (a drive's root keeps it); false if
    it cannot be made
*/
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
    for (size_t i = 0; i < _countof(SCRATCH); i++)
    {
        char path[2 * MAX_PATH];
        snprintf(path, sizeof path, "%s\\%s", folder, SCRATCH[i]);
        DeleteFileA(path);
    }
}

/* writes the file at path (folder\BOX.CFG): the configuration, the lines to run and "exit"; false if it cannot */
static int dosbox_write_config(const char* path, const char* format, va_list args)
{
    FILE* f = fopen(path, "w");
    if (!f)
    {
        return 0;
    }
    fputs(DOSBOX_CONFIG, f);
    vfprintf(f, format, args);
    fprintf(f, "exit\n");
    return fclose(f) == 0;
}

/*
    Starts DOSBox on folder\BOX.CFG and waits for it, for DOSBOX_TIMEOUT_MS at the most: DOSBox 0.74 does not end by
    itself if something in it waits for input. Returns NULL when it has ended, or else what went wrong, in error.
*/
static const char* dosbox_start(const char* dosbox, const char* folder, char* error, size_t errorsz)
{
    char cmd[2 * MAX_PATH];
    snprintf(cmd, sizeof cmd, "\"%s\" -conf BOX.CFG -noconsole", dosbox);
    SetEnvironmentVariableA("SDL_VIDEODRIVER", "dummy");
    SetEnvironmentVariableA("SDL_AUDIODRIVER", "dummy");

    /*
        A job object: DOSBox ends with the tool, so a stopped build leaves no emulator running. The job's handle is
        left open on purpose; Windows closes it when the tool ends.
    */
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
    /* started suspended, so that it is in the job before it runs */
    if (!CreateProcessA(dosbox, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW | CREATE_SUSPENDED, NULL, folder, &si, &pi))
    {
        snprintf(error, errorsz, "cannot run DOSBox \"%s\" (check DOSBOX in tools\\sdkroot.ini)", dosbox);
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
        snprintf(error, errorsz, "DOSBox did not end within %d seconds", DOSBOX_TIMEOUT_MS / 1000);
        return error;
    }
    return NULL;
}

/*
    Runs the lines of the format string under DOSBox, in folder, and then "exit". Returns NULL when DOSBox has ended,
    or else what went wrong.
*/
static const char* dosbox_run(const char* dosbox, const char* folder, const char* format, ...)
{
    static char error[2 * MAX_PATH];
    char path[2 * MAX_PATH];
    snprintf(path, sizeof path, "%s\\BOX.CFG", folder);
    va_list args;
    va_start(args, format);
    int written = dosbox_write_config(path, format, args);
    va_end(args);
    if (!written)
    {
        snprintf(error, sizeof error, "cannot write %s", path);
        return error;
    }
    return dosbox_start(dosbox, folder, error, sizeof error);
}

#endif
