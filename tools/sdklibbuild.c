/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\sdklibbuild.c
 */

/*
    Builds the custom part of what makefile.link links from the SDK, into tools\custom-sdk, as tools\sdk_order.txt
    says (see there for why): PSY-Q 3.5 libraries with their members in another order, and reference-only stub
    objects. Unchanged SDK files are not copied: the link reads them where they are installed. The SDK is only read.
    The last step of "make sdklib" (setup.bat), run from the project root.

    "make sdklib" first copies into tools\custom-sdk each stock library that is to be changed, LIBSND.LIB under the
    name SNDWORK.LIB. This tool then runs PSY-Q 3.5's PSYLIB on those copies under DOSBox (tools\dosbox.h), with the
    PSY-Q 3.5 installation mounted read-only. For a library, as the lines of sdk_order.txt ask:

        PSYLIB /d LIB @list     deletes the "remove" members
        PSYLIB /x LIB @list     extracts the "move" members to .OBJ files
        PSYLIB /u LIB @list     updates the library from those files, in the listed order: /u takes a member out
                                and appends it, so the listed members end up last, in that order

    The module lists are files because a DOS command line holds 126 characters. One command takes at most 10 members:
    this PSYLIB cannot create another file after the 14th that one /x extracts (as a DOS program that runs out of
    file handles would). So a long list is given in parts, each extracted and then updated, which keeps the order.
    The extracted .OBJ files are deleted.

    DOSBox gives no exit code, and PSYLIB goes on after a command that fails, so nothing is believed until the
    libraries are read back. Every library must have the size and the member count that its "stock" line gives, and
    the copy must be the stock file before PSYLIB runs. A changed library is then checked against the stock one:
    every entry is the stock entry of that name, byte for byte but for its date (PSYLIB gives an updated member the
    date of the .OBJ file): the same name, sizes, directory of names and object. The members that are neither moved
    nor removed come first, in stock order; the moved ones follow in the listed order; the removed ones are gone;
    nothing else is missing or added, and the file holds nothing but these entries.

    PSY-Q 4.0 PSYLIB must not be used: in the directory of a member that it moves, it puts a NUL byte before the
    name of each uninitialised global, and PSY-Q 3.5's PSYLINK does not take a member for such a name. LIBSND's
    VM_G, which holds only such globals, would not be linked. The checks refuse such a directory.

    tools\custom-sdk\LIBSND.LIB, the file the makefile checks for, is deleted first and made last, by renaming the
    checked SNDWORK.LIB: after a run that fails there is none, and "make" then asks for setup.bat instead of linking
    half-built libraries. A failed run also removes what it can name from the lines of sdk_order.txt that it has read:
    the other libraries being made, the stubs and the extracted members, with the files that running PSYLIB needed.

    usage: sdklibbuild
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define TOOL_NAME "sdklibbuild"
#include "toolutil.h"
#include "sdkroot.h"
#include "dosbox.h"

#define ORDER_FILE  "tools\\sdk_order.txt"
#define OUT_DIR     "tools\\custom-sdk"
#define SENTINEL    "LIBSND.LIB"             /* the library the makefile checks for: made last */
#define SENTINEL_WORK "SNDWORK.LIB"          /* its name until it is checked */
#define LIBRARIAN   "PSYQ\\PSYLIB.EXE"
#define BATCH       "PSYLIB.BAT"
#define LOG         "PSYLIB.LOG"
#define PER_COMMAND 10                       /* members that one PSYLIB command is given */

#define MAX_LIBS    24
#define MAX_MEMBERS 512
#define MAX_MOVED   256
#define MAX_REMOVED 16
#define MAX_STUBS   8
#define MAX_WORDS   2000
#define ENTRY_HEADER 20                      /* a member entry's name, date, object offset and size */
#define DATE_AT     8                        /* a member entry's date: the bytes from here ... */
#define DATE_END    12                       /* ... up to here */

/* ---------------------------------------------------------------------------------------- PSY-Q libraries */

typedef struct
{
    char name[9];                   /* member name, trailing blanks removed */
    const unsigned char* entry;     /* the whole entry: header, directory and object */
    size_t size;                    /* size of the entry */
} MEMBER;

typedef struct
{
    unsigned char* data;            /* the file, which the members point into */
    size_t len;
    MEMBER m[MAX_MEMBERS];
    int n;
} LIBRARY;

