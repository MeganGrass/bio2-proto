/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\bssfill.c
 */

/*
    Makes the stand-ins for the bytes of .bss that no source defines, and checks where the linker put every
    uninitialised global.

    PSY-Q 3.5's PSYLINK 2.37 places uninitialised globals ("commons") after all .bss, in ascending order of the
    hash bucket of their names, each on a 4-byte boundary. A stretch that no source defines can therefore only be
    held by a common whose name sorts into its place. These stand-ins are not game objects: no source declares,
    defines or refers to them, and their bytes count as .bss without a source. Bio2\config\bssfill.txt lists them
    (HOLD lines) together with every other common (COMMON lines).

    Two commons of one bucket lie in the reverse of the order in which the linker first sees their names, object by
    object. So a stand-in that must lie above a game global of its bucket is declared by the object that
    makefile.link includes first (A, HOLDA), and any other one by the object that it includes after the game's
    objects (Z, HOLDZ).

    usage: bssfill gen TABLE OUTDIR     write OUTDIR\HOLDA.s and OUTDIR\HOLDZ.s
           bssfill check TABLE MAP DIR  after the link: every HOLD and COMMON line must be at its address in MAP,
                                        and .bss must end at END; no object of DIR, the linked game objects, may
                                        declare, define or refer to a stand-in's name

    TABLE:  '#' comment lines
            HOLD A|Z address size name  a stand-in; name is unsourced_<address, 8 hexadecimal digits>_<letters or
                                        digits>, and the characters after the address put it in its bucket
            COMMON address name         a common that C or an SDK library member declares
            END address                 where .bss ends
*/
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

#define MAX_ENTRIES 2000
#define MAX_NAME    96

/* record types of a PSY-Q LNK object that name a symbol */
#define LNK_XDEF    12      /* a definition */
#define LNK_XREF    14      /* a reference */
#define LNK_XBSS    48      /* a common */

typedef struct
{
    int hold;                   /* 'A' or 'Z' for a HOLD line, 0 for a COMMON line */
    unsigned address;
    unsigned size;              /* HOLD lines only */
    char name[MAX_NAME];
} ENTRY;

static ENTRY g_entries[MAX_ENTRIES];
static int g_nentries;
static unsigned g_end;          /* the END line */

static void die(const char* fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "bssfill: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    exit(1);
}

/* true if name is unsourced_<address>_<one or more letters or digits> */
static int is_stand_in_name(const char* name, unsigned address)
{
    char prefix[32];
    snprintf(prefix, sizeof prefix, "unsourced_%08X_", address);
    size_t n = strlen(prefix);
    if (strncmp(name, prefix, n) != 0 || name[n] == 0)
    {
        return 0;
    }
    for (const char* p = name + n; *p; p++)
    {
        if (!isalnum((unsigned char)*p))
        {
            return 0;
        }
    }
    return 1;
}

/* reads TABLE into g_entries and g_end */
static void read_table(const char* path)
{
    FILE* f = fopen(path, "r");
    if (!f)
    {
        die("cannot open %s", path);
    }
    char line[256];
    int number = 0;
    while (fgets(line, sizeof line, f))
    {
        number++;
        if (line[0] == '#' || line[strspn(line, " \t\r\n")] == 0)
        {
            continue;
        }
        ENTRY e;
        memset(&e, 0, sizeof e);
        char which;
        char extra[2];
        unsigned end;
        if (sscanf(line, "HOLD %c 0x%x 0x%x %95s %1s", &which, &e.address, &e.size, e.name, extra) == 4)
        {
            if ((which != 'A' && which != 'Z') || e.size == 0 || e.size % 4 != 0)
            {
                die("%s:%d: a HOLD line needs A or Z and a size that is a multiple of 4", path, number);
            }
            if (!is_stand_in_name(e.name, e.address))
            {
                die("%s:%d: the stand-in at 0x%08X must be named unsourced_%08X_...", path, number, e.address,
                    e.address);
            }
            e.hold = which;
        }
        else if (sscanf(line, "COMMON 0x%x %95s %1s", &e.address, e.name, extra) == 2)
        {
            if (strncmp(e.name, "unsourced_", 10) == 0)
            {
                die("%s:%d: %s is a stand-in's name: it belongs on a HOLD line", path, number, e.name);
            }
        }
        else if (sscanf(line, "END 0x%x %1s", &end, extra) == 1)
        {
            if (g_end || end == 0)
            {
                die("%s:%d: bad END line", path, number);
            }
            g_end = end;
            continue;
        }
        else
        {
            die("%s:%d: unknown line", path, number);
        }
        if (e.address % 4 != 0)
        {
            die("%s:%d: %s: a common starts on a 4-byte boundary", path, number, e.name);
        }
        for (int k = 0; k < g_nentries; k++)
        {
            if (strcmp(g_entries[k].name, e.name) == 0 || g_entries[k].address == e.address)
            {
                die("%s:%d: %s: the name or the address is listed twice", path, number, e.name);
            }
        }
        if (g_nentries == MAX_ENTRIES)
        {
            die("%s: too many lines", path);
        }
        g_entries[g_nentries++] = e;
    }
    fclose(f);
    if (!g_end)
    {
        die("%s has no END line", path);
    }
}

