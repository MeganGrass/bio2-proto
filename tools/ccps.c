/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\ccps.c
 */

/*
    Compiles one game source into one PSY-Q object. Run it from the project root: the project's include
    folders are given relative to it.

    Pipeline: PSY-Q 4.0 CPPPSX.EXE -> tools\gcc-2.6.3-psx\cc1.exe (GNU C 2.6.3, target mips-sony-psx,
    built by tools\build_gcc.bat) -> .s rewrites, which also make its line ends CR LF -> PSY-Q 4.0
    ASPSX.EXE. The headers are PSY-Q 3.5's own, read where they are installed. CPPPSX writes CR LF line
    ends, on which this cc1 fails, so the preprocessed file is made LF in between.

    Assembler: ASPSX 2.56 differs from the original's assembler in four ways, so the text is
    rewritten before it runs:
        li reg,N          (0 <= N <= 0xFFFF)    ->  ori reg,$0,N
        OP reg,SYM(base)  (indexed load/store)  ->  la $at,SYM ; addu $at,$at,base ; OP reg,0($at)
        a load followed by a symbol macro that reads the loaded register keeps its load-delay nop
        mult/div close after mflo/mfhi get no nops (written as .word so that ASPSX adds none); a
        mult right after a div/rem macro gets one nop if it reads the macro's result, else none
    Where a div/rem macro is written out as .word too, the nop that ASPSX adds after the macro when
    the next instruction reads the result is written here.

    The other rewrites: .sdata becomes .data, ".set nomacro" becomes ".set macro", %hi() and %lo() are
    written out as arithmetic, and the GTE placeholder words are replaced (tools\gte_map.txt). With
    .sdata renamed and ASPSX run at -G0, every global is addressed by a lui/lo pair, with no
    $gp-relative access.

    Bio2\def, Bio2\prog and Bio2 are always -I paths, in that order, ahead of the SDK include dirs
    and the compiled file's own directory, so the SDK's SYS\TYPES.H does not shadow the project's
    TYPES.H. The project reaches that SDK header as <SYS/TYPES.H>.

    usage: ccps [-Wa,sNAME | -sNAME] [-D...] SRC.C -oOUT.OBJ   (other CCPSX-style flags are ignored;
    "-o OUT.OBJ" is accepted too)
      CCPS_FLAGS: compiler flags (default -O2 -G 0 -membedded-data -Wall -comments-c++, the
      makefile's CCFLAGS). The preprocessed text, OUT.OBJ.tmp.i, holds text of the SDK headers: it is
      deleted when ccps ends, after a failed compile too. The assembly, OUT.OBJ.tmp.s, is deleted once
      ASPSX has run; a run that stops earlier leaves it. CCPS_KEEP=1 keeps both. CCPS_NODMPSX=1 keeps
      the raw GTE placeholder words unrewritten. PSX_INCLUDE replaces PSY-Q 3.5's PSX\INCLUDE.
      (CCPS_KEEP and CCPS_NODMPSX are on if the variable is neither empty nor "0".)
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <stdint.h>
#include <process.h>
#include <errno.h>
#define TOOL_NAME "ccps"
#include "toolutil.h"
#include "sdkroot.h"

#define DEFAULT_FLAGS   "-O2 -G 0 -membedded-data -Wall -comments-c++"
/* the preprocessor's options and predefined macros, ahead of the -D options of the command line */
#define CPP_OPTIONS     "-undef -nostdinc -D__GNUC__=2 -D__OPTIMIZE__ -lang-c-c++-comments " \
                        "-Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx -D_PSYQ -D__EXTENSIONS__ " \
                        "-D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_C -DLANGUAGE_C"

/* true if the environment variable's value turns its option on: it is set, not empty and not "0" */
static int truthy(const char* value)
{
    return value && *value && strcmp(value, "0") != 0;
}

static int is_word_char(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

/* true if s is one or more letters, digits and underscores */
static int is_name(const char* s)
{
    if (!*s)
    {
        return 0;
    }
    while (is_word_char(*s))
    {
        s++;
    }
    return !*s;
}

/* ---------------------------------------------------------------------------------------- growing text */

typedef struct
{
    char* data;                     /* always ends in a zero byte */
    size_t len, capacity;           /* characters held, without that zero byte; bytes allocated */
} TEXT;

static TEXT text_new(void)
{
    TEXT text = { malloc(4096), 0, 4096 };
    if (!text.data)
    {
        die("out of memory");
    }
    text.data[0] = 0;
    return text;
}

static void text_add_part(TEXT* text, const char* s, size_t len)
{
    if (text->len + len + 1 > text->capacity)
    {
        while (text->len + len + 1 > text->capacity)
        {
            text->capacity *= 2;
        }
        char* data = realloc(text->data, text->capacity);
        if (!data)
        {
            die("out of memory");
        }
        text->data = data;
    }
    memcpy(text->data + text->len, s, len);
    text->len += len;
    text->data[text->len] = 0;
}

static void text_add(TEXT* text, const char* s)
{
    text_add_part(text, s, strlen(s));
}

/* adds formatted text; one call adds at most 1023 characters */
static void text_addf(TEXT* text, const char* format, ...)
{
    char formatted[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(formatted, sizeof formatted, format, args);
    va_end(args);
    text_add(text, formatted);
}

/* frees what text holds and gives it the text next instead */
static void text_replace(TEXT* text, TEXT next)
{
    free(text->data);
    *text = next;
}

/* one line of a TEXT, without its newline (a CR ahead of the newline stays in the line) */
typedef struct
{
    const char* start;              /* in the TEXT's own buffer, so not zero-terminated */
    size_t len;
    int has_newline;                /* false only for a last line that the text ends without one */
} LINE;

/* the line at *at, which moves on to the next one; false at the end of the text. Start with *at = 0 */
static int next_line(const TEXT* text, size_t* at, LINE* line)
{
    if (*at >= text->len)
    {
        return 0;
    }
    size_t end = *at;
    while (end < text->len && text->data[end] != '\n')
    {
        end++;
    }
    line->start = text->data + *at;
    line->len = end - *at;
    line->has_newline = end < text->len;
    *at = end + 1;
    return 1;
}

/* the line's length without the CRs at its end */
static size_t length_without_cr(const LINE* line)
{
    size_t len = line->len;
    while (len && line->start[len - 1] == '\r')
    {
        len--;
    }
    return len;
}

/* the number of blanks and tabs that the line starts with */
static size_t indent_of(const LINE* line)
{
    size_t n = 0;
    while (n < line->len && (line->start[n] == ' ' || line->start[n] == '\t'))
    {
        n++;
    }
    return n;
}

/* ---------------------------------------------------------------------------------------- files */

/* the whole file, with a zero byte after the last one */
static char* read_all(const char* path, size_t* len)
{
    char* data = NULL;
    size_t size = 0;
    LOADRESULT result = load_file(path, &data, &size);
    if (result == FILE_NOT_OPENED)
    {
        die("cannot open %s", path);
    }
    if (result == FILE_NOT_READ)
    {
        die("short read %s", path);
    }
    if (len)
    {
        *len = size;
    }
    return data;
}

static void write_all(const char* path, const char* data, size_t len)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        die("cannot write %s", path);
    }
    if (len && fwrite(data, 1, len, f) != len)
    {
        die("short write %s", path);
    }
    fclose(f);
}

