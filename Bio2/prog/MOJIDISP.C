/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MOJIDISP.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "MD_SUB.H"
#include "TRANS.H"
#include "ROOM.H"
#include "MOJIDISP.H"
#include "DEF\CONTROLLER.H"

// globals without an initialiser
MOJIDISP Moji;              // text queue and message state

// message table 0 (Mess_set), one message per line, in message codes (MOJIDISP.H)
UCHAR mess_tbl_data[166] =
{
    0x05, 0x01, 0x06, 0x00, 0x05, 0x00, 0x83, 0x0A, 0x52, 0x7E, 0x75, 0x63, 0x5C, 0x1B, 0x03, 0x02, 0xF9, 0x00, 0x01, 0x00,    // 0 //
    0x60, 0x6F, 0x75, 0x75, 0x92, 0x70, 0xA7, 0xA8, 0xB9, 0xC7, 0x83, 0x0A, 0xB3, 0x0A, 0x5B, 0x92, 0x5D, 0x6B, 0x58, 0x01, 0x00,    // 1 //
    0x05, 0x01, 0x06, 0x00, 0x05, 0x00, 0x83, 0x0A, 0x66, 0xA6, 0x66, 0x01, 0x00,    // 2 //
    0x05, 0x01, 0x06, 0x00, 0x05, 0x00, 0x83, 0x0A, 0xA1, 0x5D, 0x75, 0x63, 0x5C, 0x1B, 0x03, 0x02, 0xF9, 0x01, 0x01, 0x00,    // 3 //
    0x05, 0x01, 0x06, 0x00, 0x05, 0x00, 0x83, 0x0A, 0x66, 0x58, 0x75, 0x63, 0x5C, 0x1B, 0x03, 0x02, 0xF9, 0x01, 0x01, 0x00,    // 4 //
    0x05, 0x01, 0x06, 0x00, 0x05, 0x00, 0x83, 0x08, 0xC2, 0xEE, 0xA8, 0xCF, 0x6C, 0x6A, 0x8B, 0x75, 0x62, 0x66, 0x01, 0x00,    // 5 //
    0x79, 0x59, 0x60, 0x6F, 0xAC, 0xD6, 0x70, 0x0A, 0xC0, 0x0A, 0xDE, 0x6B, 0x58, 0x7C, 0x59, 0x8F, 0x08, 0x63, 0x69, 0x75, 0x63, 0x5C, 0x1B, 0x03, 0x02, 0xF9, 0x02, 0x01, 0x00,    // 6 //
    0xB2, 0xF3, 0xF6, 0xB6, 0x3B, 0x6F, 0xB3, 0xA8, 0xF6, 0xB7, 0x85, 0x57, 0x7F, 0x08, 0x5B, 0x62, 0x75, 0x63, 0x5C, 0x1B, 0x03, 0x02, 0x01    // 7 //
};

// offsets of its messages
USHORT mess_tbl_ofs[8] =
{
    0x0000,    // 0 //
    0x0014,    // 1 //
    0x0029,    // 2 //
    0x0036,    // 3 //
    0x004A,    // 4 //
    0x005E,    // 5 //
    0x0072,    // 6 //
    0x008F     // 7 //
};

// message table 1
UCHAR mess_sub_data[115] =
{
    0x58, 0x75, 0x70, 0x0A, 0x66, 0x5A, 0x6B, 0x58, 0x01, 0x00,    // 0 //
    0x09, 0x1A, 0x0C, 0x0C, 0x0F, 0x09, 0x1B, 0x6A, 0x0A, 0x37, 0x75, 0x80, 0x69, 0x58, 0x7F, 0x01, 0x00,    // 1 //
    0x0A, 0x19, 0x83, 0x0A, 0x07, 0x5F, 0x7F, 0xAC, 0xD6, 0x6F, 0x7C, 0x59, 0x8F, 0x01, 0x00,    // 2 //
    0x0A, 0xCC, 0x82, 0xA6, 0x66, 0xC5, 0x3B, 0xAE, 0x85, 0x0A, 0x37, 0x75, 0x80, 0x69, 0x58, 0x7F, 0x01, 0x00,    // 3 //
    0x0A, 0xB0, 0x0A, 0xCB, 0x6B, 0xB0, 0x3B, 0xB9, 0xEF, 0xD4, 0xD7, 0x85, 0x61, 0x80, 0x69, 0x58, 0x7F, 0x08, 0x5C, 0x6B, 0x7E, 0x0A, 0x6E, 0x0A, 0xDE, 0x6B, 0xAC, 0xD6, 0x6F, 0x7C, 0x59, 0x8F, 0x3C, 0x3C, 0x3C, 0x01, 0x00,    // 4 //
    0x93, 0x60, 0x5C, 0x6C, 0xAE, 0xD1, 0x3B, 0xDD, 0xF6, 0xBA, 0x85, 0x57, 0x7F, 0x70, 0x8C, 0x8F, 0x01, 0x00    // 5 //
};

// offsets of its messages
USHORT mess_sub_ofs[6] =
{
    0x0000,    // 0 //
    0x000A,    // 1 //
    0x001B,    // 2 //
    0x002A,    // 3 //
    0x003C,    // 4 //
    0x0061     // 5 //
};

