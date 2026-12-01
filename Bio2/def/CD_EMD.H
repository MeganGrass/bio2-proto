/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\CD_EMD.H
 */

#ifndef CD_EMD_H
#define CD_EMD_H

// CDEMD0.EMS file index: the enemy model files used while STAT_PLAYER is off (PL0), by enemy Id - 0x10.
// Each entry is {sector within the archive, size in bytes}; {NULL, NULL} = no file.
DATA_POS cdemd0_pos[64] =
{
    { 0x0000, 0x000345E0 },      //  0 // EM10.EMD
    { 0x0069, 0x00034500 },      //  1 // EM11.EMD
    { 0x00D2, 0x00034960 },      //  2 // EM12.EMD
    { 0x013C, 0x00037248 },      //  3 // EM13.EMD
    { NULL, NULL },              //  4 // EM14.EMD
    { NULL, NULL },              //  5 // EM15.EMD
    { 0x01AB, 0x00034250 },      //  6 // EM16.EMD
    { NULL, NULL },              //  7 // EM17.EMD
    { 0x0214, 0x000345C0 },      //  8 // EM18.EMD
    { NULL, NULL },              //  9 // EM19.EMD
    { 0x027D, 0x00012EC0 },      // 10 // EM1A.EMD
    { NULL, NULL },              // 11 // EM1B.EMD
    { NULL, NULL },              // 12 // EM1C.EMD
    { NULL, NULL },              // 13 // EM1D.EMD
    { NULL, NULL },              // 14 // EM1E.EMD
    { NULL, NULL },              // 15 // EM1F.EMD
    { 0x02A3, 0x0002AFB8 },      // 16 // EM20.EMD
    { 0x02F9, 0x00011138 },      // 17 // EM21.EMD
    { NULL, NULL },              // 18 // EM22.EMD
    { NULL, NULL },              // 19 // EM23.EMD
    { 0x031C, 0x0000883C },      // 20 // EM24.EMD
    { 0x032E, 0x0001F4A0 },      // 21 // EM25.EMD
    { 0x036D, 0x0000832C },      // 22 // EM26.EMD
    { 0x037E, 0x00032BD0 },      // 23 // EM27.EMD
    { NULL, NULL },              // 24 // EM28.EMD
    { 0x03E4, 0x000364D8 },      // 25 // EM29.EMD
    { NULL, NULL },              // 26 // EM2A.EMD
    { 0x0451, 0x00040270 },      // 27 // EM2B.EMD
    { NULL, NULL },              // 28 // EM2C.EMD
    { 0x04D2, 0x0000E798 },      // 29 // EM2D.EMD
    { NULL, NULL },              // 30 // EM2E.EMD
    { NULL, NULL },              // 31 // EM2F.EMD
    { 0x04EF, 0x00037464 },      // 32 // EM30.EMD
    { NULL, NULL },              // 33 // EM31.EMD
    { NULL, NULL },              // 34 // EM32.EMD
    { NULL, NULL },              // 35 // EM33.EMD
    { NULL, NULL },              // 36 // EM34.EMD
    { NULL, NULL },              // 37 // EM35.EMD
    { 0x055E, 0x0001F658 },      // 38 // EM36.EMD
    { NULL, NULL },              // 39 // EM37.EMD
    { NULL, NULL },              // 40 // EM38.EMD
    { NULL, NULL },              // 41 // EM39.EMD
    { NULL, NULL },              // 42 // EM3A.EMD
    { NULL, NULL },              // 43 // EM3B.EMD
    { NULL, NULL },              // 44 // EM3C.EMD
    { NULL, NULL },              // 45 // EM3D.EMD
    { NULL, NULL },              // 46 // EM3E.EMD
    { NULL, NULL },              // 47 // EM3F.EMD
    { 0x059D, 0x00029E78 },      // 48 // EM40.EMD
    { NULL, NULL },              // 49 // EM41.EMD
    { 0x05F1, 0x00020F9C },      // 50 // EM42.EMD
    { NULL, NULL },              // 51 // EM43.EMD
    { NULL, NULL },              // 52 // EM44.EMD
    { 0x0633, 0x00029E78 },      // 53 // EM45.EMD
    { NULL, NULL },              // 54 // EM46.EMD
    { 0x0687, 0x00029E78 },      // 55 // EM47.EMD
    { NULL, NULL },              // 56 // EM48.EMD
    { 0x06DB, 0x00022574 },      // 57 // EM49.EMD
    { NULL, NULL },              // 58 // EM4A.EMD
    { 0x0720, 0x00022000 },      // 59 // EM4B.EMD
    { NULL, NULL },              // 60 // EM4C.EMD
    { 0x0764, 0x0002A19C },      // 61 // EM4D.EMD
    { NULL, NULL },              // 62 // EM4E.EMD
    { NULL, NULL }               // 63 // EM4F.EMD
};

// check byte of each CDEMD0.EMS file, by enemy Id - 0x10; Emd_load hands it to Cd_sum_ck through floc[].sum
UCHAR cdemd0_sum[64] =
{
    0xB9, 0xF1, 0x67, 0x8C, 0x00, 0x00, 0x67, 0x00, 0x71, 0x00, 0xC6, 0x00, 0x00, 0x00, 0x00, 0x00,    // 0 // EM10-EM1F
    0xC2, 0xD8, 0x00, 0x00, 0x15, 0x1E, 0x09, 0xBC, 0x00, 0x5E, 0x00, 0x97, 0x00, 0xA0, 0x00, 0x00,    // 1 // EM20-EM2F
    0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x66, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,    // 2 // EM30-EM3F
    0x32, 0x00, 0xB1, 0x00, 0x00, 0x32, 0x00, 0x32, 0x00, 0x0D, 0x00, 0xF4, 0x00, 0xD5, 0x00, 0x00     // 3 // EM40-EM4F
};