/* makes every CR LF of a file an LF */
static void strip_cr(const char* path)
{
    size_t len;
    size_t kept = 0;
    char* text = read_all(path, &len);
    for (size_t i = 0; i < len; i++)
    {
        if (text[i] != '\r' || text[i + 1] != '\n')
        {
            text[kept++] = text[i];
        }
    }
    write_all(path, text, kept);
    free(text);
}

/* the preprocessed text of this run; empty until cpp is about to write it */
static char g_pre[512];

/* runs at every exit: a failed compile leaves no copy of SDK header text behind */
static void remove_pre(void)
{
    if (g_pre[0] && !truthy(getenv("CCPS_KEEP")))
    {
        remove(g_pre);
    }
}

/* ---------------------------------------------------------------------------------------- the command line */

typedef struct
{
    const char* source;             /* SRC.C */
    const char* output;             /* OUT.OBJ */
    char overlay[64];               /* NAME of -Wa,sNAME or -sNAME, or empty */
    TEXT defines;                   /* the -D options, each with a blank ahead of it */
} COMMANDLINE;

/* true for -DNAME and -DNAME=VALUE */
static int is_define(const char* arg)
{
    if (arg[0] != '-' || arg[1] != 'D')
    {
        return 0;
    }
    const char* p = arg + 2;
    while (is_word_char(*p))
    {
        p++;
    }
    return p > arg + 2 && (*p == 0 || *p == '=');
}

/* NAME of -Wa,sNAME or -sNAME, or NULL */
static const char* overlay_of(const char* arg)
{
    if (strncmp(arg, "-Wa,s", 5) == 0 && is_name(arg + 5))
    {
        return arg + 5;
    }
    if (arg[0] == '-' && arg[1] == 's' && is_name(arg + 2))
    {
        return arg + 2;
    }
    return NULL;
}

static int is_c_source(const char* arg)
{
    size_t len = strlen(arg);
    return len >= 2 && arg[len - 2] == '.' && (arg[len - 1] == 'c' || arg[len - 1] == 'C');
}

/* every argument that is none of these is a CCPSX-style flag, which is ignored */
static void parse_command_line(int argc, char** argv, COMMANDLINE* command)
{
    memset(command, 0, sizeof *command);
    command->defines = text_new();
    for (int i = 1; i < argc; i++)
    {
        const char* arg = argv[i];
        const char* overlay = overlay_of(arg);
        if (is_define(arg))
        {
            text_add(&command->defines, " ");
            text_add(&command->defines, arg);
        }
        else if (overlay)
        {
            strncpy(command->overlay, overlay, sizeof command->overlay - 1);
        }
        else if (arg[0] == '-' && arg[1] == 'o' && arg[2] != 0)
        {
            command->output = arg + 2;
        }
        else if (strcmp(arg, "-o") == 0 && i + 1 < argc)
        {
            command->output = argv[++i];
        }
        else if (is_c_source(arg))
        {
            command->source = arg;
        }
    }
}

/* ---------------------------------------------------------------------------------------- the programs it runs */

/* where the programs and what they read are */
typedef struct
{
    char tool_dir[MAX_PATH];        /* tools\, where this program is */
    char cpp[600];                  /* PSY-Q 4.0 CPPPSX.EXE */
    char cc1[MAX_PATH + 40];        /* GNU C 2.6.3 */
    char aspsx[600];                /* PSY-Q 4.0 ASPSX.EXE */
    const char* include;            /* the folder of the SDK's headers */
} TOOLCHAIN;

/*
    Finds the SDK's programs and headers through tools\sdkroot.ini, and cc1 under this program's folder. Ends with a
    message if the preprocessor, the header folder or cc1 is missing; a missing ASPSX shows only when it is run.
*/
static void find_toolchain(TOOLCHAIN* chain)
{
    sdkroot_exe_dir(chain->tool_dir, sizeof chain->tool_dir);
    SDKROOTS roots;
    sdkroot_load(&roots);
    char* psyq40 = sdkroot_to_fwd(roots.psyq_4_0);
    char* psyq35 = sdkroot_to_fwd(roots.psyq_3_5);
    const char* replacement = getenv("PSX_INCLUDE");
    if (replacement && *replacement)
    {
        chain->include = _strdup(replacement);
    }
    else
    {
        char include[600];
        snprintf(include, sizeof include, "%s/PSX/INCLUDE", psyq35);
        chain->include = _strdup(include);
    }
    snprintf(chain->cpp, sizeof chain->cpp, "%s/COMPILER/CPPPSX.EXE", psyq40);
    snprintf(chain->cc1, sizeof chain->cc1, "%s\\gcc-2.6.3-psx\\cc1.exe", chain->tool_dir);
    snprintf(chain->aspsx, sizeof chain->aspsx, "%s/PSYQ/ASPSX.EXE", psyq40);
    if (!file_exists(chain->cpp))
    {
        die("%s not found -- check PSYQ_4_0 in tools\\sdkroot.ini", chain->cpp);
    }
    if (!file_exists(chain->include))
    {
        die("the header folder %s not found -- check PSYQ_3_5 in tools\\sdkroot.ini", chain->include);
    }
    if (!file_exists(chain->cc1))
    {
        die("GCC 2.6.3 not found in %s\\gcc-2.6.3-psx -- run setup.bat", chain->tool_dir);
    }
}

/* strlist_add(), ending the run when there is no memory for the string */
static void add_string(STRLIST* list, const char* s)
{
    if (!strlist_add(list, s))
    {
        die("out of memory");
    }
}

/* adds each blank-separated word of s as an argument */
static void add_words(STRLIST* args, const char* s)
{
    while (*s)
    {
        size_t blanks = strspn(s, " \t");
        s += blanks;
        size_t len = strcspn(s, " \t");
        if (len && !strlist_add_part(args, s, len))
        {
            die("out of memory");
        }
        s += len;
    }
}

/* "-I" + folder + sub as one argument, quoted when the path has spaces (_spawnv joins the arguments with spaces) */
static void add_include(STRLIST* args, const char* folder, const char* sub)
{
    char arg[600];
    const char* quote = strchr(folder, ' ') ? "\"" : "";
    snprintf(arg, sizeof arg, "%s-I%s%s%s", quote, folder, sub, quote);
    add_string(args, arg);
}