// item name strings in message codes, one per line in item id order, each ending with 7
UCHAR namelist_data[615] =
{
    0x07,    // 0 //
    0xB0, 0xD4, 0xE4, 0xF6, 0xBA, 0xBB, 0xA8, 0xC2, 0x07,    // 1 //
    0xE9, 0xA8, 0xEB, 0x07,    // 2 //
    0xE6, 0xD1, 0x3B, 0xBC, 0xD4, 0xD7, 0x24, 0x2C, 0x07,    // 3 //
    0x2F, 0x25, 0x23, 0x09, 0x1C, 0x2C, 0x0E, 0x0E, 0x14, 0x07,    // 4 //
    0xE7, 0xD0, 0xF6, 0xB6, 0x29, 0x15, 0x0F, 0x2E, 0x07,    // 5 //
    0xD7, 0xD1, 0xF6, 0xD7, 0x0D, 0x14, 0x07,    // 6 //
    0x2F, 0x3B, 0xD0, 0xF6, 0xE3, 0xC4, 0x3B, 0xAE, 0x07,    // 7 //
    0xD0, 0xC6, 0xD4, 0xBA, 0xD4, 0x29, 0x14, 0x13, 0x0C, 0x07,    // 8 //
    0x0A, 0x5B, 0x88, 0x0A, 0x95, 0x07,    // 9 //
    0x0A, 0x5B, 0x88, 0x0A, 0xE5, 0x0A, 0x3F, 0x0A, 0x95, 0x07,    // 10 //
    0x0A, 0x5B, 0x88, 0x09, 0x35, 0x09, 0x2C, 0x0A, 0x95, 0x07,    // 11 //
    0xA8, 0xD4, 0xD7, 0xCD, 0xC7, 0x29, 0x0D, 0x0C, 0x07,    // 12 //
    0xB3, 0xE9, 0xB3, 0x0D, 0x0E, 0x07,    // 13 //
    0x09, 0x35, 0x09, 0x2C, 0x0A, 0xCD, 0x0A, 0x55, 0x0A, 0x16, 0x07,    // 14 //
    0xD7, 0xD0, 0xBE, 0x3B, 0xE3, 0xD5, 0xD4, 0x07,    // 15 //
    0xD7, 0xD0, 0xBE, 0x3B, 0xE3, 0xD5, 0xD4, 0x07,    // 16 //
    0xD7, 0xD0, 0xBE, 0x3B, 0xE3, 0xD5, 0xD4, 0x07,    // 17 //
    0xD1, 0xAF, 0xF6, 0xBA, 0xCD, 0xD4, 0xB7, 0xF3, 0x3B, 0x07,    // 18 //
    0x24, 0x03, 0x27, 0x00, 0x2A, 0x1F, 0x11, 0x0D, 0x07,    // 19 //
    0x62, 0xA5, 0x59, 0x5C, 0x5D, 0x07,    // 20 //
    0x15, 0x49, 0x49, 0xE9, 0xCD, 0xEC, 0xCD, 0xC7, 0x0A, 0x95, 0x07,    // 21 //
    0xB2, 0xF5, 0xF6, 0xBA, 0xD5, 0xD4, 0x6F, 0x0A, 0x95, 0x07,    // 22 //
    0xC5, 0xD7, 0xBB, 0xC7, 0x0A, 0x95, 0x07,    // 23 //
    0x09, 0x35, 0x09, 0x2C, 0x0A, 0xCD, 0x0A, 0x55, 0x0A, 0x16, 0x6F, 0x0A, 0xB6, 0x0A, 0xE6, 0x07,    // 24 //
    0xD7, 0xD0, 0xBE, 0x3B, 0xE3, 0x0A, 0xA4, 0x0B, 0x1A, 0x0A, 0x95, 0x07,    // 25 //
    0xD7, 0xD0, 0xBE, 0x3B, 0xE3, 0x0A, 0xE5, 0x0A, 0x3F, 0x0A, 0x95, 0x07,    // 26 //
    0xD7, 0xD0, 0xBE, 0x3B, 0xE3, 0x09, 0x35, 0x09, 0x2C, 0x0A, 0x95, 0x07,    // 27 //
    0x0A, 0x49, 0x07,    // 28 //
    0xD7, 0xD0, 0xBE, 0x3B, 0xE3, 0x0A, 0x21, 0x0A, 0xD9, 0x07,    // 29 //
    0xBC, 0xBA, 0xD1, 0xAC, 0xEB, 0xB4, 0xCF, 0x07,    // 30 //
    0x0A, 0x1E, 0x0A, 0x3F, 0x0A, 0x40, 0xAC, 0xEB, 0xB4, 0xCF, 0x07,    // 31 //
    0x0A, 0xBD, 0x09, 0x35, 0x0A, 0x40, 0xAC, 0xEB, 0xB4, 0xCF, 0x07,    // 32 //
    0xC8, 0xC9, 0xCE, 0x3B, 0xAC, 0x3B, 0xE3, 0x07,    // 33 //
    0x0A, 0x0F, 0x0A, 0x10, 0xB3, 0xEB, 0xD0, 0x3B, 0x07,    // 34 //
    0x0B, 0x05, 0x0A, 0xAD, 0xB3, 0xEB, 0xD0, 0x3B, 0x07,    // 35 //
    0xD7, 0xCE, 0x3B, 0xD4, 0xC8, 0xE2, 0xEF, 0xB3, 0xD4, 0x07,    // 36 //
    0xD0, 0xF6, 0xE3, 0xC8, 0xE2, 0xEF, 0xB3, 0xD4, 0x07,    // 37 //
    0xE6, 0xCF, 0x3B, 0xC8, 0xE2, 0xEF, 0xB3, 0xD4, 0x07,    // 38 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x2E, 0x07,    // 39 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x23, 0x07,    // 40 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x1E, 0x07,    // 41 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x23, 0x2E, 0x07,    // 42 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x23, 0x23, 0x07,    // 43 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x23, 0x1E, 0x07,    // 44 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x2E, 0x2E, 0x07,    // 45 //
    0x0A, 0xA0, 0x0A, 0x35, 0x62, 0x66, 0x0A, 0xD9, 0x23, 0x2E, 0x1E, 0x07,    // 46 //
    0xBB, 0xF6, 0xBA, 0x07,    // 47 //
    0xEB, 0xCD, 0xA8, 0xCA, 0x3B, 0x07,    // 48 //
    0x0B, 0x3C, 0x0A, 0xA6, 0x07,    // 49 //
    0x0B, 0x3C, 0x0A, 0xA6, 0x07,    // 50 //
    0x29, 0x20, 0xC8, 0xE2, 0xEF, 0xA7, 0x07,    // 51 //
    0x29, 0x20, 0xEB, 0xD0, 0xA8, 0xCA, 0x3B, 0x07,    // 52 //
    0x8B, 0x88, 0x84, 0x94, 0x5E, 0x8F, 0x84, 0x07,    // 53 //
    0x25, 0x20, 0xAC, 0x3B, 0xE3, 0x0D, 0x07,    // 54 //
    0x25, 0x20, 0xAC, 0x3B, 0xE3, 0x0E, 0x07,    // 55 //
    0x25, 0x20, 0xAC, 0x3B, 0xE3, 0x0F, 0x07,    // 56 //
    0x25, 0x20, 0xAC, 0x3B, 0xE3, 0x10, 0x07,    // 57 //
    0x30, 0xA9, 0xA8, 0xCF, 0xB3, 0x07,    // 58 //
    0x23, 0xA9, 0xA8, 0xCF, 0xB3, 0x07,    // 59 //
    0x60, 0x59, 0x65, 0x07,    // 60 //
    0x30, 0xD2, 0xAE, 0xB7, 0xD4, 0x07,    // 61 //
    0x23, 0xD2, 0xAE, 0xB7, 0xD4, 0x07,    // 62 //
    0x5C, 0x58, 0x67, 0xA4, 0x59, 0x93, 0x5F, 0x58, 0x07,    // 63 //
    0xC1, 0xF4, 0x3B, 0xDC, 0x07,    // 64 //
    0xCE, 0xEC, 0xA7, 0x3B, 0xEB, 0xCD, 0xD7, 0x07,    // 65 //
    0xAD, 0x3B, 0xE2, 0xEF, 0xB3, 0xAE, 0x07,    // 66 //
    0x68, 0x59, 0x62, 0x84, 0x5D, 0x5D, 0x93, 0x59, 0xAC, 0x3B, 0xE3, 0x07,    // 67 //
    0x29, 0x20, 0xEB, 0xD0, 0xA8, 0xCA, 0x3B, 0xC8, 0xE2, 0xEF, 0xA7, 0x0A, 0xB3, 0x7E, 0x07,    // 68 //
    0x0A, 0x76, 0xAD, 0x3B, 0x07,    // 69 //
    0x25, 0x20, 0xAC, 0x3B, 0xE3, 0x3B, 0x29, 0x07,    // 70 //
    0x25, 0x20, 0xAC, 0x3B, 0xE3, 0x3B, 0x28, 0x07    // 71 //
};