static unsigned char* read_all(const char* path, size_t* len)
{
    char* data = NULL;
    LOADRESULT result = load_file(path, &data, len);
    if (result == FILE_NOT_OPENED)
    {
        die("cannot open %s", path);
    }
    if (result == FILE_NOT_READ)
    {
        die("cannot read %s", path);
    }
    return (unsigned char*)data;
}

static unsigned get32(const unsigned char* p)
{
    return p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned)p[3] << 24);
}

/* the index of the member, or -1 */
static int find_member(const LIBRARY* lib, const char* name)
{
    for (int i = 0; i < lib->n; i++)
    {
        if (strcmp(lib->m[i].name, name) == 0)
        {
            return i;
        }
    }
    return -1;
}

/*
    The directory of an entry lies between its header and its object: the names the member defines, each a length byte
    and its characters, ended by a zero byte. offset is where the object starts.
*/
static void check_directory(const char* path, const char* member, const unsigned char* entry, size_t offset)
{
    size_t at = ENTRY_HEADER;
    while (at < offset && entry[at] != 0)
    {
        if (at + 1 + entry[at] >= offset)
        {
            die("%s(%s): a name of the directory runs into the object", path, member);
        }
        if (entry[at + 1] == 0)
        {
            die("%s(%s): a name of the directory starts with a NUL byte: not a PSY-Q 3.5 directory", path, member);
        }
        at += 1 + (size_t)entry[at];
    }
    if (at + 1 != offset)
    {
        die("%s(%s): the directory does not end where the object starts", path, member);
    }
}

/*
    Reads the entry that starts at e, with left bytes of the file from there on, into m: name[8], date, object offset,
    entry size (both from the start of the entry), the directory and the LNK object.
*/
static void read_member(const char* path, const unsigned char* e, size_t left, MEMBER* m)
{
    memcpy(m->name, e, 8);
    m->name[8] = 0;
    for (int i = 7; i >= 0 && m->name[i] == ' '; i--)
    {
        m->name[i] = 0;
    }
    unsigned offset = get32(e + 12);
    unsigned size = get32(e + 16);
    if (size > left)
    {
        die("%s(%s): its size, %u, runs past the end of the file (truncated?)", path, m->name, size);
    }
    if (offset <= ENTRY_HEADER || offset > size || size - offset < 4 || memcmp(e + offset, "LNK\2", 4) != 0)
    {
        die("%s(%s): no object at offset %u of its %u bytes", path, m->name, offset, size);
    }
    check_directory(path, m->name, e, offset);
    m->entry = e;
    m->size = size;
}

/*
    A library is "LIB\1" and one entry per member. Anything that is not exactly that, and not as PSY-Q 3.5 writes it,
    stops the run.
*/
static void parse_library(const char* path, LIBRARY* lib)
{
    free(lib->data);
    lib->data = read_all(path, &lib->len);
    const unsigned char* d = lib->data;
    size_t len = lib->len;
    if (len < 4 || memcmp(d, "LIB\1", 4) != 0)
    {
        die("%s is not a PSY-Q library", path);
    }
    lib->n = 0;
    size_t pos = 4;
    while (pos < len)
    {
        if (len - pos < ENTRY_HEADER)
        {
            die("%s is truncated: the %u bytes at offset %u are no member entry", path, (unsigned)(len - pos),
                (unsigned)pos);
        }
        if (lib->n == MAX_MEMBERS)
        {
            die("%s has more than %d members", path, MAX_MEMBERS);
        }
        MEMBER* m = &lib->m[lib->n];
        read_member(path, d + pos, len - pos, m);
        if (!m->name[0] || find_member(lib, m->name) >= 0)
        {
            die("%s has two members named \"%s\", or one without a name", path, m->name);
        }
        lib->n++;
        pos += m->size;
    }
}

/* ---------------------------------------------------------------------------------------- sdk_order.txt */

/* what to do to one library: its "move" and "remove" lines */
typedef struct
{
    char name[32];                  /* library file name */
    const char* moved[MAX_MOVED];   /* the moved members, in order */
    int nmoved;
    const char* removed[MAX_REMOVED];
    int nremoved;
} CHANGE;

/* a "stock" line: what the PSY-Q 3.5 library must be */
typedef struct
{
    const char* name;
    unsigned long bytes;
    int members;
} STOCK;

