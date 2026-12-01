/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM10_S0.C
 */

#define _EM10_C_
#define _EM10_S0_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "PLAYER.H"
#include "JOINT.H"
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

static AT_SIZE Em13_at = { 0, -1440, 0, 300, 1440, 300 };        // a standing hit size; not used
static AT_SIZE Em13_down_at = { 0, -180, 0, 300, 180, 300 };     // a low hit size; not used

// not referred to: Em13_Init gives pAt_size Em10_at_size
static AT_SIZE* Em13_at_size_tbl[2] = { &Em13_at, &Em13_down_at };

// routines by Routine_0
static CODE_PTR Em13_routine_0[8] =
{
    &Em13_Init,        // 0 //
    &Em13_Move,        // 1 //
    &Em13_Damage,      // 2 //
    &Em13_Die,         // 3 //
    &Em10_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em10_Dead         // 7 //
};

// walk motion numbers; not referred to: Em13_Init picks from Em10_walk_tbl
static UCHAR Em13_walk_tbl[8] =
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

// move types by the work's Type & 0xF
static CODE_PTR Em13_move_tbl[13] =
{
    &Em13_Move_type00,    // 0 //
    &Em13_Move_type01,    // 1 //
    &Em13_Move_type02,    // 2 //
    &Em13_Move_type03,    // 3 //
    &Em13_Move_type04,    // 4 //
    &Em13_Move_type05,    // 5 //
    &Em13_Move_type05,    // 6 //
    &Em13_Move_type07,    // 7 //
    &Em13_Move_type07,    // 8 //
    &Em13_Move_type09,    // 9 //
    &Em13_Move_type09,    // 10 //
    &Em13_Move_type0b,    // 11 //
    &Em13_Move_type0c     // 12 //
};

// The tables of move types 0 and 2 stop short of Routine_1 0x13 (move type 2's branch table after 13),
// which the shared Em10_mv02 and Em10_dm00 can set for Turn_no 2. Routine_1 is not checked against a
// table's size

// Em13_Move_type00: branch routines by Routine_1
static CODE_PTR Em13_br_tbl00[17] =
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
    &Em13_mv0a_br,    // 10 //
    &Em10_mv0b_br,    // 11 //
    &Em10_mv0c_br,    // 12 //
    &Em10_mv0d_br,    // 13 //
    &Em10_mv0e_br,    // 14 //
    &Em10_mv0f_br,    // 15 //
    &Em10_mv10_br     // 16 //
};

// Em13_Move_type00 and Em13_Move_type02: move routines by Routine_1
static CODE_PTR Em13_mv_tbl00[17] =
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
    &Em13_mv0a,    // 10 //
    &Em10_mv0b,    // 11 //
    &Em10_mv0c,    // 12 //
    &Em10_mv0d,    // 13 //
    &Em10_mv0e,    // 14 //
    &Em10_mv0f,    // 15 //
    &Em10_mv10     // 16 //
};

// Em13_Move_type01: branch routines by Routine_1
static CODE_PTR Em13_br_tbl01[7] =
{
    &Em10_mv00_br_type01,    // 0 //
    &Em10_mv01_br_type01,    // 1 //
    &Em10_mv01_br_type01,    // 2 //
    &Em10_mv03_br_type01,    // 3 //
    &Em10_mv03_br_type01,    // 4 //
    &Em10_mv05_br_type01,    // 5 //
    &Em10_mv10_br            // 6 //
};

// Em13_Move_type01 and Em13_Move_type03: move routines by Routine_1
static CODE_PTR Em13_mv_tbl01[7] =
{
    &Em13_mv00_type01,    // 0 //
    &Em10_mv01_type01,    // 1 //
    &Em10_mv01_type01,    // 2 //
    &Em10_mv03_type01,    // 3 //
    &Em10_mv03_type01,    // 4 //
    &Em10_mv05_type01,    // 5 //
    &Em10_mv10            // 6 //
};

// Em13_Move_type02: branch routines by Routine_1
static CODE_PTR Em13_br_tbl02[14] =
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
    &Em13_mv0a_br,           // 10 //
    &Em10_mv0b_br,           // 11 //
    &Em10_mv0c_br,           // 12 //
    &Em10_mv0d_br            // 13 //
};

// Em13_Move_type03: branch routines by Routine_1
static CODE_PTR Em13_br_tbl03[6] =
{
    &Em10_mv00_br_type01,    // 0 //
    &Em10_mv01_br_type01,    // 1 //
    &Em10_mv01_br_type01,    // 2 //
    &Em10_mv03_br_type01,    // 3 //
    &Em10_mv03_br_type01,    // 4 //
    &Em10_mv05_br_type03     // 5 //
};