// offsets of the names, by item id
USHORT namelist_ofs[72] =
{
    0x0000,    // 0 //
    0x0001,    // 1 //
    0x000A,    // 2 //
    0x000E,    // 3 //
    0x0017,    // 4 //
    0x0021,    // 5 //
    0x002A,    // 6 //
    0x0031,    // 7 //
    0x003A,    // 8 //
    0x0044,    // 9 //
    0x004A,    // 10 //
    0x0054,    // 11 //
    0x005E,    // 12 //
    0x0067,    // 13 //
    0x006D,    // 14 //
    0x0078,    // 15 //
    0x0080,    // 16 //
    0x0088,    // 17 //
    0x0090,    // 18 //
    0x009A,    // 19 //
    0x00A3,    // 20 //
    0x00A9,    // 21 //
    0x00B4,    // 22 //
    0x00BE,    // 23 //
    0x00C5,    // 24 //
    0x00D5,    // 25 //
    0x00E1,    // 26 //
    0x00ED,    // 27 //
    0x00F9,    // 28 //
    0x00FC,    // 29 //
    0x0106,    // 30 //
    0x010E,    // 31 //
    0x0119,    // 32 //
    0x0124,    // 33 //
    0x012C,    // 34 //
    0x0135,    // 35 //
    0x013E,    // 36 //
    0x0148,    // 37 //
    0x0151,    // 38 //
    0x015A,    // 39 //
    0x0165,    // 40 //
    0x0170,    // 41 //
    0x017B,    // 42 //
    0x0187,    // 43 //
    0x0193,    // 44 //
    0x019F,    // 45 //
    0x01AB,    // 46 //
    0x01B7,    // 47 //
    0x01BB,    // 48 //
    0x01C1,    // 49 //
    0x01C6,    // 50 //
    0x01CB,    // 51 //
    0x01D2,    // 52 //
    0x01DA,    // 53 //
    0x01E2,    // 54 //
    0x01E9,    // 55 //
    0x01F0,    // 56 //
    0x01F7,    // 57 //
    0x01FE,    // 58 //
    0x0204,    // 59 //
    0x020A,    // 60 //
    0x020E,    // 61 //
    0x0214,    // 62 //
    0x021A,    // 63 //
    0x0223,    // 64 //
    0x0228,    // 65 //
    0x0230,    // 66 //
    0x0237,    // 67 //
    0x0243,    // 68 //
    0x0252,    // 69 //
    0x0257,    // 70 //
    0x025F     // 71 //
};

// third message table: strings of the option screen, which CONFIG draws with Mess_print. The action
// names that it picks by action number are among them; 12 and 13 are STEREO and MONO
UCHAR mess_C00_data[120] =
{
    0x0A, 0x77, 0x0A, 0x48, 0x01, 0x00,    // 0 //
    0x0A, 0x31, 0x0A, 0x94, 0x01, 0x00,    // 1 //
    0x09, 0x1F, 0x09, 0x32, 0x0A, 0xA5, 0x01, 0x00,    // 2 //
    0x09, 0x21, 0x09, 0x32, 0x0A, 0xA5, 0x01, 0x00,    // 3 //
    0x0A, 0xA0, 0x0A, 0x41, 0x38, 0x0A, 0x36, 0x0A, 0x2C, 0x01, 0x00,    // 4 //
    0xDF, 0xF6, 0xB2, 0xF4, 0x01, 0x00,    // 5 //
    0x0A, 0x30, 0x5A, 0x7F, 0x01, 0x00,    // 6 //
    0x0B, 0x3C, 0x0A, 0x66, 0x0A, 0xDC, 0x01, 0x00,    // 7 //
    0x09, 0x1E, 0x0A, 0x0A, 0x0A, 0x30, 0x5A, 0x01, 0x00,    // 8 //
    0x09, 0x20, 0x0A, 0x0A, 0x0A, 0x30, 0x5A, 0x01, 0x00,    // 9 //
    0x0A, 0x24, 0x0A, 0xA6, 0x01, 0x00,    // 10 //
    0xAD, 0xF3, 0xD4, 0xB4, 0xCF, 0x01, 0x00,    // 11 //
    0x2F, 0x30, 0x21, 0x2E, 0x21, 0x2B, 0x01, 0x00,    // 12 //
    0x29, 0x2B, 0x2A, 0x2B, 0x01, 0x00,    // 13 //
    0x09, 0x1E, 0x01, 0x00,    // 14 //
    0x09, 0x20, 0x01, 0x00,    // 15 //
    0x09, 0x1F, 0x01, 0x00,    // 16 //
    0x09, 0x21, 0x01, 0x00    // 17 //
};

// offsets of its messages
USHORT mess_C00_ofs[18] =
{
    0x0000,    // 0 //
    0x0006,    // 1 //
    0x000C,    // 2 //
    0x0014,    // 3 //
    0x001C,    // 4 //
    0x0027,    // 5 //
    0x002D,    // 6 //
    0x0033,    // 7 //
    0x003B,    // 8 //
    0x0044,    // 9 //
    0x004D,    // 10 //
    0x0053,    // 11 //
    0x005A,    // 12 //
    0x0062,    // 13 //
    0x0068,    // 14 //
    0x006C,    // 15 //
    0x0070,    // 16 //
    0x0074     // 17 //
};

