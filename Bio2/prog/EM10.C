/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM10.C
 */

#define _EM10_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "ROOM.H"
#include "ROOT_CK.H"
#include "OBA.H"
#include "SCA.H"
#include "SCE_AT.H"
#include "ATTACK.H"
#include "ESP.H"
#include "SND.H"
#include "PL_WEP.H"
#include "MD_SUB.H"
#include "EM10.H"
#include "DEF\FLAG.H"

static AT_SIZE Em10_at = { 0, -1440, 0, 400, 1440, 400 };        // hit size of the standing zombie
static AT_SIZE Em10_down_at = { 0, -180, 0, 400, 180, 400 };     // a low hit size; not used
static AT_SIZE* Em10_at_size = &Em10_at;                         // the hit size given to pAt_size

// the head part, by enemy Id - 0x10
static UCHAR Em10_head_parts_tbl[16] =
{
    14,    // 0 //
    14,    // 1 //
    14,    // 2 //
    8,     // 3 //
    8,     // 4 //
    14,    // 5 //
    14,    // 6 //
    14,    // 7 //
    14,    // 8 //
    14,    // 9 //
    14,    // 10 //
    8,     // 11 //
    8,     // 12 //
    8,     // 13 //
    8,     // 14 //
    0      // 15 //
};

// parts that bleed, by EM10_FLG_BLOOD_SET
static UCHAR Em10_blood_parts_tbl[2][8] =
{
    { 0, 7, 8, 14, 2, 4, 9, 13 },    // 0 //
    { 0, 7, 8, 14, 1, 5, 10, 11 }    // 1 //
};

// routines by Routine_0
static CODE_PTR Em10_routine_0[8] =
{
    &Em10_Init,        // 0 //
    &Em10_Move,        // 1 //
    &Em10_Damage,      // 2 //
    &Em10_Die,         // 3 //
    &Em10_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em10_Dead         // 7 //
};

static VECTOR Em10_zero_ofs = { 0, 0, 0 };    // zero offset given to Esp_call

// walk motion numbers, picked at random by Em10_Init
static UCHAR Em10_walk_tbl[8] =
{
    2,    // 0 //
    3,    // 1 //
    4,    // 2 //
    5,    // 3 //
    2,    // 4 //
    3,    // 5 //
    4,    // 6 //
    5     // 7 //
};

// set-up routines, picked at random by Em10_Init
static CODE_PTR Em10_init_tbl[8] =
{
    &Em10_Init_type01,    // 0 //
    &Em10_Init_type00,    // 1 //
    &Em10_Init_type02,    // 2 //
    &Em10_Init_type02,    // 3 //
    &Em10_Init_type00,    // 4 //
    &Em10_Init_type04,    // 5 //
    &Em10_Init_type03,    // 6 //
    &Em10_Init_type04     // 7 //
};

// move types by Sc_id & 0xF
static CODE_PTR Em10_move_tbl[13] =
{
    &Em10_Move_type00,    // 0 //
    &Em10_Move_type01,    // 1 //
    &Em10_Move_type02,    // 2 //
    &Em10_Move_type03,    // 3 //
    &Em10_Move_type04,    // 4 //
    &Em10_Move_type05,    // 5 //
    &Em10_Move_type05,    // 6 //
    &Em10_Move_type07,    // 7 //
    &Em10_Move_type07,    // 8 //
    &Em10_Move_type09,    // 9 //
    &Em10_Move_type09,    // 10 //
    &Em10_Move_type0b,    // 11 //
    &Em10_Move_type0c     // 12 //
};

// Em10_Move_type00: branch routines by Routine_1
static CODE_PTR Em10_br_tbl00[20] =
{
    &Em10_mv00_br,    // 0 //
    &Em10_mv01_br,    // 1 //
    &Em10_mv02_br,    // 2 //
    &Em10_mv03_br,    // 3 //
    &Em10_mv03_br,    // 4 //
    &Em10_mv05_br,    // 5 //
    &Em10_mv05_br,    // 6 //
    &Em10_mv07_br,    // 7 //
    &Em10_mv08_br,    // 8 //
    &Em10_mv09_br,    // 9 //
    &Em10_mv0a_br,    // 10 //
    &Em10_mv0b_br,    // 11 //
    &Em10_mv0c_br,    // 12 //
    &Em10_mv0d_br,    // 13 //
    &Em10_mv0e_br,    // 14 //
    &Em10_mv0f_br,    // 15 //
    &Em10_mv10_br,    // 16 //
    &Em10_mv11_br,    // 17 //
    &Em10_mv12_br,    // 18 //
    &Em10_mv13_br     // 19 //
};

// Em10_Move_type00 and Em10_Move_type02: move routines by Routine_1
static CODE_PTR Em10_mv_tbl00[20] =
{
    &Em10_mv00,    // 0 //
    &Em10_mv01,    // 1 //
    &Em10_mv02,    // 2 //
    &Em10_mv03,    // 3 //
    &Em10_mv03,    // 4 //
    &Em10_mv05,    // 5 //
    &Em10_mv05,    // 6 //
    &Em10_mv07,    // 7 //
    &Em10_mv08,    // 8 //
    &Em10_mv09,    // 9 //
    &Em10_mv0a,    // 10 //
    &Em10_mv0b,    // 11 //
    &Em10_mv0c,    // 12 //
    &Em10_mv0d,    // 13 //
    &Em10_mv0e,    // 14 //
    &Em10_mv0f,    // 15 //
    &Em10_mv10,    // 16 //
    &Em10_mv11,    // 17 //
    &Em10_mv12,    // 18 //
    &Em10_mv13     // 19 //
};

// Em10_Move_type01: branch routines by Routine_1
static CODE_PTR Em10_br_tbl01[16] =
{
    &Em10_mv00_br_type01,    // 0 //
    &Em10_mv01_br_type01,    // 1 //
    &Em10_mv01_br_type01,    // 2 //
    &Em10_mv03_br_type01,    // 3 //
    &Em10_mv03_br_type01,    // 4 //
    &Em10_mv05_br_type01,    // 5 //
    &Em10_mv10_br,           // 6 //
    0,                       // 7 //
    0,                       // 8 //
    0,                       // 9 //
    0,                       // 10 //
    0,                       // 11 //
    0,                       // 12 //
    0,                       // 13 //
    0,                       // 14 //
    &Em10_mv0f_br            // 15 //
};

// Em10_Move_type01 and Em10_Move_type03: move routines by Routine_1
static CODE_PTR Em10_mv_tbl01[16] =
{
    &Em10_mv00_type01,    // 0 //
    &Em10_mv01_type01,    // 1 //
    &Em10_mv01_type01,    // 2 //
    &Em10_mv03_type01,    // 3 //
    &Em10_mv03_type01,    // 4 //
    &Em10_mv05_type01,    // 5 //
    &Em10_mv10,           // 6 //
    0,                    // 7 //
    0,                    // 8 //
    0,                    // 9 //
    0,                    // 10 //
    0,                    // 11 //
    0,                    // 12 //
    0,                    // 13 //
    0,                    // 14 //
    &Em10_mv0f            // 15 //
};

// Em10_Move_type02: branch routines by Routine_1
static CODE_PTR Em10_br_tbl02[20] =
{
    &Em10_mv00_br_type02,    // 0 //
    &Em10_mv01_br,           // 1 //
    &Em10_mv02_br,           // 2 //
    &Em10_mv03_br,           // 3 //
    &Em10_mv03_br,           // 4 //
    &Em10_mv05_br,           // 5 //
    &Em10_mv05_br,           // 6 //
    &Em10_mv07_br,           // 7 //
    &Em10_mv08_br,           // 8 //
    &Em10_mv09_br,           // 9 //
    &Em10_mv0a_br,           // 10 //
    &Em10_mv0b_br,           // 11 //
    &Em10_mv0c_br,           // 12 //
    &Em10_mv0d_br,           // 13 //
    &Em10_mv0e_br,           // 14 //
    &Em10_mv0f_br,           // 15 //
    &Em10_mv10_br,           // 16 //
    &Em10_mv11_br,           // 17 //
    &Em10_mv12_br,           // 18 //
    &Em10_mv13_br            // 19 //
};

// Em10_Move_type03: branch routines by Routine_1
static CODE_PTR Em10_br_tbl03[6] =
{
    &Em10_mv00_br_type01,    // 0 //
    &Em10_mv01_br_type01,    // 1 //
    &Em10_mv01_br_type01,    // 2 //
    &Em10_mv03_br_type01,    // 3 //
    &Em10_mv03_br_type01,    // 4 //
    &Em10_mv05_br_type03     // 5 //
};

// Em10_Move_type04: branch routines by Routine_1
static CODE_PTR Em10_br_tbl04[1] = { &Em10_mv00_br_type04 };

// Em10_Move_type04: move routines by Routine_1
static CODE_PTR Em10_mv_tbl04[1] = { &Em10_mv00_type04 };

// Em10_Move_type05: branch routines by Routine_1
static CODE_PTR Em10_br_tbl05[1] = { &Em10_mv00_br_type04 };

// Em10_Move_type05, 07 and 09: move routines by Routine_1
static CODE_PTR Em10_mv_tbl05[1] = { &Em10_mv00_type04 };

// Em10_Move_type07: branch routines by Routine_1
static CODE_PTR Em10_br_tbl07[1] = { &Em10_mv00_br_type07 };

// Em10_Move_type09: branch routines by Routine_1
static CODE_PTR Em10_br_tbl09[1] = { &Em10_mv00_br_type09 };

// Em10_Move_type0b: branch routines by Routine_1
static CODE_PTR Em10_br_tbl0b[1] = { &Em10_mv0f_br };

// Em10_Move_type0b: move routines by Routine_1
static CODE_PTR Em10_mv_tbl0b[1] = { &Em10_mv0f };

// Em10_Move_type0c: branch routines by Routine_1
static CODE_PTR Em10_br_tbl0c[1] = { &Em10_mv00_br_type0c };

// Em10_Move_type0c: move routines by Routine_1
static CODE_PTR Em10_mv_tbl0c[1] = { &Em10_mv00_type0c };

// steps of the swaying walk, by Turn_no and step; Em10_mv02 keeps the step in unk09F
static EM10_TURN Em10_turn_tbl[2][32] =
{
    {
        { 150, 1 },    // 0 //
        { 20, -1 },    // 1 //
        { 10, 1 },     // 2 //
        { 20, -1 },    // 3 //
        { 10, 1 },     // 4 //
        { 20, -1 },    // 5 //
        { 200, 1 },    // 6 //
        { 20, -1 },    // 7 //
        { 10, 1 },     // 8 //
        { 20, -1 },    // 9 //
        { 10, 1 },     // 10 //
        { 30, -1 },    // 11 //
        { 250, 1 },    // 12 //
        { 20, -1 },    // 13 //
        { 10, 1 },     // 14 //
        { 30, -1 },    // 15 //
        { 40, 1 },     // 16 //
        { 20, -1 },    // 17 //
        { 90, 1 },     // 18 //
        { 20, -1 },    // 19 //
        { 300, 1 },    // 20 //
        { 20, -1 },    // 21 //
        { 10, 1 },     // 22 //
        { 25, -1 },    // 23 //
        { 20, 1 },     // 24 //
        { 30, -1 },    // 25 //
        { 190, 1 },    // 26 //
        { 20, -1 },    // 27 //
        { 10, 1 },     // 28 //
        { 20, -1 },    // 29 //
        { 20, 1 },     // 30 //
        { 15, -1 }     // 31 //
    },  // 0 //
    {
        { 150, 1 },    // 0 //
        { 40, -1 },    // 1 //
        { 160, 1 },    // 2 //
        { 50, -1 },    // 3 //
        { 110, 1 },    // 4 //
        { 40, -1 },    // 5 //
        { 20, 1 },     // 6 //
        { 20, -1 },    // 7 //
        { 130, 1 },    // 8 //
        { 30, -1 },    // 9 //
        { 20, 1 },     // 10 //
        { 30, -1 },    // 11 //
        { 210, 1 },    // 12 //
        { 30, -1 },    // 13 //
        { 20, 1 },     // 14 //
        { 30, -1 },    // 15 //
        { 20, 1 },     // 16 //
        { 30, -1 },    // 17 //
        { 10, 1 },     // 18 //
        { 20, -1 },    // 19 //
        { 200, 1 },    // 20 //
        { 40, -1 },    // 21 //
        { 30, 1 },     // 22 //
        { 25, -1 },    // 23 //
        { 20, 1 },     // 24 //
        { 30, -1 },    // 25 //
        { 190, 1 },    // 26 //
        { 30, -1 },    // 27 //
        { 20, 1 },     // 28 //
        { 10, -1 },    // 29 //
        { 120, 1 },    // 30 //
        { 30, -1 }     // 31 //
    }  // 1 //
};

// Em10_mv02: Turn_no with 5 enemies or more, then with fewer, picked at random. The index runs to
// 31, past the end of either table
static UCHAR Em10_turn_no_tbl00[16] =
{
    0,    // 0 //
    1,    // 1 //
    2,    // 2 //
    1,    // 3 //
    2,    // 4 //
    0,    // 5 //
    2,    // 6 //
    2,    // 7 //
    2,    // 8 //
    2,    // 9 //
    1,    // 10 //
    2,    // 11 //
    2,    // 12 //
    1,    // 13 //
    2,    // 14 //
    1     // 15 //
};

