/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SND.C
 */

#define SND_C       // selects the declaration of Snd_se_walk that has parameter types
#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBCD.H>
#include <LIBSND.H>
#include <LIBSPU.H>
#include <ABS.H>
#include "MAIN.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "ROOM.H"
#include "EM_SUB.H"
#include "SUB.H"
#include "MONITOR.H"
#include "CD.H"
#include "ESP.H"
#include "SCE_AT.H"
#include "SND.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"
#include "DEF\FILECODE.H"

// Voices 0-15 are the ones the BGM fade ramps down; sound effect channels 0-7 are voices 16-23.
// Sound banks, the index of Vab_id and Vab_hdr (also the VAB id asked of libsnd): 0 door, 1 arms,
// 2 room, 3 enemy, 4 core, 5 main BGM, 6 sub BGM. Each is opened at a fixed place in SPU memory,
// except the sub BGM bank, which follows the main one

// globals without an initialiser
SCHAR Vab_id[7];                    // open VAB id of each bank, -1 = closed
SND_VOL Cd_vol;                     // CD volume
UCHAR Se_pri[8];                    // priority (0-7) per sound effect channel
SE_REQ Entory[8];                   // one request per sound effect channel, voices 16-23
UCHAR* Seq_Data_Ptr;                // stored by the BGM loaders, not read
ULONG* Vab_hdr[7];                  // VAB header of each bank
SND_VOL Pan_vol;                    // volumes of the sound effect being queued
SND_VOL Rev_vol;                    // reverb master volume
BGM_CTR Bgm;                        // BGM pair that is loaded
UCHAR* Mbgm_vabh_adr;               // VAB header of the main BGM bank
UCHAR* Sbgm_vab_addr;               // VAB header of the sub BGM bank
SND_VOL RevD_vol;                   // reverb depth
UCHAR Fade_rtn;                     // BGM fade step, 0 = none
SND_VOL Main_vol;                   // master volume
SEQ_CTR Seq_ctrl[3];                // the three sequence slots
UCHAR Fade_mode;                    // not accessed
UCHAR Fade_time;                    // frames left in the BGM fade
BGM_CTR* pBgm;                      // Bgm_room_tbl entry of the current room
CHAR Seq_table[SS_SEQ_TABSIZ * 3];  // libsnd sequence attribute table: 3 sequences, 1 track each
ULONG MainVbSize;                   // SPU bytes taken by the main BGM bank
UCHAR Snd_unk_b[8];                 // unknown; no code names it

// unused
UCHAR Snd_unused_data[0x54] =
{
    0x08,    // 0 //
    0x47,    // 1 //
    0x01,    // 2 //
    0xFF,    // 3 //
    0x8C,    // 4 //
    0xF1,    // 5 //
    0x24,    // 6 //
    0x96,    // 7 //
    0x88,    // 8 //
    0x5E,    // 9 //
    0xF7,    // 10 //
    0x0E,    // 11 //
    0x00,    // 12 //
    0x00,    // 13 //
    0x03,    // 14 //
    0x00,    // 15 //
    0x41,    // 16 //
    0x00,    // 17 //
    0x00,    // 18 //
    0x00,    // 19 //
    0xFF,    // 20 //
    0x00,    // 21 //
    0x58,    // 22 //
    0xB7,    // 23 //
    0x20,    // 24 //
    0xB8,    // 25 //
    0x4C,    // 26 //
    0x04,    // 27 //
    0xD4,    // 28 //
    0x17,    // 29 //
    0x00,    // 30 //
    0x00,    // 31 //
    0x00,    // 32 //
    0xC1,    // 33 //
    0x00,    // 34 //
    0xFF,    // 35 //
    0x5E,    // 36 //
    0xF7,    // 37 //
    0xC8,    // 38 //
    0x9C,    // 39 //
    0xB6,    // 40 //
    0xF9,    // 41 //
    0x98,    // 42 //
    0xBD,    // 43 //
    0x82,    // 44 //
    0x05,    // 45 //
    0x84,    // 46 //
    0xB8,    // 47 //
    0xBA,    // 48 //
    0x09,    // 49 //
    0x08,    // 50 //
    0xA3,    // 51 //
    0x02,    // 52 //
    0x21,    // 53 //
    0x00,    // 54 //
    0x00,    // 55 //
    0xFA,    // 56 //
    0x1E,    // 57 //
    0x3C,    // 58 //
    0xC4,    // 59 //
    0x38,    // 60 //
    0x13,    // 61 //
    0x8E,    // 62 //
    0x12,    // 63 //
    0x00,    // 64 //
    0x00,    // 65 //
    0x00,    // 66 //
    0x00,    // 67 //
    0x00,    // 68 //
    0x00,    // 69 //
    0x00,    // 70 //
    0x00,    // 71 //
    0x01,    // 72 //
    0x07,    // 73 //
    0x00,    // 74 //
    0x00,    // 75 //
    0x00,    // 76 //
    0x00,    // 77 //
    0x00,    // 78 //
    0x00,    // 79 //
    0x00,    // 80 //
    0x00,    // 81 //
    0x00,    // 82 //
    0x00     // 83 //
};

// volume of the quieter side in Snd_se_3D, by the angle off the camera's front-back axis / 8
// (4096 = one turn; the last entry is for a source nearly straight to the side)
UCHAR LRVT[128] =
{
    0x7F,    // 0 //
    0x7F,    // 1 //
    0x7F,    // 2 //
    0x7F,    // 3 //
    0x7F,    // 4 //
    0x7F,    // 5 //
    0x7F,    // 6 //
    0x7F,    // 7 //
    0x7F,    // 8 //
    0x7F,    // 9 //
    0x7F,    // 10 //
    0x7F,    // 11 //
    0x7F,    // 12 //
    0x7F,    // 13 //
    0x7F,    // 14 //
    0x7F,    // 15 //
    0x7E,    // 16 //
    0x7E,    // 17 //
    0x7E,    // 18 //
    0x7E,    // 19 //
    0x7D,    // 20 //
    0x7D,    // 21 //
    0x7D,    // 22 //
    0x7D,    // 23 //
    0x7C,    // 24 //
    0x7C,    // 25 //
    0x7C,    // 26 //
    0x7C,    // 27 //
    0x7B,    // 28 //
    0x7B,    // 29 //
    0x7A,    // 30 //
    0x7A,    // 31 //
    0x79,    // 32 //
    0x79,    // 33 //
    0x78,    // 34 //
    0x78,    // 35 //
    0x77,    // 36 //
    0x77,    // 37 //
    0x76,    // 38 //
    0x76,    // 39 //
    0x75,    // 40 //
    0x75,    // 41 //
    0x74,    // 42 //
    0x74,    // 43 //
    0x74,    // 44 //
    0x74,    // 45 //
    0x73,    // 46 //
    0x73,    // 47 //
    0x72,    // 48 //
    0x72,    // 49 //
    0x71,    // 50 //
    0x71,    // 51 //
    0x70,    // 52 //
    0x70,    // 53 //
    0x6F,    // 54 //
    0x6F,    // 55 //
    0x6E,    // 56 //
    0x6E,    // 57 //
    0x6D,    // 58 //
    0x6D,    // 59 //
    0x6C,    // 60 //
    0x6C,    // 61 //
    0x6B,    // 62 //
    0x6B,    // 63 //
    0x6A,    // 64 //
    0x6A,    // 65 //
    0x69,    // 66 //
    0x69,    // 67 //
    0x68,    // 68 //
    0x68,    // 69 //
    0x67,    // 70 //
    0x67,    // 71 //
    0x66,    // 72 //
    0x66,    // 73 //
    0x65,    // 74 //
    0x65,    // 75 //
    0x64,    // 76 //
    0x64,    // 77 //
    0x63,    // 78 //
    0x63,    // 79 //
    0x62,    // 80 //
    0x62,    // 81 //
    0x61,    // 82 //
    0x61,    // 83 //
    0x60,    // 84 //
    0x60,    // 85 //
    0x5F,    // 86 //
    0x5F,    // 87 //
    0x5E,    // 88 //
    0x5E,    // 89 //
    0x5D,    // 90 //
    0x5D,    // 91 //
    0x5C,    // 92 //
    0x5C,    // 93 //
    0x5B,    // 94 //
    0x5B,    // 95 //
    0x5A,    // 96 //
    0x5A,    // 97 //
    0x59,    // 98 //
    0x58,    // 99 //
    0x57,    // 100 //
    0x56,    // 101 //
    0x55,    // 102 //
    0x54,    // 103 //
    0x53,    // 104 //
    0x52,    // 105 //
    0x51,    // 106 //
    0x50,    // 107 //
    0x4F,    // 108 //
    0x4E,    // 109 //
    0x4D,    // 110 //
    0x4C,    // 111 //
    0x4B,    // 112 //
    0x4A,    // 113 //
    0x49,    // 114 //
    0x48,    // 115 //
    0x47,    // 116 //
    0x46,    // 117 //
    0x45,    // 118 //
    0x44,    // 119 //
    0x43,    // 120 //
    0x42,    // 121 //
    0x41,    // 122 //
    0x40,    // 123 //
    0x3F,    // 124 //
    0x3E,    // 125 //
    0x3D,    // 126 //
    0x3C     // 127 //
};