// Em13_Move_type04: branch routines by Routine_1
static CODE_PTR Em13_br_tbl04[1] = { &Em10_mv00_br_type04 };

// Em13_Move_type04: move routines by Routine_1
static CODE_PTR Em13_mv_tbl04[1] = { &Em10_mv00_type04 };

// Em13_Move_type05: branch routines by Routine_1
static CODE_PTR Em13_br_tbl05[1] = { &Em10_mv00_br_type04 };

// Em13_Move_type05, 07 and 09: move routines by Routine_1
static CODE_PTR Em13_mv_tbl05[1] = { &Em10_mv00_type04 };

// Em13_Move_type07: branch routines by Routine_1
static CODE_PTR Em13_br_tbl07[1] = { &Em10_mv00_br_type07 };

// Em13_Move_type09: branch routines by Routine_1
static CODE_PTR Em13_br_tbl09[1] = { &Em10_mv00_br_type09 };

// Em13_Move_type0b: branch routines by Routine_1
static CODE_PTR Em13_br_tbl0b[1] = { &Em10_mv00_br_type04 };

// Em13_Move_type0b: move routines by Routine_1
static CODE_PTR Em13_mv_tbl0b[1] = { &Em10_mv00_type04 };

// Em13_Move_type0c: branch routines by Routine_1
static CODE_PTR Em13_br_tbl0c[1] = { &Em10_mv00_br_type0c };

// Em13_Move_type0c: move routines by Routine_1
static CODE_PTR Em13_mv_tbl0c[1] = { &Em10_mv00_type0c };

// Em13_Damage: damage routines of a standing zombie with id 0x13, by Routine_1 and Routine_2 as in
// Em10_dm_tbl; unlike it, row 1 is empty. An entry of 0 is not guarded against
static CODE_PTR Em13_dm_tbl[21][8] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 0 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 1 //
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