static UCHAR Em10_turn_no_tbl01[16] =
{
    0,    // 0 //
    1,    // 1 //
    0,    // 2 //
    0,    // 3 //
    1,    // 4 //
    0,    // 5 //
    0,    // 6 //
    1,    // 7 //
    2,    // 8 //
    0,    // 9 //
    0,    // 10 //
    0,    // 11 //
    2,    // 12 //
    1,    // 13 //
    0,    // 14 //
    0     // 15 //
};

// Em10_mv11: waits in units of 30 frames, picked at random
static INT Em10_wait_tbl[16] =
{
    12,    // 0 //
    2,     // 1 //
    1,     // 2 //
    6,     // 3 //
    25,    // 4 //
    20,    // 5 //
    8,     // 6 //
    11,    // 7 //
    5,     // 8 //
    10,    // 9 //
    7,     // 10 //
    13,    // 11 //
    15,    // 12 //
    9,     // 13 //
    3,     // 14 //
    1      // 15 //
};

// Em10_mv13: steps of its swaying walk, kept in unk09F
static EM10_TURN Em10_mv13_turn_tbl[16] =
{
    { 200, 1 },     // 0 //
    { 80, -1 },     // 1 //
    { 210, 1 },     // 2 //
    { 100, -1 },    // 3 //
    { 180, 1 },     // 4 //
    { 90, -1 },     // 5 //
    { 150, 1 },     // 6 //
    { 75, -1 },     // 7 //
    { 110, 1 },     // 8 //
    { 100, -1 },    // 9 //
    { 150, 1 },     // 10 //
    { 80, -1 },     // 11 //
    { 130, 1 },     // 12 //
    { 70, -1 },     // 13 //
    { 130, 1 },     // 14 //
    { 90, -1 }      // 15 //
};

// Em10_Damage: damage routines by Routine_1 and Routine_2
static CODE_PTR Em10_dm_tbl[21][8] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 0 //
    { &Em10_dm00, &Em10_dm00, 0, 0, 0, 0, 0, 0 },    // 1 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 2 //
    { &Em10_dm00, &Em10_dm00, 0, 0, 0, 0, 0, 0 },    // 3 //
    { &Em10_dm00, &Em10_dm00, 0, 0, 0, 0, 0, 0 },    // 4 //
    { &Em10_dm02, &Em10_dm02, 0, 0, 0, 0, 0, 0 },    // 5 //
    { &Em10_dm02, &Em10_dm02, 0, 0, 0, 0, 0, 0 },    // 6 //
    { 0, &Em10_dm03, 0, 0, 0, 0, 0, 0 },             // 7 //
    { 0, &Em10_dm03, 0, 0, 0, 0, 0, 0 },             // 8 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 9 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 10 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 11 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 12 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 13 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 14 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 15 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 16 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 17 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 18 //
    { &Em10_dm01, &Em10_dm01, 0, 0, 0, 0, 0, 0 },    // 19 //
    { 0, 0, 0, 0, 0, 0, 0, 0 }                       // 20 //
};

// damage subroutines of Em10_dm00 to Em10_dm03
static CODE_PTR Em10_dm_sub_tbl[21] =
{
    &Em10_dm_sub00,    // 0 //
    &Em10_dm_sub02,    // 1 //
    &Em10_dm_sub02,    // 2 //
    &Em10_dm_sub03,    // 3 //
    &Em10_dm_sub03,    // 4 //
    &Em10_dm_sub03,    // 5 //
    &Em10_dm_sub03,    // 6 //
    &Em10_dm_sub00,    // 7 //
    &Em10_dm_sub00,    // 8 //
    &Em10_dm_sub00,    // 9 //
    &Em10_dm_sub00,    // 10 //
    &Em10_dm_sub00,    // 11 //
    &Em10_dm_sub00,    // 12 //
    &Em10_dm_sub00,    // 13 //
    &Em10_dm_sub00,    // 14 //
    &Em10_dm_sub00,    // 15 //
    &Em10_dm_sub00,    // 16 //
    &Em10_dm_sub01,    // 17 //
    &Em10_dm_sub01,    // 18 //
    &Em10_dm_sub01,    // 19 //
    &Em10_dm_sub01     // 20 //
};

static VECTOR Em10_dm_blood_ofs = { 200, 0, 0 };    // blood offset of the damage routines

// Em10_dm01: motion numbers, picked at random
static UCHAR Em10_dm_motion_tbl[8] =
{
    6,    // 0 //
    8,    // 1 //
    6,    // 2 //
    7,    // 3 //
    6,    // 4 //
    8,    // 5 //
    8,    // 6 //
    7     // 7 //
};

static VECTOR Em10_dm_blood_ofs2 = { 100, -200, 0 };    // second blood offset of the damage routines

// Em10_Die: death routines by Routine_1 and Routine_2
static CODE_PTR Em10_die_tbl[22][8] =
{
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 0 //
    { &Em10_die00, &Em10_die00, 0, 0, &Em10_die03, 0, 0, 0 },                        // 1 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 2 //
    { &Em10_die00, &Em10_die00, 0, 0, &Em10_die03, 0, 0, 0 },                        // 3 //
    { &Em10_die00, &Em10_die00, 0, 0, &Em10_die03, 0, 0, 0 },                        // 4 //
    { &Em10_die00, &Em10_die00, 0, 0, &Em10_die03, 0, 0, 0 },                        // 5 //
    { &Em10_die00, &Em10_die00, 0, 0, &Em10_die03, 0, 0, 0 },                        // 6 //
    { &Em10_die05, &Em10_die01, 0, 0, &Em10_die03, &Em10_die02, 0, 0 },              // 7 //
    { &Em10_die05, &Em10_die04, 0, 0, &Em10_die03, &Em10_die02, &Em10_die00, 0 },    // 8 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 9 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 10 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 11 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 12 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 13 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 14 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 15 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 16 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 17 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 18 //
    { &Em10_die05, &Em10_die00, 0, 0, &Em10_die03, 0, 0, 0 },                        // 19 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 20 //
    { &Em10_die06, 0, 0, 0, 0, 0, 0, 0 }                                             // 21 //
};

static VECTOR Em10_die_blood_ofs = { 200, 0, 0 };     // blood offset of the death routines
static VECTOR Em10_die_blood_ofs2 = { 0, -700, 0 };    // blood offset of Em10_die02 and Em10_die03

// Em10_Scenario: scripted routines by Routine_1
static CODE_PTR Em10_sce_tbl[7] =
{
    0,              // 0 //
    0,              // 1 //
    0,              // 2 //
    0,              // 3 //
    &Em10_sce00,    // 4 //
    &Em10_sce00,    // 5 //
    &Em10_sce01     // 6 //
};

// Pldamege_Em10: by the player's Routine_1
static CODE_PTR Pldamage_Em10_tbl[4] =
{
    &Em10_pldm00,    // 0 //
    &Em10_pldm00,    // 1 //
    &Em10_pldm00,    // 2 //
    &Em10_pldm00     // 3 //
};

// Em10_pldm00: by the player's Routine_1
static CODE_PTR Em10_pldm00_tbl[4] =
{
    &Em10_pldm00_00,    // 0 //
    &Em10_pldm00_01,    // 1 //
    &Em10_pldm00_02,    // 2 //
    &Em10_pldm00_03     // 3 //
};

static VECTOR Em10_pl_zero_ofs = { 0, 0, 0 };    // zero offset given to Esp_call at the player

// Pldie_Em10: by the player's Routine_1
static CODE_PTR Pldie_Em10_tbl[4] =
{
    &Em10_pldie00,    // 0 //
    &Em10_pldie00,    // 1 //
    &Em10_pldie00,    // 2 //
    &Em10_pldie00     // 3 //
};

static VOID Em10(VOID)
{
    SHORT dx;    // x offset to the player
    SHORT dz;    // z offset to the player

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Sc_id & 0x20))
        {
            dx = G.Player.Pos_x - G.pEm->Pos_x;
            dz = G.Player.Pos_z - G.pEm->Pos_z;
            EM10_FREE(G.pEm)->Pl_dist = SquareRoot0(dx * dx + dz * dz);
            if (EM10_FREE(G.pEm)->Bite_timer != 0)
            {
                if (--EM10_FREE(G.pEm)->Bite_timer == 0)
                {
                    G.Room_enemy_flg &= ~EM10_ROOM_BITE;
                }
            }
            Fall_move(-10, 20);
            Root_ck((VECTOR*)&G.Player.Pos_x, EM10_FREE(G.pEm)->Dest_area, EM10_FREE(G.pEm)->Flg & EM10_FLG_ROUTE);
            EM10_FREE(G.pEm)->Flg &= ~EM10_FLG_ROUTE;
            Em10_routine_0[G.pEm->Routine_0]();
            G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            if (EM10_FREE(G.pEm)->Flg & EM10_FLG_SIGHT)
            {
                G.pEm->Neck_flg &= ~(NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH);
            }
            Rot_neck_em();
            Em10_Kubigoro();
            Oba_set_ofs(G.pEm);
            Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
            Oba_ck_em();
            Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, EM10_FREE(G.pEm)->Sca_attr);
            Em_seq_sound();
            Floor_check(G.pEm->Pos_x, G.pEm->Pos_z);
        }
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em10_Init(VOID)
{
    VECTOR ofs0 = { -100, -600, 0 };    // blood offset of two of the first effects
    VECTOR ofs1 = { 0, 100, 0 };        // blood offset of the first effect
    PARTS_W* parts;                     // the head part
    INT no;                             // the set of parts that bleed

    G.pEm->Routine_0 = 1;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Be_flg |= 0x40000000;
    G.pEm->Timer0 = 20;
    G.pEm->pAt_size = Em10_at_size;
    EM10_FREE(G.pEm)->Walk_no = Em10_walk_tbl[Rnd() & 7];
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 14;
    G.pEm->Life = Em_life_tbl[G.pEm->Id - 0x10][Rnd() & 0xF];
    EM10_FREE(G.pEm)->Bite_timer = 0;
    EM10_FREE(G.pEm)->Flg = 0;
    EM10_FREE(G.pEm)->Sca_attr = 4;
    EM10_FREE(G.pEm)->Down_life = (Rnd() & 3) + 4;
    parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
    parts->Free.Neck.Add_dir_y = 96;
    parts->Free.Neck.Add_dir_z = 48;
    parts->Free.Neck.L_rot_y = 912;
    parts->Free.Neck.N_rot_y = 0;
    parts->Free.Neck.N_rot_z = 0;
    parts->Free.Neck.L_rot_z = 312;
    if (!(Rnd() & 3))
    {
        Em10_init_tbl[Rnd() & 7]();
    }
    if (G.Status_flg & 1)
    {
        EM10_FREE(G.pEm)->Flg |= EM10_FLG_LIE;
        no = Rnd() & 1;
        EM10_FREE(G.pEm)->Flg |= no * EM10_FLG_BLOOD_SET;
        EM10_FREE(G.pEm)->Rise_timer = (UCHAR)Rnd() + 600 + (UCHAR)Rnd();
        Esp_call(0x8031800, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][0]].Workm, &ofs1);
        Esp_call(0x8032000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][1]].Workm, &ofs0);
        Esp_call(0x8031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][2]].Workm,
                 &Em10_zero_ofs);
        Esp_call(0x8031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][3]].Workm,
                 &Em10_zero_ofs);
        Esp_call(0x8031500, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][4]].Workm,
                 &Em10_zero_ofs);
        Esp_call(0x8031500, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][5]].Workm, &ofs0);
        Esp_call(0x8031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][6]].Workm,
                 &Em10_zero_ofs);
        Esp_call(0x8031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][7]].Workm,
                 &Em10_zero_ofs);
    }
    Kage_work_set(0, 0, 600, 700, &G.pEm->Kage, 0x808080);
    G.pEm->Move_no = 0;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
    if (G.pEm->Sc_id & EM10_SC_DOWN)
    {
        if ((G.pEm->Sc_id & 0x1F) == 4 || (G.pEm->Sc_id & 0x1F) == 7 || (G.pEm->Sc_id & 0x1F) == 9)
        {
            G.pEm->Move_no = 0xC;
        }
        if ((G.pEm->Sc_id & 0x1F) == 5 || (G.pEm->Sc_id & 0x1F) == 8 || (G.pEm->Sc_id & 0x1F) == 10)
        {
            G.pEm->Move_no = 0xE;
        }
        if ((G.pEm->Sc_id & 0x1F) == 1 || (G.pEm->Sc_id & 0x1F) == 3)
        {
            G.pEm->Move_no = 0xC;
            G.pEm->Routine_1 = 5;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        if ((G.pEm->Sc_id & 0x1F) == 4 || (G.pEm->Sc_id & 0x1F) == 7 || (G.pEm->Sc_id & 0x1F) == 9)
        {
            G.pEm->Move_no = 0x12;
        }
        if ((G.pEm->Sc_id & 0x1F) == 5 || (G.pEm->Sc_id & 0x1F) == 8 || (G.pEm->Sc_id & 0x1F) == 10)
        {
            G.pEm->Move_no = 0x13;
        }
    }
    if ((G.pEm->Sc_id & 0x1F) == 6)
    {
        G.pEm->Move_no = 0x27;
        *(ULONG*)&G.pEm->Routine_0 = 0x20C01;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        G.pEm->Sc_id = 0;
    }
    if ((G.pEm->Sc_id & 0x1F) == 0xB)
    {
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
    }
    if ((G.pEm->Sc_id & 0x1F) == 0xD)
    {
        G.pEm->Move_no = 0x27;
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Sc_id = 0;
    }
    if ((G.pEm->Sc_id & 0x1F) == 0xE)
    {
        G.pEm->Move_no = 0x2A;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        *(ULONG*)&G.pEm->Routine_0 = 0x1201;
        G.pEm->Sc_id = 0;
    }
    Joint_pos_trans(G.pEm);
}