/* the stand-in of object which (A or Z) with the highest address below limit, or NULL */
static const ENTRY* next_stand_in(int which, unsigned limit)
{
    const ENTRY* best = NULL;
    for (int k = 0; k < g_nentries; k++)
    {
        const ENTRY* e = &g_entries[k];
        if (e->hold == which && e->address < limit && (!best || e->address > best->address))
        {
            best = e;
        }
    }
    return best;
}

static void generate(const char* outdir)
{
    unsigned total = 0;
    int count = 0;
    for (const char* set = "AZ"; *set; set++)
    {
        char which = *set;
        char path[600];
        snprintf(path, sizeof path, "%s\\HOLD%c.s", outdir, which);
        FILE* f = fopen(path, "wb");
        if (!f)
        {
            die("cannot write %s", path);
        }
        /*
            Highest address first. This matters only for two stand-ins of one object whose names have the same
            bucket and the same character sum: the one written first is placed higher.
        */
        for (const ENTRY* e = next_stand_in(which, ~0u); e; e = next_stand_in(which, e->address))
        {
            fprintf(f, "\t.comm\t%s,%u\r\n", e->name, e->size);
            total += e->size;
            count++;
        }
        if (fclose(f) != 0)
        {
            die("cannot write %s", path);
        }
    }
    printf("bssfill: UNFINISHED: %u bytes of .bss have no source yet (%d stand-ins)\n", total, count);
}

/* the length of the patch expression at d[at]; returns the position after it, or n + 1 if it is not one */
static size_t skip_expression(const unsigned char* d, size_t n, size_t at, int depth)
{
    if (at >= n || depth > 64)
    {
        return n + 1;
    }
    int op = d[at++];
    if (op == 0)
    {
        return at + 4;
    }
    if (op >= 2 && op <= 30 && op % 2 == 0)
    {
        return at + 2;
    }
    if (op >= 32 && op <= 72 && op % 2 == 0)
    {
        at = skip_expression(d, n, at, depth + 1);
        return skip_expression(d, n, at, depth + 1);
    }
    return n + 1;
}

/*
    The number of the object's definitions, references and commons that carry a stand-in's name. The object is in
    PSY-Q's LNK format as ASPSX writes it without -g; records of no interest here are skipped by their length.
*/
static int stand_in_uses(const char* path)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        die("cannot open %s", path);
    }
    static unsigned char d[8 * 1024 * 1024];
    size_t n = fread(d, 1, sizeof d, f);
    fclose(f);
    if (n < 4 || n == sizeof d || memcmp(d, "LNK", 3) != 0)
    {
        die("%s is not an object this tool can read", path);
    }
    int uses = 0;
    size_t at = 4;
    while (at < n)
    {
        int record = d[at++];
        size_t skip = 0;            /* fixed bytes of the record */
        int has_name = 0;           /* followed by a length-prefixed name */
        switch (record)
        {
        case 0:                     /* end */
            return uses;
        case 2:                     /* code: u16 length, bytes */
            skip = at + 2 <= n ? 2 + (size_t)(d[at] | (d[at + 1] << 8)) : n;
            break;
        case 6:  skip = 2; break;
        case 8:  skip = 4; break;
        case 10:                    /* patch: type, offset, expression */
            at = skip_expression(d, n, at + 3, 0);
            break;
        case LNK_XDEF: skip = 8; has_name = 1; break;
        case LNK_XREF: skip = 2; has_name = 1; break;
        case 16: skip = 5; has_name = 1; break;
        case 18: skip = 6; has_name = 1; break;
        case 20: skip = 3; has_name = 1; break;
        case 28: skip = 2; has_name = 1; break;
        case 46: skip = 1; break;
        case LNK_XBSS: skip = 8; has_name = 1; break;
        default:
            die("%s: unknown object record %d", path, record);
        }
        at += skip;
        if (has_name)
        {
            if (at >= n || at + 1 + d[at] > n)
            {
                break;
            }
            if (record == LNK_XDEF || record == LNK_XREF || record == LNK_XBSS)
            {
                for (int k = 0; k < g_nentries; k++)
                {
                    const ENTRY* e = &g_entries[k];
                    if (e->hold && strlen(e->name) == d[at] && memcmp(e->name, d + at + 1, d[at]) == 0)
                    {
                        fprintf(stderr, "bssfill: %s uses the stand-in's name %s: no source may\n", path, e->name);
                        uses++;
                        break;
                    }
                }
            }
            at += 1 + (size_t)d[at];
        }
    }
    die("%s ends without an end record", path);
    return 0;
}