// volume taken off both sides by Snd_se_3D, by distance / 250
UCHAR PANVT[128] =
{
    0x00,    // 0 //
    0x01,    // 1 //
    0x02,    // 2 //
    0x03,    // 3 //
    0x04,    // 4 //
    0x05,    // 5 //
    0x06,    // 6 //
    0x07,    // 7 //
    0x08,    // 8 //
    0x09,    // 9 //
    0x0A,    // 10 //
    0x0B,    // 11 //
    0x0C,    // 12 //
    0x0D,    // 13 //
    0x0E,    // 14 //
    0x0F,    // 15 //
    0x10,    // 16 //
    0x11,    // 17 //
    0x12,    // 18 //
    0x13,    // 19 //
    0x14,    // 20 //
    0x15,    // 21 //
    0x16,    // 22 //
    0x17,    // 23 //
    0x18,    // 24 //
    0x19,    // 25 //
    0x1A,    // 26 //
    0x1A,    // 27 //
    0x1B,    // 28 //
    0x1B,    // 29 //
    0x1C,    // 30 //
    0x1C,    // 31 //
    0x1D,    // 32 //
    0x1D,    // 33 //
    0x1E,    // 34 //
    0x1E,    // 35 //
    0x1F,    // 36 //
    0x1F,    // 37 //
    0x20,    // 38 //
    0x20,    // 39 //
    0x21,    // 40 //
    0x21,    // 41 //
    0x22,    // 42 //
    0x22,    // 43 //
    0x23,    // 44 //
    0x23,    // 45 //
    0x24,    // 46 //
    0x24,    // 47 //
    0x25,    // 48 //
    0x25,    // 49 //
    0x26,    // 50 //
    0x26,    // 51 //
    0x27,    // 52 //
    0x27,    // 53 //
    0x28,    // 54 //
    0x28,    // 55 //
    0x29,    // 56 //
    0x29,    // 57 //
    0x2A,    // 58 //
    0x2A,    // 59 //
    0x2B,    // 60 //
    0x2B,    // 61 //
    0x2C,    // 62 //
    0x2C,    // 63 //
    0x2D,    // 64 //
    0x2D,    // 65 //
    0x2E,    // 66 //
    0x2E,    // 67 //
    0x2F,    // 68 //
    0x2F,    // 69 //
    0x30,    // 70 //
    0x30,    // 71 //
    0x31,    // 72 //
    0x31,    // 73 //
    0x32,    // 74 //
    0x32,    // 75 //
    0x33,    // 76 //
    0x33,    // 77 //
    0x34,    // 78 //
    0x34,    // 79 //
    0x35,    // 80 //
    0x35,    // 81 //
    0x36,    // 82 //
    0x36,    // 83 //
    0x37,    // 84 //
    0x37,    // 85 //
    0x38,    // 86 //
    0x38,    // 87 //
    0x39,    // 88 //
    0x39,    // 89 //
    0x3A,    // 90 //
    0x3A,    // 91 //
    0x3B,    // 92 //
    0x3B,    // 93 //
    0x3C,    // 94 //
    0x3C,    // 95 //
    0x3D,    // 96 //
    0x3D,    // 97 //
    0x3E,    // 98 //
    0x3E,    // 99 //
    0x3F,    // 100 //
    0x3F,    // 101 //
    0x40,    // 102 //
    0x40,    // 103 //
    0x41,    // 104 //
    0x41,    // 105 //
    0x42,    // 106 //
    0x42,    // 107 //
    0x43,    // 108 //
    0x43,    // 109 //
    0x44,    // 110 //
    0x44,    // 111 //
    0x45,    // 112 //
    0x45,    // 113 //
    0x46,    // 114 //
    0x47,    // 115 //
    0x48,    // 116 //
    0x49,    // 117 //
    0x4A,    // 118 //
    0x4B,    // 119 //
    0x4C,    // 120 //
    0x4D,    // 121 //
    0x4E,    // 122 //
    0x4F,    // 123 //
    0x50,    // 124 //
    0x51,    // 125 //
    0x52,    // 126 //
    0x53     // 127 //
};

// BGM pair {Main, Sub} of every room, at nroom[stage] + room (see BGM_CTR)
BGM_CTR Bgm_room_tbl[106] =
{
    { 0xFF, 0xFF },    // 0 //
    { 0xFF, 0xFF },    // 1 //
    { 0x00, 0xFF },    // 2 //
    { 0x01, 0x00 },    // 3 //
    { 0x00, 0xFF },    // 4 //
    { 0xFF, 0xFF },    // 5 //
    { 0xFF, 0xFF },    // 6 //
    { 0x00, 0xFF },    // 7 //
    { 0xFF, 0xFF },    // 8 //
    { 0x15, 0x03 },    // 9 //
    { 0xFF, 0xFF },    // 10 //
    { 0x01, 0xFF },    // 11 //
    { 0xFF, 0xFF },    // 12 //
    { 0xFF, 0xFF },    // 13 //
    { 0xFF, 0xFF },    // 14 //
    { 0xFF, 0xFF },    // 15 //
    { 0xFF, 0xFF },    // 16 //
    { 0xFF, 0xFF },    // 17 //
    { 0xFF, 0xFF },    // 18 //
    { 0xFF, 0xFF },    // 19 //
    { 0xFF, 0xFF },    // 20 //
    { 0x00, 0xFF },    // 21 //
    { 0xFF, 0x02 },    // 22 //
    { 0xFF, 0x02 },    // 23 //
    { 0x01, 0xFF },    // 24 //
    { 0x01, 0xFF },    // 25 //
    { 0x01, 0xFF },    // 26 //
    { 0x01, 0xFF },    // 27 //
    { 0x16, 0xFF },    // 28 //
    { 0xFF, 0xFF },    // 29 //
    { 0xFF, 0xFF },    // 30 //
    { 0xFF, 0xFF },    // 31 //
    { 0xFF, 0xFF },    // 32 //
    { 0xFF, 0xFF },    // 33 //
    { 0xFF, 0xFF },    // 34 //
    { 0xFF, 0xFF },    // 35 //
    { 0xFF, 0xFF },    // 36 //
    { 0xFF, 0xFF },    // 37 //
    { 0x03, 0xFF },    // 38 //
    { 0xFF, 0xFF },    // 39 //
    { 0xFF, 0xFF },    // 40 //
    { 0xFF, 0xFF },    // 41 //
    { 0xFF, 0xFF },    // 42 //
    { 0xFF, 0xFF },    // 43 //
    { 0xFF, 0xFF },    // 44 //
    { 0xFF, 0xFF },    // 45 //
    { 0xFF, 0xFF },    // 46 //
    { 0xFF, 0x04 },    // 47 //
    { 0xFF, 0xFF },    // 48 //
    { 0x03, 0x0A },    // 49 //
    { 0x04, 0x05 },    // 50 //
    { 0x04, 0xFF },    // 51 //
    { 0x04, 0xFF },    // 52 //
    { 0xFF, 0xFF },    // 53 //
    { 0xFF, 0xFF },    // 54 //
    { 0xFF, 0xFF },    // 55 //
    { 0x04, 0x06 },    // 56 //
    { 0xFF, 0xFF },    // 57 //
    { 0xFF, 0xFF },    // 58 //
    { 0x0F, 0xFF },    // 59 //
    { 0xFF, 0xFF },    // 60 //
    { 0xFF, 0xFF },    // 61 //
    { 0xFF, 0xFF },    // 62 //
    { 0xFF, 0xFF },    // 63 //
    { 0xFF, 0xFF },    // 64 //
    { 0x12, 0x07 },    // 65 //
    { 0x14, 0xFF },    // 66 //
    { 0xFF, 0xFF },    // 67 //
    { 0xFF, 0xFF },    // 68 //
    { 0xFF, 0xFF },    // 69 //
    { 0xFF, 0xFF },    // 70 //
    { 0xFF, 0xFF },    // 71 //
    { 0xFF, 0xFF },    // 72 //
    { 0xFF, 0xFF },    // 73 //
    { 0x06, 0xFF },    // 74 //
    { 0xFF, 0xFF },    // 75 //
    { 0xFF, 0xFF },    // 76 //
    { 0xFF, 0xFF },    // 77 //
    { 0xFF, 0xFF },    // 78 //
    { 0xFF, 0xFF },    // 79 //
    { 0x14, 0xFF },    // 80 //
    { 0x0E, 0x08 },    // 81 //
    { 0xFF, 0xFF },    // 82 //
    { 0x09, 0xFF },    // 83 //
    { 0xFF, 0xFF },    // 84 //
    { 0xFF, 0xFF },    // 85 //
    { 0xFF, 0xFF },    // 86 //
    { 0x09, 0xFF },    // 87 //
    { 0xFF, 0xFF },    // 88 //
    { 0xFF, 0xFF },    // 89 //
    { 0xFF, 0xFF },    // 90 //
    { 0xFF, 0xFF },    // 91 //
    { 0xFF, 0xFF },    // 92 //
    { 0xFF, 0xFF },    // 93 //
    { 0x07, 0x09 },    // 94 //
    { 0x07, 0x09 },    // 95 //
    { 0xFF, 0xFF },    // 96 //
    { 0xFF, 0xFF },    // 97 //
    { 0xFF, 0xFF },    // 98 //
    { 0xFF, 0xFF },    // 99 //
    { 0xFF, 0xFF },    // 100 //
    { 0xFF, 0xFF },    // 101 //
    { 0xFF, 0xFF },    // 102 //
    { 0xFF, 0xFF },    // 103 //
    { 0xFF, 0xFF },    // 104 //
    { 0xFF, 0xFF }     // 105 //
};