/* a "stub" line: an object to write */
typedef struct
{
    const char* name;
    char** symbols;
    int count;
} STUB;

/* the whole file */
typedef struct
{
    CHANGE libs[MAX_LIBS];
    int nlibs;
    STOCK stock[MAX_LIBS];
    int nstock;
    STUB stubs[MAX_STUBS];
    int nstubs;
    int moves;                      /* the members of all "move" lines */
} ORDER;

static ORDER g_order;
static SDKROOTS g_roots;

/* the changes of the library name, which are added if it has none yet */
static CHANGE* change_of(const char* name)
{
    for (int i = 0; i < g_order.nlibs; i++)
    {
        if (_stricmp(g_order.libs[i].name, name) == 0)
        {
            return &g_order.libs[i];
        }
    }
    if (g_order.nlibs == MAX_LIBS)
    {
        die("too many libraries in " ORDER_FILE);
    }
    if (strlen(name) >= sizeof g_order.libs[0].name)
    {
        die(ORDER_FILE ": the name %s is too long", name);
    }
    CHANGE* change = &g_order.libs[g_order.nlibs++];
    strcpy(change->name, name);
    return change;
}

/* true if a "move" or "remove" line has named the member */
static int is_listed(const CHANGE* change, const char* member)
{
    for (int i = 0; i < change->nmoved; i++)
    {
        if (strcmp(change->moved[i], member) == 0)
        {
            return 1;
        }
    }
    for (int i = 0; i < change->nremoved; i++)
    {
        if (strcmp(change->removed[i], member) == 0)
        {
            return 1;
        }
    }
    return 0;
}

/*
    Adds a member to list, which is the moved or the removed list of change and holds *count of at most max names. A
    member may be in only one of the two lists, and only once.
*/
static void list_member(const CHANGE* change, const char* member, const char** list, int* count, int max)
{
    if (is_listed(change, member))
    {
        die(ORDER_FILE ": %s(%s) is listed twice", change->name, member);
    }
    if (*count == max)
    {
        die(ORDER_FILE ": too many members of %s", change->name);
    }
    if (strlen(member) > 8)
    {
        die(ORDER_FILE ": %s is no member name", member);
    }
    list[(*count)++] = member;
}

static const STOCK* find_stock(const char* name)
{
    for (int i = 0; i < g_order.nstock; i++)
    {
        if (_stricmp(g_order.stock[i].name, name) == 0)
        {
            return &g_order.stock[i];
        }
    }
    return NULL;
}

/* "stock LIBRARY BYTES MEMBERS" */
static void add_stock_line(char** words)
{
    char* end1;
    char* end2;
    unsigned long bytes = strtoul(words[2], &end1, 10);
    long members = strtol(words[3], &end2, 10);
    if (g_order.nstock == MAX_LIBS || *end1 || *end2 || !bytes || members <= 0 || members > MAX_MEMBERS)
    {
        die(ORDER_FILE ": bad \"stock\" line of %s", words[1]);
    }
    if (find_stock(words[1]))
    {
        die(ORDER_FILE ": two \"stock\" lines of %s", words[1]);
    }
    STOCK* stock = &g_order.stock[g_order.nstock++];
    stock->name = words[1];
    stock->bytes = bytes;
    stock->members = (int)members;
}

/* "stub OBJECT SYMBOL..." */
static void add_stub_line(char** words, int count)
{
    if (g_order.nstubs == MAX_STUBS)
    {
        die(ORDER_FILE ": more than %d stubs", MAX_STUBS);
    }
    STUB* stub = &g_order.stubs[g_order.nstubs++];
    stub->name = words[1];
    stub->symbols = words + 2;
    stub->count = count - 2;
}

/* "remove LIBRARY MEMBER" */
static void add_remove_line(char** words)
{
    CHANGE* change = change_of(words[1]);
    list_member(change, words[2], change->removed, &change->nremoved, MAX_REMOVED);
}

/* "move LIBRARY MEMBER..." */
static void add_move_line(char** words, int count)
{
    CHANGE* change = change_of(words[1]);
    for (int i = 2; i < count; i++)
    {
        list_member(change, words[i], change->moved, &change->nmoved, MAX_MOVED);
        g_order.moves++;
    }
}