// digit characters of Print8
UCHAR ascii_tbl[2][17] =
{
    "0123456789ABCDEF",    // 0 //
    "0123456789abcdef"     // 1 //
};

// most bytes of Moji_buff used so far
ULONG Moji_buff_max = 0;

VOID Print8(ULONG xy, ULONG c, UCHAR* pPtr, LONG p)
{
    UCHAR* pOut;                    // write position in the queue
    UCHAR* pDigit;                  // digit characters in use (upper or lower case)
    LONG Sign;                      // -1 while printing a negative %d
    LONG Keta;                      // number of decimal digits
    LONG i;                         // %d: place value of the next digit; %x: the digit's shift
    LONG Pad;                       // leading characters needed to fill the width
    UCHAR* pEnd;                    // end of the room for text: the queue's last byte is for the 0
    INT q;                          // the next decimal digit

    if (*pPtr)
    {
        pOut = Moji.pBuff_ptr;
        if (pOut < Moji.Moji_buff + 0xF9)
        {
            // the packet header: x, y, attribute
            *(USHORT*)pOut = xy;
            pOut += 2;
            *(USHORT*)pOut = xy >> 16;
            pOut += 2;
            *(USHORT*)pOut = c;
            pOut += 2;
            pEnd = Moji.Moji_buff + 0xFF;
            pDigit = ascii_tbl[0];

            do
            {
                if (*pPtr == '%')
                {
                    c = 0;          // from here c is the conversion's width, 0 for none
                    pPtr++;
                    while (*pPtr >= '0' && *pPtr <= '9')
                    {
                        c *= 10;
                        c += *pPtr++ - '0';
                    }

                    switch (*pPtr++)
                    {
                    case 's':
                        while (*(UCHAR*)p)
                        {
                            *pOut++ = *(UCHAR*)p;
                            if (pOut >= pEnd)
                            {
                                goto print_end;
                            }
                            p++;
                        }
                        break;

                    case 'd':
                        Sign = 1;
                        if (p < 0)
                        {
                            *pOut++ = '-';
                            Sign = -1;
                            if (pOut >= pEnd)
                            {
                                goto print_end;
                            }
                        }
                        i = 1;
                        Keta = 1;
                        while (p * Sign / i >= 10)
                        {
                            i *= 10;
                            Keta++;
                        }
                        if (c)
                        {
                            Pad = c - Keta;
                            if (Sign == -1)
                            {
                                // the '-' already written takes one of the width
                                Pad--;
                                c--;
                                while (Pad > 0)
                                {
                                    // move the '-' one place right, leaving a space
                                    *pOut = '-';
                                    pOut[-1] = ' ';
                                    pOut++;
                                    if (pOut >= pEnd)
                                    {
                                        goto print_end;
                                    }
                                    Pad--;
                                    c--;
                                }
                            }
                            else
                            {
                                while (Pad > 0)
                                {
                                    *pOut++ = ' ';
                                    if (pOut >= pEnd)
                                    {
                                        goto print_end;
                                    }
                                    Pad--;
                                    c--;
                                }
                            }
                            // the rest of the width is filled with digits from the leading one;
                            // p and q carry the number's sign, which Sign takes off each digit
                            while (c)
                            {
                                q = p / i;
                                p %= i;
                                q %= 10;
                                *pOut++ = pDigit[q * Sign];
                                if (pOut >= pEnd)
                                {
                                    goto print_end;
                                }
                                i /= 10;
                                c--;
                            }
                        }
                        else
                        {
                            do
                            {
                                q = p / i;
                                p %= i;
                                q %= 10;
                                *pOut++ = pDigit[q * Sign];
                                if (pOut >= pEnd)
                                {
                                    goto print_end;
                                }
                                i /= 10;
                            } while (--Keta);
                        }
                        break;

                    case 'x':
                        pDigit = ascii_tbl[1];
                    case 'X':
                        if (c == 0)
                        {
                            // count the hex digits the value needs
                            c = 1;
                            if (p & ~0xF)
                            {
                                do
                                {
                                } while (((ULONG)p >> (c++ << 2)) & ~0xF);
                            }
                        }
                        c--;
                        do
                        {
                            i = c * 4;
                            *pOut++ = pDigit[(ULONG)(p & (0xF << i)) >> i];
                            if (pOut >= pEnd)
                            {
                                goto print_end;
                            }
                        } while (c--);
                        break;

                    case 'b':
                        if (c == 0)
                        {
                            // count the bits the value needs
                            c = 1;
                            if (p & ~1)
                            {
                                do
                                {
                                } while (((ULONG)p >> c++) & ~1);
                            }
                        }
                        c--;        // now the number of the highest bit to print
                        do
                        {
                            *pOut++ = pDigit[(p & (1 << c)) != 0];
                            if (pOut >= pEnd)
                            {
                                goto print_end;
                            }
                            if (!(c & 7))
                            {
                                *pOut++ = ' ';
                                if (pOut >= pEnd)
                                {
                                    goto print_end;
                                }
                            }
                        } while (c--);
                        break;
                    }
                }
                else
                {
                    *pOut++ = *pPtr++;
                    if (pOut >= pEnd)
                    {
                        goto print_end;
                    }
                }
            } while (*pPtr);

print_end:
            *pOut = 0;
            // the next even address after the 0
            Moji.pBuff_ptr = (UCHAR*)(((ULONG)pOut + 2) >> 1 << 1);
        }
    }
}