static VOID Em10_Init_type00(VOID)
{
    PARTS_W* parts;    // the zombie's body parts

    parts = G.pEm->pSin_parts_ptr;
    parts[2].Be_flg |= 0x400;
    parts[2].Scale_x = 0x7E8;
    parts[2].Scale_y = 0x1000;
    parts[2].Scale_z = 0x7E8;
    parts[2].Be_flg |= 0x80;
    parts[2].Free.Color.Color1 = 0x80;
    parts[2].Free.Color.Color2 = 0x8080E0;
}

static VOID Em10_Init_type01(VOID)
{
    PARTS_W* parts;    // the zombie's body parts

    parts = G.pEm->pSin_parts_ptr;
    parts[12].Be_flg |= 0x400;
    parts[12].Scale_x = 0x5F4;
    parts[12].Scale_y = 0x1000;
    parts[12].Scale_z = 0x5F4;
    parts[12].Be_flg |= 0x80;
    parts[12].Free.Color.Color1 = 0x80;
    parts[12].Free.Color.Color2 = 0x8080E0;
}

static VOID Em10_Init_type02(VOID)
{
    PARTS_W* parts0;    // the body parts, for the first part
    PARTS_W* parts1;    // the body parts, for the second part

    parts0 = G.pEm->pSin_parts_ptr;
    parts0[8].Be_flg |= 0x400;
    parts0[8].Scale_x = 0x5F4;
    parts0[8].Scale_y = 0x1000;
    parts0[8].Scale_z = 0x5F4;
    parts0[8].Be_flg |= 0x80;
    parts0[8].Free.Color.Color1 = 0x80;
    parts0[8].Free.Color.Color2 = 0x8080E0;
    parts1 = G.pEm->pSin_parts_ptr;
    parts1[9].Be_flg |= 0x400;
    parts1[9].Scale_x = 0x5F4;
    parts1[9].Scale_y = 0x1000;
    parts1[9].Scale_z = 0x5F4;
    parts1[9].Be_flg |= 0x80;
    parts1[9].Free.Color.Color1 = 0x80;
    parts1[9].Free.Color.Color2 = 0x8080E0;
}

static VOID Em10_Init_type03(VOID)
{
    PARTS_W* parts;    // the zombie's body parts

    parts = G.pEm->pSin_parts_ptr;
    parts[5].Be_flg |= 0x400;
    parts[5].Scale_x = 0x7E8;
    parts[5].Scale_y = 0x1000;
    parts[5].Scale_z = 0x7E8;
    parts[5].Be_flg |= 0x80;
    parts[5].Free.Color.Color1 = 0x80;
    parts[5].Free.Color.Color2 = 0x8080E0;
}

static VOID Em10_Init_type04(VOID)
{
    PARTS_W* parts0;    // the body parts, for the first part
    PARTS_W* parts1;    // the body parts, for the second part

    parts0 = G.pEm->pSin_parts_ptr;
    parts0[4].Be_flg |= 0x400;
    parts0[4].Scale_x = 0x7E8;
    parts0[4].Scale_y = 0x1000;
    parts0[4].Scale_z = 0x7E8;
    parts0[4].Be_flg |= 0x80;
    parts0[4].Free.Color.Color1 = 0x80;
    parts0[4].Free.Color.Color2 = 0x8080E0;
    parts1 = G.pEm->pSin_parts_ptr;
    parts1[5].Be_flg |= 0x400;
    parts1[5].Scale_x = 0x5F4;
    parts1[5].Scale_y = 0x1000;
    parts1[5].Scale_z = 0x5F4;
    parts1[5].Be_flg |= 0x80;
    parts1[5].Free.Color.Color1 = 0x80;
    parts1[5].Free.Color.Color2 = 0x8080E0;
}

static VOID Em10_Move(VOID)
{
    UCHAR no;       // the set of parts that bleed; never set here
    UCHAR sight;    // result of the sight check

    if ((EM10_FREE(G.pEm)->Flg & EM10_FLG_LIE) && !(G.pEm->Be_flg & 0x1000))
    {
        EM10_FREE(G.pEm)->Rise_timer--;
        if (EM10_FREE(G.pEm)->Rise_timer == 300)
        {
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][0]].Workm);
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][1]].Workm);
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][2]].Workm);
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][3]].Workm);
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][4]].Workm);
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][5]].Workm);
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][6]].Workm);
            Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][7]].Workm);
        }
        if (EM10_FREE(G.pEm)->Rise_timer == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x1503;
            G.pEm->Move_no = 0xB;
            if (G.pEm->Sc_id & EM10_SC_DOWN)
            {
                G.pEm->Move_no = 0x1F;
            }
            return;
        }
    }
    sight = Sight_ck_pl();
    if (!(sight >> 1))
    {
        EM10_FREE(G.pEm)->Flg &= ~EM10_FLG_SIGHT;
        EM10_FREE(G.pEm)->Flg |= sight << 4;
    }
    if (!(G.pEm->Sc_id & EM10_SC_DOWN))
    {
        G.pEm->Be_flg &= 0x1FFFFFFF;
        G.pEm->Be_flg |= 0x40000000;
    }
    Em_atk_flg_set(3000);
    if (G.pEm->Sc_id & EM10_SC_DOWN)
    {
        G.pEm->Be_flg &= 0xBFFFFFFF;
        Em_atk_flg_set29(5000);
    }
    Em10_move_tbl[G.pEm->Sc_id & 0xF]();
}

static VOID Em10_Move_type00(VOID)
{
    Em10_br_tbl00[G.pEm->Routine_1]();
    Em10_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em10_Move_type01(VOID)
{
    Em10_br_tbl01[G.pEm->Routine_1]();
    Em10_mv_tbl01[G.pEm->Routine_1]();
}

static VOID Em10_Move_type02(VOID)
{
    Em10_br_tbl02[G.pEm->Routine_1]();
    Em10_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em10_Move_type03(VOID)
{
    Em10_br_tbl03[G.pEm->Routine_1]();
    Em10_mv_tbl01[G.pEm->Routine_1]();
}

static VOID Em10_Move_type04(VOID)
{
    Em10_br_tbl04[G.pEm->Routine_1]();
    Em10_mv_tbl04[G.pEm->Routine_1]();
}

static VOID Em10_Move_type05(VOID)
{
    Em10_br_tbl05[G.pEm->Routine_1]();
    Em10_mv_tbl05[G.pEm->Routine_1]();
}

static VOID Em10_Move_type07(VOID)
{
    Em10_br_tbl07[G.pEm->Routine_1]();
    Em10_mv_tbl05[G.pEm->Routine_1]();
}

static VOID Em10_Move_type09(VOID)
{
    Em10_br_tbl09[G.pEm->Routine_1]();
    Em10_mv_tbl05[G.pEm->Routine_1]();
}

static VOID Em10_Move_type0b(VOID)
{
    Em10_br_tbl0b[G.pEm->Routine_1]();
    Em10_mv_tbl0b[G.pEm->Routine_1]();
}

static VOID Em10_Move_type0c(VOID)
{
    Em10_br_tbl0c[G.pEm->Routine_1]();
    Em10_mv_tbl0c[G.pEm->Routine_1]();
}

static VOID Em10_mv00_br(VOID)
{
    SHORT turn0;    // 0 when the player is within the narrow angle
    SHORT turn1;    // 0 when the player is within the wide angle

    turn0 = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x2C8);
    turn1 = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x5F4);
    if (G.pEm->Timer0-- == 0)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
    }
    if (EM10_FREE(G.pEm)->Pl_dist < 2000 && turn0)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x701;
    }
    if (!turn1)
    {
        if (EM10_FREE(G.pEm)->Flg & EM10_FLG_SIGHT)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x201;
            if (EM10_FREE(G.pEm)->Pl_dist > 10000)
            {
                if (!(Rnd() & 7))
                {
                    *(ULONG*)&G.pEm->Routine_0 = 0x801;
                }
            }
        }
    }
}

static VOID Em10_mv00_br_type02(VOID)
{
    SHORT turn;    // 0 when the player is within the angle

    turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x5F4);
    if (!turn)
    {
        if ((EM10_FREE(G.pEm)->Flg & EM10_FLG_SIGHT) && EM10_FREE(G.pEm)->Pl_dist < 4000)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x201;
            if (!(Rnd() & 7))
            {
                *(ULONG*)&G.pEm->Routine_0 = 0x801;
            }
        }
    }
}

static VOID Em10_mv00(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Timer0 = (Rnd() & 0x3F) + 300;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Damage_flg = 0;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
    if (!G.pEm->Hokan_flg)
    {
        Em10_Foot_set(0, 1);
    }
}

static VOID Em10_mv01_br(VOID)
{
    SHORT turn0;    // 0 when the player is within the narrow angle
    SHORT turn1;    // 0 when the player is within the wide angle

    turn0 = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x2C8);
    turn1 = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x5F4);
    if (EM10_FREE(G.pEm)->Pl_dist < 2000 && turn0)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x701;
    }
    if (!turn1)
    {
        if (EM10_FREE(G.pEm)->Flg & EM10_FLG_SIGHT)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x201;
            if (EM10_FREE(G.pEm)->Pl_dist > 10000)
            {
                if (!(Rnd() & 3))
                {
                    *(ULONG*)&G.pEm->Routine_0 = 0x801;
                }
            }
        }
    }
    if (G.pEm->Sce_flg & 0x1000)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x1001;
    }
}

static VOID Em10_mv01(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Timer0 = (Rnd() & 0xFF) + 600;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        EM10_FREE(G.pEm)->Dest_area = Rnd_area();
        G.pEm->Damage_flg = 0;
    }
    EM10_FREE(G.pEm)->Flg |= EM10_FLG_ROUTE;
    if (G.pEm->Timer0-- == 0)
    {
        *(ULONG*)&G.pEm->Routine_0 = 1;
    }
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 8);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
    if (*G.pEm->pNow_seq & 0x2000)
    {
        Em10_Foot_set(0, 1);
    }
    else
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_mv02_br(VOID)
{
    UCHAR sca;    // Sca_info of the zombie

    sca = G.pEm->Sca_info;
    if ((sca & 3) && ((((sca & 0xF0) << 4) - G.pEm->Cdir_y + 0x200) & 0xFFF) < 0x400)
    {
        *(ULONG*)&G.pEm->Routine_0 = (((sca & 1) + 9) << 8) | 1;
        return;
    }
    if (EM10_FREE(G.pEm)->Pl_dist < 2000)
    {
        if (Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x2C8))
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x701;
        }
    }
    if (!G.Player.Damage_flg)
    {
        if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            if (G.Player.nFloor == G.pEm->nFloor)
            {
                *(ULONG*)&G.pEm->Routine_0 = ((Cdir_ck((ENEMY_WORK*)&G.Player) + 3) << 8) | 1;
            }
        }
    }
    if (EM10_FREE(G.pEm)->Pl_dist < 1500)
    {
        if (G.Player.Life < 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0xC01;
        }
    }
    if (G.pEm->Sce_flg & 0x1000)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x1001;
    }
}

static VOID Em10_mv02(VOID)
{
    SHORT turn;    // turn of this frame

    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->unk09E = (Rnd() & 0xF) + 8;
        G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
        G.pEm->Move_cnt = Rnd() & 0x1F;
        G.pEm->Hokan_flg = 0xF;
        if (!(Rnd() & 3))
        {
            Snd_se_enem((Rnd() & 1) ? 4 : 5);
        }
        G.pEm->Sc_id &= ~EM10_SC_DOWN;
        if (G.Enemy_num >= 5)
        {
            EM10_FREE(G.pEm)->Turn_no = Em10_turn_no_tbl00[Rnd() & 0x1F];
        }
        else
        {
            EM10_FREE(G.pEm)->Turn_no = Em10_turn_no_tbl01[Rnd() & 0x1F];
        }
        if (EM10_FREE(G.pEm)->Turn_no == 2)
        {
            G.pEm->Routine_1 = 0x13;
            G.pEm->Routine_2 = 0;
        }
        G.pEm->unk09F = Rnd() & 0x1F;
        G.pEm->Timer0 = Em10_turn_tbl[EM10_FREE(G.pEm)->Turn_no][(SCHAR)G.pEm->unk09F].Time;
    }
    turn = (SCHAR)G.pEm->unk09E * Em10_turn_tbl[EM10_FREE(G.pEm)->Turn_no][(SCHAR)G.pEm->unk09F].Turn;
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, turn);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
    if (G.pEm->Timer0-- == 0)
    {
        if ((SCHAR)++G.pEm->unk09F >= 32)
        {
            G.pEm->unk09F = 0;
        }
        G.pEm->Timer0 = Em10_turn_tbl[EM10_FREE(G.pEm)->Turn_no][(SCHAR)G.pEm->unk09F].Time;
        G.pEm->Cdir_y += turn - (Rnd() & 1) * (turn << 1);
    }
    if (*G.pEm->pNow_seq & 0x2000)
    {
        Em10_Foot_set(0, 1);
    }
    else
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_mv03_br(VOID)
{
}