/*
    Runs a program, waits for it and returns its exit code.

    system() on Windows runs the whole command string through cmd.exe, whose quote-stripping rules
    break a command line that starts with a quoted path and has further quoted arguments. _spawnv
    starts the program with no shell in between. It joins the arguments into one command line with
    spaces, so an argument that holds a space has to bring its own quotes.
*/
static int run_program(const char* program, STRLIST* args)
{
    /* _spawnv joins the arguments with spaces, so argument 0 (a path that may hold spaces) is quoted */
    if (args->item[0][0] != '"' && strchr(args->item[0], ' '))
    {
        char* quoted = malloc(strlen(args->item[0]) + 3);
        if (!quoted)
        {
            die("out of memory");
        }
        sprintf(quoted, "\"%s\"", args->item[0]);
        args->item[0] = quoted;
    }
    int code = (int)_spawnv(_P_WAIT, program, (const char* const*)args->item);
    if (code == -1)
    {
        die("cannot launch %s: %s", program, strerror(errno));
    }
    return code;
}

static void fail_step(const char* step, int code)
{
    fprintf(stderr, "%s failed (%d)\n", step, code);
    exit(1);
}

/* the folder of path, "." for a bare file name */
static char* folder_of(const char* path)
{
    char* folder = _strdup(path);
    if (!folder)
    {
        die("out of memory");
    }
    const char* separator = last_separator(folder);
    if (!separator)
    {
        return ".";
    }
    folder[separator - folder] = 0;
    return folder;
}

/* source -> g_pre, with LF line ends; g_pre is deleted when this program ends, unless CCPS_KEEP is on */
static void preprocess(const TOOLCHAIN* chain, const COMMANDLINE* command)
{
    snprintf(g_pre, sizeof g_pre, "%s.tmp.i", command->output);
    atexit(remove_pre);

    STRLIST args = {0};
    add_string(&args, chain->cpp);
    add_words(&args, CPP_OPTIONS);
    add_words(&args, command->defines.data);
    add_string(&args, "-IBio2\\def");
    add_string(&args, "-IBio2\\prog");
    add_string(&args, "-IBio2");
    add_include(&args, chain->include, "");
    add_include(&args, chain->include, "/SYS");
    add_include(&args, folder_of(command->source), "");
    add_string(&args, command->source);
    add_string(&args, g_pre);
    int code = run_program(chain->cpp, &args);
    if (code)
    {
        fail_step("cpppsx", code);
    }
    strip_cr(g_pre);
}

/* removes the first occurrence of option, with the blanks ahead of it */
static void drop_option(char* flags, const char* option)
{
    char* found = strstr(flags, option);
    if (!found)
    {
        return;
    }
    const char* rest = found + strlen(option);
    while (found > flags && (found[-1] == ' ' || found[-1] == '\t'))
    {
        found--;
    }
    memmove(found, rest, strlen(rest) + 1);
}

/* makes "-G N" the one word "-GN" */
static void join_g_value(char* flags)
{
    char* option = strstr(flags, "-G");
    if (!option)
    {
        return;
    }
    const char* value = option + 2;
    while (*value == ' ' || *value == '\t')
    {
        value++;
    }
    if (isdigit((unsigned char)*value))
    {
        memmove(option + 2, value, strlen(value) + 1);
    }
}

/* cc1 puts its temporary files in TMPDIR; if that is not set, it is set to TEMP, or else to the current folder */
static void set_tmpdir(void)
{
    const char* tmpdir = getenv("TMPDIR");
    if (!tmpdir || !*tmpdir)
    {
        const char* temp = getenv("TEMP");
        _putenv_s("TMPDIR", (temp && *temp) ? temp : ".");
    }
}

/* g_pre -> asm_path. cc1 gets the flags without -comments-c++, which is an option of the compiler's driver only */
static void compile(const TOOLCHAIN* chain, const char* flags, const char* asm_path)
{
    char* cc1_flags = _strdup(flags);
    if (!cc1_flags)
    {
        die("out of memory");
    }
    drop_option(cc1_flags, "-comments-c++");
    join_g_value(cc1_flags);
    set_tmpdir();

    STRLIST args = {0};
    add_string(&args, chain->cc1);
    add_string(&args, "-quiet");
    add_words(&args, cc1_flags);
    add_string(&args, g_pre);
    add_string(&args, "-o");
    add_string(&args, asm_path);
    int code = run_program(chain->cc1, &args);
    if (code)
    {
        fail_step("cc1psx", code);
    }
    free(cc1_flags);
}

/*
    asm_path -> the object; ASPSX's exit codes 0 and 2 both pass if it wrote one. For an overlay, ASPSX gets -sNAME,
    which names the object's sections NAME.text and so on. asm_path is then deleted, unless CCPS_KEEP is on.
*/
static void assemble(const TOOLCHAIN* chain, const COMMANDLINE* command, const char* asm_path)
{
    STRLIST args = {0};
    add_string(&args, chain->aspsx);
    add_string(&args, "-q");
    add_string(&args, "-G0");
    if (command->overlay[0])
    {
        char option[80];
        snprintf(option, sizeof option, "-s%s", command->overlay);
        add_string(&args, option);
    }
    add_string(&args, asm_path);
    add_string(&args, "-o");
    add_string(&args, command->output);
    remove(command->output);        /* so that an object left from an earlier run can never pass for this one's */
    int code = run_program(chain->aspsx, &args);
    if (!truthy(getenv("CCPS_KEEP")))
    {
        remove(asm_path);
    }
    if ((code != 0 && code != 2) || !file_exists(command->output))
    {
        fail_step("aspsx", code);
    }
}

/* ---------------------------------------------------------------------------------------- rewrite: names */

/* true if the len characters at s start with word, and no letter, digit or underscore follows it */
static int starts_with_word(const char* s, size_t len, const char* word)
{
    size_t n = strlen(word);
    return len >= n && memcmp(s, word, n) == 0 && (len == n || !is_word_char(s[n]));
}

/* the line's first keep characters, then replacement, then what follows the line's first skip characters */
static void add_replaced(TEXT* out, const LINE* line, size_t keep, const char* replacement, size_t skip)
{
    text_add_part(out, line->start, keep);
    text_add(out, replacement);
    text_add_part(out, line->start + skip, line->len - skip);
}