LONG Mess_set(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data)
{
    if (Moji.Mess_flg & MESS_FLG_ACTIVE)
    {
        return -1;
    }

    Moji.Mess_flg = MESS_FLG_ACTIVE;
    Moji.Stop_data = Stop_data;
    Moji.Mess_r_no0 = 0;
    Moji.Mess_attr = 3;
    Moji.Stop_keep = G.Stop_flg;
    G.Stop_flg |= Stop_data;

    // the preset forms set Mess_type to 0x80, so KEY_CONFIRM speeds them up
    switch (Attr & 0x300)
    {
    case 0x100:
        Moji.Pos_x_def = 0x22;
        Moji.Pos_y_def = 0xB4;
        Moji.Mess_type = 0x80;
        Moji.Mess_top = mess_tbl_data + mess_tbl_ofs[Mess_no];
        break;
    case 0x200:
        Moji.Pos_x_def = 0x22;
        Moji.Pos_y_def = 0xBA;
        Moji.Mess_type = 0x80;
        Moji.Mess_top = mess_sub_data + mess_sub_ofs[Mess_no];
        break;
    case 0x300:
        Moji.Pos_x_def = 0x22;
        Moji.Pos_y_def = 0xB4;
        Moji.Mess_type = 0x80;
        // the room's messages start with a table of their halfword offsets from its own start
        Moji.Mess_top = G.pRoom->pMessage;
        Moji.Mess_top += *(USHORT*)(Moji.Mess_top + (Mess_no << 1));
        break;
    default:
        Moji.Pos_y_def = Pos_xy >> 16;
        Moji.Mess_type = Attr & 0x80;
        Moji.Mess_attr = Attr & 7;
        Moji.Pos_x_def = Pos_xy;
        switch (Attr & 0xC00)
        {
        case 0:
            Moji.Mess_top = mess_tbl_data + mess_tbl_ofs[Mess_no];
            break;
        case 0x400:
            Moji.Mess_top = mess_sub_data + mess_sub_ofs[Mess_no];
            break;
        case 0x800:
            break;
        case 0xC00:
            Moji.Mess_top = mess_C00_data + mess_C00_ofs[Mess_no];
            break;
        }
    }
    return 0;
}

VOID Moji_trans_main(VOID)
{
    if (Moji.Mess_flg & MESS_FLG_ACTIVE)
    {
        Mess_disp();
    }
    moji_trans_main();
    if (Moji_buff_max < (ULONG)(Moji.pBuff_ptr - Moji.Moji_buff))
    {
        Moji_buff_max = Moji.pBuff_ptr - Moji.Moji_buff;
    }
    Moji_buff_init();
}

VOID Mess_disp(VOID)
{
    UCHAR* pMp;                     // read position in the message text
    ULONG fast;                     // 1 when Main.Vloop (the VSync argument) is 0: frame counts double
    LONG n;                         // characters still to be revealed after the next one

    pMp = Moji.Mess_end;
    fast = (Main.Vloop == 0);

    switch (Moji.Mess_r_no0)
    {
    case 0:
        // start: 2 frames per step. This frame counts toward the first step, which is therefore due
        // at once, or on the next frame when frame counts double
        Moji.Mess_r_no0 = 1;
        Moji.Mess_time = 1 << fast;
        Moji.Mess_wait = 2 << fast;
        pMp = Moji.Mess_top;
        Moji.Mcol_init = 0;
        Moji.Mcol_next = 0;
        // fall through
    case 1:
        // reveal text. A step that comes due reveals one character. If Mess_type is not 0, holding
        // KEY_CONFIRM takes 3 more off the step each frame and can make it reveal two (n = 2,
        // decremented below)
        n = 1;
        Moji.Mess_time--;
        if (Moji.Mess_type)
        {
            if (!Moji.Mess_time)
            {
                goto text;
            }
            if (G.Key & KEY_CONFIRM)
            {
                Moji.Mess_time -= 3;
                if (Moji.Mess_wait < 4)
                {
                    n = 2;
                }
            }
        }
        if (Moji.Mess_time > 0)
        {
            break;
        }
text:
        n--;
        // obey control codes up to the next character (0 or 0x0C-0xF7)
        while (*pMp != 0 && !(*pMp >= 0xC && *pMp < 0xF8))
        {
            switch (*pMp)
            {
            case 1:                 // end
                pMp++;
                if (*pMp)
                {
                    goto timed_end;
                }
                Moji.Mess_r_no0 = 5;
                goto render;
            case 2:                 // page break
                pMp++;
                if (*pMp)
                {
                    Moji.Mess_r_no0 = 3;
                    Moji.Mess_time = *pMp << fast;
                }
                else
                {
                    Moji.Mess_r_no0 = 2;
                }
                pMp++;
                goto render;
            case 3:                 // yes/no question; pMp stays on the code (Mess_branch_exec)
                Moji.Mess_r_no0 = 4;
                goto render;
            case 4:                 // speed
                pMp++;
                if (*pMp == 0)
                {
                    // 4, 0: jump past the next 4, so that the text up to it appears in this
                    // step, and take the speed after it. Codes in that text are not obeyed;
                    // the extra increment steps over the argument of codes 5, 6 and 9-11
                    pMp++;
                    while (*pMp != 4)
                    {
                        switch (*pMp)
                        {
                        case 5:
                        case 6:
                        case 9:
                        case 10:
                        case 11:
                            pMp++;
                        }
                        pMp++;
                    }
                    pMp++;
                }
                Moji.Mess_wait = *pMp << fast;
                pMp++;
                break;
            case 5:                 // colour; mess_trans applies it
                pMp++;
                Moji.Mcol_next = *pMp;
                pMp++;
                break;
            case 6:                 // item name: go on in the name string
                Moji.Mess_svp = pMp;
                {
                    ULONG Item_id;  // id of the item whose name is spliced in

                    Item_id = pMp[1];
                    if (Item_id)
                    {
                        Item_id--;
                    }
                    else
                    {
                        Item_id = Moji.Mess_item;
                    }
                    pMp = name_ptr_set(Item_id);
                }
                break;
            case 7:                 // end of the name: back past the 6 and its argument
                pMp = Moji.Mess_svp + 2;
                break;
            case 8:                 // second line
                pMp++;
                break;
            case 9:                 // a prefix and its argument make one character
            case 10:
            case 11:
                pMp++;
                goto glyph_end;
            }
        }
glyph_end:
        pMp++;
        if (n)
        {
            goto text;
        }
        Moji.Mess_time = Moji.Mess_wait;
        break;

    case 2:
        // page break: a button starts the next page
        if (G.Key_trg & (KEY_CONFIRM | KEY_CANCEL))
        {
            // marks every game key as held, so that the next Pad_set finds no new press
            G.Key = 0xFFFF;
            Moji.Mess_r_no0 = 1;
            Moji.Mess_top = pMp;
            Moji.Mess_time = 1 << fast;
            Moji.Mcol_init = Moji.Mcol_next;
        }
        else
        {
            Moji.Mess_time--;
            // the blinking "wait" mark: on for 24 of every 32 frames (48 of 64 when doubled)
            if (Moji.Mess_time & (0x18 << fast))
            {
                Print8(((Moji.Pos_y_def + 0x1C) << 16) | 0x99, 0x80, "/", 0);
            }
        }
        break;

    case 3:
        // timed page break. Mess_wait is already doubled when fast; it is shifted again here
        if (--Moji.Mess_time == 0)
        {
            Moji.Mess_r_no0 = 1;
            Moji.Mess_top = pMp;
            Moji.Mess_time = Moji.Mess_wait << fast;
            Moji.Mcol_init = Moji.Mcol_next;
        }
        break;

    case 4:
        // yes/no choice: confirm closes the message and acts on the answer
        if (G.Key_trg & KEY_CONFIRM)
        {
            G.Key = 0xFFFF;
            Moji.Mess_flg &= ~MESS_FLG_ACTIVE;
            G.Stop_flg = Moji.Stop_keep;
            Mess_branch_exec();
            return;
        }
        if (G.Key_trg & (KEY_PREV | KEY_NEXT))
        {
            Moji.Mess_flg ^= 1;
            Moji.Mess_time = 0;     // restarts the blink in its visible part
        }
        // the blinking cursor, at x 160 for Yes or 230 for No
        if (--Moji.Mess_time & (0x18 << fast))
        {
            Print8(((Moji.Pos_y_def + 0x10) << 16) | ((Moji.Mess_flg & 1) * 0x46 + 0xA0), 0x80, "&", 0);
        }
        Print8(((Moji.Pos_y_def + 0x10) << 16) | 0xAE, 0x80, "Yes  No", 0);
        break;

    case 5:
        // the end is shown: a button closes the message
        if (G.Key_trg & (KEY_CONFIRM | KEY_CANCEL))
        {
            G.Key = 0xFFFF;
            Moji.Mess_flg &= ~MESS_FLG_ACTIVE;
            G.Stop_flg = Moji.Stop_keep;
            return;
        }
        break;

    case 6:
        // the end is shown: the message closes by itself
        if (--Moji.Mess_time == 0)
        {
            Moji.Mess_flg &= ~MESS_FLG_ACTIVE;
            G.Stop_flg = Moji.Stop_keep;
            return;
        }
        break;

        // reached only from code 1 with a nonzero argument, the number of frames before closing
timed_end:
        Moji.Mess_r_no0 = 6;
        Moji.Mess_time = *pMp << fast;
        break;
    }

render:
    Moji.Mess_end = pMp;
    mess_trans();
}