static void check_objects(const char* dir)
{
    char pattern[600];
    snprintf(pattern, sizeof pattern, "%s\\*.OBJ", dir);
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(pattern, &fd);
    if (h == INVALID_HANDLE_VALUE)
    {
        die("no objects in %s", dir);
    }
    int bad = 0;
    do
    {
        char path[900];
        snprintf(path, sizeof path, "%s\\%s", dir, fd.cFileName);
        bad += stand_in_uses(path);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
    if (bad)
    {
        die("game objects use %d stand-in names", bad);
    }
}

/* PSYLINK's map: a section table "start stop length obj group name", and lines "address name" */
static void check_map(const char* mappath)
{
    FILE* f = fopen(mappath, "r");
    if (!f)
    {
        die("cannot open %s", mappath);
    }
    static unsigned found[MAX_ENTRIES];
    static int seen[MAX_ENTRIES];
    unsigned bss_end = 0;
    char line[512];
    while (fgets(line, sizeof line, f))
    {
        unsigned a;
        unsigned b;
        unsigned c;
        unsigned d;
        char group[64];
        char name[256];
        char extra[2];
        if (sscanf(line, " %8x %8x %8x %8x %63s %255s", &a, &b, &c, &d, group, name) == 6)
        {
            if (strcmp(name, ".bss") == 0)
            {
                bss_end = b + 1;
            }
        }
        else if (sscanf(line, " %8x %255s %1s", &a, name, extra) == 2)
        {
            for (int k = 0; k < g_nentries; k++)
            {
                if (strcmp(g_entries[k].name, name) == 0)
                {
                    seen[k] = 1;
                    found[k] = a;
                }
            }
        }
    }
    fclose(f);
    int bad = 0;
    int stand_ins = 0;
    for (int k = 0; k < g_nentries; k++)
    {
        stand_ins += g_entries[k].hold != 0;
        if (!seen[k] || found[k] != g_entries[k].address)
        {
            if (bad < 10)
            {
                if (seen[k])
                {
                    fprintf(stderr, "bssfill: %s is at 0x%08X, the table says 0x%08X\n", g_entries[k].name, found[k],
                            g_entries[k].address);
                }
                else
                {
                    fprintf(stderr, "bssfill: %s is not in the map; the table says 0x%08X\n", g_entries[k].name,
                            g_entries[k].address);
                }
            }
            bad++;
        }
    }
    if (bss_end != g_end)
    {
        fprintf(stderr, "bssfill: .bss ends at 0x%08X, the table says 0x%08X\n", bss_end, g_end);
        bad++;
    }
    if (bad)
    {
        die("%d placements differ from the table: a global was added, removed, renamed or resized, a section before "
            ".bss changed size, or the table is out of date", bad);
    }
    printf("bssfill: %d commons of C and the SDK, %d stand-ins and the end of .bss are where the table says\n",
           g_nentries - stand_ins, stand_ins);
}

int main(int argc, char** argv)
{
    if (argc == 4 && strcmp(argv[1], "gen") == 0)
    {
        read_table(argv[2]);
        generate(argv[3]);
    }
    else if (argc == 5 && strcmp(argv[1], "check") == 0)
    {
        read_table(argv[2]);
        check_objects(argv[4]);
        check_map(argv[3]);
    }
    else
    {
        fprintf(stderr, "usage: bssfill gen TABLE OUTDIR | bssfill check TABLE MAP OBJDIR\n");
        return 2;
    }
    return 0;
}