/* a line that starts ".sdata" gets ".data"; one that starts ".set nomacro" gets ".set macro" */
static void rename_sdata_and_nomacro(TEXT* text)
{
    TEXT out = text_new();
    LINE line;
    for (size_t at = 0; next_line(text, &at, &line);)
    {
        size_t indent = indent_of(&line);
        const char* word = line.start + indent;
        size_t len = line.len - indent;
        size_t argument = 4;            /* of ".set": where what is set starts, from word */
        while (argument < len && (word[argument] == ' ' || word[argument] == '\t'))
        {
            argument++;
        }
        if (starts_with_word(word, len, ".sdata"))
        {
            add_replaced(&out, &line, indent, ".data", indent + strlen(".sdata"));
        }
        else if (len >= 4 && memcmp(word, ".set", 4) == 0 && argument > 4 && argument < len
            && starts_with_word(word + argument, len - argument, "nomacro"))
        {
            add_replaced(&out, &line, indent, ".set macro", indent + argument + strlen("nomacro"));
        }
        else
        {
            text_add_part(&out, line.start, line.len);
        }
        if (line.has_newline)
        {
            text_add(&out, "\n");
        }
    }
    text_replace(text, out);
}

/* ---------------------------------------------------------------------------------------- rewrite: %hi and %lo */

/*
    Replaces every "TAG ARGUMENT )" whose argument is not empty and holds no parenthesis with before ARGUMENT after.
    tag is "%hi(" or "%lo(", the operators for the two halves of a 32-bit value X, and before and after write each
    out as arithmetic. The low half is added as a signed 16-bit number: %lo(X) sign-extends the low 16 bits of X
    (the XOR with 0x8000 and the subtraction), and %hi(X) is (X + 0x8000) >> 16, one more than the plain upper half
    when the low half is negative, which makes up for that.
*/
static void expand_operator(TEXT* text, const char* tag, const char* before, const char* after)
{
    TEXT out = text_new();
    size_t tag_len = strlen(tag);
    size_t copied = 0;
    for (size_t at = 0; at + tag_len <= text->len; at++)
    {
        if (memcmp(text->data + at, tag, tag_len) != 0)
        {
            continue;
        }
        size_t argument = at + tag_len;
        size_t end = argument;
        while (end < text->len && text->data[end] != ')' && text->data[end] != '(')
        {
            end++;
        }
        if (end >= text->len || text->data[end] != ')' || end == argument)
        {
            continue;
        }
        text_add_part(&out, text->data + copied, at - copied);
        text_add(&out, before);
        text_add_part(&out, text->data + argument, end - argument);
        text_add(&out, after);
        copied = end + 1;
        at = end;
    }
    text_add_part(&out, text->data + copied, text->len - copied);
    text_replace(text, out);
}

/* ---------------------------------------------------------------------------------------- rewrite: GTE words */

/*
    The PSY-Q 3.5 INLINE.H macros write the GTE instructions (and the loads and stores around them) as
    placeholder words inside asm statements. Sony's DMPSX replaces those words in the object; here the
    same replacement is made in the .s.

    A line of gte_map.txt is a placeholder word and the word that replaces it. A macro's first
    placeholder is (index << 6) | 0x3F and every following one is (index << 6) | 0x3E, so a placeholder word
    can have several lines: a macro's lines stand together, in the order of its placeholders, and the macro's
    k-th placeholder takes the k-th of them. Only lines between #APP and #NO_APP (cc1's marks around the text
    of asm statements) are looked at, and a macro whose placeholders are incomplete or out of order stops the
    compile. A line of the map in any other form, a blank one included, stops it too: each line is two words
    of eight lower-case hex digits with one blank between them, and ends in LF or CR LF.
*/
#define GTE_MAP_MAX         1024
#define GTE_LINE_LEN        17          /* of a line of the map, without its line end */
#define GTE_FIRST_BITS      0x3F        /* the low 6 bits of a macro's first placeholder word */
#define GTE_FOLLOWING_BITS  0x3E        /* and of every following one */

/* a line of the map */
typedef struct
{
    uint32_t placeholder, word;
} GTEPAIR;

typedef struct
{
    GTEPAIR pair[GTE_MAP_MAX];
    int count;
} GTEMAP;

/* true if the zero-terminated text at line starts with a whole line of the map, its line end included */
static int is_gte_map_line(const char* line)
{
    for (int i = 0; i < GTE_LINE_LEN; i++)      /* a text that ends early fails at its zero */
    {
        int fits = i == 8 ? line[i] == ' ' : isdigit((unsigned char)line[i]) || (line[i] >= 'a' && line[i] <= 'f');
        if (!fits)
        {
            return 0;
        }
    }
    const char* end = line + GTE_LINE_LEN;
    return end[0] == '\n' || (end[0] == '\r' && end[1] == '\n');
}

static void load_gte_map(const char* path, GTEMAP* map)
{
    size_t len;
    char* text = read_all(path, &len);
    if (strlen(text) != len)
    {
        die("%s holds a zero byte", path);
    }
    map->count = 0;
    for (const char* line = text; *line; line = strchr(line, '\n') + 1)
    {
        /* checked ahead of sscanf, which would pass over a blank line and read the one after it */
        unsigned int placeholder, word;
        if (!is_gte_map_line(line) || sscanf(line, "%8x %8x", &placeholder, &word) != 2)
        {
            die("%s:%d: not a placeholder word and its replacement", path, map->count + 1);
        }
        if (map->count == GTE_MAP_MAX)
        {
            die("%s has more than %d lines", path, GTE_MAP_MAX);
        }
        map->pair[map->count].placeholder = placeholder;
        map->pair[map->count].word = word;
        map->count++;
    }
    free(text);
}

/*
    1 when the line is only ".word 0xXXXXXXXX" with a placeholder value, which is stored in *value: the upper 16 bits
    are zero and the low 6 are those of a first or a following placeholder
*/
static int is_gte_placeholder(const LINE* line, uint32_t* value)
{
    char copy[64], number[16], extra[2];
    if (line->len >= sizeof copy)
    {
        return 0;
    }
    memcpy(copy, line->start, line->len);
    copy[line->len] = 0;
    if (sscanf(copy, " .word %15s %1s", number, extra) != 1 || strncmp(number, "0x0000", 6) != 0
        || strlen(number) != 10)
    {
        return 0;
    }
    char* end;
    *value = (uint32_t)strtoul(number, &end, 16);
    return !*end && ((*value & 0x3F) == GTE_FIRST_BITS || (*value & 0x3F) == GTE_FOLLOWING_BITS);
}

static void gte_fail(const char* why, uint32_t placeholder)
{
    die("GTE placeholder .word 0x%08x: %s (see tools\\gte_map.txt)", placeholder, why);
}

/* how far the replacement of the placeholder words has got */
typedef struct
{
    const GTEMAP* map;
    uint32_t following;             /* the following placeholder word of the latest macro, 0 before the first */
    int next_line;                  /* the line of the map that the macro's next placeholder takes */
    uint32_t last;                  /* the latest placeholder word replaced */
} GTEPROGRESS;

/* true if the map has a further line for the latest macro */
static int gte_macro_incomplete(const GTEPROGRESS* progress)
{
    return progress->following && progress->next_line < progress->map->count
        && progress->map->pair[progress->next_line].placeholder == progress->following;
}

