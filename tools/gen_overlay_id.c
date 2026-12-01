/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\gen_overlay_id.c
 */

/*
    Writes one NAME_id.s stub per overlay, each a single word holding the overlay file's ID, the u32 that every
    overlay BIN starts with. The makefile has ASPSX assemble each into NAMEID.OBJ: the linker runs under DOSBox and
    takes only 8.3 names, and STAGE1_id.OBJ is too long. makefile.link places the section .id_NAME and that object
    first in the overlay's group.

    ENTRIES lists each overlay and its ID, and is where the IDs are defined.

    The stubs go into the output directory: argv[1], else the OUT environment variable, else OBJ\PSX. Missing
    directories are created, parents first.

    usage: gen_overlay_id [OUTDIR]   (run from the project root, like the makefile does)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>

typedef struct
{
    const char* name;               /* the overlay: NAME.BIN */
    unsigned int id;                /* the word that its file starts with */
} ENTRY;

static const ENTRY ENTRIES[] =
{
    { "TITLE", 0x0E },
    { "STAGE1", 0x0F },
    { "STAGE2", 0x10 },
    { "STAGE3", 0x11 },
    { "STAGE4", 0x12 },
    { "STAGE5", 0x13 },
    { "STAGE6", 0x14 },
};

/* creates every level of path (backslash- or slash-separated, relative) that does not exist yet */
static void make_dirs(const char* path)
{
    char part[300];
    size_t n = strlen(path);
    if (n >= sizeof part)
    {
        n = sizeof part - 1;
    }
    memcpy(part, path, n);
    part[n] = 0;
    for (size_t i = 1; i <= n; i++)
    {
        if (part[i] == '\\' || part[i] == '/' || part[i] == 0)
        {
            char c = part[i];
            part[i] = 0;
            _mkdir(part);
            part[i] = c;
        }
    }
}

int main(int argc, char** argv)
{
    const char* outdir = (argc > 1) ? argv[1] : getenv("OUT");
    if (!outdir || !outdir[0])
    {
        outdir = "OBJ\\PSX";
    }

    make_dirs(outdir);

    for (size_t i = 0; i < sizeof(ENTRIES) / sizeof(ENTRIES[0]); i++)
    {
        char path[300];
        snprintf(path, sizeof path, "%s\\%s_id.s", outdir, ENTRIES[i].name);
        FILE* o = fopen(path, "wb");
        if (!o)
        {
            fprintf(stderr, "gen_overlay_id: cannot write %s\n", path);
            return 1;
        }
        /* CR LF line ends: ASPSX rejects a bare LF */
        fprintf(o, "\t.section\t.id_%s\r\n", ENTRIES[i].name);
        fprintf(o, "\t.globl\t%s_id\r\n", ENTRIES[i].name);
        fprintf(o, "%s_id:\r\n", ENTRIES[i].name);
        fprintf(o, "\t.word\t0x%02x\r\n", ENTRIES[i].id);
        if (fclose(o) != 0)
        {
            fprintf(stderr, "gen_overlay_id: cannot write %s\n", path);
            return 1;
        }
    }
    return 0;
}