// Bgm_room_tbl base index per stage
UCHAR nroom[8] =
{
    0x00,    // 0 //
    0x26,    // 1 //
    0x32,    // 2 //
    0x41,    // 3 //
    0x4D,    // 4 //
    0x62,    // 5 //
    0x00,    // 6 //
    0x00     // 7 //
};

// file numbers of the door banks (all 0)
USHORT Door_edh[10] =
{
    0,    // 0 //
    0,    // 1 //
    0,    // 2 //
    0,    // 3 //
    0,    // 4 //
    0,    // 5 //
    0,    // 6 //
    0,    // 7 //
    0,    // 8 //
    0     // 9 //
};

// sample data of the door banks (all 0)
USHORT Door_vbd[10] =
{
    0,    // 0 //
    0,    // 1 //
    0,    // 2 //
    0,    // 3 //
    0,    // 4 //
    0,    // 5 //
    0,    // 6 //
    0,    // 7 //
    0,    // 8 //
    0     // 9 //
};

// file numbers of the arms banks, by arms type
USHORT Arms_edh[22] =
{
    ARMS00_EDH, // 0 //
    ARMS01_EDH, // 1 //
    ARMS02_EDH, // 2 //
    ARMS03_EDH, // 3 //
    ARMS04_EDH, // 4 //
    ARMS05_EDH, // 5 //
    ARMS06_EDH, // 6 //
    ARMS07_EDH, // 7 //
    ARMS08_EDH, // 8 //
    ARMS09_EDH, // 9 //
    ARMS0A_EDH, // 10 //
    ARMS0B_EDH, // 11 //
    ARMS0C_EDH, // 12 //
    ARMS0D_EDH, // 13 //
    ARMS0E_EDH, // 14 //
    ARMS0F_EDH, // 15 //
    ARMS10_EDH, // 16 //
    ARMS11_EDH, // 17 //
    ARMS12_EDH, // 18 //
    ARMS13_EDH, // 19 //
    ARMS14_EDH, // 20 //
    0           // 21 //
};

// sample data of the arms banks. Entry 0 is ARMS01_VB, although Arms_edh[0] is ARMS00_EDH
USHORT Arms_vbd[22] =
{
    ARMS01_VB, // 0 //
    ARMS01_VB, // 1 //
    ARMS02_VB, // 2 //
    ARMS03_VB, // 3 //
    ARMS04_VB, // 4 //
    ARMS05_VB, // 5 //
    ARMS06_VB, // 6 //
    ARMS07_VB, // 7 //
    ARMS08_VB, // 8 //
    ARMS09_VB, // 9 //
    ARMS0A_VB, // 10 //
    ARMS0B_VB, // 11 //
    ARMS0C_VB, // 12 //
    ARMS0D_VB, // 13 //
    ARMS0E_VB, // 14 //
    ARMS0F_VB, // 15 //
    ARMS10_VB, // 16 //
    ARMS11_VB, // 17 //
    ARMS12_VB, // 18 //
    ARMS13_VB, // 19 //
    ARMS14_VB, // 20 //
    0          // 21 //
};

// file numbers of the core banks, by core type
USHORT Core_edh[2] =
{
    CORE00_EDH, // 0 //
    CORE01_EDH  // 1 //
};

// sample data of the core banks
USHORT Core_vbd[2] =
{
    CORE00_VB, // 0 //
    CORE01_VB  // 1 //
};

// file numbers of the main BGM banks, by pBgm->Main & 0x3F. An index with no MAINxx file of its own
// has MAIN00_BGM
USHORT Main_bgm[64] =
{
    MAIN00_BGM, // 0 //
    MAIN01_BGM, // 1 //
    MAIN02_BGM, // 2 //
    MAIN03_BGM, // 3 //
    MAIN04_BGM, // 4 //
    MAIN05_BGM, // 5 //
    MAIN06_BGM, // 6 //
    MAIN07_BGM, // 7 //
    MAIN00_BGM, // 8 //
    MAIN09_BGM, // 9 //
    MAIN00_BGM, // 10 //
    MAIN0B_BGM, // 11 //
    MAIN00_BGM, // 12 //
    MAIN0D_BGM, // 13 //
    MAIN0E_BGM, // 14 //
    MAIN0F_BGM, // 15 //
    MAIN10_BGM, // 16 //
    MAIN00_BGM, // 17 //
    MAIN12_BGM, // 18 //
    MAIN13_BGM, // 19 //
    MAIN14_BGM, // 20 //
    MAIN15_BGM, // 21 //
    MAIN16_BGM, // 22 //
    MAIN00_BGM, // 23 //
    MAIN00_BGM, // 24 //
    MAIN00_BGM, // 25 //
    MAIN00_BGM, // 26 //
    MAIN00_BGM, // 27 //
    MAIN00_BGM, // 28 //
    MAIN00_BGM, // 29 //
    MAIN00_BGM, // 30 //
    MAIN00_BGM, // 31 //
    MAIN00_BGM, // 32 //
    MAIN00_BGM, // 33 //
    MAIN00_BGM, // 34 //
    MAIN00_BGM, // 35 //
    MAIN00_BGM, // 36 //
    MAIN00_BGM, // 37 //
    MAIN00_BGM, // 38 //
    MAIN00_BGM, // 39 //
    MAIN00_BGM, // 40 //
    MAIN00_BGM, // 41 //
    MAIN00_BGM, // 42 //
    MAIN00_BGM, // 43 //
    MAIN00_BGM, // 44 //
    MAIN00_BGM, // 45 //
    MAIN00_BGM, // 46 //
    MAIN00_BGM, // 47 //
    MAIN00_BGM, // 48 //
    MAIN00_BGM, // 49 //
    MAIN00_BGM, // 50 //
    MAIN00_BGM, // 51 //
    MAIN00_BGM, // 52 //
    MAIN00_BGM, // 53 //
    MAIN00_BGM, // 54 //
    MAIN00_BGM, // 55 //
    MAIN00_BGM, // 56 //
    MAIN00_BGM, // 57 //
    MAIN00_BGM, // 58 //
    MAIN00_BGM, // 59 //
    MAIN00_BGM, // 60 //
    MAIN00_BGM, // 61 //
    MAIN00_BGM, // 62 //
    MAIN3F_BGM  // 63 //
};