// Em13_Die: death routines of a standing zombie with id 0x13, by Routine_1 and Routine_2 as in
// Em10_die_tbl; unlike it, row 1 has only Em10_die03. An entry of 0 is not guarded against
static CODE_PTR Em13_die_tbl[22][8] =
{
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 0 //
    { 0, 0, 0, 0, &Em10_die03, 0, 0, 0 },                                            // 1 //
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

// Pldamege_Em13: by the player's Routine_1
static CODE_PTR Pldamage_Em13_tbl[4] =
{
    &Em10_pldm00,    // 0 //
    &Em10_pldm00,    // 1 //
    &Em10_pldm00,    // 2 //
    &Em10_pldm00     // 3 //
};

// Pldie_Em13: by the player's Routine_1
static CODE_PTR Pldie_Em13_tbl[4] =
{
    &Em10_pldie00,    // 0 //
    &Em10_pldie00,    // 1 //
    &Em10_pldie00,    // 2 //
    &Em10_pldie00     // 3 //
};

static VOID Em13(VOID)
{
    SHORT dx;    // x offset to the player
    SHORT dz;    // z offset to the player

    // the frame of Em10, step for step; see there
    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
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
            Root_ck((VECTOR*)&G.Player.Pos_x, EM10_FREE(G.pEm)->Rnd_area, EM10_FREE(G.pEm)->Etc_flg & EM10_FLG_ROUTE);
            EM10_FREE(G.pEm)->Etc_flg &= ~EM10_FLG_ROUTE;
            Em13_routine_0[G.pEm->Routine_0]();
            G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            if (EM10_FREE(G.pEm)->Etc_flg & EM10_FLG_SIGHT)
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

static VOID Em13_Init(VOID)
{
    VECTOR ofs0 = { -100, -600, 0 };    // offset of two of the effect 8 calls
    VECTOR ofs1 = { 0, 100, 0 };        // offset of the first effect 8 call
    PARTS_W* parts;                     // the zombie's body parts
    INT no;                             // row of Em10_blood_parts_tbl

    G.pEm->Routine_0 = 1;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Be_flg |= 0x40000000;
    G.pEm->Timer0 = 20;
    G.pEm->Life = (Rnd() & 0x1F) + 50;
    G.pEm->pAt_size = Em10_at_size;
    EM10_FREE(G.pEm)->Walk_no = Em10_walk_tbl[Rnd() & 7];
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 8;
    EM10_FREE(G.pEm)->Bite_timer = 0;
    EM10_FREE(G.pEm)->Etc_flg = 0;
    EM10_FREE(G.pEm)->Sca_attr = 4;
    parts = G.pEm->pSin_parts_ptr;
    // how Rot_neck_em turns the head, part 8: turn per frame and largest turn, about y and z
    parts[8].Free.Neck.Add_dir_y = 96;
    parts[8].Free.Neck.Add_dir_z = 48;
    parts[8].Free.Neck.L_rot_y = 912;
    parts[8].Free.Neck.N_rot_y = 0;
    parts[8].Free.Neck.N_rot_z = 0;
    parts[8].Free.Neck.L_rot_z = 312;
    if (G.Status_flg & STAT_EM10_LIE_BLOOD)
    {
        EM10_FREE(G.pEm)->Etc_flg |= EM10_FLG_LIE;
        no = Rnd() & 1;
        EM10_FREE(G.pEm)->Etc_flg |= no * EM10_FLG_BLOOD_SET;
        EM10_FREE(G.pEm)->Rise_timer = (UCHAR)Rnd() + 600 + (UCHAR)Rnd();    // 600 to 1110 frames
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
    // the down starts of Em10_Init, here with 0x14 in place of get-up motion 0x13. A standing
    // zombie gets no first motion here
    if (G.pEm->Type & EM10_SC_DOWN)
    {
        if ((G.pEm->Type & 0xF) == 4 || (G.pEm->Type & 0xF) == 7 || (G.pEm->Type & 0xF) == 9)
        {
            G.pEm->Move_no = 0xC;
        }
        if ((G.pEm->Type & 0xF) == 5 || (G.pEm->Type & 0xF) == 8 || (G.pEm->Type & 0xF) == 10)
        {
            G.pEm->Move_no = 0xE;
        }
        if ((G.pEm->Type & 0xF) == 1 || (G.pEm->Type & 0xF) == 3)
        {
            G.pEm->Move_no = 0xC;
            G.pEm->Routine_1 = 5;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        if ((G.pEm->Type & 0xF) == 4 || (G.pEm->Type & 0xF) == 7 || (G.pEm->Type & 0xF) == 9)
        {
            G.pEm->Move_no = 0x12;
        }
        if ((G.pEm->Type & 0xF) == 5 || (G.pEm->Type & 0xF) == 8 || (G.pEm->Type & 0xF) == 10)
        {
            G.pEm->Move_no = 0x14;
        }
    }
    if (G.pEm->Type == 6)
    {
        G.pEm->Move_no = 0x27;
        // Routine_0 0, Routine_1 0xC, Routine_2 2: with Routine_0 0 this routine runs once more,
        // then with Type 0
        *(ULONG*)&G.pEm->Routine_0 = 0x20C00;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        G.pEm->Type = 0;
    }
}

static VOID Em13_Move(VOID)
{
    UCHAR no;       // row of Em10_blood_parts_tbl; never set here
    UCHAR sight;    // result of the sight check

    // as Em10_Move; see there for the countdown and the Be_flg bits
    if ((EM10_FREE(G.pEm)->Etc_flg & EM10_FLG_LIE) && !(G.pEm->Be_flg & 0x1000))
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
            if (G.pEm->Type & EM10_SC_DOWN)
            {
                G.pEm->Move_no = 0x1F;
            }
            return;
        }
    }
    sight = Sight_ck_pl();
    if (!(sight >> 1))
    {
        EM10_FREE(G.pEm)->Etc_flg &= ~EM10_FLG_SIGHT;
        EM10_FREE(G.pEm)->Etc_flg |= sight << 4;
    }
    if (!(G.pEm->Type & EM10_SC_DOWN))
    {
        G.pEm->Be_flg &= 0x1FFFFFFF;
        G.pEm->Be_flg |= 0x40000000;
    }
    Em_atk_flg_set(3000);
    if (G.pEm->Type & EM10_SC_DOWN)
    {
        G.pEm->Be_flg &= 0xBFFFFFFF;
    }
    Em13_move_tbl[G.pEm->Type & 0xF]();
}

static VOID Em13_Move_type00(VOID)
{
    // falling (bit 15) with a fall time of 1 (bits 0-12), whatever the number of floors (bits 13-14)
    if ((G.pEm->Down_cnt & 0x9FFF) == 0x8001)
    {
        G.pEm->Routine_1 = 9;
        G.pEm->Routine_2 = 0;
    }
    Em13_br_tbl00[G.pEm->Routine_1]();
    Em13_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em13_Move_type01(VOID)
{
    Em13_br_tbl01[G.pEm->Routine_1]();
    Em13_mv_tbl01[G.pEm->Routine_1]();
}

static VOID Em13_Move_type02(VOID)
{
    Em13_br_tbl02[G.pEm->Routine_1]();
    Em13_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em13_Move_type03(VOID)
{
    Em13_br_tbl03[G.pEm->Routine_1]();
    Em13_mv_tbl01[G.pEm->Routine_1]();
}

static VOID Em13_Move_type04(VOID)
{
    Em13_br_tbl04[G.pEm->Routine_1]();
    Em13_mv_tbl04[G.pEm->Routine_1]();
}

static VOID Em13_Move_type05(VOID)
{
    Em13_br_tbl05[G.pEm->Routine_1]();
    Em13_mv_tbl05[G.pEm->Routine_1]();
}

static VOID Em13_Move_type07(VOID)
{
    Em13_br_tbl07[G.pEm->Routine_1]();
    Em13_mv_tbl05[G.pEm->Routine_1]();
}

static VOID Em13_Move_type09(VOID)
{
    Em13_br_tbl09[G.pEm->Routine_1]();
    Em13_mv_tbl05[G.pEm->Routine_1]();
}

static VOID Em13_Move_type0b(VOID)
{
    Em13_br_tbl0b[G.pEm->Routine_1]();
    Em13_mv_tbl0b[G.pEm->Routine_1]();
}

static VOID Em13_Move_type0c(VOID)
{
    Em13_br_tbl0c[G.pEm->Routine_1]();
    Em13_mv_tbl0c[G.pEm->Routine_1]();
}

static VOID Em13_mv0a_br(VOID)
{
}

static VOID Em13_mv0a(VOID)
{
    SHORT turn;    // turn toward the side hit

    // the steps of Em10_mv0a; see there
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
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
        G.pEm->unk096 = 0;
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
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = 0;
            G.pEm->Kage.unk00 = 0;
            Add_speedXZ(0);
        }
        break;
    }
}

static VOID Em13_mv00_br_type01(VOID)
{
}

static VOID Em13_mv00_type01(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = 20;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x1A;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        EM10_FREE(G.pEm)->Sca_attr = 8;
    }
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x10);
    Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x100);
    // sequence bit 13 picks the hand that is held in place, as in Em10_mv00_type01
    if (!G.pEm->Hokan_flg)
    {
        if (*G.pEm->pNow_seq & 0x2000)
        {
            if (!(EM10_FREE(G.pEm)->Etc_flg & EM10_FLG_HAND1_FREE))
            {
                Em13_Hand_set(0, 1);
            }
        }
        else
        {
            if (!(EM10_FREE(G.pEm)->Etc_flg & EM10_FLG_HAND0_FREE))
            {
                Em13_Hand_set(0, 0);
            }
        }
    }
}