/* one line of the file, as its count words (at least one) */
static void add_order_line(char** words, int count)
{
    if (strcmp(words[0], "stock") == 0 && count == 4)
    {
        add_stock_line(words);
    }
    else if (strcmp(words[0], "stub") == 0 && count >= 3)
    {
        add_stub_line(words, count);
    }
    else if (strcmp(words[0], "remove") == 0 && count == 3)
    {
        add_remove_line(words);
    }
    else if (strcmp(words[0], "move") == 0 && count >= 3)
    {
        add_move_line(words, count);
    }
    else
    {
        die(ORDER_FILE ": unknown line \"%s\"", words[0]);
    }
}

/* reads ORDER_FILE into g_order, whose names point into the text, which is therefore not freed */
static void read_order(void)
{
    size_t len;
    char* text = (char*)read_all(ORDER_FILE, &len);
    if (strlen(text) != len)
    {
        die(ORDER_FILE " holds a NUL byte");
    }
    static char* words[MAX_WORDS];
    int nwords = 0;
    for (char* rest = text; rest && *rest;)
    {
        char* line = split_line(&rest);
        char* comment = strchr(line, '#');
        if (comment)
        {
            *comment = 0;
        }
        int first = nwords;
        for (char* word = strtok(line, " \t\r"); word; word = strtok(NULL, " \t\r"))
        {
            if (nwords == MAX_WORDS)
            {
                die(ORDER_FILE " has more than %d words", MAX_WORDS);
            }
            words[nwords++] = word;
        }
        if (nwords > first)
        {
            add_order_line(words + first, nwords - first);
        }
    }
}

/* the library that becomes the sentinel must be one of those that are built */
static void require_sentinel_lines(void)
{
    for (int i = 0; i < g_order.nlibs; i++)
    {
        if (_stricmp(g_order.libs[i].name, SENTINEL) == 0)
        {
            return;
        }
    }
    die(ORDER_FILE " has no lines for " SENTINEL ", the file the makefile checks for");
}

/* ---------------------------------------------------------------------------------------- before PSYLIB */

/* reads the SDK's library and holds it to its "stock" line */
static void load_stock(const char* name, LIBRARY* lib)
{
    char path[MAX_PATH + 64];
    snprintf(path, sizeof path, "%s\\PSX\\LIB\\%s", g_roots.psyq_3_5, name);
    if (!file_exists(path))
    {
        die("there is no %s (PSYQ_3_5 in tools\\sdkroot.ini)", path);
    }
    parse_library(path, lib);
    const STOCK* stock = find_stock(name);
    if (!stock)
    {
        die(ORDER_FILE " has no \"stock\" line for %s", name);
    }
    if (lib->len != stock->bytes || lib->n != stock->members)
    {
        die("%s has %u bytes and %d members, " ORDER_FILE " expects %lu and %d (truncated, or not the "
            "PSY-Q 3.5 library)", path, (unsigned)lib->len, lib->n, stock->bytes, stock->members);
    }
}

/* the file of tools\custom-sdk that a library is built in */
static const char* work_name(const CHANGE* change)
{
    return _stricmp(change->name, SENTINEL) == 0 ? SENTINEL_WORK : change->name;
}

static void out_path(char* path, size_t size, const char* name)
{
    snprintf(path, size, "%s\\%s", OUT_DIR, name);
}

/* a listed member must be in the stock library */
static const MEMBER* stock_member(const LIBRARY* stock, const CHANGE* change, const char* member)
{
    int i = find_member(stock, member);
    if (i < 0)
    {
        die("%s has no member %s (" ORDER_FILE " lists it)", change->name, member);
    }
    return &stock->m[i];
}

/* before PSYLIB runs: every listed member is in the stock library, and the copy to work on is that library */
static void check_copy(const CHANGE* change)
{
    static LIBRARY stock, copy;
    load_stock(change->name, &stock);
    for (int i = 0; i < change->nremoved; i++)
    {
        stock_member(&stock, change, change->removed[i]);
    }
    for (int i = 0; i < change->nmoved; i++)
    {
        stock_member(&stock, change, change->moved[i]);
    }
    char path[MAX_PATH];
    out_path(path, sizeof path, work_name(change));
    if (!file_exists(path))
    {
        die("there is no %s: \"make sdklib\" copies the stock %s there (its recipe must copy every library that "
            ORDER_FILE " changes)", path, change->name);
    }
    parse_library(path, &copy);
    if (copy.len != stock.len || memcmp(copy.data, stock.data, stock.len) != 0)
    {
        die("%s is not a fresh copy of the stock %s: run \"make sdklib\"", path, change->name);
    }
}