VOID Mess_branch_exec(VOID)
{
    ULONG code;                     // first byte of the chosen part

    Moji.Mess_end++;
    // at the length of the Yes part: No (bit 0 of Mess_flg set) skips that many bytes
    Moji.Mess_end += *Moji.Mess_end * (Moji.Mess_flg & 1);
    Moji.Mess_end++;
    code = *Moji.Mess_end;
    Moji.Mess_end++;
    switch (code)
    {
    case 0:
    case 0xF8:
        break;
    case 0xF9:
        Mess_func_tbl[*Moji.Mess_end]();
        break;
    }
}

UCHAR* name_ptr_set(UCHAR Item_id)
{
    return namelist_data + namelist_ofs[Item_id];
}

VOID mess_trans(VOID)
{
    UCHAR* pMp;                     // read position in the message text
    UCHAR* pMp_keep;                // position of the item name code being expanded
    ULONG* pOt;                     // draw-mode primitive the sprite is linked after
    ULONG Clt;                      // CLUT id of the current colour
    ULONG Prio;                     // draw-mode primitive index of the message's priority
    ULONG Pos_xy;                   // x and y of the next character
    ULONG Item_id;                  // id of the item whose name is spliced in
    ULONG code;                     // argument of colour code 5
    ULONG flag;                     // 1 when bit 2 of the colour argument is set
    ULONG color;                    // CLUT row offset of the colour
    ULONG bias;                     // first CLUT row of the set chosen by flag
    SPRT* pP;                       // next free sprite
    SPRT* pP_limit;                 // end of this buffer's sprites

    pP = Trans.pSprt_keep;
    pP_limit = Trans.Prim_sprt[G.Cbuf_id] + 128;
    Clt = 0x7810;                   // the CLUT at VRAM (256, 480): colour 0
    Pos_xy = Moji.Pos_x_def | (Moji.Pos_y_def << 16);
    if (Moji.Mess_attr & 0xF)
    {
        Prio = (Moji.Mess_attr & 7) << 1;
    }
    else
    {
        Prio = 6;
    }
    pMp = Moji.Mess_top;

    // item names are followed as Mess_disp follows them, since Mess_end can lie inside one
    while (pMp != Moji.Mess_end)
    {
        if (*pMp)
        {
            switch (*pMp)
            {
            case 2:
            case 4:
                pMp++;              // skip the argument too
                // fall through
            case 1:
                pMp++;
                continue;
            case 5:
                pMp++;
                // CLUT x 256, row 480 + 2 * (bits 0-1) + (bit 2)
                code = *pMp++;
                flag = code & 4;
                flag = flag != 0;
                color = (code & 3) << 1;
                bias = flag + 0x1E0;
                Clt = ((color + bias) << 6) | 0x10;
                continue;
            case 8:
                pMp++;
                Pos_xy = Moji.Pos_x_def | ((Moji.Pos_y_def + 16) << 16);
                continue;
            // cases 9-11 and the default pick the character's v and font page (message codes,
            // MOJIDISP.H); Prio + 1 is the second page
            case 9:
                pMp++;
                pP->v0 = (*pMp / 18) * 14 - 0x2E;
                goto set_ot;
            case 10:
                pMp++;
                pOt = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][Prio + 1];
                pP->v0 = (*pMp / 18) * 14;
                break;
            case 11:
                pMp++;
                pOt = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][Prio + 1];
                pP->v0 = (*pMp / 18) * 14 - 0x3C;
                break;
            case 6:
                pMp_keep = pMp;
                Item_id = pMp[1];
                if (Item_id)
                {
                    Item_id--;
                }
                else
                {
                    Item_id = Moji.Mess_item;
                }
                pMp = name_ptr_set(Item_id);
                continue;
            case 7:
                pMp = pMp_keep + 2;
                continue;
            default:
                pP->v0 = (*pMp / 18) * 14 + 0x1C;
            set_ot:
                pOt = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][Prio];
                break;
            }

            *(ULONG*)&pP->x0 = Pos_xy;
            *(ULONG*)&pP->r0 = 0x64808080;      // SPRT code 0x64, the texture's own brightness
            pP->u0 = (*pMp % 18) * 14;          // 18 characters to a row
            pP->clut = Clt;
            *(ULONG*)&pP->w = 0x000E000E;       // w and h: 14 x 14
            addPrim(pOt, pP);
            pP++;
            if (pP == pP_limit)
            {
                break;
            }
        }
        pMp++;
        Pos_xy += 14;
    }

    Trans.pSprt_keep = pP;
}