static VOID Em13_Damage(VOID)
{
    if (G.pEm->Type & EM10_SC_DOWN)
    {
        if (G.pEm->Routine_1 != 2)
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
        Em13_dm_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
    }
}

static VOID Em13_Die(VOID)
{
    if (G.pEm->Type & EM10_SC_DOWN)
    {
        Em10_die_down();
    }
    else
    {
        Em13_die_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
    }
}

static VOID Em13_Hand_set(ULONG Mode, ULONG Hand_no)
{
    MATRIX m;          // world matrix of the hand
    PARTS_W* parts;    // the zombie's body parts, then the hand

    parts = G.pEm->pSin_parts_ptr;
    // as Em10_Foot_set, along the chain work, root, part 7 and the three parts of the arm
    CompM((MATRIX*)&G.pEm->M, &parts[0].M, &m);
    CompM(&m, &parts[7].M, &m);
    parts = &parts[11 + 3 * Hand_no];
    CompM(&m, &parts[-2].M, &m);
    CompM(&m, &parts[-1].M, &m);
    CompM(&m, &parts[0].M, &m);
    G.pEm->Pos_x -= m.t[0] - parts->Workm.t[0];
    G.pEm->Pos_z -= m.t[2] - parts->Workm.t[2];
}

static VOID Pldamege_Em13(VOID)
{
    Pldamage_Em13_tbl[G.Player.Routine_1]();
}

static VOID Pldie_Em13(VOID)
{
    Pldie_Em13_tbl[G.Player.Routine_1]();
}