// CDEMD1.EMS file index: as cdemd0_pos, for the files used while STAT_PLAYER is on (PL1)
DATA_POS cdemd1_pos[64] =
{
    { 0x0000, 0x00034720 },      //  0 // EM10.EMD
    { 0x0069, 0x00034640 },      //  1 // EM11.EMD
    { 0x00D2, 0x00034AA0 },      //  2 // EM12.EMD
    { 0x013C, 0x0003777C },      //  3 // EM13.EMD
    { NULL, NULL },              //  4 // EM14.EMD
    { NULL, NULL },              //  5 // EM15.EMD
    { 0x01AB, 0x00034390 },      //  6 // EM16.EMD
    { NULL, NULL },              //  7 // EM17.EMD
    { 0x0214, 0x00034700 },      //  8 // EM18.EMD
    { NULL, NULL },              //  9 // EM19.EMD
    { 0x027D, 0x00012EC0 },      // 10 // EM1A.EMD
    { NULL, NULL },              // 11 // EM1B.EMD
    { NULL, NULL },              // 12 // EM1C.EMD
    { NULL, NULL },              // 13 // EM1D.EMD
    { NULL, NULL },              // 14 // EM1E.EMD
    { NULL, NULL },              // 15 // EM1F.EMD
    { 0x02A3, 0x0002AFB8 },      // 16 // EM20.EMD
    { 0x02F9, 0x000112DC },      // 17 // EM21.EMD
    { NULL, NULL },              // 18 // EM22.EMD
    { NULL, NULL },              // 19 // EM23.EMD
    { 0x031C, 0x0000883C },      // 20 // EM24.EMD
    { 0x032E, 0x0001F4A0 },      // 21 // EM25.EMD
    { 0x036D, 0x0000832C },      // 22 // EM26.EMD
    { 0x037E, 0x00032984 },      // 23 // EM27.EMD
    { NULL, NULL },              // 24 // EM28.EMD
    { 0x03E4, 0x00036284 },      // 25 // EM29.EMD
    { NULL, NULL },              // 26 // EM2A.EMD
    { 0x0451, 0x00041824 },      // 27 // EM2B.EMD
    { NULL, NULL },              // 28 // EM2C.EMD
    { 0x04D5, 0x0000E798 },      // 29 // EM2D.EMD
    { NULL, NULL },              // 30 // EM2E.EMD
    { NULL, NULL },              // 31 // EM2F.EMD
    { 0x04F2, 0x00037464 },      // 32 // EM30.EMD
    { NULL, NULL },              // 33 // EM31.EMD
    { NULL, NULL },              // 34 // EM32.EMD
    { NULL, NULL },              // 35 // EM33.EMD
    { NULL, NULL },              // 36 // EM34.EMD
    { NULL, NULL },              // 37 // EM35.EMD
    { 0x0561, 0x0001F658 },      // 38 // EM36.EMD
    { NULL, NULL },              // 39 // EM37.EMD
    { NULL, NULL },              // 40 // EM38.EMD
    { NULL, NULL },              // 41 // EM39.EMD
    { NULL, NULL },              // 42 // EM3A.EMD
    { NULL, NULL },              // 43 // EM3B.EMD
    { NULL, NULL },              // 44 // EM3C.EMD
    { NULL, NULL },              // 45 // EM3D.EMD
    { NULL, NULL },              // 46 // EM3E.EMD
    { NULL, NULL },              // 47 // EM3F.EMD
    { 0x05A0, 0x00029E78 },      // 48 // EM40.EMD
    { NULL, NULL },              // 49 // EM41.EMD
    { 0x05F4, 0x00020F9C },      // 50 // EM42.EMD
    { NULL, NULL },              // 51 // EM43.EMD
    { NULL, NULL },              // 52 // EM44.EMD
    { 0x0636, 0x00029E78 },      // 53 // EM45.EMD
    { NULL, NULL },              // 54 // EM46.EMD
    { 0x068A, 0x00029E78 },      // 55 // EM47.EMD
    { NULL, NULL },              // 56 // EM48.EMD
    { 0x06DE, 0x00022574 },      // 57 // EM49.EMD
    { NULL, NULL },              // 58 // EM4A.EMD
    { 0x0723, 0x00022000 },      // 59 // EM4B.EMD
    { NULL, NULL },              // 60 // EM4C.EMD
    { 0x0767, 0x0002A19C },      // 61 // EM4D.EMD
    { NULL, NULL },              // 62 // EM4E.EMD
    { NULL, NULL }               // 63 // EM4F.EMD
};

// check byte of each CDEMD1.EMS file, as cdemd0_sum
UCHAR cdemd1_sum[64] =
{
    0xE8, 0x1F, 0x24, 0xE1, 0x00, 0x00, 0xE5, 0x00, 0xBC, 0x00, 0xC6, 0x00, 0x00, 0x00, 0x00, 0x00,    // 0 // EM10-EM1F
    0x75, 0xD1, 0x00, 0x00, 0x15, 0xF4, 0x09, 0xD8, 0x00, 0xA4, 0x00, 0x47, 0x00, 0xA0, 0x00, 0x00,    // 1 // EM20-EM2F
    0xE5, 0x00, 0x00, 0x00, 0x00, 0x00, 0x66, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,    // 2 // EM30-EM3F
    0x32, 0x00, 0xB1, 0x00, 0x00, 0x32, 0x00, 0x32, 0x00, 0x0D, 0x00, 0xF4, 0x00, 0xD5, 0x00, 0x00     // 3 // EM40-EM4F
};

#endif      // CD_EMD_H