VOID Name_disp(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id)
{
    UCHAR* pName;                   // read position in the item name
    ULONG* pOt;                     // draw-mode primitive the sprite is linked after
    ULONG* pOt_keep0;               // draw-mode primitive of the first font page
    ULONG* pOt_keep1;               // draw-mode primitive of the second font page
    ULONG Clt;                      // CLUT id
    ULONG Prio;                     // draw-mode primitive index of the priority
    SPRT* pP;                       // next free sprite
    SPRT* pP_limit;                 // end of this buffer's sprites

    pP = Trans.pSprt_keep;
    pP_limit = Trans.Prim_sprt[G.Cbuf_id] + 128;

    Prio = (Attr & 7) << 1;
    if (!Prio)
    {
        Prio = 6;
    }

    pOt_keep0 = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][Prio];
    pOt_keep1 = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][Prio + 1];

    // Attr's colour moves the CLUT down from VRAM row 480 by two rows a step
    Clt = ((Attr & 0x30) << 3) | 0x7810;

    pName = name_ptr_set(Item_id);

    while (*pName != 7)
    {
        switch (*pName)
        {
        case 9:
            pName++;
            pOt = pOt_keep0;
            pP->v0 = (*pName / 18) * 14 - 0x2E;
            break;
        case 10:
            pName++;
            pOt = pOt_keep1;
            pP->v0 = (*pName / 18) * 14;
            break;
        case 11:
            pName++;
            pOt = pOt_keep1;
            pP->v0 = (*pName / 18) * 14 - 0x3C;
            break;
        default:
            pP->v0 = (*pName / 18) * 14 + 0x1C;
            pOt = pOt_keep0;
            break;
        }

        *(ULONG*)&pP->r0 = 0x64808080;
        *(ULONG*)&pP->x0 = Pos_x | (Pos_y << 16);
        *(ULONG*)&pP->w = 0x000E000E;
        pP->u0 = (*pName % 18) * 14;
        pP->clut = Clt;
        addPrim(pOt, pP);
        pP++;
        if (pP == pP_limit)
        {
            break;
        }
        pName++;
        Pos_x += 14;
    }

    Trans.pSprt_keep = pP;
}

VOID Mess_print(LONG Pos_x, LONG Pos_y, UCHAR* pMess, ULONG Attr)
{
    ULONG* pOt;                     // draw-mode primitive the sprite is linked after
    ULONG* pOt_keep0;               // draw-mode primitive of the first font page
    ULONG* pOt_keep1;               // draw-mode primitive of the second font page
    ULONG Clt;                      // CLUT id
    ULONG Prio;                     // draw-mode primitive index of the priority
    SPRT* pP;                       // next free sprite
    SPRT* pP_limit;                 // end of this buffer's sprites

    pP = Trans.pSprt_keep;
    pP_limit = Trans.Prim_sprt[G.Cbuf_id] + 128;

    Prio = (Attr & 7) << 1;
    if (!Prio)
    {
        Prio = 6;
    }

    pOt_keep0 = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][Prio];
    pOt_keep1 = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][Prio + 1];

    Clt = ((Attr & 0x30) << 3) | 0x7810;

    while (*pMess != 1)
    {
        if (*pMess)
        {
            switch (*pMess)
            {
            case 1:
            case 7:
                return;
            case 0xFB:
                goto moji_next;
            case 0xFC:
                Pos_x += 7;
                goto moji_next;
            case 9:
                pMess++;
                pOt = pOt_keep0;
                pP->v0 = (*pMess / 18) * 14 - 0x2E;
                break;
            case 10:
                pMess++;
                pOt = pOt_keep1;
                pP->v0 = (*pMess / 18) * 14;
                break;
            case 11:
                pMess++;
                pOt = pOt_keep1;
                pP->v0 = (*pMess / 18) * 14 - 0x3C;
                break;
            default:
                pP->v0 = (*pMess / 18) * 14 + 0x1C;
                pOt = pOt_keep0;
                break;
            }

            *(ULONG*)&pP->r0 = 0x64808080;
            *(ULONG*)&pP->x0 = Pos_x | (Pos_y << 16);
            *(ULONG*)&pP->w = 0x000E000E;
            pP->u0 = (*pMess % 18) * 14;
            pP->clut = Clt;
            addPrim(pOt, pP);
            pP++;
            if (pP == pP_limit)
            {
                break;
            }
        }
        Pos_x += 14;
moji_next:
        pMess++;
    }

    Trans.pSprt_keep = pP;
}

VOID moji_trans_main(VOID)
{
    LONG Pos;                       // x and y of the packet
    UCHAR* pBuff0;                  // packet being read
    UCHAR* pBuff1;                  // end of the queued packets

    if (Moji.pBuff_ptr != Moji.Moji_buff)
    {
        pBuff0 = Moji.Moji_buff;
        pBuff1 = Moji.pBuff_ptr;
        do
        {
            // join x and y into a packed position word; both are signed, so a negative x
            // takes 1 off the y half
            Pos = *(SHORT*)pBuff0;
            pBuff0 += 2;
            Pos += *(SHORT*)pBuff0 << 16;
            pBuff0 += 2;
            if (*(USHORT*)pBuff0 & 0x80)
            {
                pBuff0 = moji_trans_14(pBuff0, Pos);
            }
            else
            {
                pBuff0 = moji_trans_8(pBuff0, Pos);
            }
        } while (pBuff0 < pBuff1);
    }
}