// file numbers of the sub BGM banks, by pBgm->Sub & 0x3F. An index with no SUB_xx file of its own
// has SUB_00_BGM
USHORT Sub_bgm[64] =
{
    SUB_00_BGM, // 0 //
    SUB_01_BGM, // 1 //
    SUB_02_BGM, // 2 //
    SUB_03_BGM, // 3 //
    SUB_04_BGM, // 4 //
    SUB_05_BGM, // 5 //
    SUB_06_BGM, // 6 //
    SUB_07_BGM, // 7 //
    SUB_08_BGM, // 8 //
    SUB_09_BGM, // 9 //
    SUB_0A_BGM, // 10 //
    SUB_00_BGM, // 11 //
    SUB_00_BGM, // 12 //
    SUB_00_BGM, // 13 //
    SUB_00_BGM, // 14 //
    SUB_00_BGM, // 15 //
    SUB_00_BGM, // 16 //
    SUB_00_BGM, // 17 //
    SUB_00_BGM, // 18 //
    SUB_00_BGM, // 19 //
    SUB_00_BGM, // 20 //
    SUB_00_BGM, // 21 //
    SUB_00_BGM, // 22 //
    SUB_00_BGM, // 23 //
    SUB_00_BGM, // 24 //
    SUB_00_BGM, // 25 //
    SUB_00_BGM, // 26 //
    SUB_00_BGM, // 27 //
    SUB_00_BGM, // 28 //
    SUB_00_BGM, // 29 //
    SUB_00_BGM, // 30 //
    SUB_00_BGM, // 31 //
    SUB_00_BGM, // 32 //
    SUB_00_BGM, // 33 //
    SUB_00_BGM, // 34 //
    SUB_00_BGM, // 35 //
    SUB_00_BGM, // 36 //
    SUB_00_BGM, // 37 //
    SUB_00_BGM, // 38 //
    SUB_00_BGM, // 39 //
    SUB_00_BGM, // 40 //
    SUB_00_BGM, // 41 //
    SUB_00_BGM, // 42 //
    SUB_00_BGM, // 43 //
    SUB_00_BGM, // 44 //
    SUB_00_BGM, // 45 //
    SUB_00_BGM, // 46 //
    SUB_00_BGM, // 47 //
    SUB_00_BGM, // 48 //
    SUB_00_BGM, // 49 //
    SUB_00_BGM, // 50 //
    SUB_00_BGM, // 51 //
    SUB_00_BGM, // 52 //
    SUB_00_BGM, // 53 //
    SUB_00_BGM, // 54 //
    SUB_00_BGM, // 55 //
    SUB_00_BGM, // 56 //
    SUB_00_BGM, // 57 //
    SUB_00_BGM, // 58 //
    SUB_00_BGM, // 59 //
    SUB_00_BGM, // 60 //
    SUB_00_BGM, // 61 //
    SUB_00_BGM, // 62 //
    SUB_3F_BGM  // 63 //
};

VOID Snd_sys_init(VOID)
{
    Snd_sys_init_sub();
    SsInit();
    SsSetTableSize(Seq_table, 3, 1);
    SsSetTickMode(1);           // sequencer tick: SS_TICK60
    SsUtSetReverbType(3);       // SS_REV_TYPE_STUDIO_B; the same type's work area is cleared below
    while (SpuClearReverbWorkArea(3) == -1)
    {
    }
    SsUtReverbOn();
    SsUtSetReverbDepth(RevD_vol.left, RevD_vol.right);
    SsSetReservedVoice(16);
    Snd_sys_start(1);
}

VOID Snd_sys_init2(VOID)
{
    ULONG i;                        // sequence slot, then VAB slot

    MainVbSize = 0;
    for (i = 0; i < 3; i++)
    {
        if (Seq_ctrl[i].Flg != 0)
        {
            SsSeqStop(Seq_ctrl[i].Seq_no);
            Seq_ctrl[i].Flg = 0;
        }
        if (Seq_ctrl[i].Seq_no >= 0)
        {
            SsSeqClose(Seq_ctrl[i].Seq_no);
            Seq_ctrl[i].Seq_no = -1;
        }
    }
    for (i = 0; i < 7; i++)
    {
        if (Vab_id[i] >= 0)
        {
            SsVabClose(Vab_id[i]);
            Vab_id[i] = -1;
        }
    }
}

VOID Snd_sys_init_sub(VOID)
{
    Fade_rtn = 0;
    Fade_time = 0;
    Main_vol.left = Main_vol.right = 0x7F;
    Rev_vol.left = Rev_vol.right = 0x40;
    RevD_vol.left = RevD_vol.right = 0x40;
    Cd_vol.left = Cd_vol.right = 0x7F;
    Vab_id[0] = Vab_id[1] = Vab_id[2] = Vab_id[3] = -1;
    Vab_id[4] = Vab_id[5] = Vab_id[6] = -1;
    Se_pri[0] = 0;
    Se_pri[4] = 0;
}

VOID Snd_sys_init_sub2(VOID)
{
    INT i;                          // sequence slot, counted down

    MainVbSize = 0;
    Bgm.Main = 0xFF;
    Bgm.Sub = 0xFF;
    i = 3;
    do
    {
        i--;
        Seq_ctrl[i].Flg = 0;
        Seq_ctrl[i].Ctrl = 0xFF;
        Seq_ctrl[i].Seq_no = -1;
        Seq_ctrl[i].Vab_id = -1;
        Seq_ctrl[i].Vol.left = 0x7F;
        Seq_ctrl[i].Vol.right = 0x7F;
    } while (i != 0);
}

VOID Snd_sys_start(UCHAR ck)
{
    if (ck != 0)
    {
        SsStart();
    }
    SsSetMVol(Main_vol.left, Main_vol.right);
    SsSetRVol(Rev_vol.left, Rev_vol.right);
    SsSetSerialAttr(0, 0, 0);
    SsSetSerialVol(0, Cd_vol.left, Cd_vol.right);
}

VOID Snd_sys_stereo(UCHAR sorm)
{
    CdlATV atv;                     // CD mixer volumes

    if (sorm != 0)
    {
        SsSetStereo();
        atv.val0 = 0x7F;
        atv.val1 = 0;
        atv.val2 = 0x7F;
        atv.val3 = 0;
    }
    else
    {
        SsSetMono();
        atv.val0 = 0x3F;
        atv.val1 = 0x3F;
        atv.val2 = 0x3F;
        atv.val3 = 0x3F;
    }
    CdMix(&atv);
}

VOID Snd_sys_door_set(UCHAR door_type_no)
{
    ULONG size;                     // bytes read from the EDT/VH file
    UCHAR* edt;                     // buffer the EDT/VH file is read into

    if (Vab_id[0] >= 0)
    {
        SsVabClose(Vab_id[0]);
        Vab_id[0] = -1;
    }
    edt = Door_edt_buf;
    // an .EDH file starts with the effect table and holds the VAB header; the word 8 bytes before its
    // end is the header's offset
    do
    {
        size = Cd_read(Door_edh[door_type_no], (ULONG*)edt, 1, "DOOR EDH");
        Vab_hdr[0] = (ULONG*)(edt + *(LONG*)(edt - 8 + size));
        Vab_id[0] = SsVabOpenHeadSticky((UCHAR*)Vab_hdr[0], 0, 0x1020);
    } while (Vab_id[0] == -1);
    do
    {
        Cd_read(Door_vbd[door_type_no], (ULONG*)RDTFile, 1, "DOOR VBD");
    } while (SsVabTransBody((UCHAR*)RDTFile, Vab_id[0]) == -1);
    SsVabTransCompleted(1);     // wait until the transfer is done
}

VOID Snd_sys_arms_set(UCHAR arms_type_no, UCHAR* buf)
{
    ULONG size;                     // bytes read from the EDT/VH file
    UCHAR* edt;                     // buffer the EDT/VH file is read into

    if (Vab_id[1] >= 0)
    {
        SsVabClose(Vab_id[1]);
        Vab_id[1] = -1;
    }
    edt = Arms_edt_buf;
    do
    {
        size = Cd_read(Arms_edh[arms_type_no], (ULONG*)edt, 0);
        Vab_hdr[1] = (ULONG*)(edt + *(LONG*)(edt + size - 8));
        Vab_id[1] = SsVabOpenHeadSticky((UCHAR*)Vab_hdr[1], 1, 0x7330);
    } while (Vab_id[1] == -1);
    do
    {
        Cd_read(Arms_vbd[arms_type_no], (ULONG*)buf, 0);
    } while (SsVabTransBody(buf, Vab_id[1]) == -1);
    SsVabTransCompleted(1);
}

VOID Snd_sys_room_set(VOID)
{
    ULONG* pVh;                     // the room's first VAB header

    pVh = G.pRoom->pVh0;
    if (*pVh != 0xFFFFFFFF)
    {
        Vab_hdr[2] = pVh;
        if (Vab_id[2] >= 0)
        {
            SsVabClose(Vab_id[2]);
            Vab_id[2] = -1;
        }
        if (*Vab_hdr[2] != 0)
        {
            do
            {
                Vab_id[2] = SsVabOpenHeadSticky((UCHAR*)Vab_hdr[2], 2, 0x2F3D0);
            } while (Vab_id[2] == -1);
            while (SsVabTransBody((UCHAR*)G.pRoom->pVb0, Vab_id[2]) == -1)
            {
            }
            do
            {
                Task_sleep(1);
            } while (SsVabTransCompleted(0) == 0);
        }
    }
}

