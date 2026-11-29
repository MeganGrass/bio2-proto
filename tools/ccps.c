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
    Compiles one game source.

    Pipeline: PSY-Q 4.0 CPPPSX.EXE -> tools\gcc-2.6.3-psx\cc1.exe (GNU C 2.6.3, target mips-sony-psx,
    built by tools\build_gcc.bat) -> .s rewrites -> CRLF -> PSY-Q 4.0 ASPSX.EXE. The headers are
    PSY-Q 3.5's own, read where they are installed. CPPPSX writes CR LF line ends, on which this cc1
    fails, so the preprocessed file is made LF in between.

    Assembler: ASPSX 2.56 differs from the original's assembler in four ways, so the text is
    rewritten before it runs:
        li reg,N          (0 <= N <= 0xFFFF)    ->  ori reg,$0,N
        OP reg,SYM(base)  (indexed load/store)  ->  la $at,SYM ; addu $at,$at,base ; OP reg,0($at)
        a load followed by a symbol macro that reads the loaded register keeps its load-delay nop
        mult/div close after mflo/mfhi get no nops (written as .word so that ASPSX adds none)
    Since the div/rem macros are written out as .word too, the nop ASPSX adds after them when the
    next instruction reads the result is written here.

    Bio2\def, Bio2\prog and Bio2 are always -I paths, in that order, ahead of the SDK include dirs
    and the compiled file's own directory, so the SDK's SYS\TYPES.H does not shadow the project's
    TYPES.H. The project reaches that SDK header as <SYS/TYPES.H>.

    The compiler's .sdata is renamed .data and ASPSX runs at -G0: every global is addressed by a
    lui/lo pair, with no $gp-relative access.

    usage: ccps [-Wa,sNAME | -sNAME] [-D...] SRC.C -oOUT.OBJ   (other CCPSX-style flags are ignored)
      CCPS_FLAGS: compiler flags (default -O2 -G 0 -membedded-data -Wall -comments-c++, the
      makefile's CCFLAGS). The preprocessed text, OUT.OBJ.tmp.i, holds text of the SDK headers: it is
      deleted when ccps ends, after a failed compile too. CCPS_KEEP=1 keeps it and .tmp.s. CCPS_NODMPSX=1
      keeps the raw GTE placeholder words unrewritten. PSX_INCLUDE replaces PSY-Q 3.5's PSX\INCLUDE.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <ctype.h>
#include <stdint.h>
#include <process.h>
#include <errno.h>
#include "sdkroot.h"

/*
    system() on Windows runs the whole command string through cmd.exe, whose quote-stripping rules
    break a command line that starts with a quoted path and has further quoted arguments. _spawnv
    hands the argv array straight to CreateProcess with no shell re-parsing.
*/
typedef struct
{
    char** v;
    int n, cap;
} ARGV;

static void av_init(ARGV* a)
{
    a->cap = 32;
    a->n = 0;
    a->v = malloc(sizeof(char*) * a->cap);
    a->v[0] = NULL;
}

static void av_push(ARGV* a, const char* s)
{
    if (a->n + 2 > a->cap)
    {
        a->cap *= 2;
        a->v = realloc(a->v, sizeof(char*) * a->cap);
    }
    a->v[a->n++] = strdup(s);
    a->v[a->n] = NULL;
}

static void av_push_split(ARGV* a, const char* s)
{
    const char* p = s;
    while (*p)
    {
        while (*p == ' ' || *p == '\t')
        {
            p++;
        }
        if (!*p)
        {
            break;
        }
        const char* start = p;
        while (*p && *p != ' ' && *p != '\t')
        {
            p++;
        }
        char* tok = malloc((size_t)(p - start) + 1);
        memcpy(tok, start, (size_t)(p - start));
        tok[p - start] = 0;
        av_push(a, tok);
        free(tok);
    }
}

/* "-I" + dir + sub as one argument, quoted when the path has spaces (_spawnv joins the arguments with spaces) */
static void av_push_include(ARGV* a, const char* dir, const char* sub)
{
    char tok[600];
    const char* quote = strchr(dir, ' ') ? "\"" : "";
    snprintf(tok, sizeof tok, "%s-I%s%s%s", quote, dir, sub, quote);
    av_push(a, tok);
}

static int run_argv(const char* prog, ARGV* a)
{
    /* _spawnv joins the arguments with spaces, so argument 0 (a path that may hold spaces) is quoted */
    if (a->v[0][0] != '"' && strchr(a->v[0], ' '))
    {
        char* q = malloc(strlen(a->v[0]) + 3);
        sprintf(q, "\"%s\"", a->v[0]);
        a->v[0] = q;
    }
    int r = (int)_spawnv(_P_WAIT, prog, (const char* const*)a->v);
    if (r == -1)
    {
        fprintf(stderr, "ccps: cannot launch %s: %s\n", prog, strerror(errno));
        exit(1);
    }
    return r;
}

typedef struct
{
    char* data;
    size_t len, cap;
} SBUF;

static void sb_init(SBUF* b)
{
    b->cap = 4096;
    b->len = 0;
    b->data = malloc(b->cap);
    b->data[0] = 0;
}

static void sb_ensure(SBUF* b, size_t extra)
{
    if (b->len + extra + 1 > b->cap)
    {
        while (b->len + extra + 1 > b->cap)
        {
            b->cap *= 2;
        }
        b->data = realloc(b->data, b->cap);
    }
}

static void sb_add(SBUF* b, const char* s, size_t n)
{
    sb_ensure(b, n);
    memcpy(b->data + b->len, s, n);
    b->len += n;
    b->data[b->len] = 0;
}

static void sb_cstr(SBUF* b, const char* s)
{
    sb_add(b, s, strlen(s));
}

static void sb_fmt(SBUF* b, const char* fmt, ...)
{
    char tmp[1024];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(tmp, sizeof tmp, fmt, ap);
    va_end(ap);
    sb_cstr(b, tmp);
}

static char* read_all(const char* path, size_t* outlen)
{
    FILE* f = fopen(path, "rb");
    if (!f)
    {
        fprintf(stderr, "ccps: cannot open %s\n", path);
        exit(1);
    }
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* b = malloc((size_t)n + 1);
    if (n && fread(b, 1, (size_t)n, f) != (size_t)n)
    {
        fprintf(stderr, "ccps: short read %s\n", path);
        exit(1);
    }
    b[n] = 0;
    fclose(f);
    if (outlen)
    {
        *outlen = (size_t)n;
    }
    return b;
}

static void write_all(const char* path, const char* data, size_t len)
{
    FILE* f = fopen(path, "wb");
    if (!f)
    {
        fprintf(stderr, "ccps: cannot write %s\n", path);
        exit(1);
    }
    if (len && fwrite(data, 1, len, f) != len)
    {
        fprintf(stderr, "ccps: short write %s\n", path);
        exit(1);
    }
    fclose(f);
}

/* makes every CR LF of a file an LF */
static void strip_cr(const char* path)
{
    size_t len;
    size_t n = 0;
    char* s = read_all(path, &len);
    for (size_t i = 0; i < len; i++)
    {
        if (s[i] != '\r' || s[i + 1] != '\n')
        {
            s[n++] = s[i];
        }
    }
    write_all(path, s, n);
    free(s);
}

static int is_word_char(char c)
{
    return isalnum((unsigned char)c) || c == '_';
}

static int truthy(const char* v)
{
    return v && *v && strcmp(v, "0") != 0;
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

/* ---------------- %hi(EXPR) / %lo(EXPR) global expansion ---------------- */

static char* expand_percent(const char* s, size_t slen, const char* tag, const char* pre, const char* post, size_t* outlen)
{
    SBUF out;
    sb_init(&out);
    size_t taglen = strlen(tag);
    size_t i = 0, copied = 0;
    while (1)
    {
        size_t j = i;
        int found = 0;
        for (; j + taglen <= slen; j++)
        {
            if (memcmp(s + j, tag, taglen) == 0)
            {
                found = 1;
                break;
            }
        }
        if (!found)
        {
            sb_add(&out, s + copied, slen - copied);
            break;
        }
        size_t argstart = j + taglen, k = argstart;
        while (k < slen && s[k] != ')' && s[k] != '(')
        {
            k++;
        }
        if (k >= slen || s[k] != ')' || k == argstart)
        {
            /* not a real match: keep scanning */
            i = j + 1;
            continue;
        }
        sb_add(&out, s + copied, j - copied);
        sb_cstr(&out, pre);
        sb_add(&out, s + argstart, k - argstart);
        sb_cstr(&out, post);
        copied = k + 1;
        i = copied;
    }
    *outlen = out.len;
    return out.data;
}

/* ---------------- GTE placeholder map (tools\gte_map.txt) ---------------- */

/*
    The PSY-Q 3.5 INLINE.H macros write every GTE instruction (and the loads and stores around it) as a
    placeholder word inside an asm statement. Sony's DMPSX replaces those words in the object; here the
    same replacement is made in the .s.

    As in bio2-ds, a line of gte_map.txt is a placeholder word and the word that replaces it. A macro's first
    placeholder is (index << 6) | 0x3F and every following one is (index << 6) | 0x3E, so a placeholder word
    can have several lines: a macro's lines stand together, in the order of its placeholders, and the macro's
    k-th placeholder takes the k-th of them. Only lines between #APP and #NO_APP are looked at, and a macro
    whose placeholders are incomplete or out of order stops the compile.
*/
#define GTE_MAP_MAX 1024

typedef struct
{
    uint32_t key, val;
} GTEMAP;

static GTEMAP* load_gte_map(const char* path, int* n)
{
    size_t len;
    char* buf = read_all(path, &len);
    GTEMAP* arr = malloc(sizeof(GTEMAP) * GTE_MAP_MAX);
    int cnt = 0;
    char* line = buf;
    while (*line)
    {
        char* nl = strchr(line, '\n');
        unsigned int a, b;
        if (sscanf(line, "%8x %8x", &a, &b) == 2)
        {
            if (cnt == GTE_MAP_MAX)
            {
                fprintf(stderr, "ccps: %s has more than %d lines\n", path, GTE_MAP_MAX);
                exit(1);
            }
            arr[cnt].key = a;
            arr[cnt].val = b;
            cnt++;
        }
        if (!nl)
        {
            break;
        }
        line = nl + 1;
    }
    free(buf);
    *n = cnt;
    return arr;
}

/* the first line of the placeholder word key, or -1 */
static int gte_lookup(const GTEMAP* m, int n, uint32_t key)
{
    for (int i = 0; i < n; i++)
    {
        if (m[i].key == key)
        {
            return i;
        }
    }
    return -1;
}

/* 1 when the line is only ".word 0xXXXXXXXX" with a placeholder value, which is stored in *val */
static int gte_placeholder(const char* line, size_t len, uint32_t* val)
{
    char buf[64], num[16], extra[2];
    if (len >= sizeof buf)
    {
        return 0;
    }
    memcpy(buf, line, len);
    buf[len] = 0;
    if (sscanf(buf, " .word %15s %1s", num, extra) != 1 || strncmp(num, "0x0000", 6) != 0 || strlen(num) != 10)
    {
        return 0;
    }
    char* end;
    *val = (uint32_t)strtoul(num, &end, 16);
    return !*end && ((*val & 0x3F) == 0x3F || (*val & 0x3F) == 0x3E);
}

static void gte_fail(const char* why, uint32_t val)
{
    fprintf(stderr, "ccps: GTE placeholder .word 0x%08x: %s (see tools\\gte_map.txt)\n", val, why);
    exit(1);
}

/* 1 when line next of the map still belongs to the macro whose following placeholder word is more */
static int gte_incomplete(const GTEMAP* m, int n, int next, uint32_t more)
{
    return more && next < n && m[next].key == more;
}

static char* rewrite_gte(const char* s, size_t slen, const char* map_path, size_t* outlen)
{
    int nmap;
    GTEMAP* map = load_gte_map(map_path, &nmap);
    SBUF o;
    sb_init(&o);
    int in_app = 0;
    uint32_t more = 0;          /* the following placeholder word of the macro being replaced, 0 before the first */
    int next = 0;               /* the line of the map that it takes */
    uint32_t last = 0;
    size_t i = 0;
    while (i < slen)
    {
        size_t linestart = i;
        while (i < slen && s[i] != '\n')
        {
            i++;
        }
        size_t lineend = i;
        int term_nl = (i < slen);
        size_t p = linestart;
        while (p < lineend && (s[p] == ' ' || s[p] == '\t'))
        {
            p++;
        }
        if (lineend - p >= 4 && memcmp(s + p, "#APP", 4) == 0)
        {
            in_app = 1;
        }
        else if (lineend - p >= 7 && memcmp(s + p, "#NO_APP", 7) == 0)
        {
            in_app = 0;
        }
        uint32_t val;
        if (in_app && gte_placeholder(s + linestart, lineend - linestart, &val))
        {
            int at;
            if ((val & 0x3F) == 0x3F)
            {
                if (gte_incomplete(map, nmap, next, more))
                {
                    gte_fail("the macro before it is incomplete", val);
                }
                at = gte_lookup(map, nmap, val);
                if (at < 0)
                {
                    gte_fail("no such entry", val);
                }
                more = val - 1;
            }
            else if (val == more && next < nmap && map[next].key == val)
            {
                at = next;
            }
            else
            {
                gte_fail("out of sequence", val);
            }
            next = at + 1;
            sb_fmt(&o, "\t.word\t0x%08x", map[at].val);
            last = val;
        }
        else
        {
            sb_add(&o, s + linestart, lineend - linestart);
        }
        if (term_nl)
        {
            sb_add(&o, "\n", 1);
            i++;
        }
    }
    if (gte_incomplete(map, nmap, next, more))
    {
        gte_fail("the last macro is incomplete", last);
    }
    free(map);
    *outlen = o.len;
    return o.data;
}

/* ---------------- older-ASPSX expansions (see the file header) ---------------- */

static int is_mem_op(const char* s)
{
    static const char* const ops[] = {"lb", "lbu", "lh", "lhu", "lw", "sb", "sh", "sw"};
    for (int i = 0; i < 8; i++)
    {
        if (strcmp(ops[i], s) == 0)
        {
            return 1;
        }
    }
    return 0;
}

/* writes the replacement for one line into o and returns 1, or returns 0 to keep the line */
static int rewrite_old_aspsx(SBUF* o, const char* line, size_t len)
{
    char buf[512], op[16], rest[448], reg[16], tail[8];
    if (len >= sizeof buf)
    {
        return 0;
    }
    memcpy(buf, line, len);
    buf[len] = 0;
    /* an instruction and its operands, optionally followed by a "#" comment (cc1 writes one after li) */
    int fields = sscanf(buf, " %15s %447s %7s", op, rest, tail);
    if (fields != 2 && !(fields == 3 && tail[0] == '#'))
    {
        return 0;
    }
    char* comma = strchr(rest, ',');
    if (!comma || (size_t)(comma - rest) >= sizeof reg || rest[0] != '$')
    {
        return 0;
    }
    memcpy(reg, rest, (size_t)(comma - rest));
    reg[comma - rest] = 0;
    char* arg = comma + 1;

    if (strcmp(op, "li") == 0)
    {
        char* end;
        long long v = _strtoi64(arg, &end, 0);
        if (end == arg || *end || v < 0 || v > 0xFFFF)
        {
            return 0;
        }
        sb_fmt(o, "\tori\t%s,$0,%s", reg, arg);
        return 1;
    }

    if (!is_mem_op(op))
    {
        return 0;
    }
    /* SYM(base): SYM is a name or a compiler label ($L12), optionally +N or -N; a number is a plain offset */
    size_t al = strlen(arg);
    char* open = strrchr(arg, '(');
    if (!open || open == arg || arg[al - 1] != ')' || open[1] != '$')
    {
        return 0;
    }
    if (!(isalpha((unsigned char)arg[0]) || arg[0] == '_' || (arg[0] == '$' && arg[1] == 'L')))
    {
        return 0;
    }
    arg[al - 1] = 0;
    *open = 0;
    sb_fmt(o, "\t.set\tnoat\r\n\tla\t$1,%s\r\n\taddu\t$1,$1,%s\r\n\t%s\t%s,0($1)\r\n\t.set\tat", arg, open + 1, op, reg);
    return 1;
}

/* ---------------- older-ASPSX nop placement (see the file header) ---------------- */

typedef struct
{
    char** v;
    int n, cap;
} LINES;

static void ln_push(LINES* l, const char* s)
{
    if (l->n == l->cap)
    {
        l->cap = l->cap ? l->cap * 2 : 1024;
        l->v = realloc(l->v, sizeof(char*) * l->cap);
    }
    l->v[l->n++] = _strdup(s);
}

typedef struct
{
    char op[16];
    char a[3][64];
    int na;
} INSN;

static void trim_copy(char* out, size_t outsz, const char* b, const char* e)
{
    while (b < e && isspace((unsigned char)*b))
    {
        b++;
    }
    while (e > b && isspace((unsigned char)e[-1]))
    {
        e--;
    }
    size_t n = (size_t)(e - b) < outsz - 1 ? (size_t)(e - b) : outsz - 1;
    memcpy(out, b, n);
    out[n] = 0;
}

/* 1 when the line is an instruction (not blank, a comment, a label or a directive) */
static int parse_insn(const char* line, INSN* in)
{
    char t[512];
    const char* hash = strchr(line, '#');
    trim_copy(t, sizeof t, line, hash ? hash : line + strlen(line));
    size_t n = strlen(t);
    if (!n || t[n - 1] == ':' || t[0] == '.')
    {
        return 0;
    }
    memset(in, 0, sizeof *in);
    size_t k = 0;
    while (t[k] && !isspace((unsigned char)t[k]))
    {
        k++;
    }
    trim_copy(in->op, sizeof in->op, t, t + k);
    const char* p = t + k;
    while (*p && in->na < 3)
    {
        const char* c = strchr(p, ',');
        trim_copy(in->a[in->na++], sizeof in->a[0], p, c ? c : p + strlen(p));
        if (!c)
        {
            break;
        }
        p = c + 1;
    }
    return 1;
}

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

#define LOAD_OPS "lb lbu lh lhu lw"
#define STORE_OPS "sb sh sw"

/* trimmed line text, for directive tests */
static void line_text(const char* line, char* out, size_t outsz)
{
    trim_copy(out, outsz, line, line + strlen(line));
}

static int is_set_noat(const char* t)
{
    return strncmp(t, ".set", 4) == 0 && strstr(t, "noat") != NULL;
}

/*
    A load into R, cc1's "#nop", then a macro that reads R through a symbol or a constant address:
    a store of R to it, or an indexed access with R as index or as the stored value. The
    prototype has the load-delay nop there; ASPSX 2.56 leaves it out, so a real nop is written.
    The same holds when a label separates a load from a symbol store of the loaded register, or
    from an indexed access that reads it; cc1 writes no "#nop" there, and the nop goes after the
    label.
*/

/* 1 when the operand is N($r) with N too large for the instruction, so the assembler expands it */
static int is_far_operand(const char* a)
{
    char* end;
    long long v = _strtoi64(a, &end, 0);
    return end != a && end[0] == '(' && end[1] == '$' && (v < -32768 || v > 32767);
}

/* 1 when the operand's base register is reg */
static int based_on(const char* a, const char* reg)
{
    const char* open = strrchr(a, '(');
    size_t n = strlen(reg);
    return open && strncmp(open + 1, reg, n) == 0 && open[n + 1] == ')';
}

/*
    1 when the ".set noat" block that starts at line k (an indexed access that was expanded above)
    uses reg as the index or as the stored value
*/
static int noat_block_reads(const LINES* in, int k, const char* reg)
{
    int hit = 0;
    for (int j = k + 1; j < in->n; j++)
    {
        char u[512];
        INSN q;
        line_text(in->v[j], u, sizeof u);
        size_t ul = strlen(u);
        if (strncmp(u, ".set", 4) == 0 && ul >= 2 && strcmp(u + ul - 2, "at") == 0 && !is_set_noat(u))
        {
            break;
        }
        if (parse_insn(in->v[j], &q))
        {
            if (strcmp(q.op, "addu") == 0 && (strcmp(q.a[1], reg) == 0 || strcmp(q.a[2], reg) == 0))
            {
                hit = 1;
            }
            if (op_in(q.op, STORE_OPS) && strcmp(q.a[0], reg) == 0)
            {
                hit = 1;
            }
        }
    }
    return hit;
}

static void add_load_nops(const LINES* in, LINES* out)
{
    INSN last, cur;
    int have_last = 0;
    char pending[64] = "";
    int label_since = 0, nop_since = 0;     /* since the last instruction */
    int noreorder = 0, last_in_slot = 0;
    for (int k = 0; k < in->n; k++)
    {
        char t[512];
        line_text(in->v[k], t, sizeof t);
        if (strncmp(t, ".set", 4) == 0 && strstr(t, "reorder") != NULL)
        {
            noreorder = strstr(t, "noreorder") != NULL;
        }
        if (t[0] && t[0] != '#' && t[strlen(t) - 1] == ':')
        {
            label_since = 1;
        }
        if (strcmp(t, "#nop") == 0)
        {
            nop_since = 1;
            if (have_last && op_in(last.op, LOAD_OPS))
            {
                strcpy(pending, last.a[0]);
            }
            ln_push(out, in->v[k]);
            continue;
        }
        int isinsn = parse_insn(in->v[k], &cur);
        if (pending[0])
        {
            int hit = 0;
            if (is_set_noat(t))
            {
                hit = noat_block_reads(in, k, pending);
            }
            else if (isinsn && op_in(cur.op, STORE_OPS) && strcmp(cur.a[0], pending) == 0 && !strstr(cur.a[1], "($"))
            {
                hit = 1;
            }
            else if (isinsn && op_in(cur.op, LOAD_OPS " " STORE_OPS) && is_far_operand(cur.a[1])
                && (based_on(cur.a[1], pending) || (op_in(cur.op, STORE_OPS) && strcmp(cur.a[0], pending) == 0)))
            {
                hit = 1;
            }
            if (hit)
            {
                ln_push(out, "\tnop");
            }
            if (isinsn || strncmp(t, ".set", 4) == 0 || (t[0] && t[strlen(t) - 1] == ':'))
            {
                pending[0] = 0;
            }
        }
        if (isinsn && label_since && !nop_since && !last_in_slot && have_last && op_in(last.op, LOAD_OPS)
            && op_in(cur.op, STORE_OPS) && strcmp(cur.a[0], last.a[0]) == 0 && !strstr(cur.a[1], "($"))
        {
            ln_push(out, "\tnop");
        }
        /* the same across a label before an indexed access */
        if (is_set_noat(t) && label_since && !nop_since && !last_in_slot && have_last && op_in(last.op, LOAD_OPS)
            && noat_block_reads(in, k, last.a[0]))
        {
            ln_push(out, "	nop");
        }
        if (isinsn)
        {
            /* in a noreorder block the instruction after a jump is its delay slot */
            last_in_slot = noreorder && have_last && (strcmp(last.op, "j") == 0 || strcmp(last.op, "jr") == 0);
            last = cur;
            have_last = 1;
            label_since = 0;
            nop_since = 0;
        }
        ln_push(out, in->v[k]);
    }
}

static unsigned reg_number(const char* r)
{
    static const struct { const char* name; unsigned n; } named[] = {{"$sp", 29}, {"$fp", 30}, {"$ra", 31}, {"$at", 1}, {"$gp", 28}};
    for (int i = 0; i < 5; i++)
    {
        if (strcmp(r, named[i].name) == 0)
        {
            return named[i].n;
        }
    }
    return (unsigned)atoi(r + 1);
}

/* 1 when the instruction reads reg */
static int reads_reg(const INSN* in, const char* reg)
{
    int writes_first = !(op_in(in->op, STORE_OPS " mult multu j jr jal jalr") || in->op[0] == 'b');
    if (in->na == 3 && op_in(in->op, "div divu") && strcmp(in->a[0], "$0") == 0)
    {
        writes_first = 0;
    }
    for (int i = writes_first ? 1 : 0; i < in->na; i++)
    {
        if (strcmp(in->a[i], reg) == 0 || based_on(in->a[i], reg))
        {
            return 1;
        }
    }
    return 0;
}

/*
    The prototype has no nops between mflo/mfhi and a following mult or div. ASPSX 2.56 inserts
    them (also under .set noreorder), but not before an instruction written as .word, so such a
    mult or div is written as its machine words.
*/
static void fix_hilo_hazards(const LINES* in, LINES* out)
{
    INSN recent[2], cur;            /* recent[1] is the latest instruction */
    int nrecent = 0;
    for (int k = 0; k < in->n; k++)
    {
        if (!parse_insn(in->v[k], &cur))
        {
            ln_push(out, in->v[k]);
            continue;
        }
        const INSN* prev = nrecent ? &recent[1] : NULL;
        int is_mul = op_in(cur.op, "mult multu");
        int is_div = op_in(cur.op, "div divu rem remu");
        int near_hilo = 0;
        for (int j = 2 - (nrecent < 2 ? nrecent : 2); j < 2; j++)
        {
            if (op_in(recent[j].op, "mflo mfhi"))
            {
                near_hilo = 1;
            }
        }
        /* after "mflo; load R; mult R" ASPSX's own output (one load-delay nop) is already the prototype's */
        if ((is_mul || is_div) && prev && op_in(prev->op, LOAD_OPS) && cur.na >= 2
            && (strcmp(prev->a[0], cur.a[cur.na - 1]) == 0 || strcmp(prev->a[0], cur.a[cur.na - 2]) == 0))
        {
            near_hilo = 0;
        }
        SBUF w;
        sb_init(&w);
        /* right after a div/rem macro the prototype has one nop when the mult reads the quotient, else none */
        if (prev && op_in(prev->op, "div divu rem remu") && prev->na == 3 && strcmp(prev->a[0], "$0") != 0
            && is_mul && cur.na == 2)
        {
            unsigned rs = reg_number(cur.a[0]), rt = reg_number(cur.a[1]), rd = reg_number(prev->a[0]);
            if (rd == rs || rd == rt)
            {
                sb_cstr(&w, "\tnop\r\n");
            }
            sb_fmt(&w, "\t.word\t0x%08X", (rs << 21) | (rt << 16) | (strcmp(cur.op, "mult") == 0 ? 0x18u : 0x19u));
            near_hilo = 0;
        }
        if (near_hilo && is_mul && cur.na == 2)
        {
            unsigned rs = reg_number(cur.a[0]), rt = reg_number(cur.a[1]);
            w.len = 0;
            w.data[0] = 0;
            sb_fmt(&w, "\t.word\t0x%08X", (rs << 21) | (rt << 16) | (strcmp(cur.op, "mult") == 0 ? 0x18u : 0x19u));
        }
        if (near_hilo && is_div && cur.na == 3 && strcmp(cur.a[0], "$0") != 0 && cur.a[2][0] == '$')
        {
            unsigned rd = reg_number(cur.a[0]), rs = reg_number(cur.a[1]), rt = reg_number(cur.a[2]);
            int uns = cur.op[strlen(cur.op) - 1] == 'u';
            unsigned words[11];
            int n = 0;
            words[n++] = (rs << 21) | (rt << 16) | (uns ? 0x1Bu : 0x1Au);
            words[n++] = 0x14000002u | (rt << 21);
            words[n++] = 0;
            words[n++] = 0x0007000Du;
            if (!uns)
            {
                words[n++] = 0x2401FFFFu;
                words[n++] = 0x14010004u | (rt << 21);
                words[n++] = 0x3C018000u;
                words[n++] = 0x14010002u | (rs << 21);
                words[n++] = 0;
                words[n++] = 0x0006000Du;
            }
            words[n++] = (rd << 11) | (strncmp(cur.op, "rem", 3) == 0 ? 0x10u : 0x12u);
            for (int i = 0; i < n; i++)
            {
                sb_fmt(&w, "%s\t.word\t0x%08X", i ? "\r\n" : "", words[i]);
            }
            /* ASPSX adds a nop after its own div/rem macro when the result is read at once */
            for (int j = k + 1; j < in->n; j++)
            {
                INSN next;
                if (parse_insn(in->v[j], &next))
                {
                    if (reads_reg(&next, cur.a[0]))
                    {
                        sb_cstr(&w, "\r\n\tnop");
                    }
                    break;
                }
            }
            strcpy(cur.op, "mflo");         /* what the words end in */
            cur.na = 1;
        }
        ln_push(out, w.len ? w.data : in->v[k]);
        free(w.data);
        recent[0] = recent[1];
        recent[1] = cur;
        if (nrecent < 2)
        {
            nrecent++;
        }
    }
}

/* splits text at line ends (CR removed) */
static void ln_split(LINES* l, const char* s, size_t len)
{
    size_t i = 0;
    while (i < len)
    {
        size_t b = i;
        while (i < len && s[i] != '\n')
        {
            i++;
        }
        size_t e = i;
        while (e > b && s[e - 1] == '\r')
        {
            e--;
        }
        char* t = malloc(e - b + 1);
        memcpy(t, s + b, e - b);
        t[e - b] = 0;
        ln_push(l, t);
        free(t);
        i++;
    }
}

int main(int argc, char** argv)
{
    char ovl[64] = "";
    char* src = NULL;
    char* out = NULL;
    SBUF cmddefs;
    sb_init(&cmddefs);

    for (int i = 1; i < argc; i++)
    {
        char* a = argv[i];
        if (a[0] == '-' && a[1] == 'D')
        {
            char* p = a + 2;
            char* start = p;
            while (is_word_char(*p))
            {
                p++;
            }
            if (p > start && (*p == 0 || *p == '='))
            {
                sb_cstr(&cmddefs, " ");
                sb_cstr(&cmddefs, a);
                continue;
            }
        }
        if (strncmp(a, "-Wa,s", 5) == 0 && is_word_char(a[5]))
        {
            char* p = a + 5;
            int ok = 1;
            for (char* q = p; *q; q++)
            {
                if (!is_word_char(*q))
                {
                    ok = 0;
                    break;
                }
            }
            if (ok)
            {
                strncpy(ovl, p, sizeof ovl - 1);
                continue;
            }
        }
        if (a[0] == '-' && a[1] == 's' && is_word_char(a[2]))
        {
            char* p = a + 2;
            int ok = 1;
            for (char* q = p; *q; q++)
            {
                if (!is_word_char(*q))
                {
                    ok = 0;
                    break;
                }
            }
            if (ok)
            {
                strncpy(ovl, p, sizeof ovl - 1);
                continue;
            }
        }
        if (a[0] == '-' && a[1] == 'o' && a[2] != 0)
        {
            out = a + 2;
            continue;
        }
        if (strcmp(a, "-o") == 0 && i + 1 < argc)
        {
            out = argv[++i];
            continue;
        }
        size_t al = strlen(a);
        if (al >= 2 && a[al - 2] == '.' && (a[al - 1] == 'c' || a[al - 1] == 'C'))
        {
            src = a;
            continue;
        }
        /* other CCPSX-style flags are ignored */
    }
    if (!src || !out)
    {
        fprintf(stderr, "usage: ccps [-Wa,sNAME] SRC.C -oOUT.OBJ\n");
        return 1;
    }

    char flags_buf[256];
    {
        const char* f = getenv("CCPS_FLAGS");
        strcpy(flags_buf, (f && *f) ? f : "-O2 -G 0 -membedded-data -Wall -comments-c++");
    }

    char tmp[512];
    snprintf(tmp, sizeof tmp, "%s.tmp.s", out);

    char exe_dir[MAX_PATH];
    sdkroot_exe_dir(exe_dir, sizeof exe_dir);
    SDKROOTS roots;
    sdkroot_load(&roots);
    char* psyq40_fwd = sdkroot_to_fwd(roots.psyq_4_0);
    char sdk_buf[600];
    snprintf(sdk_buf, sizeof sdk_buf, "%s/PSYQ", psyq40_fwd);
    const char* sdk = sdk_buf;
    char* psyq35_fwd = sdkroot_to_fwd(roots.psyq_3_5);

    char inc[512];
    {
        const char* v = getenv("PSX_INCLUDE");
        if (v && *v)
        {
            strcpy(inc, v);
        }
        else
        {
            snprintf(inc, sizeof inc, "%s/PSX/INCLUDE", psyq35_fwd);
        }
    }

    int r;
    {
        char cpp[600];
        char cc1[MAX_PATH + 40];
        snprintf(cpp, sizeof cpp, "%s/COMPILER/CPPPSX.EXE", psyq40_fwd);
        snprintf(cc1, sizeof cc1, "%s\\gcc-2.6.3-psx\\cc1.exe", exe_dir);
        if (GetFileAttributesA(cpp) == INVALID_FILE_ATTRIBUTES)
        {
            fprintf(stderr, "ccps: %s not found -- check PSYQ_4_0 in tools\\sdkroot.ini\n", cpp);
            return 1;
        }
        if (GetFileAttributesA(inc) == INVALID_FILE_ATTRIBUTES)
        {
            fprintf(stderr, "ccps: the header folder %s not found -- check PSYQ_3_5 in tools\\sdkroot.ini\n", inc);
            return 1;
        }
        if (GetFileAttributesA(cc1) == INVALID_FILE_ATTRIBUTES)
        {
            fprintf(stderr, "ccps: GCC 2.6.3 not found in %s\\gcc-2.6.3-psx -- run setup.bat\n", exe_dir);
            return 1;
        }
        char srcdir[512];
        strcpy(srcdir, src);
        {
            char* slash = strrchr(srcdir, '\\');
            char* slash2 = strrchr(srcdir, '/');
            if (slash2 && (!slash || slash2 > slash))
            {
                slash = slash2;
            }
            if (slash)
            {
                *slash = 0;
            }
            else
            {
                strcpy(srcdir, ".");
            }
        }
        snprintf(g_pre, sizeof g_pre, "%s.tmp.i", out);
        atexit(remove_pre);

        SBUF defs;
        sb_init(&defs);
        sb_cstr(&defs, "-undef -nostdinc -D__GNUC__=2 -D__OPTIMIZE__ -lang-c-c++-comments -Dmips -D__mips__ -D__mips -Dpsx -D__psx__ -D__psx "
            "-D_PSYQ -D__EXTENSIONS__ -D_MIPSEL -D__CHAR_UNSIGNED__ -D_LANGUAGE_C -DLANGUAGE_C");
        sb_cstr(&defs, cmddefs.data);

        ARGV av;
        av_init(&av);
        av_push(&av, cpp);
        av_push_split(&av, defs.data);
        {
            av_push(&av, "-IBio2\\def");
            av_push(&av, "-IBio2\\prog");
            av_push(&av, "-IBio2");
            av_push_include(&av, inc, "");
            av_push_include(&av, inc, "/SYS");
            av_push_include(&av, srcdir, "");
        }
        av_push(&av, src);
        av_push(&av, g_pre);
        r = run_argv(cpp, &av);
        if (r)
        {
            fprintf(stderr, "cpppsx failed (%d)\n", r);
            return 1;
        }
        strip_cr(g_pre);

        /* cc1flags = CCPS_FLAGS with "-comments-c++" stripped (driver-only option) and "-G N" joined to "-GN" */
        char cc1flags[256];
        strcpy(cc1flags, flags_buf);
        {
            char* p = strstr(cc1flags, "-comments-c++");
            if (p)
            {
                char* start = p;
                while (start > cc1flags && (start[-1] == ' ' || start[-1] == '\t'))
                {
                    start--;
                }
                memmove(start, p + strlen("-comments-c++"), strlen(p + strlen("-comments-c++")) + 1);
            }
            p = strstr(cc1flags, "-G");
            if (p)
            {
                char* q = p + 2;
                while (*q == ' ' || *q == '\t')
                {
                    q++;
                }
                if (isdigit((unsigned char)*q))
                {
                    memmove(p + 2, q, strlen(q) + 1);
                }
            }
        }
        {
            const char* td = getenv("TMPDIR");
            if (!td || !*td)
            {
                const char* t = getenv("TEMP");
                _putenv_s("TMPDIR", (t && *t) ? t : ".");
            }
        }

        ARGV av2;
        av_init(&av2);
        av_push(&av2, cc1);
        av_push(&av2, "-quiet");
        av_push_split(&av2, cc1flags);
        av_push(&av2, g_pre);
        av_push(&av2, "-o");
        av_push(&av2, tmp);
        r = run_argv(cc1, &av2);
        if (r)
        {
            fprintf(stderr, "cc1psx failed (%d)\n", r);
            return 1;
        }
    }

    size_t slen;
    char* s = read_all(tmp, &slen);

    /* ---- line-anchored: ^\s*\.sdata\b -> \.data , ^\s*\.set\s+nomacro\b -> .set macro ---- */
    {
        SBUF o;
        sb_init(&o);
        size_t i = 0;
        while (i < slen)
        {
            size_t linestart = i;
            while (i < slen && s[i] != '\n')
            {
                i++;
            }
            size_t lineend = i;
            int term_nl = (i < slen);
            size_t p = linestart;
            while (p < lineend && (s[p] == ' ' || s[p] == '\t'))
            {
                p++;
            }
            int matched = 0;
            if (lineend - p >= 6 && memcmp(s + p, ".sdata", 6) == 0 && (lineend - p == 6 || !is_word_char(s[p + 6])))
            {
                sb_add(&o, s + linestart, p - linestart);
                sb_cstr(&o, ".data");
                sb_add(&o, s + p + 6, lineend - (p + 6));
                matched = 1;
            }
            else if (lineend - p >= 4 && memcmp(s + p, ".set", 4) == 0)
            {
                size_t q = p + 4, ws0 = q;
                while (q < lineend && (s[q] == ' ' || s[q] == '\t'))
                {
                    q++;
                }
                if (q > ws0 && lineend - q >= 7 && memcmp(s + q, "nomacro", 7) == 0 && (lineend - q == 7 || !is_word_char(s[q + 7])))
                {
                    sb_add(&o, s + linestart, p - linestart);
                    sb_cstr(&o, ".set macro");
                    sb_add(&o, s + q + 7, lineend - (q + 7));
                    matched = 1;
                }
            }
            if (!matched)
            {
                sb_add(&o, s + linestart, lineend - linestart);
            }
            if (term_nl)
            {
                sb_add(&o, "\n", 1);
                i++;
            }
        }
        free(s);
        s = o.data;
        slen = o.len;
    }

    /* ---- %hi() / %lo() ---- */
    {
        size_t n2;
        char* s2 = expand_percent(s, slen, "%hi(", "(((", ")+0x8000)>>16)", &n2);
        free(s);
        s = s2;
        slen = n2;
    }
    {
        size_t n2;
        char* s2 = expand_percent(s, slen, "%lo(", "((((", ")&0xffff)^0x8000)-0x8000)", &n2);
        free(s);
        s = s2;
        slen = n2;
    }

    /* ---- GTE placeholder rewrite: the PSY-Q 3.5 INLINE.H placeholder words -> real words ---- */
    if (!truthy(getenv("CCPS_NODMPSX")))
    {
        char gte_map_path[600];
        snprintf(gte_map_path, sizeof gte_map_path, "%s\\gte_map.txt", exe_dir);
        size_t n2;
        char* s2 = rewrite_gte(s, slen, gte_map_path, &n2);
        free(s);
        s = s2;
        slen = n2;
    }

    /* ---- older-ASPSX expansions, then CRLF line ends (ASPSX rejects a bare LF; this cc1 writes LF) ---- */
    {
        SBUF o;
        sb_init(&o);
        size_t i = 0;
        while (i < slen)
        {
            size_t linestart = i;
            while (i < slen && s[i] != '\n')
            {
                i++;
            }
            size_t lineend = i;
            int term_nl = (i < slen);
            while (lineend > linestart && s[lineend - 1] == '\r')
            {
                lineend--;
            }
            if (!rewrite_old_aspsx(&o, s + linestart, lineend - linestart))
            {
                sb_add(&o, s + linestart, lineend - linestart);
            }
            if (term_nl)
            {
                sb_add(&o, "\r\n", 2);
                i++;
            }
        }
        free(s);
        s = o.data;
        slen = o.len;
    }

    /* ---- older-ASPSX nop placement, on the expanded text ---- */
    {
        LINES a = {0}, b = {0}, c = {0};
        ln_split(&a, s, slen);
        add_load_nops(&a, &b);
        fix_hilo_hazards(&b, &c);
        SBUF o;
        sb_init(&o);
        for (int i = 0; i < c.n; i++)
        {
            sb_cstr(&o, c.v[i]);
            sb_cstr(&o, "\r\n");
        }
        free(s);
        s = o.data;
        slen = o.len;
    }

    write_all(tmp, s, slen);
    free(s);

    char aspsx[512];
    snprintf(aspsx, sizeof aspsx, "%s/ASPSX.EXE", sdk);
    ARGV av3;
    av_init(&av3);
    av_push(&av3, aspsx);
    av_push(&av3, "-q");
    av_push(&av3, "-G0");
    if (ovl[0])
    {
        char tok[80];
        snprintf(tok, sizeof tok, "-s%s", ovl);
        av_push(&av3, tok);
    }
    av_push(&av3, tmp);
    av_push(&av3, "-o");
    av_push(&av3, out);
    remove(out);        /* so that an object left from an earlier run can never pass for this one's */
    r = run_argv(aspsx, &av3);
    if (!truthy(getenv("CCPS_KEEP")))
    {
        remove(tmp);
    }
    if ((r != 0 && r != 2) || GetFileAttributesA(out) == INVALID_FILE_ATTRIBUTES)
    {
        fprintf(stderr, "aspsx failed (%d)\n", r);
        return 1;
    }
    return 0;
}