/* the first line of the map for a placeholder word, or -1 */
static int gte_first_line(const GTEMAP* map, uint32_t placeholder)
{
    for (int i = 0; i < map->count; i++)
    {
        if (map->pair[i].placeholder == placeholder)
        {
            return i;
        }
    }
    return -1;
}

/* the word that replaces the next placeholder word of the text */
static uint32_t gte_replace(GTEPROGRESS* progress, uint32_t placeholder)
{
    int line = -1;
    if ((placeholder & 0x3F) == GTE_FIRST_BITS)
    {
        if (gte_macro_incomplete(progress))
        {
            gte_fail("the macro before it is incomplete", placeholder);
        }
        line = gte_first_line(progress->map, placeholder);
        if (line < 0)
        {
            gte_fail("no such entry", placeholder);
        }
        progress->following = placeholder - 1;      /* same index, low bits 0x3E */
    }
    else if (placeholder == progress->following && progress->next_line < progress->map->count
        && progress->map->pair[progress->next_line].placeholder == placeholder)
    {
        line = progress->next_line;
    }
    else
    {
        gte_fail("out of sequence", placeholder);
    }
    progress->next_line = line + 1;
    progress->last = placeholder;
    return progress->map->pair[line].word;
}

static void replace_gte_placeholders(TEXT* text, const char* map_path)
{
    static GTEMAP map;
    load_gte_map(map_path, &map);
    GTEPROGRESS progress = { &map, 0, 0, 0 };
    TEXT out = text_new();
    int in_asm = 0;                 /* between #APP and #NO_APP */
    LINE line;
    for (size_t at = 0; next_line(text, &at, &line);)
    {
        size_t indent = indent_of(&line);
        if (line.len - indent >= 4 && memcmp(line.start + indent, "#APP", 4) == 0)
        {
            in_asm = 1;
        }
        else if (line.len - indent >= 7 && memcmp(line.start + indent, "#NO_APP", 7) == 0)
        {
            in_asm = 0;
        }
        uint32_t placeholder;
        if (in_asm && is_gte_placeholder(&line, &placeholder))
        {
            text_addf(&out, "\t.word\t0x%08x", gte_replace(&progress, placeholder));
        }
        else
        {
            text_add_part(&out, line.start, line.len);
        }
        if (line.has_newline)
        {
            text_add(&out, "\n");
        }
    }
    if (gte_macro_incomplete(&progress))
    {
        gte_fail("the last macro is incomplete", progress.last);
    }
    text_replace(text, out);
}

/* ---------------------------------------------------------------------------------------- rewrite: li, indexed */

#define LOAD_OPS    "lb lbu lh lhu lw"
#define STORE_OPS   "sb sh sw"
#define MULT_OPS    "mult multu"
#define DIVIDE_OPS  "div divu rem remu"

/* true if op is one of the blank-separated words of list */
static int op_in(const char* op, const char* list)
{
    size_t n = strlen(op);
    for (const char* p = list; (p = strstr(p, op)) != NULL; p += n)
    {
        if ((p == list || p[-1] == ' ') && (p[n] == 0 || p[n] == ' '))
        {
            return 1;
        }
    }
    return 0;
}

/* li reg,N with 0 <= N <= 0xFFFF -> ori reg,$0,N */
static int expand_li(TEXT* out, const char* reg, const char* value)
{
    char* end;
    long long number = _strtoi64(value, &end, 0);
    if (end == value || *end || number < 0 || number > 0xFFFF)
    {
        return 0;
    }
    text_addf(out, "\tori\t%s,$0,%s", reg, value);
    return 1;
}

/*
    OP reg,SYM(base) -> la $1,SYM ; addu $1,$1,base ; OP reg,0($1), between ".set noat" and ".set at" because it
    uses $1 ($at) itself. SYM is a name or a compiler label ($L12) with whatever follows it, such as +N or -N; an
    operand N(base) that starts with a number is a plain offset and is kept. address, "SYM(base)", is cut into its
    two parts.
*/
static int expand_indexed(TEXT* out, const char* op, const char* reg, char* address)
{
    size_t len = strlen(address);
    char* open = strrchr(address, '(');
    if (!open || open == address || address[len - 1] != ')' || open[1] != '$')
    {
        return 0;
    }
    if (!(isalpha((unsigned char)address[0]) || address[0] == '_' || (address[0] == '$' && address[1] == 'L')))
    {
        return 0;
    }
    address[len - 1] = 0;
    *open = 0;
    text_addf(out, "\t.set\tnoat\r\n\tla\t$1,%s\r\n\taddu\t$1,$1,%s\r\n\t%s\t%s,0($1)\r\n\t.set\tat", address, open + 1,
        op, reg);
    return 1;
}

/* writes the replacement of one line into out and returns 1, or returns 0 to keep the line */
static int expand_line(TEXT* out, const char* line, size_t len)
{
    char copy[512], op[16], operands[448], reg[16], comment[8];
    if (len >= sizeof copy)
    {
        return 0;
    }
    memcpy(copy, line, len);
    copy[len] = 0;
    /* an instruction and its operands, optionally followed by a "#" comment (cc1 writes one after li) */
    int fields = sscanf(copy, " %15s %447s %7s", op, operands, comment);
    if (fields != 2 && !(fields == 3 && comment[0] == '#'))
    {
        return 0;
    }
    char* comma = strchr(operands, ',');
    if (!comma || (size_t)(comma - operands) >= sizeof reg || operands[0] != '$')
    {
        return 0;
    }
    memcpy(reg, operands, (size_t)(comma - operands));
    reg[comma - operands] = 0;

    if (strcmp(op, "li") == 0)
    {
        return expand_li(out, reg, comma + 1);
    }
    return op_in(op, LOAD_OPS " " STORE_OPS) && expand_indexed(out, op, reg, comma + 1);
}

/* the two expansions above. Every line end becomes CR LF: ASPSX rejects a bare LF, and this cc1 writes LF */
static void expand_li_and_indexed(TEXT* text)
{
    TEXT out = text_new();
    LINE line;
    for (size_t at = 0; next_line(text, &at, &line);)
    {
        size_t len = length_without_cr(&line);
        if (!expand_line(&out, line.start, len))
        {
            text_add_part(&out, line.start, len);
        }
        if (line.has_newline)
        {
            text_add(&out, "\r\n");
        }
    }
    text_replace(text, out);
}

/* ---------------------------------------------------------------------------------------- reading instructions */

typedef struct
{
    char op[16];                    /* the mnemonic */
    char arg[3][64];                /* the operands, as written */
    int args;                       /* how many of them there are */
} INSTRUCTION;

/* copies the characters from begin up to end, without the blanks around them, cut off to fit out */
static void trim_copy(char* out, size_t size, const char* begin, const char* end)
{
    while (begin < end && isspace((unsigned char)*begin))
    {
        begin++;
    }
    while (end > begin && isspace((unsigned char)end[-1]))
    {
        end--;
    }
    size_t n = (size_t)(end - begin) < size - 1 ? (size_t)(end - begin) : size - 1;
    memcpy(out, begin, n);
    out[n] = 0;
}

