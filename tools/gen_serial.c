/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  tools\gen_serial.c
 */

/*
    Writes Bio2\def\SERIAL.H, defining Serial_no with the current build's date/time in place of the prototype's value
    ("CAPCOM-Nov  6 1996-13:09:19-CAPCOM"), which the file keeps as a comment. Runs once in every "make" build, before
    any file is compiled. Exits nonzero, which stops the build, if the file cannot be written.

    Known, deliberate exception to byte-identical matching: the date/time in this string differs from the prototype's
    on every build, since it is meant to carry the actual build time. Nothing else may differ.

    usage: gen_serial   (run from the project root, like the makefile does)
*/
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <direct.h>

int main(void)
{
    static const char* const MONTH[12] =
    {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec",
    };

    time_t now = time(NULL);
    struct tm* t = localtime(&now);

    /*
        The local time as "Mmm dd yyyy-hh:mm:ss", the day padded with a blank: 20 characters, as in the prototype's
        value, so the string with its two "CAPCOM" ends and closing zero fills Serial_no[35] exactly
    */
    char stamp[32];
    snprintf(stamp, sizeof stamp, "%s %2d %04d-%02d:%02d:%02d",
        MONTH[t->tm_mon], t->tm_mday, t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec);

    _mkdir("Bio2");
    _mkdir("Bio2\\def");

    FILE* o = fopen("Bio2\\def\\SERIAL.H", "wb");
    if (!o)
    {
        fprintf(stderr, "gen_serial: cannot write Bio2\\def\\SERIAL.H\n");
        return 1;
    }
    fprintf(o,
        "/*\n"
        " *  Resident Evil 2 Prototype (1996.11.06)\n"
        " *  Complete Decompilation (MIPS R3000A ASM -> C)\n"
        " *\n"
        " *  Sony PlayStation (1994)\n"
        " *  PSX.EXE\n"
        " *\n"
        " *  D:\\Bio2\\def\\SERIAL.H\n"
        " *\n"
        " *  note: this file is auto-generated before executable build process\n"
        " */\n"
        "\n"
        "#ifndef SERIAL_H\n"
        "#define SERIAL_H\n"
        "\n"
        "// UCHAR Serial_no[35] = \"CAPCOM-Nov  6 1996-13:09:19-CAPCOM\";\n"
        "\n"
        "UCHAR Serial_no[35] = \"CAPCOM-%s-CAPCOM\";\n"
        "\n"
        "#endif // SERIAL_H\n",
        stamp);
    int write_error = ferror(o);
    if (fclose(o) != 0 || write_error)
    {
        fprintf(stderr, "gen_serial: write error on Bio2\\def\\SERIAL.H\n");
        return 1;
    }
    return 0;
}