/* tools\custom-sdk may hold no library but the ones that are built here */
static void check_no_other_library(void)
{
    WIN32_FIND_DATAA found;
    HANDLE h = FindFirstFileA(OUT_DIR "\\*.LIB", &found);
    if (h == INVALID_HANDLE_VALUE)
    {
        return;
    }
    do
    {
        int known = 0;
        for (int i = 0; i < g_order.nlibs; i++)
        {
            known |= _stricmp(found.cFileName, work_name(&g_order.libs[i])) == 0;
        }
        if (!known)
        {
            die(OUT_DIR "\\%s is no library that " ORDER_FILE " changes: delete it", found.cFileName);
        }
    } while (FindNextFileA(h, &found));
    FindClose(h);
}

/* ---------------------------------------------------------------------------------------- running PSYLIB */

static int g_psylib_ran;
static int g_nlists;                /* the module lists written */

/* a text file for DOS (CR LF line ends) in tools\custom-sdk */
static FILE* create_dos_text(const char* name)
{
    char path[MAX_PATH];
    out_path(path, sizeof path, name);
    FILE* f = fopen(path, "w");
    if (!f)
    {
        die("cannot write %s", path);
    }
    return f;
}

static void close_dos_text(FILE* f, const char* name)
{
    if (fclose(f) != 0)
    {
        die("cannot write " OUT_DIR "\\%s", name);
    }
}

/* the name of a module list */
static void list_name(char* name, size_t size, int number)
{
    snprintf(name, size, "M%d.LST", number);
}

/*
    One command of the batch file, "PSYLIB /option library @list", with the list it reads. PSYLIB's messages are
    collected in the log.
*/
static void write_command(FILE* batch, char option, const CHANGE* change, const char* const* members, int count,
                          const char* suffix)
{
    char name[16];
    list_name(name, sizeof name, g_nlists++);
    FILE* f = create_dos_text(name);
    for (int i = 0; i < count; i++)
    {
        fprintf(f, "%s%s\n", members[i], suffix);
    }
    close_dos_text(f, name);
    fprintf(batch, DOS_PSYQ_3_5_DRIVE ":\\" LIBRARIAN " /%c %s @%s >> " LOG "\n", option, work_name(change), name);
}

/* the number of members, of total, that the command starting at member "at" is given */
static int part_of(int total, int at)
{
    return total - at < PER_COMMAND ? total - at : PER_COMMAND;
}

/* the commands that make one library */
static void write_commands(FILE* batch, const CHANGE* change)
{
    for (int at = 0; at < change->nremoved; at += PER_COMMAND)
    {
        write_command(batch, 'd', change, change->removed + at, part_of(change->nremoved, at), "");
    }
    for (int at = 0; at < change->nmoved; at += PER_COMMAND)
    {
        int count = part_of(change->nmoved, at);
        write_command(batch, 'x', change, change->moved + at, count, "");
        write_command(batch, 'u', change, change->moved + at, count, ".OBJ");
    }
    if (change->nmoved)
    {
        /* libraries can hold members of one name (SYS): no extracted file may stay for the next one */
        fprintf(batch, "del *.OBJ\n");
    }
}

/* the module lists and the batch file that runs PSYLIB with them */
static void write_batch(void)
{
    FILE* batch = create_dos_text(BATCH);
    fprintf(batch, "@echo off\n");
    for (int i = 0; i < g_order.nlibs; i++)
    {
        write_commands(batch, &g_order.libs[i]);
    }
    close_dos_text(batch, BATCH);
}