VOID Snd_sys_enem_set(VOID)
{
    ULONG* pVh;                     // the room's second VAB header

    pVh = G.pRoom->pVh1;
    if (*pVh != 0xFFFFFFFF)
    {
        Vab_hdr[3] = pVh;
        if (Vab_id[3] >= 0)
        {
            SsVabClose(Vab_id[3]);
            Vab_id[3] = -1;
        }
        if (*Vab_hdr[3] != 0)
        {
            do
            {
                Vab_id[3] = SsVabOpenHeadSticky((UCHAR*)Vab_hdr[3], 3, 0xFFD0);
                Task_sleep(1);
            } while (Vab_id[3] == -1);
            do
            {
                Task_sleep(1);
            } while (SsVabTransBody((UCHAR*)G.pRoom->pVb1, Vab_id[3]) == -1);
            do
            {
                Task_sleep(1);
            } while (SsVabTransCompleted(0) == 0);
        }
    }
}

VOID Snd_sys_core_set(UCHAR core_type_no)
{
    ULONG size;                     // bytes read from the EDT/VH file
    UCHAR* edt;                     // buffer the EDT/VH file is read into

    if (Vab_id[4] >= 0)
    {
        SsVabClose(Vab_id[4]);
        Vab_id[4] = -1;
    }
    edt = Core_edt_buf;
    do
    {
        size = Cd_read(Core_edh[core_type_no], (ULONG*)edt, 1, "CORE EDH");
        Vab_hdr[4] = (ULONG*)(edt + *(LONG*)(edt + size - 8));
        Vab_id[4] = SsVabOpenHeadSticky((UCHAR*)Vab_hdr[4], 4, 0x38840);
    } while (Vab_id[4] == -1);
    do
    {
        Cd_read(Core_vbd[core_type_no], (ULONG*)G.pFree_work, 1, "CORE VBD");
    } while (SsVabTransBody(G.pFree_work, Vab_id[4]) == -1);
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(0) == 0);
}

VOID Snd_bgm_set(VOID)
{
    UCHAR bgm_main;                 // the room's main track byte
    USHORT bgm_sub;                 // the room's sub track byte

    pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
    pBgm += G.SaveData.Room_no;
    bgm_main = pBgm->Main;
    bgm_sub = pBgm->Sub;
    // only the track numbers (bits 0-5) are compared; "none" (0xFF) therefore counts as track 0x3F.
    // A new main track also reloads the sub bank, which is placed after the main one in SPU memory
    if ((bgm_main & 0x3F) != (Bgm.Main & 0x3F))
    {
        if (Fade_rtn != 0)
        {
            do
            {
                Task_sleep(1);
            } while (Fade_rtn != 0);
        }
        if ((SCHAR)Snd_bgm_main() != 0)
        {
            Seq_ctrl[0].Ctrl = 0xFF;
        }
        else
        {
            Seq_ctrl[0].Ctrl = bgm_main >> 6;   // the control bits of the table byte
        }
        if ((SCHAR)Snd_bgm_sub() != 0)
        {
            Seq_ctrl[1].Ctrl = 0xFF;
            Seq_ctrl[2].Ctrl = 0xFF;
        }
        else
        {
            Seq_ctrl[1].Ctrl = bgm_sub >> 6 & 1;
            Seq_ctrl[2].Ctrl = bgm_sub >> 7;
        }
    }
    else if ((bgm_sub & 0x3F) != (Bgm.Sub & 0x3F))
    {
        if (Seq_ctrl[1].Flg != 0)
        {
            SsSeqStop(Seq_ctrl[1].Seq_no);
            Seq_ctrl[1].Flg = 0;
        }
        if (Seq_ctrl[2].Flg != 0)
        {
            SsSeqStop(Seq_ctrl[2].Seq_no);
            Seq_ctrl[2].Flg = 0;
        }
        if ((SCHAR)Snd_bgm_sub() != 0)
        {
            Seq_ctrl[1].Ctrl = 0xFF;
            Seq_ctrl[2].Ctrl = 0xFF;
        }
        else
        {
            Seq_ctrl[1].Ctrl = bgm_sub >> 6 & 1;
            Seq_ctrl[2].Ctrl = bgm_sub >> 7;
        }
    }
    Bgm = *pBgm;
}

VOID Snd_bgm_ck(VOID)
{
    SsUtKeyOffV(16);
    SsUtKeyOffV(17);
    SsUtKeyOffV(18);
    SsUtKeyOffV(19);
    SsUtKeyOffV(20);
    SsUtKeyOffV(21);
    SsUtKeyOffV(22);
    SsUtKeyOffV(23);
    pBgm = &Bgm_room_tbl[nroom[G.SaveData.Stage_no]];
    pBgm += G.SaveData.Room_no;
    if ((pBgm->Main & 0x3F) != (Bgm.Main & 0x3F))
    {
        Snd_bgm_fade_ON(60);
    }
}

VOID Snd_bgm_play_ck(VOID)
{
    if (Seq_ctrl[0].Ctrl != 0xFF && Seq_ctrl[0].Ctrl == 0)
    {
        SsSeqReplay(Seq_ctrl[0].Seq_no);
        Seq_ctrl[0].Flg = 1;
    }
    if (Seq_ctrl[1].Ctrl != 0xFF)
    {
        if (Seq_ctrl[1].Ctrl == 0)
        {
            SsSeqReplay(Seq_ctrl[1].Seq_no);
            Seq_ctrl[1].Flg = 1;
        }
        if (Seq_ctrl[2].Ctrl == 0)
        {
            SsSeqReplay(Seq_ctrl[2].Seq_no);
            Seq_ctrl[2].Flg = 1;
        }
    }
}

INT Snd_bgm_main(VOID)
{
    ULONG size;                     // bytes of the BGM file
    UCHAR* work;                    // free work the file is read into
    LONG* foot;                     // offset words at the end of the file, read backwards
    UCHAR* pVh;                     // VAB header, in the VH buffer
    UCHAR* pVb;                     // VB data, still in free work
    SCHAR seq;                      // sequence number from SsSeqOpen
    UCHAR* buf;                     // the main VH buffer

    MainVbSize = 0;
    if (Seq_ctrl[0].Seq_no >= 0)
    {
        SsSeqClose(Seq_ctrl[0].Seq_no);
    }
    if (Vab_id[5] >= 0)
    {
        SsVabClose(Vab_id[5]);
        Vab_id[5] = -1;
    }
    if (pBgm->Main == 0xFF)
    {
        return -1;
    }
retry:
    buf = Bgm_main_vh_buf;
    work = G.pFree_work;
    // a main .BGM file: the sequence at its start, then the VAB header, then the VB data. Of the offset
    // words at its end, the word 8 bytes before the end gives the VAB header and the one before that
    // the VB data. All before the VB data is copied to the VH buffer
    size = Cd_read(Main_bgm[pBgm->Main & 0x3F], (ULONG*)work, 1, "MAIN BGM");
    foot = (LONG*)(work + (size - 8));
    pVh = (UCHAR*)(*foot + (ULONG)buf);
    foot--;
    pVb = G.pFree_work;
    Mbgm_vabh_adr = pVh;
    pVb += *foot;
    Seq_Data_Ptr = buf;
    Seq_Data_Ptr += *foot;
    // the bytes from the VB data to the VB offset word, rounded up to the next multiple of 16 (a
    // multiple of 16 gains 16)
    MainVbSize = ((ULONG)foot - (ULONG)pVb + 0x10) & ~0xF;
    Memcpy(Bgm_main_vh_buf, G.pFree_work, *foot);
    Vab_id[5] = SsVabOpenHeadSticky(pVh, 5, 0x42FC0);
    if (Vab_id[5] == -1)
    {
        goto retry;
    }
    if (SsVabTransBody(pVb, Vab_id[5]) == -1)
    {
        goto retry;
    }
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(0) == 0);
    Seq_ctrl[0].Seq_no = seq = SsSeqOpen((ULONG*)buf, Vab_id[5]);
    SsSeqSetVol(seq, Seq_ctrl[0].Vol.left, Seq_ctrl[0].Vol.left);
    SsSeqPlay(seq, 0, 1);       // mode 0 (SSPLAY_PAUSE): starts paused
    return 0;
}