static VOID Em10_mv03(VOID)
{
    MATRIX m;          // not used
    PARTS_W* sin;      // the zombie's body parts
    PARTS_W* parts;    // the part that bleeds
    ENEMY_WORK* em;    // zombie run into while pushed back
    INT count;         // frames of the bite left

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = (G.pEm->Routine_1 - 3) * 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        Set_base_pos((ENEMY_WORK*)&G.Player);
        G.pEm->Be_flg |= 0x1000;
        G.Player.Be_flg |= 0x1000;
        *(ULONG*)&G.Player.Routine_0 = ((G.pEm->Routine_1 - 3) << 8) | 5;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x800);
        EM10_FREE(G.pEm)->Flg |= EM10_FLG_GRAB;
        Snd_se_enem(4);
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Move_no = (G.pEm->Routine_1 - 3) * 3 + 1;
        G.pEm->Timer0 = 110;
        if (G.Room_enemy_flg & EM10_ROOM_BITE)
        {
            G.pEm->Timer0 = 5;
        }
        G.pEm->Routine_2 = 3;
        G.pEm->unk09E = 100;
        G.Player.Life -= 10;
        // fall through
    case 3:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
        {
            G.Player.Life -= 5;
            sin = G.pEm->pSin_parts_ptr;
            parts = &sin[10];
            if (G.pEm->Id == 0x13 || G.pEm->Id == 0x14)
            {
                parts = &sin[11];
            }
            Esp_call(0x1500, G.pEm->Cdir_y, &parts->Workm, &Em10_zero_ofs);
        }
        G.pEm->Timer0 -= Gacha_ch() * 5 + 1;
        if (G.pEm->Timer0 < 0)
        {
            G.Player.Routine_2 = G.pEm->Routine_2 = 4;
        }
        count = G.pEm->unk09E;
        G.pEm->unk09E = count - 1;
        if (count == 0 || G.Player.Life < 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = ((G.pEm->Routine_1 + 2) << 8) | 1;
        }
        break;
    case 4:
        G.pEm->Move_no = (G.pEm->Routine_1 - 3) * 3 + 2;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        Snd_se_enem(7);
        EM10_FREE(G.pEm)->Bite_timer = 90;
        G.Room_enemy_flg |= EM10_ROOM_BITE;
        EM10_FREE(G.pEm)->Flg &= ~EM10_FLG_GRAB;
        Snd_se_enem(7);
        // fall through
    case 5:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 24)
        {
            G.pEm->Routine_2 = 6;
        }
        if ((G.pEm->At_hit_flg & AT_HIT_FLG_EM) && G.pEm->Move_cnt >= 8)
        {
            em = G.pEm->pAt_hit_em;
            if (em->Life >= 0 && !(em->Sc_id & EM10_SC_DOWN) && !(EM10_FREE(em)->Flg & EM10_FLG_GRAB))
            {
                *(ULONG*)&em->Routine_0 = 0xB01;
            }
        }
        break;
    case 6:
        G.pEm->Move_no = 0x11;
        G.pEm->Routine_2 = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Spd_x = 50;
        G.pEm->unk09F = 1;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.pEm->unk09E = 2;
        // fall through
    case 7:
        G.pEm->unk09F -= Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 1, 0x100);
        if (!*(SCHAR*)&G.pEm->unk09F)
        {
            G.pEm->Routine_2 = 8;
        }
        Add_speedXZ(0x800);
        G.pEm->Spd_x -= (SCHAR)G.pEm->unk09E;
        if (G.pEm->Spd_x < 10)
        {
            G.pEm->Spd_x = 10;
        }
        break;
    case 8:
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Be_flg &= ~0x1000;
        break;
    }
}

static VOID Em10_mv05_br(VOID)
{
}

static VOID Em10_mv05(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = G.pEm->Routine_1 + 4;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        *(ULONG*)&G.Player.Routine_0 = ((G.pEm->Routine_1 - 5) << 8) | 6;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        Snd_se_enem(4);
        // fall through
    case 1:
        if (G.pEm->Move_cnt == 40)
        {
            Snd_se_enem(3);
        }
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        break;
    }
}

static VOID Em10_mv07_br(VOID)
{
    if (!G.Player.Damage_flg)
    {
        if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            if (G.Player.nFloor == G.pEm->nFloor)
            {
                *(ULONG*)&G.pEm->Routine_0 = ((Cdir_ck((ENEMY_WORK*)&G.Player) + 3) << 8) | 1;
            }
        }
    }
}

static VOID Em10_mv07(VOID)
{
    SHORT turn;    // turn needed to face the player

    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        if (!(Rnd() & 3))
        {
            Snd_se_enem((Rnd() & 1) ? 4 : 5);
        }
    }
    turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x80);
    if (!turn)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x80);
        G.pEm->unk09E = (Rnd() & 0x1F) + 8;
        G.pEm->unk09F = (Rnd() & 1) + 1;
    }
    G.pEm->Cdir_y += turn;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
}

static VOID Em10_mv08_br(VOID)
{
    UCHAR sca;    // Sca_info of the zombie

    sca = G.pEm->Sca_info;
    if ((sca & 3) && ((((sca & 0xF0) << 4) - G.pEm->Cdir_y + 0x200) & 0xFFF) < 0x400)
    {
        *(ULONG*)&G.pEm->Routine_0 = (((sca & 1) + 9) << 8) | 1;
        return;
    }
    if (!G.Player.Damage_flg)
    {
        if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            if (G.Player.nFloor == G.pEm->nFloor)
            {
                *(ULONG*)&G.pEm->Routine_0 = ((Cdir_ck((ENEMY_WORK*)&G.Player) + 3) << 8) | 1;
            }
        }
    }
}

static VOID Em10_mv08(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 25;
        G.pEm->Timer0 = (Rnd() & 0x3F) + 150;
        if (!(Rnd() & 3))
        {
            Snd_se_enem((Rnd() & 1) ? 4 : 5);
        }
    }
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x40);
    if (G.pEm->Timer0-- == 0)
    {
        G.pEm->Routine_1 = 2;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (*G.pEm->pNow_seq & 0x2000)
    {
        Em10_Foot_set(0, 1);
    }
    else
    {
        Em10_Foot_set(0, 0);
    }
    Add_speedXZ(0);
}

static VOID Em10_mv09_br(VOID)
{
    if (!(G.pEm->Down_cnt & 0x8000))
    {
        if (G.pEm->Routine_2 < 4)
        {
            G.pEm->Routine_2 = 4;
        }
    }
}

static VOID Em10_mv09(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x17;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Damage_flg = DAMAGE_FLG_BUSY;
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no++;
        G.pEm->Move_cnt = 0;
        // fall through
    case 3:
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no = 0x19;
        G.pEm->Move_cnt = 1;
        G.pEm->Damage_flg = 0;
        Snd_se_enem(0);
        // fall through
    case 1:
    case 5:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 6:
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Damage_flg = 0;
        G.pEm->Neck_flg = 0;
        EM10_FREE(G.pEm)->Down_life = 3;
        G.pEm->Sc_id &= ~EM10_SC_DOWN;
        break;
    }
}

static VOID Em10_mv0a_br(VOID)
{
}

static VOID Em10_mv0a(VOID)
{
    SHORT turn;    // turn toward the side hit

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        turn = Goto01_ck((G.pEm->Sca_info & 0xF0) << 4, 0x10);
        G.pEm->Cdir_y += turn;
        if (!turn)
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 0x16;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 1140;
        G.pEm->Cdir_y = (G.pEm->Sca_info & 0xF0) << 4;
        // fall through
    case 3:
        if (G.pEm->Move_cnt == 70)
        {
            G.pEm->Kage.unk00 = 1140;
            G.pEm->Ground -= 1800;
        }
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
        {
            G.pEm->nFloor++;
            G.pEm->Pos_y -= 1800;
            *(ULONG*)&G.pEm->Routine_0 = 1;
            G.pEm->Kage.unk00 = 0;
            Add_speedXZ(0);
        }
        break;
    }
}

static VOID Em10_mv00_br_type01(VOID)
{
    if (!G.Player.Damage_flg)
    {
        if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            if (G.Player.nFloor == G.pEm->nFloor)
            {
                *(ULONG*)&G.pEm->Routine_0 = ((Cdir_ck((ENEMY_WORK*)&G.Player) + 1) << 8) | 1;
            }
        }
    }
    if (G.pEm->Sce_flg & 0x2000)
    {
        if (!(EM10_FREE(G.pEm)->Flg & EM10_FLG_NO_MV06))
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x601;
        }
    }
}

static VOID Em10_mv00_type01(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = 30;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x1A;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        EM10_FREE(G.pEm)->Sca_attr = 8;
    }
    if (*G.pEm->pNow_seq & 0x10000)
    {
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x10);
    }
    Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
    if (G.pEm->Move_cnt == 35 || G.pEm->Move_cnt == 80)
    {
        Snd_se_enem(2);
    }
    if (!G.pEm->Hokan_flg)
    {
        if (*G.pEm->pNow_seq & 0x2000)
        {
            if (!(EM10_FREE(G.pEm)->Flg & EM10_FLG_HAND1_FREE))
            {
                Em10_Hand_set(0, 1);
            }
        }
        else
        {
            if (!(EM10_FREE(G.pEm)->Flg & EM10_FLG_HAND0_FREE))
            {
                Em10_Hand_set(0, 0);
            }
        }
    }
}

static VOID Em10_mv0b_br(VOID)
{
}

static VOID Em10_mv0b(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Move_no = 0x10;
        G.pEm->Routine_2 = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 300;
        G.pEm->unk09E = 50;
        Snd_se_enem(0);
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
    }
    if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
    }
    Add_speedXZ(0x800);
    G.pEm->Spd_x -= (SCHAR)G.pEm->unk09E;
    if (G.pEm->Spd_x < 10)
    {
        G.pEm->Spd_x = 10;
    }
}

static VOID Em10_mv00_br_type04(VOID)
{
    if (EM10_FREE(G.pEm)->Pl_dist < 4000 && G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Timer0 = Rnd() & 0xF;
        if (!(Rnd() & 3))
        {
            Snd_se_enem(5);
        }
    }
}

static VOID Em10_mv00_br_type07(VOID)
{
}

static VOID Em10_mv00_br_type09(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 2;
        G.pEm->Hokan_flg = 0xF;
        if (!(Rnd() & 3))
        {
            Snd_se_enem(5);
        }
    }
}

static VOID Em10_mv00_type04(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        break;
    case 1:
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Hokan_flg = 0xF;
        }
        break;
    case 2:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 3:
        G.pEm->Sc_id = 0;
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.pEm->Neck_flg = 0;
        break;
    }
}

static VOID Em10_mv01_br_type01(VOID)
{
}