/* writes the module lists and the batch file, and runs it under DOSBox */
static void run_psylib(void)
{
    char dosbox[MAX_PATH];
    if (!dosbox_locate(dosbox, sizeof dosbox))
    {
        die("there is no DOSBox at \"%s\" (DOSBOX in tools\\sdkroot.ini)", dosbox);
    }
    char psyq35[MAX_PATH];
    char custom[MAX_PATH];
    if (!dosbox_full_dir(g_roots.psyq_3_5, psyq35, sizeof psyq35) || !dosbox_full_dir(OUT_DIR, custom, sizeof custom))
    {
        die("bad directory");
    }
    char librarian[MAX_PATH + 64];
    snprintf(librarian, sizeof librarian, "%s\\" LIBRARIAN, psyq35);
    if (!file_exists(librarian))
    {
        die("there is no %s (PSYQ_3_5 in tools\\sdkroot.ini)", librarian);
    }
    if (!DeleteFileA(OUT_DIR "\\" LOG) && GetLastError() != ERROR_FILE_NOT_FOUND)
    {
        die("cannot delete " OUT_DIR "\\" LOG);
    }
    write_batch();

    printf("sdklibbuild: PSY-Q 3.5 PSYLIB under DOSBox, in " OUT_DIR "\n");
    fflush(stdout);
    g_psylib_ran = 1;
    const char* error = dosbox_run(dosbox, custom,
                                   "mount " DOS_OUT_DRIVE " \"%s\"\n"
                                   "mount " DOS_PSYQ_3_5_DRIVE " \"%s\" -t cdrom\n"
                                   DOS_OUT_DRIVE ":\n"
                                   "call " BATCH "\n",
                                   custom, psyq35);
    if (error)
    {
        die("%s", error);
    }
    if (!file_exists(OUT_DIR "\\" LOG))
    {
        die("PSYLIB wrote no log: it did not run");
    }
}

/* ---------------------------------------------------------------------------------------- after PSYLIB */

/*
    The member at index "at" of the made library must be the stock entry s: the same bytes but for the date, the four
    bytes after the name of eight.
*/
static void check_entry(const char* name, const LIBRARY* made, int at, const MEMBER* s)
{
    if (at >= made->n || strcmp(made->m[at].name, s->name) != 0)
    {
        die("%s: member %d is not %s", name, at, s->name);
    }
    if (made->m[at].size != s->size || memcmp(made->m[at].entry, s->entry, DATE_AT) != 0
        || memcmp(made->m[at].entry + DATE_END, s->entry + DATE_END, s->size - DATE_END) != 0)
    {
        die("%s(%s) is not the stock entry", name, s->name);
    }
}

/* reads the written library and the stock one again and compares them */
static void check_library(const CHANGE* change)
{
    static LIBRARY stock, made;
    load_stock(change->name, &stock);
    char path[MAX_PATH];
    out_path(path, sizeof path, work_name(change));
    parse_library(path, &made);

    int at = 0;
    size_t bytes = 4;
    for (int i = 0; i < stock.n; i++)
    {
        if (!is_listed(change, stock.m[i].name))
        {
            check_entry(change->name, &made, at++, &stock.m[i]);
            bytes += stock.m[i].size;
        }
    }
    for (int i = 0; i < change->nmoved; i++)
    {
        const MEMBER* s = stock_member(&stock, change, change->moved[i]);
        check_entry(change->name, &made, at++, s);
        bytes += s->size;
    }
    for (int i = 0; i < change->nremoved; i++)
    {
        if (find_member(&made, change->removed[i]) >= 0)
        {
            die("%s still has %s", change->name, change->removed[i]);
        }
    }
    if (made.n != at || made.n != stock.n - change->nremoved || made.len != bytes)
    {
        die("%s has %d members in %u bytes, expected %d in %u", change->name, made.n, (unsigned)made.len,
            stock.n - change->nremoved, (unsigned)bytes);
    }
}

/* no extracted member may be left (the stub objects are written afterwards) */
static void check_no_object_left(void)
{
    WIN32_FIND_DATAA found;
    HANDLE h = FindFirstFileA(OUT_DIR "\\*.OBJ", &found);
    if (h != INVALID_HANDLE_VALUE)
    {
        FindClose(h);
        die(OUT_DIR "\\%s was not deleted", found.cFileName);
    }
}

/* "LNK\2", the processor record, one XREF record per symbol, end */
static void write_stub(const STUB* stub)
{
    char path[MAX_PATH];
    out_path(path, sizeof path, stub->name);
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        die("cannot write %s", path);
    }
    /* "LNK", version 2, then record 0x2E (the processor) with the processor type 7 */
    fwrite("LNK\2\x2e\x07", 1, 6, f);
    for (int i = 0; i < stub->count; i++)
    {
        int n = (int)strlen(stub->symbols[i]);
        fputc(14, f);                   /* XREF: number, name */
        fputc((i + 1) & 0xFF, f);
        fputc((i + 1) >> 8, f);
        fputc(n, f);
        fwrite(stub->symbols[i], 1, (size_t)n, f);
    }
    fputc(0, f);
    if (fclose(f) != 0)
    {
        die("cannot write %s", path);
    }
}