INT Snd_bgm_sub(VOID)
{
    ULONG size;                     // bytes of the BGM file
    UCHAR* work;                    // free work the file is read into
    LONG* foot;                     // offset words at the end of the file, read backwards
    UCHAR* pVh;                     // VAB header, in the VH buffer
    UCHAR* pVb;                     // VB data, still in free work
    UCHAR* pSeq;                    // second sequence
    SCHAR seq;                      // sequence number from SsSeqOpen
    UCHAR* buf;                     // first sequence, at the start of the VH buffer
    ULONG spu;                      // SPU address of the sub bank, after the main one

    if (Seq_ctrl[1].Seq_no >= 0)
    {
        SsSeqClose(Seq_ctrl[1].Seq_no);
        Seq_ctrl[1].Seq_no = -1;
    }
    if (Seq_ctrl[2].Seq_no >= 0)
    {
        SsSeqClose(Seq_ctrl[2].Seq_no);
        Seq_ctrl[2].Seq_no = -1;
    }
    if (Vab_id[6] >= 0)
    {
        SsVabClose(Vab_id[6]);
        Vab_id[6] = -1;
    }
    if (pBgm->Sub == 0xFF)
    {
        return -1;
    }
retry:
    work = G.pFree_work;
    // a sub .BGM file: as a main one, with a second sequence. Reading the offset words backwards from 8
    // bytes before the end: the second sequence, the VAB header, the VB data
    size = Cd_read(Sub_bgm[pBgm->Sub & 0x3F], (ULONG*)work, 1, "SUB BGM");
    foot = (LONG*)(work + size);
    foot -= 2;
    Seq_Data_Ptr = Bgm_sub_vh_buf;
    buf = Bgm_sub_vh_buf;
    pSeq = Bgm_sub_vh_buf;
    pSeq += *foot--;
    pVh = (UCHAR*)(*foot-- + (ULONG)buf);
    Sbgm_vab_addr = pVh;
    pVb = G.pFree_work;
    pVb += *foot;
    Memcpy(Bgm_sub_vh_buf, G.pFree_work, *foot);
    spu = 0x42FC0;              // the main bank's place in SPU memory
    spu = MainVbSize + spu;
    Vab_id[6] = SsVabOpenHeadSticky(pVh, 6, spu);
    if (Vab_id[6] == -1)
    {
        goto retry;
    }
    if (SsVabTransBody(pVb, Vab_id[6]) == -1)
    {
        goto retry;
    }
    do
    {
        Task_sleep(1);
    } while (SsVabTransCompleted(0) == 0);
    Seq_ctrl[1].Seq_no = seq = SsSeqOpen((ULONG*)buf, Vab_id[6]);
    SsSeqSetVol(seq, Seq_ctrl[1].Vol.left, Seq_ctrl[1].Vol.left);
    SsSeqPlay(seq, 0, 1);
    Seq_ctrl[2].Seq_no = seq = SsSeqOpen((ULONG*)pSeq, Vab_id[6]);
    SsSeqSetVol(seq, Seq_ctrl[2].Vol.left, Seq_ctrl[2].Vol.left);
    SsSeqPlay(seq, 0, 1);
    return 0;
}

VOID Snd_bgm_fade_ON(UCHAR time)
{
    Fade_rtn = 1;
    Fade_time = time;
    if (Seq_ctrl[0].Flg != 0)
    {
        SsSeqSetDecrescendo(Seq_ctrl[0].Seq_no, Seq_ctrl[0].Vol.left, Fade_time);
    }
    if (Seq_ctrl[1].Flg != 0)
    {
        SsSeqSetDecrescendo(Seq_ctrl[1].Seq_no, Seq_ctrl[1].Vol.left, Fade_time);
    }
    if (Seq_ctrl[2].Flg != 0)
    {
        SsSeqSetDecrescendo(Seq_ctrl[2].Seq_no, Seq_ctrl[2].Vol.left, Fade_time);
    }
}

VOID Snd_bgm_fade(VOID)
{
    USHORT i;                       // voice or sequence number
    SHORT vol[4];                   // left and right voice volume

    // each ramp frame takes 1 / Fade_time off every volume and then counts Fade_time down, so the
    // volumes fall in near-equal steps: from v with T frames, to about v * (T - k) / T after k frames
    switch (Fade_rtn)
    {
    case 0:
        break;
    case 1:     // first ramp frame
        i = 16;
        do
        {
            i--;
            SsUtGetDetVVol((SHORT)i, &vol[0], &vol[1]);
            vol[0] -= vol[0] / Fade_time;
            vol[1] -= vol[1] / Fade_time;
            if (vol[0] < 0)
            {
                vol[0] = 0;
            }
            if (vol[1] < 0)
            {
                vol[1] = 0;
            }
            SsUtSetDetVVol((SHORT)i, vol[0], vol[1]);
        } while (i != 0);
        Fade_rtn = 2;
        Fade_time--;
        break;
    case 2:     // further ramp frames, until one frame is left
        i = 16;
        do
        {
            i--;
            SsUtGetDetVVol((SHORT)i, &vol[0], &vol[1]);
            vol[0] -= vol[0] / Fade_time;
            vol[1] -= vol[1] / Fade_time;
            if (vol[0] < 0)
            {
                vol[0] = 0;
            }
            if (vol[1] < 0)
            {
                vol[1] = 0;
            }
            SsUtSetDetVVol((SHORT)i, vol[0], vol[1]);
        } while (i != 0);
        Fade_time--;
        if (Fade_time == 1)
        {
            Fade_rtn = 3;
        }
        break;
    case 3:     // stop the sequences
        Fade_time = 0;
        Fade_rtn = 0;
        for (i = 0; i < 3; i++)
        {
            if (Seq_ctrl[i].Flg != 0)
            {
                SsSeqStop(Seq_ctrl[i].Seq_no);
                Seq_ctrl[i].Flg = 0;
            }
        }
        break;
    }
}

INT Snd_bgm_ctr(ULONG code)
{
    UCHAR ch;                       // sequence slot
    UCHAR idx;                      // program number + 1, 0 = the whole bank
    UCHAR vol;                      // volume + 1, 0 = unchanged
    UCHAR pan;                      // pan + 1, 0 = unchanged
    UCHAR cmd;                      // command
    VabHdr* pVh;                    // VAB header of the main or sub bank
    ProgAtr* pProg;                 // its program attributes

    // the fields of the code are described in SND.H
    ch = code >> 28;
    idx = code >> 16;
    vol = code >> 8;
    cmd = (code >> 24) & 0xF;
    pan = code;
    switch (cmd)
    {
    case BGM_NOP:
        break;
    case BGM_START:
        SsSeqSetVol(Seq_ctrl[ch].Seq_no, Seq_ctrl[ch].Vol.left, Seq_ctrl[ch].Vol.left);
        SsSeqPlay(Seq_ctrl[ch].Seq_no, 1, 1);
        Seq_ctrl[ch].Flg = 1;
        break;
    case BGM_STOP:
        SsSeqStop(Seq_ctrl[ch].Seq_no);
        Seq_ctrl[ch].Flg = 2;
        break;
    case BGM_REPLAY:
        SsSeqSetVol(Seq_ctrl[ch].Seq_no, Seq_ctrl[ch].Vol.left, Seq_ctrl[ch].Vol.left);
        SsSeqReplay(Seq_ctrl[ch].Seq_no);
        Seq_ctrl[ch].Flg = 1;
        break;
    case BGM_PAUSE:
        SsSeqPause(Seq_ctrl[ch].Seq_no);
        Seq_ctrl[ch].Flg = 4;
        break;
    case BGM_FADEOUT:
        Snd_bgm_fade_ON(60);
        break;
    }
    // volume and pan are written into the bank's VAB header in RAM: the master values, or those of one
    // program in the program attributes that follow the header
    if (vol != 0)
    {
        if (ch != 0)
        {
            pVh = (VabHdr*)Sbgm_vab_addr;
        }
        else
        {
            pVh = (VabHdr*)Mbgm_vabh_adr;
        }
        pProg = (ProgAtr*)(pVh + 1);
        if (idx != 0)
        {
            pProg[idx - 1].mvol = vol - 1;
        }
        else
        {
            pVh->mvol = vol - 1;
        }
    }
    if (pan != 0)
    {
        if (ch != 0)
        {
            pVh = (VabHdr*)Sbgm_vab_addr;
        }
        else
        {
            pVh = (VabHdr*)Mbgm_vabh_adr;
        }
        pProg = (ProgAtr*)(pVh + 1);
        if (idx != 0)
        {
            pProg[idx - 1].mpan = pan - 1;
        }
        else
        {
            pVh->pan = pan - 1;
        }
    }
}