static VOID Em10_mv01_type01(VOID)
{
    VECTOR ofs = { 0, 0, 0 };    // zero offset given to Esp_call for the head
    PARTS_W* sin;                // the zombie's body parts
    PARTS_W* parts;              // the part that bleeds
    INT count;                   // frames of the bite left

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x1B;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        Set_base_pos((ENEMY_WORK*)&G.Player);
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Be_flg |= 0x1000;
        G.Player.Be_flg |= 0x1000;
        *(ULONG*)&G.Player.Routine_0 = ((G.pEm->Routine_1 + 1) << 8) | 5;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x800);
        EM10_FREE(G.pEm)->Flg |= EM10_FLG_GRAB;
        Snd_se_enem(4);
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Move_no = 0x1C;
        G.pEm->Timer0 = 100;
        if (G.Room_enemy_flg & EM10_ROOM_BITE)
        {
            G.pEm->Timer0 = 10;
        }
        G.pEm->Routine_2 = 3;
        G.pEm->unk09E = 90;
        G.Player.Life -= 5;
        // fall through
    case 3:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
        {
            G.Player.Life -= 1;
            sin = G.pEm->pSin_parts_ptr;
            parts = &sin[10];
            if (G.pEm->Id == 0x13 || G.pEm->Id == 0x14)
            {
                parts = &sin[11];
            }
            Esp_call(0x1500, G.pEm->Cdir_y, &parts->Workm, &Em10_zero_ofs);
        }
        G.pEm->Timer0 -= Gacha_ch() * 5 + 1;
        if (G.pEm->Timer0 < 0)
        {
            G.Player.Routine_2 = G.pEm->Routine_2 = 4;
        }
        count = G.pEm->unk09E;
        G.pEm->unk09E = count - 1;
        if (count == 0 || G.Player.Life < 0)
        {
            G.pEm->Routine_1 += 2;
            G.pEm->Routine_2 = 0;
        }
        break;
    case 4:
        G.pEm->Move_no = 0x1D;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        EM10_FREE(G.pEm)->Bite_timer = 90;
        G.Room_enemy_flg |= EM10_ROOM_BITE;
        Snd_se_enem(7);
        // fall through
    case 5:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        if (!(G.Player.Id & 4))
        {
            if (G.pEm->Move_cnt == 25)
            {
                G.pEm->Neck_flg = NECK_FLG_DISABLE;
                parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
                Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &ofs);
                parts->Be_flg |= 0x4A;
                parts->Poly_rgb = 0x6F;
                parts->Free.Bomb.unk00 = 0;
                parts->Free.Bomb.V0_y = 0;
                parts->Free.Bomb.unk04 = 0;
                parts->Free.Bomb.G = 0;
                parts->Free.Bomb.Cnt0 = 0;
                parts->Free.Bomb.unk0A = 0;
                Snd_se_enem(9);
            }
        }
        else
        {
            if (G.pEm->Move_cnt == 25)
            {
                EM10_FREE(G.pEm)->Flg |= EM10_FLG_HEAD_CUT;
                Snd_se_enem(9);
                if (Rnd() & 1)
                {
                    Snd_se_enem(5);
                }
                else
                {
                    Snd_se_enem(8);
                }
            }
        }
        break;
    case 6:
        G.pEm->Be_flg |= 2;
        G.pEm->Life = -1;
        *(USHORT*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em10_Kubigoro(VOID)
{
    MATRIX m;                          // rotation matrix
    SVECTOR spd = { 300, -300, 0 };    // starting speed of the head, in the zombie's frame
    VECTOR pos;                        // position of the head before the step, then an offset
    UCHAR hit;                         // step flag of the floor under the head
    PARTS_W* parts;                    // the head
    SHORT ground;                      // floor height under the head

    if (EM10_FREE(G.pEm)->Flg & (EM10_FLG_HEAD_CUT | EM10_FLG_HEAD_FLY))
    {
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        if (EM10_FREE(G.pEm)->Flg & EM10_FLG_HEAD_CUT)
        {
            G.pEm->Neck_flg = NECK_FLG_DISABLE;
            parts->Be_flg |= 0x40;
            EM10_FREE(G.pEm)->Flg &= ~EM10_FLG_HEAD_CUT;
            EM10_FREE(G.pEm)->Flg |= EM10_FLG_HEAD_FLY;
            m = GsIDMATRIX;
            RotMatrixY(G.pEm->Cdir_y + 0x800, &m);
            ApplyMatrixSV(&m, &spd, (SVECTOR*)&parts->Spd_x);
            parts->Timer1 = 6;
        }
        m = GsIDMATRIX;
        RotMatrixZ(0x80, &m);
        RotMatrixX(0x40, &m);
        CompM(&parts->Workm, &m, &parts->Workm);
        pos = *(VECTOR*)parts->Workm.t;
        parts->Workm.t[0] += parts->Spd_x;
        parts->Workm.t[1] += parts->Spd_y;
        parts->Workm.t[2] += parts->Spd_z;
        ground = Floor_high_ck((VECTOR*)parts->Workm.t, 100, &hit);
        if (hit)
        {
            *(VECTOR*)parts->Workm.t = pos;
            ground = Floor_high_ck((VECTOR*)parts->Workm.t, 100, &hit);
            parts->Spd_x *= -1;
            parts->Spd_z *= -1;
            pos.vx = pos.vy = pos.vz = 0;
            Esp_call(0x1000, G.pEm->Cdir_y, &parts->Workm, &pos);
            Snd_se_enem(1);
        }
        parts->Spd_y += 50;
        if (ground < parts->Workm.t[1])
        {
            parts->Workm.t[1] = ground;
            parts->Spd_x >>= 1;
            parts->Spd_z >>= 1;
            parts->Spd_y = -(parts->Spd_y >> 2);
            pos.vx = pos.vy = pos.vz = 0;
            Esp_call(0x1000, G.pEm->Cdir_y, &parts->Workm, &pos);
            Snd_se_enem(1);
            if (parts->Timer1-- == 0)
            {
                EM10_FREE(G.pEm)->Flg &= ~EM10_FLG_HEAD_FLY;
            }
        }
    }
}

static VOID Em10_mv03_br_type01(VOID)
{
}

static VOID Em10_mv03_type01(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = G.pEm->Routine_1 + 6;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        *(ULONG*)&G.Player.Routine_0 = ((G.pEm->Routine_1 - 1) << 8) | 6;
        // fall through
    case 1:
        if (G.pEm->Move_cnt == 40)
        {
            Snd_se_enem(3);
        }
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        break;
    }
}

static VOID Em10_mv05_br_type01(VOID)
{
    if (!G.Player.Damage_flg)
    {
        if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            if (G.Player.nFloor == G.pEm->nFloor)
            {
                *(ULONG*)&G.pEm->Routine_0 = ((Cdir_ck((ENEMY_WORK*)&G.Player) + 1) << 8) | 1;
            }
        }
    }
    if (EM10_FREE(G.pEm)->Pl_dist < 3000)
    {
        if (!Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            *(ULONG*)&G.pEm->Routine_0 = 1;
        }
    }
}

static VOID Em10_mv05_br_type03(VOID)
{
    if (!G.Player.Damage_flg)
    {
        if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            if (G.Player.nFloor == G.pEm->nFloor)
            {
                *(ULONG*)&G.pEm->Routine_0 = ((Cdir_ck((ENEMY_WORK*)&G.Player) + 1) << 8) | 1;
            }
        }
    }
}

static VOID Em10_mv05_type01(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0xC;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    EM10_FREE(G.pEm)->Flg &= ~EM10_FLG_SIGHT;
    Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
}

static VOID Em10_mv0c_br(VOID)
{
    if (EM10_FREE(G.pEm)->Pl_dist < 3000)
    {
        if (G.Player.Life >= 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0xD01;
        }
    }
}

static VOID Em10_mv0c(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x29;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x20);
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 1, 0x200);
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = (Rnd() & 1) + 0x27;
        // fall through
    case 3:
        EM10_FREE(G.pEm)->Flg &= ~EM10_FLG_SIGHT;
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    }
}

static VOID Em10_mv0d_br(VOID)
{
}

static VOID Em10_mv0d(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x29;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        if (!(Rnd() & 3))
        {
            Snd_se_enem(5);
        }
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        break;
    }
}

static VOID Em10_mv00_br_type0c(VOID)
{
}

static VOID Em10_mv00_type0c(VOID)
{
    VECTOR ofs = { 0, 0, 0 };    // zero offset given to Esp_call
    PARTS_W* parts0;             // the body parts, for the first part
    PARTS_W* parts1;             // the body parts, for the second part

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x18;
        G.pEm->Move_cnt = 0;
        G.pEm->Timer0 = 0;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        // fall through
    case 1:
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        G.pEm->Pos_y += G.pEm->Timer0;
        G.pEm->Timer0 += 30;
        if (G.pEm->Pos_y > G.pEm->Ground - 200)
        {
            G.pEm->Pos_y = G.pEm->Ground;
            G.pEm->Routine_2 = 2;
            if (Rnd() & 1)
            {
                G.pEm->Routine_2 = 5;
            }
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 0x19;
        G.pEm->Move_cnt = 1;
        Snd_se_enem(0);
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Sc_id = 0;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    case 5:
        G.pEm->Routine_2 = 6;
        G.pEm->Move_no = 0x1F;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 4;
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[2]);
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[3]);
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[5]);
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[6]);
        Esp_call(0x5002000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[1].Workm, &ofs);
        parts0 = G.pEm->pSin_parts_ptr;
        parts0[1].Free.Color.Color1 = 0x80;
        parts0[1].Free.Color.Color2 = 0x20;
        parts0[1].Be_flg |= 0x80;
        if (Rnd() & 1)
        {
            parts0[1].Scale_x = 0x5F4;
            parts0[1].Scale_y = 0xC18;
            parts0[1].Scale_z = 0x5F4;
            parts0[1].Be_flg |= 0x400;
        }
        parts1 = G.pEm->pSin_parts_ptr;
        parts1[4].Free.Color.Color1 = 0x80;
        parts1[4].Free.Color.Color2 = 0x20;
        parts1[4].Be_flg |= 0x80;
        if (Rnd() & 1)
        {
            parts1[4].Scale_x = 0x5F4;
            parts1[4].Scale_y = 0xC18;
            parts1[4].Scale_z = 0x5F4;
            parts1[4].Be_flg |= 0x400;
        }
        // fall through
    case 6:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 7:
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.pEm->Sc_id = EM10_SC_DOWN | 1;
        *(ULONG*)&G.pEm->Routine_0 = 1;
        EM10_FREE(G.pEm)->Flg |= EM10_FLG_NO_MV06;
        break;
    }
}

static VOID Em10_mv10_br(VOID)
{
}

static VOID Em10_mv10(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Move_no = 0x12;
        G.pEm->Move_cnt = Rnd() & 3;
        G.pEm->Routine_2 = 1;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->unk09F = 0;
        if (!(G.pEm->Sc_id & EM10_SC_DOWN))
        {
            G.pEm->unk09F = 1;
        }
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr,
                                       (SCHAR)G.pEm->unk09F, 0x100);
        break;
    case 2:
        G.pEm->Sc_id = 0;
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        EM10_FREE(G.pEm)->Sca_attr = 4;
        if (*(SCHAR*)&G.pEm->unk09F)
        {
            G.pEm->Sc_id = EM10_SC_DOWN | 1;
            *(ULONG*)&G.pEm->Routine_0 = 1;
            EM10_FREE(G.pEm)->Sca_attr = 8;
        }
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em10_mv11_br(VOID)
{
}

static VOID Em10_mv11(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Move_no = 0xB;
        G.pEm->Move_cnt = 0;
        G.pEm->Routine_2 = 1;
        G.pEm->Hokan_flg = 0xF;
        if (!(Rnd() & 3))
        {
            Snd_se_enem((Rnd() & 1) ? 5 : 8);
        }
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        EM10_FREE(G.pEm)->Down_life = 0x80;
        G.pEm->Sc_id |= EM10_SC_DOWN;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        Em10_Foot_set(0, 0);
        break;
    case 2:
        G.pEm->Sc_id |= EM10_SC_DOWN;
        G.pEm->Routine_2 = 3;
        G.pEm->Timer0 = Em10_wait_tbl[Rnd() & 0xF] * 30;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        // fall through
    case 3:
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 4;
        }
        break;
    case 4:
        G.pEm->Move_no = 0x12;
        G.pEm->Move_cnt = 0;
        G.pEm->Routine_2 = 5;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Neck_flg = 0;
        if (!(Rnd() & 7))
        {
            Snd_se_enem((Rnd() & 1) ? 5 : 8);
        }
        // fall through
    case 5:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 6:
        G.pEm->Sc_id &= ~EM10_SC_DOWN;
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        EM10_FREE(G.pEm)->Down_life = (Rnd() & 3) + 4;
        break;
    }
}

static VOID Em10_mv12_br(VOID)
{
    if ((G.pEm->Sc_id & 0x1F) == 0xF && G.pEm->Routine_2 == 1)
    {
        G.pEm->Routine_2 = 2;
    }
    if (EM10_FREE(G.pEm)->Pl_dist < 3000 && G.Player.Life >= 0)
    {
        if (G.pEm->Routine_2 == 1)
        {
            G.pEm->Routine_2 = 2;
        }
    }
}

static VOID Em10_mv12(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        G.pEm->Routine_2 = 1;
        break;
    case 1:
        break;
    case 2:
        G.pEm->Move_no = 0x2A;
        G.pEm->Move_cnt = 0;
        G.pEm->Routine_2 = 3;
        G.pEm->Hokan_flg = 0;
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        *(ULONG*)&G.pEm->Routine_0 = 0xD01;
        G.pEm->Neck_flg = 0;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em10_mv13_br(VOID)
{
    UCHAR sca;    // Sca_info of the zombie

    sca = G.pEm->Sca_info;
    if ((sca & 3) && ((((sca & 0xF0) << 4) - G.pEm->Cdir_y + 0x200) & 0xFFF) < 0x400)
    {
        *(ULONG*)&G.pEm->Routine_0 = (((sca & 1) + 9) << 8) | 1;
        return;
    }
    if (EM10_FREE(G.pEm)->Pl_dist < 2000)
    {
        if (Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x2C8))
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x701;
        }
    }
    if (!G.Player.Damage_flg)
    {
        if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            if (G.Player.nFloor == G.pEm->nFloor)
            {
                *(ULONG*)&G.pEm->Routine_0 = ((Cdir_ck((ENEMY_WORK*)&G.Player) + 3) << 8) | 1;
            }
        }
    }
    if (EM10_FREE(G.pEm)->Pl_dist < 1500)
    {
        if (G.Player.Life < 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0xC01;
        }
    }
    if (G.pEm->Sce_flg & 0x1000)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x1001;
    }
}

static VOID Em10_mv13(VOID)
{
    SHORT turn;    // turn of this frame

    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->unk09E = (Rnd() & 7) + 8;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = Rnd() & 0x1F;
        G.pEm->Hokan_flg = 0xF;
        if (!(Rnd() & 3))
        {
            Snd_se_enem((Rnd() & 1) ? 4 : 5);
        }
        G.pEm->unk09F = Rnd() & 0xF;
        G.pEm->Timer0 = Em10_mv13_turn_tbl[(SCHAR)G.pEm->unk09F].Time;
    }
    turn = (SCHAR)G.pEm->unk09E * Em10_mv13_turn_tbl[(SCHAR)G.pEm->unk09F].Turn;
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, turn);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
    if (G.pEm->Timer0-- == 0)
    {
        if ((SCHAR)++G.pEm->unk09F >= 16)
        {
            G.pEm->unk09F = 0;
        }
        G.pEm->Timer0 = Em10_mv13_turn_tbl[(SCHAR)G.pEm->unk09F].Time;
        G.pEm->Cdir_y += turn - (Rnd() & 1) * (turn << 1);
    }
    if (*G.pEm->pNow_seq & 0x2000)
    {
        Em10_Foot_set(0, 1);
    }
    else
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_dm_sub00(VOID)
{
}

static VOID Em10_dm_sub01(VOID)
{
    EM10_FREE(G.pEm)->Down_life -= 1;
}

static VOID Em10_dm_sub02(VOID)
{
    EM10_FREE(G.pEm)->Down_life -= 2;
}

static VOID Em10_dm_sub03(VOID)
{
    EM10_FREE(G.pEm)->Down_life -= 3;
}