/* 1 when the line is an instruction (not blank, a comment, a label or a directive) */
static int parse_instruction(const char* line, INSTRUCTION* instruction)
{
    char text[512];
    const char* comment = strchr(line, '#');
    trim_copy(text, sizeof text, line, comment ? comment : line + strlen(line));
    size_t n = strlen(text);
    if (!n || text[n - 1] == ':' || text[0] == '.')
    {
        return 0;
    }
    memset(instruction, 0, sizeof *instruction);
    size_t op_len = 0;
    while (text[op_len] && !isspace((unsigned char)text[op_len]))
    {
        op_len++;
    }
    trim_copy(instruction->op, sizeof instruction->op, text, text + op_len);
    const char* p = text + op_len;
    while (*p && instruction->args < (int)_countof(instruction->arg))
    {
        const char* comma = strchr(p, ',');
        trim_copy(instruction->arg[instruction->args++], sizeof instruction->arg[0], p, comma ? comma : p + strlen(p));
        if (!comma)
        {
            break;
        }
        p = comma + 1;
    }
    return 1;
}

static int is_load(const INSTRUCTION* instruction)
{
    return op_in(instruction->op, LOAD_OPS);
}

static int is_store(const INSTRUCTION* instruction)
{
    return op_in(instruction->op, STORE_OPS);
}

/* true if the operand's base register is reg */
static int based_on(const char* operand, const char* reg)
{
    const char* open = strrchr(operand, '(');
    size_t n = strlen(reg);
    return open && strncmp(open + 1, reg, n) == 0 && open[n + 1] == ')';
}

/*
    True if the instruction reads reg. Its first operand counts as the destination, not as read, except for stores,
    multiplies, jumps, branches (every mnemonic that starts with 'b') and the bare divide "div $0,rs,rt".
*/
static int reads_register(const INSTRUCTION* instruction, const char* reg)
{
    int writes_first = !(op_in(instruction->op, STORE_OPS " " MULT_OPS " j jr jal jalr") || instruction->op[0] == 'b');
    if (instruction->args == 3 && op_in(instruction->op, "div divu") && strcmp(instruction->arg[0], "$0") == 0)
    {
        writes_first = 0;
    }
    for (int i = writes_first ? 1 : 0; i < instruction->args; i++)
    {
        if (strcmp(instruction->arg[i], reg) == 0 || based_on(instruction->arg[i], reg))
        {
            return 1;
        }
    }
    return 0;
}

/* the number, 0 to 31, of a register operand: one of the names in NAMED, or else $N */
static unsigned register_number(const char* reg)
{
    static const struct { const char* name; unsigned number; } NAMED[] =
    {
        { "$sp", 29 },
        { "$fp", 30 },
        { "$ra", 31 },
        { "$at", 1 },
        { "$gp", 28 },
    };
    for (size_t i = 0; i < _countof(NAMED); i++)
    {
        if (strcmp(reg, NAMED[i].name) == 0)
        {
            return NAMED[i].number;
        }
    }
    return (unsigned)atoi(reg + 1);
}

/* ---------------------------------------------------------------------------------------- rewrite: load nops */

/*
    A load into R, cc1's "#nop", then a macro that reads R through a symbol or a constant address:
    a store of R to it, or an indexed access with R as index or as the stored value. The
    prototype has the load-delay nop there; ASPSX 2.56 leaves it out, so a real nop is written.
    The same is done for a load or store of N($r), N too large for the 16-bit offset, that reads
    R as $r or as the stored value.

    A nop also goes in when a label, and no "#nop", separates a load from a store of the loaded
    register to a symbol or a constant address, or from an indexed access that reads it; the nop
    goes after the label. It does not when the load is in the delay slot of a j or jr in a
    noreorder block, from which execution does not run on into the line after the label.

    Indexed accesses are looked for as the ".set noat" blocks that expand_indexed writes.
*/

/* 1 when the operand is N($r) with N too large for the instruction, so the assembler expands it */
static int is_far_operand(const char* operand)
{
    char* end;
    long long offset = _strtoi64(operand, &end, 0);
    return end != operand && end[0] == '(' && end[1] == '$' && (offset < -32768 || offset > 32767);
}

/* true for a store of reg to a symbol or a constant address, with no base register */
static int stores_without_base(const INSTRUCTION* instruction, const char* reg)
{
    return is_store(instruction) && strcmp(instruction->arg[0], reg) == 0 && !strstr(instruction->arg[1], "($");
}

/* true for a load or store with a far operand, so one that the assembler expands, with reg as its base or value */
static int far_access_reads(const INSTRUCTION* instruction, const char* reg)
{
    return (is_load(instruction) || is_store(instruction)) && is_far_operand(instruction->arg[1])
        && (based_on(instruction->arg[1], reg) || (is_store(instruction) && strcmp(instruction->arg[0], reg) == 0));
}

/* the line without the blanks around it */
static void trim_line(const char* line, char* out, size_t size)
{
    trim_copy(out, size, line, line + strlen(line));
}

/* these three take a line as trim_line leaves it */
static int is_directive_set(const char* text)
{
    return strncmp(text, ".set", 4) == 0;
}

static int is_set_noat(const char* text)
{
    return is_directive_set(text) && strstr(text, "noat") != NULL;
}

static int ends_like_label(const char* text)
{
    size_t len = strlen(text);
    return len && text[len - 1] == ':';
}

/*
    1 when the ".set noat" block that starts at line start (an indexed access that was expanded above)
    uses reg as the index or as the stored value
*/
static int noat_block_reads(const STRLIST* lines, int start, const char* reg)
{
    int reads = 0;
    for (int i = start + 1; i < lines->count; i++)
    {
        char text[512];
        trim_line(lines->item[i], text, sizeof text);
        size_t len = strlen(text);
        if (is_directive_set(text) && len >= 2 && strcmp(text + len - 2, "at") == 0 && !is_set_noat(text))
        {
            break;
        }
        INSTRUCTION instruction;
        if (parse_instruction(lines->item[i], &instruction))
        {
            if (strcmp(instruction.op, "addu") == 0
                && (strcmp(instruction.arg[1], reg) == 0 || strcmp(instruction.arg[2], reg) == 0))
            {
                reads = 1;
            }
            if (is_store(&instruction) && strcmp(instruction.arg[0], reg) == 0)
            {
                reads = 1;
            }
        }
    }
    return reads;
}