INT Snd_bgm_tbl_set(ULONG code)
{
    BGM_CTR* pTbl;                  // the stage's part of Bgm_room_tbl

    pTbl = &Bgm_room_tbl[nroom[code >> 24]];
    // (code >> 15) & 0x1FE is the room number times 2, the entry's byte offset
    *(USHORT*)((UCHAR*)pTbl + ((code >> 15) & 0x1FE)) = code;
}

VOID Snd_se_stad(ULONG bits, VECTOR* pVec)
{
    ULONG bank;                     // sound bank
    ULONG se_no;                    // SE number in the bank
    ULONG flg_3d;                   // non-zero: position the sound
    LONG vab;                       // VAB id
    UCHAR* pVh;                     // VAB header of the bank
    EDT_ENTRY* pEdt;                // EDT entry of the SE
    ULONG ch;                       // channel
    ULONG tno;                      // tone number
    ULONG extra;                    // further tones to play on the following channels
    ULONG pno;                      // program number
    ULONG pri;                      // priority
    VagAtr* pTone;                  // the program's first tone attributes
    VagAtr* pVag;                   // attributes of the tone played
    SE_REQ* pReq;                   // SE request being filled

    bank = bits >> 24;
    if (Vab_id[bank] == -1)
    {
        return;
    }
    vab = Vab_id[bank];
    pVh = (UCHAR*)Vab_hdr[bank];
    se_no = (bits >> 16) & 0xFF;
    flg_3d = bits & 0xFF;
    switch (bank)
    {
    case 0:
        if (se_no > 0x20)
        {
            return;
        }
        pEdt = (EDT_ENTRY*)Door_edt_buf;
        break;
    case 1:
        if (se_no > 0x20)
        {
            return;
        }
        pEdt = (EDT_ENTRY*)Arms_edt_buf;
        break;
    case 2:
        if (se_no > 0x20)
        {
            return;
        }
        pEdt = (EDT_ENTRY*)G.pRoom->pEdt0;
        break;
    case 3:
        if (se_no > 0x18)
        {
            return;
        }
        pEdt = (EDT_ENTRY*)G.pRoom->pEdt1;
        break;
    case 4:
        if (se_no > 0x20)
        {
            return;
        }
        pEdt = (EDT_ENTRY*)Core_edt_buf;
        break;
    case 5:
        pEdt = (EDT_ENTRY*)G.pRoom->pEdt0;
        break;
    default:
        return;
    }
    pEdt += se_no;
    if (pEdt->id_check & 0x80)
    {
        vab = pEdt->id_check & 0x7F;
    }
    tno = pEdt->tone_pri >> 4;
    extra = pEdt->monopoly >> 5;
    ch = pEdt->monopoly & 0x1F;
    pno = pEdt->pan_prog & 0x7F;
    // the tone attributes follow the VAB header (0x20 bytes) and 128 program attributes (0x800 bytes),
    // in tables of 16 tones (0x200 bytes); the table at index pno is taken
    pTone = (VagAtr*)(pVh + ((pno << 9) + 0x820));
    pVag = pTone + tno;
    pri = pEdt->tone_pri & 0xF;
    // the room's reverb setting goes into the mode byte of the tone played, and also into the pan byte
    // of the table's first tone
    pVag->mode = pTone->pan = G.pRoom->Reverb_lv;
    if (ch < 16)
    {
        if (flg_3d != 0)
        {
            Snd_se_3D(pVec);
        }
        else
        {
            Pan_vol.left = Pan_vol.right = pVag->vol;
        }
        SsUtKeyOnV(ch, vab, pno, tno, pVag->min, pVag->shift, Pan_vol.left, Pan_vol.right);
    }
    else
    {
        ch -= 16;
        if (Snd_se_pri_ck(ch, pri))
        {
            return;
        }
        Se_pri[ch] = pri & 7;
    }
    if (flg_3d != 0)
    {
        Snd_se_3D(pVec);
    }
    else
    {
        Pan_vol.left = Pan_vol.right = pVag->vol;
    }
    // reached for a voice below 16 as well, with ch still the voice number; Entory has 8 entries, and
    // the index is not checked
    pReq = &Entory[ch];
    pReq->SENo = se_no;
    pReq->Be_flg = 1;
    pReq->Vid = vab;
    pReq->Pno = pno;
    pReq->Tno = tno;
    pReq->Not = pVag->min;      // each tone is keyed at the lowest note of its range
    pReq->Fin = pVag->shift;
    pReq->Vol = Pan_vol.left;
    pReq->Vor = Pan_vol.right;
    // further tones go to the channels that follow, with the same volumes and no priority check; ch
    // is not checked against the number of channels
    while (extra != 0)
    {
        ch++;
        pReq = &Entory[ch];
        tno++;
        pVag = pTone + tno;
        pVag->mode = pTone->pan = G.pRoom->Reverb_lv;
        Se_pri[ch] = pri & 7;
        pReq->SENo = se_no;
        pReq->Be_flg = 1;
        pReq->Vid = vab;
        pReq->Pno = pno;
        pReq->Tno = tno;
        pReq->Not = pVag->min;
        pReq->Fin = pVag->shift;
        pReq->Vol = Pan_vol.left;
        pReq->Vor = Pan_vol.right;
        extra--;
    }
}

VOID Snd_se_enem(UCHAR se_no)
{
    LONG vab;                       // VAB id
    UCHAR* pVh;                     // VAB header of the enemy bank
    EDT_ENTRY* pEdt;                // EDT entry of the SE
    ULONG ch;                       // SE channel
    ULONG tno;                      // tone number
    ULONG extra;                    // further tones to play on the following channels
    ULONG pno;                      // program number
    ULONG pri;                      // priority
    VagAtr* pTone;                  // the program's first tone attributes
    VagAtr* pVag;                   // attributes of the tone played
    SE_REQ* pReq;                   // SE request being filled

    if (G.pEm->Be_flg & 0x2000)
    {
        se_no += 12;
    }
    if (se_no > 0x18)
    {
        return;
    }
    vab = Vab_id[3];
    pVh = (UCHAR*)Vab_hdr[3];
    pEdt = (EDT_ENTRY*)G.pRoom->pEdt1;
    if (vab == -1)
    {
        return;
    }
    pEdt += se_no;
    if (pEdt->id_check & 0x80)
    {
        vab = pEdt->id_check & 0x7F;
    }
    tno = pEdt->tone_pri >> 4;
    extra = pEdt->monopoly >> 5;
    ch = pEdt->monopoly & 0x1F;
    ch -= 16;                   // voice to channel; there is no case for a voice below 16
    pno = pEdt->pan_prog & 0x7F;
    pTone = (VagAtr*)(pVh + ((pno << 9) + 0x820));
    pVag = pTone + tno;
    pri = pEdt->tone_pri & 0xF;
    pVag->mode = pTone->pan = G.pRoom->Reverb_lv;
    if (Snd_se_pri_ck(ch, pri))
    {
        return;
    }
    Se_pri[ch] = pri & 7;
    Snd_se_3D((VECTOR*)&G.pEm->Pos_x);
    pReq = &Entory[ch];
    pReq->SENo = se_no;
    pReq->Be_flg = 1;
    pReq->Vid = vab;
    pReq->Pno = pno;
    pReq->Tno = tno;
    pReq->Not = pVag->min;
    pReq->Fin = pVag->shift;
    pReq->Vol = Pan_vol.left;
    pReq->Vor = Pan_vol.right;
    while (extra != 0)
    {
        extra--;
        ch++;
        pReq = &Entory[ch];
        tno++;
        pVag = pTone + tno;
        if (ch >= 8)
        {
            return;
        }
        pVag->mode = pTone->pan = G.pRoom->Reverb_lv;
        Se_pri[ch] = pri & 7;
        pReq->SENo = se_no;
        pReq->Be_flg = 1;
        pReq->Vid = vab;
        pReq->Pno = pno;
        pReq->Tno = tno;
        pReq->Not = pVag->min;
        pReq->Fin = pVag->shift;
        pReq->Vol = Pan_vol.left;
        pReq->Vor = Pan_vol.right;
    }
}