static VOID Em10_Damage(VOID)
{
    if (G.pEm->Sc_id & EM10_SC_DOWN)
    {
        if (G.pEm->Routine_1 != 18 && G.pEm->Routine_1 != 19)
        {
            Em10_dm_down00();
        }
        else
        {
            Em10_dm_down01();
        }
    }
    else
    {
        Em10_dm_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
        if (EM10_FREE(G.pEm)->Down_life < 0 && !(G.pEm->Sc_id & EM10_SC_DOWN))
        {
            G.pEm->Routine_0 = 1;
            G.pEm->Routine_1 = 0x11;
            G.pEm->Routine_2 = 0;
        }
    }
}

static VOID Em10_dm00(VOID)
{
    PARTS_W* parts;    // the part swung by the hit
    INT count;         // frames left of the swing

    parts = &G.pEm->pSin_parts_ptr[7];
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->unk09E = 2;
        G.pEm->Timer0 = 0;
        G.pEm->Spd_x = 20;
        G.pEm->Hokan_flg = 0;
        G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
        if (G.pEm->Routine_2 == 1)
        {
            parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
            Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_dm_blood_ofs);
        }
        if (G.pEm->Routine_2 == 0)
        {
            parts = &G.pEm->pSin_parts_ptr[2];
            Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_dm_blood_ofs);
        }
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_enem(6);
        Em10_dm_sub_tbl[G.pEm->Routine_1]();
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        parts->Cdir.vz += G.pEm->Timer0;
        G.pEm->Timer0 -= 0x80;
        RotMatrix(&parts->Cdir, &parts->M);
        count = G.pEm->unk09E;
        G.pEm->unk09E = count - 1;
        if (count == 0)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        G.pEm->unk09E = 2;
        // fall through
    case 3:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        parts->Cdir.vz += G.pEm->Timer0;
        G.pEm->Timer0 += 0x80;
        RotMatrix(&parts->Cdir, &parts->M);
        count = G.pEm->unk09E;
        G.pEm->unk09E = count - 1;
        if (count == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x10201;
            G.pEm->unk09E = (Rnd() & 0x1F) + 8;
            G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
            G.pEm->Hokan_flg = 7;
            if (G.Enemy_num >= 5)
            {
                EM10_FREE(G.pEm)->Turn_no = Em10_turn_no_tbl00[Rnd() & 0x1F];
            }
            else
            {
                EM10_FREE(G.pEm)->Turn_no = Em10_turn_no_tbl01[Rnd() & 0x1F];
            }
            if (EM10_FREE(G.pEm)->Turn_no == 2)
            {
                G.pEm->Routine_1 = 0x13;
                G.pEm->Routine_2 = 0;
            }
            G.pEm->unk09F = Rnd() & 0x1F;
            G.pEm->Timer0 = Em10_turn_tbl[EM10_FREE(G.pEm)->Turn_no][(SCHAR)G.pEm->unk09F].Time;
            G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
            if (!(Rnd() & 0xF))
            {
                Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
                *(ULONG*)&G.pEm->Routine_0 = 0x801;
            }
            if (Cdir_ck((ENEMY_WORK*)&G.Player))
            {
                *(ULONG*)&G.pEm->Routine_0 = 0x701;
                Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
            }
        }
        break;
    }
    Add_speedXZ(0);
}

static VOID Em10_dm01(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = Em10_dm_motion_tbl[Rnd() & 7];
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 10;
        if (G.pEm->Routine_2 == 1)
        {
            Esp_call(0x1500, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[7].Workm, &Em10_dm_blood_ofs2);
        }
        if (G.pEm->Routine_2 == 0)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em10_dm_blood_ofs);
        }
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        if (!(Rnd() & 7))
        {
            Snd_se_enem(6);
        }
        Em10_dm_sub_tbl[G.pEm->Routine_1]();
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        if (!(Rnd() & 7))
        {
            G.pEm->Routine_1 = 8;
        }
        if (Cdir_ck((ENEMY_WORK*)&G.Player))
        {
            G.pEm->Routine_1 = 7;
        }
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
    Em10_Foot_set(0, 0);
    Add_speedXZ(0x800);
}

static VOID Em10_dm02(VOID)
{
    PARTS_W* parts;    // the head

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 6;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        if (G.pEm->Routine_2 == 1)
        {
            parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
            Esp_call(0x1000, G.pEm->Cdir_y, &parts->Workm, &Em10_dm_blood_ofs);
        }
        if (G.pEm->Routine_2 == 0)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em10_dm_blood_ofs);
        }
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_enem(6);
        Em10_dm_sub_tbl[G.pEm->Routine_1]();
        // fall through
    case 1:
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_3 = 2;
            G.pEm->Move_no = 7;
            G.pEm->Hokan_flg = 7;
            if (G.pEm->Routine_2 == 1)
            {
                parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
                Esp_call(0x1000, G.pEm->Cdir_y, &parts->Workm, &Em10_dm_blood_ofs);
            }
            if (G.pEm->Routine_2 == 0)
            {
                Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em10_dm_blood_ofs);
            }
        }
        break;
    case 2:
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_3 = 3;
            G.pEm->Move_no = 8;
            G.pEm->Hokan_flg = 7;
            if (G.pEm->Routine_2 == 1)
            {
                parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
                Esp_call(0x1000, G.pEm->Cdir_y, &parts->Workm, &Em10_dm_blood_ofs);
            }
            if (G.pEm->Routine_2 == 0)
            {
                Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em10_dm_blood_ofs);
            }
        }
        break;
    case 3:
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200))
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x201;
            G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
            if (!(Rnd() & 7))
            {
                G.pEm->Routine_1 = 8;
            }
            if (Cdir_ck((ENEMY_WORK*)&G.Player))
            {
                G.pEm->Routine_1 = 7;
            }
        }
        break;
    }
    Em10_Foot_set(0, 0);
}

static VOID Em10_dm03(VOID)
{
    PARTS_W* parts;    // the part that bleeds

    if (G.pEm->Routine_3 == 0)
    {
        G.pEm->Routine_3 = 1;
        G.pEm->unk09F = G.pEm->Damage_flg >> 7;
        G.pEm->Move_no = *(SCHAR*)&G.pEm->unk09F * -1 + 0x10;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 3;
        G.pEm->Spd_x = 100;
        G.pEm->unk09E = 12;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        parts = G.pEm->pSin_parts_ptr;
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_dm_blood_ofs);
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_dm_blood_ofs);
        if (!(Rnd() & 1))
        {
            Snd_se_enem(6);
        }
    }
    if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x400))
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        if (!(Rnd() & 1))
        {
            G.pEm->Routine_1 = 8;
        }
        if (Cdir_ck((ENEMY_WORK*)&G.Player))
        {
            G.pEm->Routine_1 = 7;
        }
    }
    Add_speedXZ(0x800 - ((SCHAR)G.pEm->unk09F << 11));
    G.pEm->Spd_x -= (SCHAR)G.pEm->unk09E;
    G.pEm->unk09E--;
    if (*(SCHAR*)&G.pEm->unk09E < 0)
    {
        G.pEm->unk09E = 0;
    }
}

static VOID Em10_dm_down00(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 0x1E;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 3;
        Esp_call(0x1500, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[7].Workm, &Em10_dm_blood_ofs2);
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_enem(6);
        if (EM10_FREE(G.pEm)->Down_life == 0x80)
        {
            G.pEm->Routine_0 = 1;
            G.pEm->Routine_1 = 0x11;
            G.pEm->Routine_2 = 4;
        }
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x400);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 1;
        if ((G.pEm->Sc_id & 0x1F) == 3)
        {
            G.pEm->Routine_1 = 5;
        }
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em10_dm_down01(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = (Rnd() & 1) + 0x25;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 4;
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[0].Workm, &Em10_dm_blood_ofs2);
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        if (!(Rnd() & 7))
        {
            Snd_se_enem(6);
        }
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 1;
        if ((G.pEm->Sc_id & 0x1F) == 3)
        {
            G.pEm->Routine_1 = 5;
        }
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em10_Die(VOID)
{
    if (G.pEm->Sc_id & EM10_SC_DOWN)
    {
        Em10_die_down();
    }
    else
    {
        Em10_die_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
    }
}

static VOID Em10_die00(VOID)
{
    PARTS_W* parts;    // the part that bleeds

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = (G.pEm->Damage_flg >> 7) * -2 + 0xD;
        G.pEm->Move_cnt = Rnd() & 3;
        G.pEm->Hokan_flg = 0xF;
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        if (G.pEm->Routine_2 == 1)
        {
            parts = G.pEm->pSin_parts_ptr;
            Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        }
        if (G.pEm->Routine_2 == 0)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em10_die_blood_ofs);
        }
        if (Rnd() & 1)
        {
            Snd_se_enem(5);
        }
        else
        {
            Snd_se_enem(8);
        }
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        if (G.SaveData.Stage_no < 3)
        {
            Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        }
        else
        {
            Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        }
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 2:
        if (!(Rnd() & 7))
        {
            *(USHORT*)&G.pEm->Routine_2 = 4;
            return;
        }
        G.pEm->Be_flg |= 2;
        *(USHORT*)&G.pEm->Routine_0 = 7;
        break;
    }
    if (!G.pEm->Hokan_flg)
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_die01(VOID)
{
    PARTS_W* parts;    // the head
    PARTS_W* torso;    // the body parts, for the colour change

    switch (G.pEm->Routine_3)
    {
    case 0:
        if (!(Rnd() & 1))
        {
            G.pEm->Routine_2 = 5;
            return;
        }
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = (G.pEm->Damage_flg >> 7) * -2 + 0xD;
        G.pEm->Move_cnt = Rnd() & 3;
        G.pEm->Hokan_flg = 0xF;
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        Esp_call(0x5002800, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        parts->Be_flg |= 0x4A;
        parts->Poly_rgb = 0x8F;
        parts->Free.Bomb.unk00 = 0;
        parts->Free.Bomb.V0_y = -50;
        parts->Free.Bomb.unk04 = 0;
        parts->Free.Bomb.G = 3;
        parts->Free.Bomb.Cnt0 = 0;
        parts->Free.Bomb.unk0A = 0;
        Snd_se_enem(9);
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        torso = G.pEm->pSin_parts_ptr;
        torso[7].Free.Color.Color1 = 0x80;
        torso[7].Free.Color.Color2 = 0x20;
        torso[7].Be_flg |= 0x80;
        if (G.SaveData.Stage_no < 3)
        {
            Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        }
        else
        {
            Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        }
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 2:
        if (!(Rnd() & 7))
        {
            *(USHORT*)&G.pEm->Routine_2 = 4;
            return;
        }
        G.pEm->Be_flg |= 2;
        *(USHORT*)&G.pEm->Routine_0 = 7;
        break;
    }
    if (!G.pEm->Hokan_flg)
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_die02(VOID)
{
    PARTS_W* parts;    // the head
    PARTS_W* torso;    // the body parts, for the colour change
    INT count;         // frames left of the walk

    if (G.pEm->Routine_3 == 0)
    {
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_3 = 1;
        G.pEm->unk09E = 40;
        G.pEm->unk09F = (Rnd() & 0x3F) + 60;
        G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
        G.pEm->Move_cnt = Rnd() & 3;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = 4;
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        Esp_call(0x5002800, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        parts->Be_flg |= 0x4A;
        parts->Poly_rgb = 0x8F;
        parts->Free.Bomb.unk00 = 0;
        parts->Free.Bomb.V0_y = -50;
        parts->Free.Bomb.unk04 = 0;
        parts->Free.Bomb.G = 3;
        parts->Free.Bomb.Cnt0 = 0;
        parts->Free.Bomb.unk0A = 0;
        Snd_se_enem(9);
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        torso = G.pEm->pSin_parts_ptr;
        torso[7].Free.Color.Color1 = 0x80;
        torso[7].Free.Color.Color2 = 0x20;
        torso[7].Be_flg |= 0x80;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
        if (G.SaveData.Stage_no < 3)
        {
            Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        }
        else
        {
            Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        }
    }
    if (G.pEm->Damage_flg & DAMAGE_FLG_REHIT)
    {
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[7].Workm, &Em10_die_blood_ofs2);
        G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->unk09F = 0;
        }
    }
    Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    count = G.pEm->unk09F;
    G.pEm->unk09F = count - 1;
    if (count == 0)
    {
        *(USHORT*)&G.pEm->Routine_2 = 0x101;
        G.pEm->Move_no = 0xB;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
    }
    if (*G.pEm->pNow_seq & 0x2000)
    {
        Em10_Foot_set(0, 1);
    }
    else
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_die03(VOID)
{
    ENEMY_WORK* em;    // the zombie, while the player's motion is stepped
    INT count;         // hits left before the zombie falls

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Timer0 = (Rnd() & 0x7F) + 60;
        G.pEm->Routine_3 = 1;
        if (G.SaveData.Stage_no < 3)
        {
            Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        }
        else
        {
            Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        }
        // fall through
    case 1:
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        if (G.pEm->Move_no == 0xD)
        {
            G.pEm->Move_no = 0x13;
        }
        else
        {
            G.pEm->Move_no = 0x12;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
        G.pEm->Hokan_flg = 7;
        G.pEm->Routine_3 = 5;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
        G.pEm->Timer0 = (Rnd() & 7) + 2;
        G.pEm->unk09E = 4;
        // fall through
    case 5:
        if (G.pEm->Damage_flg & DAMAGE_FLG_REHIT)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[7].Workm, &Em10_die_blood_ofs2);
            G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
            count = G.pEm->unk09E;
            G.pEm->unk09E = count - 1;
            if (count == 0)
            {
                G.pEm->Routine_3 = 6;
                break;
            }
        }
        if (!G.Player.Damage_flg)
        {
            if (EM10_FREE(G.pEm)->Pl_dist < 1200 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
            {
                if (G.Player.nFloor == G.pEm->nFloor)
                {
                    G.pEm->unk09F = Cdir_ck((ENEMY_WORK*)&G.Player);
                    G.pEm->Routine_3 = 9;
                }
            }
        }
        G.pEm->Timer0 -= Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Timer0 == 0)
        {
            G.pEm->Routine_3 = 6;
        }
        Goto00((VECTOR*)&G.Player.Pos_x, 0x20);
        if (*G.pEm->pNow_seq & 0x2000)
        {
            Em10_Foot_set(0, 1);
        }
        else
        {
            Em10_Foot_set(0, 0);
        }
        break;
    case 6:
        G.pEm->Move_no = 0xB;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Routine_3 = 7;
        G.pEm->Move_cnt = 0;
        // fall through
    case 7:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        Em10_Foot_set(0, 1);
        break;
    case 8:
        G.pEm->Be_flg |= 2;
        *(USHORT*)&G.pEm->Routine_0 = 7;
        break;
    case 9:
        G.pEm->Routine_3 = 10;
        G.pEm->Move_no = (SCHAR)G.pEm->unk09F * 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        Set_base_pos((ENEMY_WORK*)&G.Player);
        G.pEm->Be_flg |= 0x1000;
        G.Player.Be_flg |= 0x1000;
        G.pEm->Be_flg |= 2;
        *(ULONG*)&G.Player.Routine_0 = ((SCHAR)G.pEm->unk09F << 8) | 5;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x800);
        // fall through
    case 10:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr);
        // fall through
    case 3:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 11:
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.pEm->Be_flg &= ~0x1000;
        G.Player.Be_flg &= ~0x1000;
        *(ULONG*)&G.Player.Routine_0 = 0x101;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.pEm->Routine_3 = 6;
        if (!*(SCHAR*)&G.pEm->unk09F)
        {
            G.Player.Cdir_y += 0x800;
        }
        em = G.pEm;
        G.pEm = (ENEMY_WORK*)&G.Player;
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        G.pEm = em;
        break;
    }
}