/* what the lines so far tell about a load that may need its nop */
typedef struct
{
    INSTRUCTION previous;           /* the latest instruction */
    int has_previous;               /* there has been one */
    int previous_in_delay_slot;     /* it is in the delay slot of a j or jr, in a noreorder block */
    int noreorder;                  /* the lines are under ".set noreorder" */
    int label_since;                /* a label since the latest instruction */
    int nop_since;                  /* a "#nop" since the latest instruction */
    char loaded[64];                /* the register loaded ahead of a "#nop", until what follows it is seen */
} LOADTRACK;

/* the line after a load and its "#nop": true if it is a macro that reads the loaded register */
static int needs_nop_before(const STRLIST* lines, int at, const char* text, const INSTRUCTION* instruction,
    const char* loaded)
{
    if (is_set_noat(text))
    {
        return noat_block_reads(lines, at, loaded);
    }
    return instruction && (stores_without_base(instruction, loaded) || far_access_reads(instruction, loaded));
}

/* the same where a label, and no "#nop", separates the load from the line */
static int needs_nop_after_label(const LOADTRACK* track, const STRLIST* lines, int at, const char* text,
    const INSTRUCTION* instruction)
{
    if (!track->label_since || track->nop_since || track->previous_in_delay_slot || !track->has_previous
        || !is_load(&track->previous))
    {
        return 0;
    }
    if (is_set_noat(text))
    {
        return noat_block_reads(lines, at, track->previous.arg[0]);
    }
    return instruction && stores_without_base(instruction, track->previous.arg[0]);
}

static void note_instruction(LOADTRACK* track, const INSTRUCTION* instruction)
{
    /* in a noreorder block the instruction after a jump is its delay slot */
    track->previous_in_delay_slot = track->noreorder && track->has_previous
        && (strcmp(track->previous.op, "j") == 0 || strcmp(track->previous.op, "jr") == 0);
    track->previous = *instruction;
    track->has_previous = 1;
    track->label_since = 0;
    track->nop_since = 0;
}

/* copies the lines to out with the load-delay nops added */
static void add_load_nops(const STRLIST* lines, STRLIST* out)
{
    LOADTRACK track = {0};
    for (int i = 0; i < lines->count; i++)
    {
        char text[512];
        trim_line(lines->item[i], text, sizeof text);
        if (is_directive_set(text) && strstr(text, "reorder") != NULL)
        {
            track.noreorder = strstr(text, "noreorder") != NULL;
        }
        if (text[0] != '#' && ends_like_label(text))
        {
            track.label_since = 1;
        }
        if (strcmp(text, "#nop") == 0)
        {
            track.nop_since = 1;
            if (track.has_previous && is_load(&track.previous))
            {
                strcpy(track.loaded, track.previous.arg[0]);
            }
            add_string(out, lines->item[i]);
            continue;
        }
        INSTRUCTION parsed;
        const INSTRUCTION* instruction = parse_instruction(lines->item[i], &parsed) ? &parsed : NULL;
        if (track.loaded[0])
        {
            if (needs_nop_before(lines, i, text, instruction, track.loaded))
            {
                add_string(out, "\tnop");
            }
            if (instruction || is_directive_set(text) || ends_like_label(text))
            {
                track.loaded[0] = 0;
            }
        }
        if (needs_nop_after_label(&track, lines, i, text, instruction))
        {
            add_string(out, "\tnop");
        }
        if (instruction)
        {
            note_instruction(&track, instruction);
        }
        add_string(out, lines->item[i]);
    }
}

/* ---------------------------------------------------------------------------------------- rewrite: mult, div */

/*
    The R3000 must not start a multiply or divide within the two instructions after an mflo or
    mfhi, which read its result registers HI and LO. The prototype has no nops there for it.
    ASPSX 2.56 inserts them (also under .set noreorder), but not before an instruction written as
    .word, so such a mult or div is written as its machine words. Left to ASPSX are a mult or
    div that comes right after a load of one of its operands, and a divide with a number as its
    divisor or in the bare form "div $0,rs,rt".

    A div/rem macro ends in mflo or mfhi too. One that is written as words here counts as that
    instruction from then on. After one that is left to ASPSX, only a mult that comes right after
    it is handled, and only if the divide is not in the bare form.
*/

/* the machine word of "mult rs,rt" or "multu rs,rt": rs in bits 25-21, rt in 20-16, the function code at the bottom */
static void add_mult_word(TEXT* out, const INSTRUCTION* mult)
{
    unsigned rs = register_number(mult->arg[0]);
    unsigned rt = register_number(mult->arg[1]);
    unsigned funct = strcmp(mult->op, "mult") == 0 ? 0x18u : 0x19u;
    text_addf(out, "\t.word\t0x%08X", (rs << 21) | (rt << 16) | funct);
}

/*
    The machine words of ASPSX's macro "div|divu|rem|remu rd,rs,rt": the divide, a check that stops with break 7 if
    the divisor is zero, for the signed forms a check that stops with break 6 if 0x80000000 is divided by -1, and
    the move of the quotient (mflo) or the remainder (mfhi) to rd. A branch offset counts words from the word after
    the branch, its delay slot.
*/
static void add_divide_words(TEXT* out, const INSTRUCTION* divide)
{
    unsigned rd = register_number(divide->arg[0]);
    unsigned rs = register_number(divide->arg[1]);
    unsigned rt = register_number(divide->arg[2]);
    int is_unsigned = divide->op[strlen(divide->op) - 1] == 'u';
    int is_remainder = strncmp(divide->op, "rem", 3) == 0;
    unsigned words[11];
    int count = 0;
    words[count++] = (rs << 21) | (rt << 16) | (is_unsigned ? 0x1Bu : 0x1Au);   /* divu / div rs,rt */
    words[count++] = 0x14000002u | (rt << 21);          /* bne rt,$0,+2 */
    words[count++] = 0;                                 /* nop */
    words[count++] = 0x0007000Du;                       /* break 7: division by zero */
    if (!is_unsigned)
    {
        words[count++] = 0x2401FFFFu;                   /* li $at,-1 */
        words[count++] = 0x14010004u | (rt << 21);      /* bne rt,$at,+4 */
        words[count++] = 0x3C018000u;                   /* lui $at,0x8000: in the delay slot */
        words[count++] = 0x14010002u | (rs << 21);      /* bne rs,$at,+2 */
        words[count++] = 0;                             /* nop */
        words[count++] = 0x0006000Du;                   /* break 6: signed overflow */
    }
    words[count++] = (rd << 11) | (is_remainder ? 0x10u : 0x12u);               /* mfhi / mflo rd */
    for (int i = 0; i < count; i++)
    {
        text_addf(out, "%s\t.word\t0x%08X", i ? "\r\n" : "", words[i]);
    }
}

/* true if the first instruction from line from on reads reg */
static int next_instruction_reads(const STRLIST* lines, int from, const char* reg)
{
    for (int i = from; i < lines->count; i++)
    {
        INSTRUCTION instruction;
        if (parse_instruction(lines->item[i], &instruction))
        {
            return reads_register(&instruction, reg);
        }
    }
    return 0;
}