/* ---------------------------------------------------------------------------------------- cleaning up */

/* deletes the files that only the run of PSYLIB needed */
static void delete_scratch(void)
{
    for (int i = 0; i < g_nlists; i++)
    {
        char name[16];
        char path[MAX_PATH];
        list_name(name, sizeof name, i);
        out_path(path, sizeof path, name);
        DeleteFileA(path);
    }
    DeleteFileA(OUT_DIR "\\" BATCH);
    DeleteFileA(OUT_DIR "\\" LOG);
    dosbox_delete_scratch(OUT_DIR);
}

static void print_log(void)
{
    FILE* f = fopen(OUT_DIR "\\" LOG, "r");
    if (!f)
    {
        return;
    }
    fprintf(stderr, "sdklibbuild: PSYLIB's messages:\n");
    char line[512];
    while (fgets(line, sizeof line, f))
    {
        if (line[0] != '\n')
        {
            fprintf(stderr, "    %s", line);
        }
    }
    fclose(f);
}

/* removes the library being made and the members that PSYLIB may have left extracted */
static void remove_library_files(const CHANGE* change)
{
    char path[MAX_PATH];
    out_path(path, sizeof path, work_name(change));
    remove(path);
    for (int k = 0; k < change->nmoved; k++)
    {
        snprintf(path, sizeof path, "%s\\%s.OBJ", OUT_DIR, change->moved[k]);
        remove(path);
    }
}

static int g_complete;

/*
    Every error that the program reports ends it through exit(1), which runs this; after a complete build it does
    nothing. Once the run of PSYLIB has begun, it first prints PSYLIB's log, if there is one. It then removes the
    sentinel, the files that only the run of PSYLIB needed and, as far as the lines of sdk_order.txt read so far name
    them, the libraries being made, the extracted members and the stub objects.
*/
static void discard_failed_build(void)
{
    if (g_complete)
    {
        return;
    }
    if (g_psylib_ran)
    {
        print_log();
    }
    remove(OUT_DIR "\\" SENTINEL);
    for (int i = 0; i < g_order.nlibs; i++)
    {
        remove_library_files(&g_order.libs[i]);
    }
    for (int i = 0; i < g_order.nstubs; i++)
    {
        char path[MAX_PATH];
        out_path(path, sizeof path, g_order.stubs[i].name);
        remove(path);
    }
    delete_scratch();
    fprintf(stderr, "sdklibbuild: FAILED - the custom SDK in " OUT_DIR " is incomplete\n");
}

/* ---------------------------------------------------------------------------------------- the steps */

/* first of all: from here on the makefile finds no library that it could take for a complete build */
static void remove_sentinel(void)
{
    CreateDirectoryA(OUT_DIR, NULL);
    SetFileAttributesA(OUT_DIR "\\" SENTINEL, FILE_ATTRIBUTE_NORMAL);
    if (!DeleteFileA(OUT_DIR "\\" SENTINEL) && GetLastError() != ERROR_FILE_NOT_FOUND)
    {
        die("cannot delete " OUT_DIR "\\" SENTINEL);
    }
}

/* the last step: the checked library gets the name that the makefile checks for */
static void install_sentinel(void)
{
    if (!MoveFileA(OUT_DIR "\\" SENTINEL_WORK, OUT_DIR "\\" SENTINEL))
    {
        die("cannot rename " OUT_DIR "\\" SENTINEL_WORK " to " SENTINEL);
    }
}

int main(void)
{
    atexit(discard_failed_build);
    remove_sentinel();
    sdkroot_load(&g_roots);
    read_order();
    require_sentinel_lines();
    for (int i = 0; i < g_order.nlibs; i++)
    {
        check_copy(&g_order.libs[i]);
    }
    check_no_other_library();

    run_psylib();
    for (int i = 0; i < g_order.nlibs; i++)
    {
        check_library(&g_order.libs[i]);
    }
    check_no_object_left();
    for (int i = 0; i < g_order.nstubs; i++)
    {
        write_stub(&g_order.stubs[i]);
    }
    delete_scratch();
    install_sentinel();

    g_complete = 1;
    printf("sdklibbuild: %d libraries reordered (%d members), %d stub objects, in " OUT_DIR "\n",
           g_order.nlibs, g_order.moves, g_order.nstubs);
    return 0;
}