static VOID Em10_die_down(VOID)
{
    PARTS_W* parts;    // the part that bleeds

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 0x1F;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        parts = G.pEm->pSin_parts_ptr;
        Esp_call(0x2500, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        if (G.SaveData.Stage_no < 3)
        {
            Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        }
        else
        {
            Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        }
        // fall through
    case 1:
        if (G.pEm->Move_cnt == 7)
        {
            Snd_se_enem((Rnd() & 1) ? 5 : 8);
        }
        if (G.pEm->Move_cnt == 35)
        {
            parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
            Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        }
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 2:
        G.pEm->Be_flg |= 2;
        *(USHORT*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em10_die04(VOID)
{
    VECTOR v = { 0, 0, 0 };    // direction from the player to the zombie
    VECTOR pos;                // position of the zombie while the upper body is checked for collision
    VECTOR unused;             // not used
    MATRIX m;                  // turn of the upper body about z
    PARTS_W* torso;            // the body parts, for the colour change
    PARTS_W* sin;              // the body parts, while a part is blown off
    PARTS_W* trunk;            // the body parts, while the zombie is cut in two
    PARTS_W* upper;            // the body parts, while the upper body flies
    PARTS_W* legs;             // the body parts, when the upper body has landed
    PARTS_W* parts;            // one of the parts

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = (G.pEm->Damage_flg >> 7) * -2 + 0xD;
        G.pEm->Move_cnt = Rnd() & 3;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        if (!(G.pEm->Damage_flg & DAMAGE_FLG_HEAVY))
        {
            *(USHORT*)&G.pEm->Routine_2 = 6;
            break;
        }
        torso = G.pEm->pSin_parts_ptr;
        torso[7].Free.Color.Color1 = 0x80;
        torso[7].Free.Color.Color2 = 0x20;
        torso[7].Be_flg |= 0x80;
        parts = G.pEm->pSin_parts_ptr;
        parts->Free.Color.Color1 = 0x80;
        parts->Free.Color.Color2 = 0x20;
        parts->Be_flg |= 0x80;
        if ((Rnd() & 1) && G.pEm->Id != 0x13)
        {
            parts->Scale_x = 0x5F4;
            parts->Scale_y = 0x1000;
            parts->Scale_z = 0x5F4;
            parts->Be_flg |= 0x400;
        }
        Esp_call(0x2800, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        Snd_se_enem(9);
        if (Rnd() & 1)
        {
            G.pEm->Routine_3 = 3;
            Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]]);
            sin = G.pEm->pSin_parts_ptr;
            parts = &sin[8];
            if (Rnd() & 1)
            {
                sin[8].Scale_x = 0x5F4;
                sin[8].Scale_y = 0xC18;
                sin[8].Scale_z = 0x5F4;
                sin[8].Be_flg |= 0x400;
                Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[9]);
            }
            else
            {
                Em10_Bomb_parts(parts);
                G.pEm->pSin_parts_ptr[9].Be_flg = 0;
            }
            G.pEm->pSin_parts_ptr[10].Be_flg = 0;
            sin = G.pEm->pSin_parts_ptr;
            parts = &sin[11];
            if (Rnd() & 1)
            {
                sin[11].Scale_x = 0x5F4;
                sin[11].Scale_y = 0xC18;
                sin[11].Scale_z = 0x5F4;
                sin[11].Be_flg |= 0x400;
                Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[12]);
            }
            else
            {
                Em10_Bomb_parts(parts);
                G.pEm->pSin_parts_ptr[12].Be_flg = 0;
            }
            G.pEm->pSin_parts_ptr[13].Be_flg = 0;
            G.pEm->Spd_x = 200;
            if (G.SaveData.Stage_no < 3)
            {
                Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
            }
            else
            {
                Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
            }
            break;
        }
        if (!(Rnd() & 3))
        {
            Snd_se_enem(!(Rnd() & 1) ? 8 : 6);
        }
        trunk = G.pEm->pSin_parts_ptr;
        trunk[7].Be_flg |= 0x40;
        v.vx = G.pEm->Pos_x - G.Player.Pos_x;
        v.vy = 0;
        v.vz = G.pEm->Pos_z - G.Player.Pos_z;
        VectorNormalS(&v, (SVECTOR*)&trunk[7].Spd_x);
        trunk[7].Spd_y = 80;
        trunk[7].Timer1 = 3;
        trunk[7].unk76 = 10;
        trunk[7].unk82 = 8;
        trunk[7].Spd_x >>= 3;
        trunk[7].Spd_z >>= 3;
        Esp_call(0x2800, G.pEm->Cdir_y, &trunk[7].Workm, &Em10_die_blood_ofs);
        Esp_call(0x5002800, G.pEm->Cdir_y, &trunk[7].Workm, &Em10_die_blood_ofs);
        parts = &G.pEm->pSin_parts_ptr[Em10_head_parts_tbl[G.pEm->Id - 0x10]];
        Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
        // fall through
    case 1:
        upper = G.pEm->pSin_parts_ptr;
        upper[7].Workm.t[0] += upper[7].Spd_x;
        upper[7].Workm.t[2] += upper[7].Spd_z;
        pos = *(VECTOR*)&G.pEm->Pos_x;
        *(VECTOR*)&G.pEm->Pos_x = *(VECTOR*)upper[7].Workm.t;
        parts = &upper[7];
        Oba_set_ofs(G.pEm);
        Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
        Oba_ck_em();
        Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
        *(VECTOR*)upper[7].Workm.t = *(VECTOR*)&G.pEm->Pos_x;
        *(VECTOR*)&G.pEm->Pos_x = pos;
        upper[7].Spd_x >>= 1;
        upper[7].Spd_z >>= 1;
        if (upper[7].Timer1 < 4)
        {
            if (upper[7].Timer1 == 0)
            {
                upper[7].unk76 = 0;
                upper[7].Spd_y = 0;
            }
            upper[7].Workm.t[1] += upper[7].Spd_y;
            upper[7].Spd_y += upper[7].unk76;
            if (G.pEm->Ground - 200 < upper[7].Workm.t[1])
            {
                upper[7].Spd_y = -(upper[7].Spd_y >> 2);
                upper[7].Workm.t[1] = G.pEm->Ground - 200;
                Esp_call(0x2000, G.pEm->Cdir_y, &upper[7].Workm, &Em10_die_blood_ofs);
                if (upper[7].Timer1 != 0)
                {
                    upper[7].Timer1--;
                }
            }
            if (parts->unk82 != 0)
            {
                parts->unk82--;
                m = GsIDMATRIX;
                RotMatrixZ(0x80, &m);
                CompM(&parts->Workm, &m, &parts->Workm);
                if (parts->unk82 & 1)
                {
                    Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &Em10_die_blood_ofs);
                }
            }
            else
            {
                G.pEm->pSin_parts_ptr[8].Be_flg |= 0x200;
                G.pEm->pSin_parts_ptr[11].Be_flg |= 0x200;
            }
        }
        else
        {
            upper[7].Timer1--;
            if (upper[7].unk82 & 1)
            {
                Esp_call(0x2000, G.pEm->Cdir_y, &upper[7].Workm, &Em10_die_blood_ofs);
            }
        }
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        if (!G.pEm->Hokan_flg)
        {
            Em10_Foot_set(0, 0);
        }
        break;
    case 2:
        if (!(G.pEm->Damage_flg & DAMAGE_FLG_BEHIND))
        {
            parts = G.pEm->pSin_parts_ptr;
            parts->Key_rot.vz = (parts->Key_rot.vz + 0x800) & 0xFFF;
            parts->Cdir.vz = (parts->Cdir.vz + 0x800) & 0xFFF;
            RotMatrix(&parts->Cdir, &parts->M);
        }
        G.pEm->pSin_parts_ptr[1].Be_flg |= 0x40;
        G.pEm->pSin_parts_ptr[2].Be_flg |= 0x40;
        G.pEm->pSin_parts_ptr[4].Be_flg |= 0x40;
        G.pEm->pSin_parts_ptr[5].Be_flg |= 0x40;
        legs = G.pEm->pSin_parts_ptr;
        G.pEm->Pos_x = legs[7].Workm.t[0];
        G.pEm->Pos_z = legs[7].Workm.t[2];
        legs[7].Be_flg &= ~0x40;
        Esp_call(0x2000, G.pEm->Cdir_y, &legs[7].Workm, &Em10_die_blood_ofs);
        G.pEm->pSin_parts_ptr[8].Be_flg &= ~0x200;
        G.pEm->pSin_parts_ptr[11].Be_flg &= ~0x200;
        G.pEm->Sc_id = EM10_SC_DOWN | 1;
        *(ULONG*)&G.pEm->Routine_0 = 1;
        G.pEm->Life = 30;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        EM10_FREE(G.pEm)->Flg |= EM10_FLG_NO_MV06;
        break;
    case 3:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        Add_speedXZ((~G.pEm->Damage_flg >> 7) << 11);
        G.pEm->Spd_x -= 20;
        if (G.pEm->Spd_x < 0)
        {
            G.pEm->Spd_x = 0;
        }
        if (!G.pEm->Hokan_flg)
        {
            Em10_Foot_set(0, 0);
        }
        break;
    case 4:
        G.pEm->Be_flg |= 2;
        *(USHORT*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em10_die05(VOID)
{
    PARTS_W* parts0;    // the body parts, for the first part
    PARTS_W* parts1;    // the body parts, for the second part

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 0xB;
        G.pEm->Move_cnt = Rnd() & 3;
        G.pEm->Hokan_flg = 0xF;
        EM10_FREE(G.pEm)->Flg |= EM10_FLG_NO_MV06;
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[2]);
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[3]);
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[5]);
        Em10_Bomb_parts(&G.pEm->pSin_parts_ptr[6]);
        parts0 = G.pEm->pSin_parts_ptr;
        parts0[1].Free.Color.Color1 = 0x80;
        parts0[1].Free.Color.Color2 = 0x20;
        parts0[1].Be_flg |= 0x80;
        parts1 = G.pEm->pSin_parts_ptr;
        parts1[4].Free.Color.Color1 = 0x80;
        parts1[4].Free.Color.Color2 = 0x20;
        parts1[4].Be_flg |= 0x80;
        if (Rnd() & 1)
        {
            parts1[4].Be_flg = 0;
        }
        Snd_se_enem(!(Rnd() & 1) ? 5 : 6);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 2:
        G.pEm->Sc_id = EM10_SC_DOWN | 1;
        *(ULONG*)&G.pEm->Routine_0 = 1;
        G.pEm->Life = 30;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em10_Bomb_parts(PARTS_W* pParts)
{
    Esp_call(0x2000, G.pEm->Cdir_y, &pParts->Workm, &Em10_die_blood_ofs);
    pParts->Be_flg |= 0x4A;
    pParts->Poly_rgb = 0x8F;
    pParts->Free.Bomb.unk00 = 0;
    pParts->Free.Bomb.V0_y = 0;
    pParts->Free.Bomb.unk04 = 0;
    pParts->Free.Bomb.G = 0;
    pParts->Free.Bomb.Cnt0 = 0;
    pParts->Free.Bomb.unk0A = 0;
}