/* the latest instructions: recent[1] is the latest one; count says how many there are, up to 2 */
typedef struct
{
    INSTRUCTION recent[2];
    int count;
} HISTORY;

/* true if one of the two latest instructions is mflo or mfhi */
static int follows_hilo_read(const HISTORY* history)
{
    for (int i = 2 - history->count; i < 2; i++)
    {
        if (op_in(history->recent[i].op, "mflo mfhi"))
        {
            return 1;
        }
    }
    return 0;
}

/* true if the latest instruction loads one of the two last operands of a mult or divide */
static int loads_operand_of(const INSTRUCTION* previous, const INSTRUCTION* current)
{
    return is_load(previous) && current->args >= 2
        && (strcmp(previous->arg[0], current->arg[current->args - 1]) == 0
            || strcmp(previous->arg[0], current->arg[current->args - 2]) == 0);
}

/*
    Writes into words what takes the place of the instruction current, at line at, if it must not be left to ASPSX;
    leaves words empty if the line is to stay. A divide that is replaced then counts as the mflo that the history sees.
*/
static void replace_mult_or_divide(TEXT* words, INSTRUCTION* current, const HISTORY* history, const STRLIST* lines,
    int at)
{
    const INSTRUCTION* previous = history->count ? &history->recent[1] : NULL;
    int is_mult = op_in(current->op, MULT_OPS);
    int is_divide = op_in(current->op, DIVIDE_OPS);
    if (!is_mult && !is_divide)
    {
        return;
    }
    /*
        Right after a div/rem macro, which ends in mflo or mfhi, the prototype has one nop when the mult reads the
        macro's result (the quotient, or for rem the remainder), else none.
    */
    if (is_mult && current->args == 2 && previous && op_in(previous->op, DIVIDE_OPS) && previous->args == 3
        && strcmp(previous->arg[0], "$0") != 0)
    {
        unsigned quotient = register_number(previous->arg[0]);
        if (quotient == register_number(current->arg[0]) || quotient == register_number(current->arg[1]))
        {
            text_add(words, "\tnop\r\n");
        }
        add_mult_word(words, current);
        return;
    }
    if (!follows_hilo_read(history))
    {
        return;
    }
    /*
        After "mflo; load R; mult R" ASPSX's own output (one load-delay nop) is already the prototype's: the load and
        the nop are the two instructions between mflo and mult. The same holds for a divide.
    */
    if (previous && loads_operand_of(previous, current))
    {
        return;
    }
    if (is_mult && current->args == 2)
    {
        add_mult_word(words, current);
    }
    else if (is_divide && current->args == 3 && strcmp(current->arg[0], "$0") != 0 && current->arg[2][0] == '$')
    {
        add_divide_words(words, current);
        /* ASPSX adds a nop after its own div/rem macro when the result is read at once */
        if (next_instruction_reads(lines, at + 1, current->arg[0]))
        {
            text_add(words, "\r\n\tnop");
        }
        strcpy(current->op, "mflo");            /* what the words end in */
        current->args = 1;
    }
}

/* copies the lines to out, with every mult and divide that needs it (replace_mult_or_divide) written as words */
static void fix_hilo_hazards(const STRLIST* lines, STRLIST* out)
{
    HISTORY history = {0};
    TEXT words = text_new();
    for (int i = 0; i < lines->count; i++)
    {
        INSTRUCTION current;
        if (!parse_instruction(lines->item[i], &current))
        {
            add_string(out, lines->item[i]);
            continue;
        }
        words.len = 0;
        words.data[0] = 0;
        replace_mult_or_divide(&words, &current, &history, lines, i);
        add_string(out, words.len ? words.data : lines->item[i]);
        history.recent[0] = history.recent[1];
        history.recent[1] = current;
        if (history.count < 2)
        {
            history.count++;
        }
    }
    free(words.data);
}

/* ---------------------------------------------------------------------------------------- the rewrites */

/* splits text at its line ends, without the CRs ahead of them */
static void split_lines(const TEXT* text, STRLIST* lines)
{
    LINE line;
    for (size_t at = 0; next_line(text, &at, &line);)
    {
        if (!strlist_add_part(lines, line.start, length_without_cr(&line)))
        {
            die("out of memory");
        }
    }
}

/*
    Gives the expanded text the nops that the prototype has; every line then ends in CR LF. The load nops go in first,
    so that the mult/div pass counts them among the latest instructions.
*/
static void place_nops(TEXT* text)
{
    STRLIST lines = {0}, with_load_nops = {0}, fixed = {0};
    split_lines(text, &lines);
    add_load_nops(&lines, &with_load_nops);
    fix_hilo_hazards(&with_load_nops, &fixed);
    TEXT out = text_new();
    for (int i = 0; i < fixed.count; i++)
    {
        text_add(&out, fixed.item[i]);
        text_add(&out, "\r\n");
    }
    text_replace(text, out);
}

/*
    Turns cc1's assembly, in place, into what ASPSX is to assemble. The order matters at the end: place_nops looks for
    the ".set noat" blocks that expand_li_and_indexed writes.
*/
static void rewrite_assembly(const char* asm_path, const char* tool_dir)
{
    TEXT text = {0};
    text.data = read_all(asm_path, &text.len);
    text.capacity = text.len + 1;

    rename_sdata_and_nomacro(&text);
    expand_operator(&text, "%hi(", "(((", ")+0x8000)>>16)");
    expand_operator(&text, "%lo(", "((((", ")&0xffff)^0x8000)-0x8000)");
    if (!truthy(getenv("CCPS_NODMPSX")))
    {
        char gte_map_path[600];
        snprintf(gte_map_path, sizeof gte_map_path, "%s\\gte_map.txt", tool_dir);
        replace_gte_placeholders(&text, gte_map_path);
    }
    expand_li_and_indexed(&text);
    place_nops(&text);

    write_all(asm_path, text.data, text.len);
    free(text.data);
}

int main(int argc, char** argv)
{
    COMMANDLINE command;
    parse_command_line(argc, argv, &command);
    if (!command.source || !command.output)
    {
        fprintf(stderr, "usage: ccps [-Wa,sNAME] SRC.C -oOUT.OBJ\n");
        return 1;
    }
    const char* env_flags = getenv("CCPS_FLAGS");
    char* flags = _strdup((env_flags && *env_flags) ? env_flags : DEFAULT_FLAGS);
    if (!flags)
    {
        die("out of memory");
    }
    char asm_path[512];
    snprintf(asm_path, sizeof asm_path, "%s.tmp.s", command.output);

    TOOLCHAIN chain;
    find_toolchain(&chain);
    preprocess(&chain, &command);
    compile(&chain, flags, asm_path);
    rewrite_assembly(asm_path, chain.tool_dir);
    assemble(&chain, &command, asm_path);
    return 0;
}