VOID Snd_se_walk(USHORT no, USHORT lr)
{
    USHORT kutu;                    // floor value under the work (footstep set)
    PARTS_W* pParts;                // the foot's body part
    VECTOR ofs;                     // offset of the splash effect from the foot
    LONG vab;                       // VAB id
    UCHAR* pVh;                     // VAB header of the room bank
    EDT_ENTRY* pEdt;                // EDT entry of the footstep
    ULONG ch;                       // SE channel
    ULONG tno;                      // tone number
    ULONG pno;                      // program number
    ULONG pri;                      // priority
    VagAtr* pTone;                  // the program's first tone attributes
    VagAtr* pVag;                   // attributes of the tone played
    SE_REQ* pReq;                   // SE request being filled

    kutu = Floor_check(G.pEm->Pos_x, G.pEm->Pos_z);
    pParts = G.pEm->pSin_parts_ptr;
    pParts += lr;
    // 0x06050D00 and 0x06032000 are Esp_call codes: effect id 6 with types 5 and 3
    if ((UCHAR)kutu & 0x80)
    {
        ofs.vx = 0;
        ofs.vy = 100;
        ofs.vz = 0;
        Esp_call(0x06050D00, G.pEm->Cdir_y, &pParts->Workm, &ofs);
    }
    else if (G.pEm->Water != 0)
    {
        kutu -= 3;
        ofs.vx = 0;
        ofs.vy = 100;
        ofs.vz = 0;
        Esp_call(0x06032000, 0x800, &pParts[-1].Workm, &ofs);
    }
    no += kutu & 0x7F;
    if (G.pEm->Id >= 0x40)
    {
        vab = Vab_id[2];
        pVh = (UCHAR*)Vab_hdr[2];
        pEdt = (EDT_ENTRY*)G.pRoom->pEdt0;
        no -= 8;
    }
    else
    {
        vab = Vab_id[2];
        pVh = (UCHAR*)Vab_hdr[2];
        pEdt = (EDT_ENTRY*)G.pRoom->pEdt0;
        if (G.Status_flg & STAT_ON_OBJ)
        {
            no = 9;
        }
    }
    pEdt += no;
    ch = pEdt->monopoly & 0x1F;
    ch -= 16;
    ch += lr != 4;              // part 4 uses the entry's channel, any other part the next one
    pri = pEdt->tone_pri & 0xF;
    pno = pEdt->pan_prog & 0x7F;
    pTone = (VagAtr*)(pVh + ((pno << 9) + 0x820));
    tno = pEdt->tone_pri >> 4;
    pVag = pTone + tno;
    pVag->mode = pTone->pan = G.pRoom->Reverb_lv;
    if (Snd_se_pri_ck(ch, pri))
    {
        return;
    }
    Se_pri[ch] = pri & 7;
    Snd_se_3D((VECTOR*)&G.pEm->Pos_x);
    pReq = &Entory[ch];
    pReq->SENo = no;
    pReq->Be_flg = 1;
    pReq->Vid = vab;
    pReq->Pno = pno;
    pReq->Tno = tno;
    pReq->Not = (Rnd() & 2) + pVag->min;    // at random, the tone's lowest note or 2 above it
    pReq->Fin = pVag->shift;
    pReq->Vol = Pan_vol.left;
    pReq->Vor = Pan_vol.right;
}

VOID Snd_se_call(VOID)
{
    INT i;                          // SE channel, counted down

    i = 8;
    do
    {
        i--;
        if (Entory[i].Be_flg != 0)
        {
            SsUtKeyOnV(i + 16, Entory[i].Vid, Entory[i].Pno, Entory[i].Tno, Entory[i].Not, Entory[i].Fin,
                       Entory[i].Vol, Entory[i].Vor);
            Entory[i].Be_flg = 0;
        }
        if (SpuGetKeyStatus(1 << (i + 16)) == 0)
        {
            Se_pri[i] = 0;
        }
    } while (i != 0);
    Snd_bgm_fade();
}

UCHAR Snd_se_pri_ck(UCHAR Sv_ch, UCHAR Sv_pri)
{
    INT ret;                        // return value

    if ((Sv_pri & 7) < Se_pri[Sv_ch])
    {
        ret = 1;
    }
    else
    {
        ret = 0;
        if (Se_pri[Sv_ch] == (Sv_pri & 7))
        {
            ret = Sv_pri > 7;
        }
    }
    return ret;
}

VOID Snd_se_3D(VECTOR* pVec)
{
    RCUT* pView;                    // the current cut's camera
    SHORT vol0;                     // angle camera to source, less the base angle; later the full volume
    SHORT vol1;                     // angle camera to look-at, less the base angle; later the quieter volume
    LONG dist;                      // distance to the source in units of 250, at most 0x7F
    LONG dx;                        // x distance
    LONG dy;                        // height distance
    LONG dz;                        // z distance
    SHORT sedir;                    // angle of the source relative to the view, then the LRVT index
    SCHAR ck_flg0;                  // 1 when the right channel is the quieter one
    SCHAR ck_flg1;                  // 1 when the left channel is the quieter one

    pView = &G.pRoom->pRcut[G.SaveData.Cut_no];
    dx = abs(pView->View_p[0] - pVec->vx);
    dz = abs(pView->View_p[2] - pVec->vz);
    dy = abs(pView->View_p[1] - pVec->vy);
    // dist = sqrt(horizontal distance squared + height term squared) / 250.
    // the height term is not dy itself but the camera height less dy
    dist = SquareRoot0((pView->View_p[1] - dy) * (pView->View_p[1] - dy) +
                       SquareRoot0(dx * dx + dz * dz) * SquareRoot0(dx * dx + dz * dz)) / 250u;
    if (dist > 0x7F)
    {
        dist = 0x7F;
    }

    // sedir = the source's angle from the view direction, 0..0xFFF (4096 = one turn). The angle from
    // the origin to the camera is taken off both directions and cancels in their difference
    vol0 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pVec->vx, pVec->vz);
    vol1 = Snd_se_dir_ck(pView->View_p[0], pView->View_p[2], pView->View_r[0], pView->View_r[2]);
    vol0 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    vol1 -= Snd_se_dir_ck(0, 0, pView->View_p[0], pView->View_p[2]);
    if (vol0 < vol1)
    {
        sedir = vol0 - (vol1 - 0x1000);
    }
    else
    {
        sedir = vol0 - vol1;
    }

    if (sedir == 0 || sedir == 0x1000 || sedir == 0x800)   // straight ahead or behind
    {
        Pan_vol.left = Pan_vol.right = 0x89;
    }
    else
    {
        // from 0x800 on the right side is the quieter one, below it the left side
        if (sedir & 0x800)
        {
            ck_flg0 = 1;
            ck_flg1 = 0;
        }
        else
        {
            ck_flg0 = 0;
            ck_flg1 = 1;
        }
        // n = the angle's place in its quarter turn, / 8 (0..127). In the second and fourth quarters n
        // grows from the side towards the front-back axis, so there the LRVT index is mirrored (0x400
        // itself is not). The mirror is 0x89 - n: for n below 10 that is 128 or more, past the end of
        // LRVT, in the first entries of PANVT
        if (sedir > 0x400 && sedir < 0xC00)
        {
            sedir = (sedir & 0x3FF) >> 3;
            if (ck_flg1)
            {
                sedir = 0x89 - sedir;
            }
        }
        else
        {
            sedir = (sedir & 0x3FF) >> 3;
            if (ck_flg0)
            {
                sedir = 0x89 - sedir;
            }
        }
        vol0 = 0x89;
        vol1 = LRVT[sedir];
        Pan_vol.right = ck_flg0 * vol1 + ck_flg1 * vol0;
        Pan_vol.left = ck_flg0 * vol0 + ck_flg1 * vol1;
    }
    // the masks do not clamp, so a result above 0x7F or below 0 wraps to another volume: a side at
    // 0x89 stays above 0x7F while less than 10 is taken off
    Pan_vol.left -= PANVT[dist];
    Pan_vol.right -= PANVT[dist];
    Pan_vol.left &= 0x7F;
    Pan_vol.right &= 0x7F;
}

SHORT Snd_se_dir_ck(LONG B_x, LONG B_z, LONG T_x, LONG T_z)
{
    LONG dx;                        // x difference
    LONG dz;                        // z difference
    LONG cang;                      // arctangent of dz / dx
    INT ang;                        // return value

    dx = T_x - B_x;
    dz = T_z - B_z;
    // the result is -atan2(dz, dx) in 4096ths of a turn. catan takes the tangent with 4096 = 1.0 and
    // covers only +-0x400, so half a turn is added when dx is negative
    if (dx != 0)
    {
        cang = catan((dz << 12) / dx);
        ang = ((dx < 0 ? 0x800 : 0x1000) - cang) & 0xFFF;
    }
    else
    {
        ang = 0x400;
        if (dz > 0)
        {
            ang = 0xC00;
        }
    }
    return ang;
}
