/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\lf2crlf.c
 */

/*
    Copies a text file, converting every bare LF to CRLF (an LF that already follows a CR is left alone).

    The build runs it on the hand-written .S files, which are LF: ASPSX rejects a bare LF.

    usage: lf2crlf IN OUT
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char** argv)
{
    if (argc != 3)
    {
        fprintf(stderr, "usage: lf2crlf IN OUT\n");
        return 1;
    }
    FILE* in = fopen(argv[1], "rb");
    if (!in)
    {
        fprintf(stderr, "lf2crlf: cannot open %s\n", argv[1]);
        return 1;
    }
    FILE* out = fopen(argv[2], "wb");
    if (!out)
    {
        fprintf(stderr, "lf2crlf: cannot write %s\n", argv[2]);
        fclose(in);
        return 1;
    }
    int c, prev = 0;
    while ((c = fgetc(in)) != EOF)
    {
        if (c == '\n' && prev != '\r')
        {
            fputc('\r', out);
        }
        fputc(c, out);
        prev = c;
    }
    int read_error = ferror(in);
    fclose(in);
    if (read_error)
    {
        fprintf(stderr, "lf2crlf: read error on %s\n", argv[1]);
        fclose(out);
        return 1;
    }
    int write_error = ferror(out);
    if (fclose(out) != 0 || write_error)
    {
        fprintf(stderr, "lf2crlf: write error on %s\n", argv[2]);
        return 1;
    }
    return 0;
}