UCHAR* moji_trans_8(UCHAR* pBuff0, ULONG Pos)
{
    ULONG color;                    // CLUT row offset of the colour
    ULONG bias;                     // first CLUT row of the set chosen by Moji_back
    LONG i;                         // priority bits, then the character's font cell
    ULONG column;                   // draw-mode primitive index
    ULONG* pOld_prim;               // primitive the next sprite is chained after
    ULONG Moji_back;                // 1 when attribute bit 0x40 is set
    ULONG Clt;                      // CLUT id in the high halfword
    ULONG Keep_tag;                 // the tag that followed the draw-mode primitive
    ULONG D0;                       // the packet's attribute halfword
    SPRT_8* pP;                     // next free 8x8 sprite
    SPRT_8* pP_limit;               // end of this buffer's 8x8 sprites

    pP = Trans.pSprt_8_keep;
    pP_limit = Trans.Prim_sprt_8[G.Cbuf_id] + 128;

    if (pP == pP_limit)
    {
        return Moji.pBuff_ptr;
    }

    // the attribute: priority (draw mode of the first font page), colour and bit 0x40. The CLUT is
    // at x 256, row 480 + 2 * colour, plus 1 with bit 0x40
    D0 = *(USHORT*)pBuff0;
    i = D0 & 7;
    if (i)
    {
        column = i << 1;
    }
    else
    {
        column = 6;
    }

    Moji_back = D0 & 0x40;
    Moji_back = Moji_back != 0;
    color = (*pBuff0 & 0x30) >> 3;
    bias = Moji_back + 0x1E0;
    Clt = (((color + bias) << 6) | 0x10) << 16;

    pBuff0 += 2;

    // the sprites are chained in text order behind the draw mode. Only the 24-bit links change (a
    // tag's top byte is the packet length); the last sprite gets the draw mode's old link
    pOld_prim = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][column];
    Keep_tag = *pOld_prim;
    do
    {
        if (*pBuff0 != ' ')
        {
            // SPRT_8 code 0x74; bit 1 of the code byte makes it semi-transparent
            *(ULONG*)&pP->r0 = (Moji_back << 25) | 0x74808080;
            *(ULONG*)&pP->x0 = Pos;
            i = *pBuff0 - ' ';
            // u0, v0 and the CLUT in one word: 32 cells of 8 x 8 to a row, starting at space
            *(ULONG*)&pP->u0 = ((i & 0x1F) << 3) + ((i & 0xE0) << 6) + Clt;
            *pOld_prim = (*pOld_prim & 0xFF000000) | ((ULONG)pP & 0xFFFFFF);
            pOld_prim = (ULONG*)pP;
            pP++;
            if (pP == pP_limit)
            {
                break;
            }
        }
        pBuff0++;
        Pos += 8;
        if (!*pBuff0)
        {
            break;
        }
    } while (1);
    *pOld_prim = (*pOld_prim & 0xFF000000) | (Keep_tag & 0xFFFFFF);

    Trans.pSprt_8_keep = pP;

    return (UCHAR*)(((ULONG)pBuff0 + 2) >> 1 << 1);
}

UCHAR* moji_trans_14(UCHAR* pBuff0, ULONG Pos)
{
    LONG i;                         // priority bits
    ULONG color;                    // CLUT row offset of the colour
    ULONG bias;                     // first CLUT row of the set chosen by Moji_back
    ULONG column;                   // draw-mode primitive index
    ULONG* pOld_prim;               // primitive the next sprite is chained after
    ULONG Moji_back;                // 1 when attribute bit 0x40 is set
    ULONG Clt;                      // CLUT id in the high halfword
    ULONG Keep_tag;                 // the tag that followed the draw-mode primitive
    ULONG D0;                       // the packet's attribute halfword
    SPRT* pP;                       // next free sprite
    SPRT* pP_limit;                 // end of this buffer's sprites

    pP = Trans.pSprt_keep;
    pP_limit = Trans.Prim_sprt[G.Cbuf_id] + 128;

    if (pP == pP_limit)
    {
        return Moji.pBuff_ptr;
    }

    // attribute and sprite chain as in moji_trans_8
    D0 = *(USHORT*)pBuff0;
    i = D0 & 7;
    if (i)
    {
        column = i << 1;
    }
    else
    {
        column = 6;
    }

    Moji_back = D0 & 0x40;
    Moji_back = Moji_back != 0;
    color = (*pBuff0 & 0x30) >> 3;
    bias = Moji_back + 0x1E0;
    Clt = (((color + bias) << 6) | 0x10) << 16;

    pBuff0 += 2;

    pOld_prim = (ULONG*)&Moji.Moji_mode[G.Cbuf_id][column];
    Keep_tag = *pOld_prim;
    do
    {
        if (*pBuff0 != ' ')
        {
            *(ULONG*)&pP->r0 = (Moji_back << 25) | 0x64808080;
            *(ULONG*)&pP->x0 = Pos;
            // u0, v0 and the CLUT in one word: 18 cells of 14 x 14 to a row, indexed by the
            // character code itself
            *(ULONG*)&pP->u0 = (*pBuff0 % 18) * 14 + (((*pBuff0 / 18) * 14) << 8) + Clt;
            *(ULONG*)&pP->w = 0x000E000E;
            *pOld_prim = (*pOld_prim & 0xFF000000) | ((ULONG)pP & 0xFFFFFF);
            pOld_prim = (ULONG*)pP;
            pP++;
            if (pP == pP_limit)
            {
                break;
            }
        }
        pBuff0++;
        Pos += 14;
        if (!*pBuff0)
        {
            break;
        }
    } while (1);
    *pOld_prim = (*pOld_prim & 0xFF000000) | (Keep_tag & 0xFFFFFF);

    Trans.pSprt_keep = pP;

    return (UCHAR*)(((ULONG)pBuff0 + 2) >> 1 << 1);
}

VOID Moji_buff_init(VOID)
{
    INT i;                          // words left to clear
    ULONG* pBuff;                   // word being cleared

    pBuff = (ULONG*)Moji.Moji_buff;
    i = 0x40;                       // the whole of Moji_buff
    do
    {
        *pBuff = 0;
        i--;
        pBuff++;
    } while (i != 0);
    Moji.pBuff_ptr = Moji.Moji_buff;
}

VOID Moji_init(VOID)
{
    INT i;                          // display buffer
    INT j;                          // priority

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 8; j++)
        {
            SetDrawMode(&Moji.Moji_mode[i][j * 2], 0, 0, GetTPage(0, 0, 0x300, 0x100), 0);
            SetDrawMode(&Moji.Moji_mode[i][j * 2 + 1], 0, 0, GetTPage(0, 0, 0x340, 0x100), 0);
        }
    }
    Moji_buff_init();
    Moji_mode_init();
}

VOID Moji_mode_init(VOID)
{
    INT i;                          // priority

    i = 8;
    do
    {
        i--;
        addPrim(&G.Ot0[G.Cbuf_id][i], &Moji.Moji_mode[G.Cbuf_id][i * 2]);
        addPrim(&G.Ot0[G.Cbuf_id][i], &Moji.Moji_mode[G.Cbuf_id][i * 2 + 1]);
    } while (i != 0);
}