static VOID Em10_die06(VOID)
{
    INT no;    // the set of parts that bleed

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_3 = 1;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Move_cnt = 0;
        if (Rnd() & 1)
        {
            Snd_se_enem(5);
        }
        else
        {
            Snd_se_enem(8);
        }
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        no = EM10_BLOOD_SET_NO(G.pEm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][0]].Workm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][1]].Workm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][2]].Workm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][3]].Workm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][4]].Workm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][5]].Workm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][6]].Workm);
        Esp_ctrl(8, 3, 0x16, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][7]].Workm);
        if (G.SaveData.Stage_no < 3)
        {
            Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        }
        else
        {
            Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        }
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
        break;
    case 2:
        G.pEm->Be_flg |= 2;
        *(USHORT*)&G.pEm->Routine_0 = 7;
        break;
    }
    if (!G.pEm->Hokan_flg)
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_Scenario(VOID)
{
    Em10_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em10_sce00(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = EM10_FREE(G.pEm)->Walk_no;
        G.pEm->Move_cnt = Rnd() & 0x1F;
        G.pEm->Hokan_flg = 0xF;
        if (!(Rnd() & 3))
        {
            Snd_se_enem((Rnd() & 1) ? 4 : 5);
        }
    }
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 8);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
    if (*G.pEm->pNow_seq & 0x2000)
    {
        Em10_Foot_set(0, 1);
    }
    else
    {
        Em10_Foot_set(0, 0);
    }
}

static VOID Em10_sce01(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
    if (!G.pEm->Hokan_flg)
    {
        Em10_Foot_set(0, 1);
    }
}

static VOID Em10_Foot_set(ULONG Mode, ULONG Foot_no)
{
    MATRIX m;        // matrix of the foot as the motion places it
    PARTS_W* sin;    // the body parts, then the foot

    sin = G.pEm->pSin_parts_ptr;
    CompM((MATRIX*)G.pEm->M, &sin[0].M, &m);
    sin += Foot_no * 3 + 3;
    CompM(&m, &sin[-2].M, &m);
    CompM(&m, &sin[-1].M, &m);
    CompM(&m, &sin->M, &m);
    G.pEm->Pos_x -= m.t[0] - sin->Workm.t[0];
    G.pEm->Pos_z -= m.t[2] - sin->Workm.t[2];
}

static VOID Em10_Hand_set(ULONG Mode, ULONG Hand_no)
{
    MATRIX m;        // matrix of the hand as the motion places it
    PARTS_W* sin;    // the body parts, then the hand

    sin = G.pEm->pSin_parts_ptr;
    CompM((MATRIX*)G.pEm->M, &sin[0].M, &m);
    CompM(&m, &sin[7].M, &m);
    sin += Hand_no * 3 + 10;
    CompM(&m, &sin[-2].M, &m);
    CompM(&m, &sin[-1].M, &m);
    CompM(&m, &sin->M, &m);
    G.pEm->Pos_x -= m.t[0] - sin->Workm.t[0];
    G.pEm->Pos_z -= m.t[2] - sin->Workm.t[2];
}

static VOID Em10_Dead(VOID)
{
    INT no;             // the set of parts that bleed
    KAGE_WORK* kage;    // the shadow, which becomes a growing pool of blood
    PARTS_W* sin;       // the body parts
    INT count;          // frames left of the first motion
    INT wait;           // frames left before the next twitch

    switch (G.pEm->Routine_1)
    {
    case 0:
        G.pEm->unk09E = 90;
        G.pEm->Routine_1 = 1;
        G.pEm->Be_flg |= 2;
        Shitai_save_set(G.pEm);
        kage = &G.pEm->Kage;
        KAGE_RGB(kage->Prim[0]) = (KAGE_RGB(kage->Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(kage->Prim[1]) = (KAGE_RGB(kage->Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        G.pEm->unk09F = 1;
        if (G.pEm->Sc_id & EM10_SC_DOWN)
        {
            G.pEm->unk09F = 0;
        }
        if (G.pEm->Move_no == 0xB)
        {
            G.pEm->unk09F = 0;
        }
        G.pEm->Move_no = G.pEm->unk09F + 0x14;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Timer0 = 0;
        if (G.SaveData.Stage_no < 3)
        {
            Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        }
        else
        {
            Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        }
        // fall through
    case 1:
        kage = &G.pEm->Kage;
        kage->Half_x += 8;
        kage->Half_z += 8;
        count = G.pEm->unk09E;
        G.pEm->unk09E = count - 1;
        if (count == 0)
        {
            G.pEm->Routine_1 = 2;
            G.pEm->unk09E = (Rnd() & 0x1F) + 1;
            G.pEm->Timer0 = 500;
            if (EM10_FREE(G.pEm)->Flg & EM10_FLG_LIE)
            {
                G.pEm->Be_flg |= 0x800;
                G.pEm->Size = 0x1000;
            }
        }
        if (G.pEm->Timer0 == 0)
        {
            if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100))
            {
                G.pEm->Timer0 = (Rnd() & 7) + 1;
            }
        }
        else
        {
            G.pEm->Timer0--;
        }
        break;
    case 2:
        wait = G.pEm->unk09E;
        G.pEm->unk09E = wait - 1;
        if (wait == 0)
        {
            G.pEm->Routine_1 = 3;
        }
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_1 = 4;
        }
        break;
    case 3:
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x400))
        {
            G.pEm->Routine_1 = 2;
            G.pEm->unk09E = (Rnd() & 0x1F) + 1;
        }
        if (EM10_FREE(G.pEm)->Flg & EM10_FLG_LIE)
        {
            G.pEm->Size -= 2;
        }
        break;
    case 4:
        if (EM10_FREE(G.pEm)->Flg & EM10_FLG_LIE)
        {
            G.pEm->Timer0 = (UCHAR)Rnd() + 100;
            G.pEm->Routine_1 = 5;
        }
        break;
    case 5:
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_1 = 6;
        }
        G.pEm->Size -= 2;
        if (G.pEm->Size < 100)
        {
            G.pEm->Size = 100;
        }
        break;
    case 6:
        no = EM10_BLOOD_SET_NO(G.pEm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][0]].Workm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][1]].Workm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][2]].Workm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][3]].Workm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][4]].Workm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][5]].Workm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][6]].Workm);
        Esp_ctrl(8, 3, 0x14, &G.pEm->pSin_parts_ptr[Em10_blood_parts_tbl[no][7]].Workm);
        EM10_PARTS_CLEAR_COLOR(0);
        EM10_PARTS_CLEAR_COLOR(7);
        EM10_PARTS_CLEAR_COLOR(8);
        EM10_PARTS_CLEAR_COLOR(14);
        EM10_PARTS_CLEAR_COLOR(11);
        sin = G.pEm->pSin_parts_ptr;
        sin[9].Be_flg |= 0x80;
        sin[9].Free.Color.Color1 = 0;
        sin[9].Free.Color.Color2 = 0;
        EM10_PARTS_CLEAR_COLOR(12);
        G.pEm->Routine_1 = 7;
        break;
    case 7:
        break;
    }
}

static VOID Em10_mv0e_br(VOID)
{
}

static VOID Em10_mv0e(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Move_no = Rnd() & 1;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    if (Joint_move(G.pEm->pRoom_kan_t_ptr, G.pEm->pRoom_seq_t_ptr, 0, 0x200))
    {
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em10_mv0f_br(VOID)
{
}

static VOID Em10_mv0f(VOID)
{
    PARTS_W* chest;    // the body parts, for the chest
    PARTS_W* hips;     // the first body part, the hips
    INT count;         // frames left before the zombie crawls on

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Move_no = (Rnd() & 1) + 3;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_cnt = Rnd() & 7;
        G.pEm->Hokan_flg = 7;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_enem(!(Rnd() & 1) ? 5 : 8);
        if (G.pEm->Sc_id & EM10_SC_DOWN)
        {
            G.pEm->Move_cnt = 70;
        }
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pRoom_kan_t_ptr, G.pEm->pRoom_seq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 75)
        {
            Snd_se_enem(!(Rnd() & 1) ? 5 : 8);
            chest = G.pEm->pSin_parts_ptr;
            chest[7].Free.Color.Color1 = 0x80;
            chest[7].Free.Color.Color2 = 0x20;
            chest[7].Be_flg |= 0x80;
            hips = G.pEm->pSin_parts_ptr;
            hips->Free.Color.Color1 = 0x80;
            hips->Free.Color.Color2 = 0x20;
            hips->Be_flg |= 0x80;
            hips->Scale_x = 0x5F4;
            hips->Scale_y = 0xC18;
            hips->Scale_z = 0x5F4;
            hips->Be_flg |= 0x400;
            Esp_call(0x2800, G.pEm->Cdir_y, &hips->Workm, &Em10_zero_ofs);
            G.pEm->pSin_parts_ptr[1].Be_flg |= 0x40;
            G.pEm->pSin_parts_ptr[2].Be_flg |= 0x40;
            G.pEm->pSin_parts_ptr[4].Be_flg |= 0x40;
            G.pEm->pSin_parts_ptr[5].Be_flg |= 0x40;
        }
        break;
    case 2:
        G.pEm->unk09F = (Rnd() & 0x1F) + 2;
        G.pEm->Routine_2 = 3;
        EM10_FREE(G.pEm)->Flg |= EM10_FLG_NO_MV06;
        // fall through
    case 3:
        count = G.pEm->unk09F;
        G.pEm->unk09F = count - 1;
        if (count == 0)
        {
            G.pEm->Routine_2 = 4;
        }
        break;
    case 4:
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        *(ULONG*)&G.pEm->Routine_0 = 1;
        G.pEm->Sc_id = EM10_SC_DOWN | 1;
        if (!(Rnd() & 3))
        {
            G.pEm->Sc_id = EM10_SC_DOWN | 3;
            *(ULONG*)&G.pEm->Routine_0 = 0x501;
        }
        break;
    }
}

static VOID Em10_pldm00_00(VOID)
{
    Pl_move_vram_add(0, 10);
    Pl_move_vram_add(5, 50);
    Pl_move_vram_add(7, 50);
}

static VOID Em10_pldm00_01(VOID)
{
    Pl_move_vram_add(0, 10);
    Pl_move_vram_add(4, 50);
    Pl_move_vram_add(7, 50);
}

static VOID Em10_pldm00_02(VOID)
{
    Pl_move_vram_add(1, 50);
}

static VOID Em10_pldm00_03(VOID)
{
    Pl_move_vram_add(2, 50);
}

static VOID Pldamege_Em10(VOID)
{
    Pldamage_Em10_tbl[G.Player.Routine_1]();
}

static VOID Em10_pldm00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.unk09F = 0;
        G.Player.Spd_x = 0;
        if (G.Player.Routine_1 == 1 || G.Player.Routine_1 == 3)
        {
            G.Player.unk09F = 1;
        }
        G.Player.Routine_2 = 1;
        G.Player.Move_no = (SCHAR)G.Player.unk09F * 3;
        if (G.Player.Routine_1 >= 2)
        {
            G.Player.Move_no = (SCHAR)G.Player.unk09F * 3 + 8;
        }
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 0x800 - ((SCHAR)G.Player.unk09F << 12));
        if (!*(SCHAR*)&G.Player.unk09F)
        {
            G.Player.Cdir_y += 0x800;
        }
        Snd_se_stad(0x4000001, (VECTOR*)&G.pEm->Pos_x);
        G.Status_flg |= STAT_BG_HOLD | STAT_PL_BUSY;
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = (SCHAR)G.Player.unk09F * 3 + 1;
        if (G.Player.Routine_1 >= 2)
        {
            G.Player.Move_no = (SCHAR)G.Player.unk09F * 3 + 9;
        }
        // fall through
    case 3:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = (SCHAR)G.Player.unk09F * 3 + 2;
        if (G.Player.Routine_1 >= 2)
        {
            G.Player.Move_no = (SCHAR)G.Player.unk09F * 3 + 10;
            Esp_call(0x1500, G.Player.Cdir_y, &G.Player.pSin_parts_ptr[3].Workm, &Em10_zero_ofs);
        }
        else
        {
            Esp_call(0x1500, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em10_pl_zero_ofs);
        }
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        Em10_pldm00_tbl[G.Player.Routine_1]();
        // fall through
    case 5:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            if (!*(SCHAR*)&G.Player.unk09F)
            {
                G.Player.Cdir_y += 0x800;
            }
            if (G.Player.Routine_1 == 3)
            {
                G.Player.Cdir_y -= 0x800;
            }
            *(ULONG*)&G.Player.Routine_0 = 1;
            G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
            G.Player.Be_flg &= ~0x1000;
            G.Status_flg &= ~STAT_BG_HOLD;
            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;
    }
}

static VOID Pldie_Em10(VOID)
{
    Pldie_Em10_tbl[G.Player.Routine_1]();
}

static VOID Em10_pldie00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_cnt = 0;
        G.Player.Move_no = G.Player.unk09F + 6;
        if (G.Player.Routine_1 != 0)
        {
            G.Player.Move_no = G.Player.unk09F + 6;
        }
        G.Player.Hokan_flg = 0;
        Esp_call(0x1500, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em10_pl_zero_ofs);
        Snd_se_stad(0x4010001, (VECTOR*)&G.pEm->Pos_x);
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (G.Player.Move_cnt == 35)
        {
            Snd_se_stad(0x2070001, (VECTOR*)&G.pEm->Pos_x);
            G.Player.Life = -1;
        }
        if (G.Player.Move_cnt == 55)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em10_pl_zero_ofs);
            Snd_se_stad(0x4030001, (VECTOR*)&G.pEm->Pos_x);
        }
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Routine_0 = 7;
        G.Player.Routine_1 = 0;
        break;
    }
}

#include "EM10_S0.C"
