/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM30.C
 */

#define _EM30_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "MAIN.H"
#include "ATTACK.H"
#include "EM_SET.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OBA.H"
#include "PL_WEP.H"
#include "PLAYER.H"
#include "ROOT_CK.H"
#include "SABUN.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"
#include "EM30.H"
#include "DEF\FLAG.H"

static AT_SIZE Em30_at = { 0, -1440, 0, 1000, 1440, 1000 };           // hit size of em30
static AT_SIZE Em30_down_at = { 0, -180, 0, 1000, 180, 1000 };        // a low hit size, which no routine selects
static AT_SIZE* Em30_at_size_tbl[2] = { &Em30_at, &Em30_down_at };    // Em30_Init gives pAt_size the first

// routines by Routine_0
static CODE_PTR Em30_routine_0[8] =
{
    &Em30_Init,        // 0 //
    &Em30_Move,        // 1 //
    &Em30_Damage,      // 2 //
    &Em30_Die,         // 3 //
    &Em30_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em30_Dead         // 7 //
};

// Em30_Move: move types by the work's Type & 0xF
static CODE_PTR Em30_move_tbl[5] =
{
    &Em30_Move_type00,    // 0 //
    &Em30_Move_type00,    // 1 //
    &Em30_Move_type00,    // 2 //
    &Em30_Move_type00,    // 3 //
    &Em30_Move_type04     // 4 //
};

// Em30_Move_type00: branch routines by Routine_1
static CODE_PTR Em30_br_tbl00[14] =
{
    &Em30_mv00_br,    // 0 //
    &Em30_mv01_br,    // 1 //
    &Em30_mv02_br,    // 2 //
    &Em30_mv03_br,    // 3 //
    &Em30_mv04_br,    // 4 //
    &Em30_mv05_br,    // 5 //
    &Em30_mv06_br,    // 6 //
    &Em30_mv07_br,    // 7 //
    &Em30_mv08_br,    // 8 //
    &Em30_mv09_br,    // 9 //
    &Em30_mv0a_br,    // 10 //
    &Em30_mv0b_br,    // 11 //
    &Em30_mv0c_br,    // 12 //
    &Em30_mv0d_br     // 13 //
};

// Em30_Move_type00: move routines by Routine_1
static CODE_PTR Em30_mv_tbl00[14] =
{
    &Em30_mv00,    // 0 //
    &Em30_mv01,    // 1 //
    &Em30_mv02,    // 2 //
    &Em30_mv03,    // 3 //
    &Em30_mv04,    // 4 //
    &Em30_mv05,    // 5 //
    &Em30_mv06,    // 6 //
    &Em30_mv07,    // 7 //
    &Em30_mv08,    // 8 //
    &Em30_mv09,    // 9 //
    &Em30_mv0a,    // 10 //
    &Em30_mv0b,    // 11 //
    &Em30_mv0c,    // 12 //
    &Em30_mv0d     // 13 //
};

// Em30_Move_type04: branch routines by Routine_1
static CODE_PTR Em30_br_tbl04[1] = { &Em30_mv00_br_type04 };

// Em30_Move_type04: move routines by Routine_1
static CODE_PTR Em30_mv_tbl04[6] =
{
    &Em30_mv00_type04,    // 0 //
    0,                    // 1 //
    0,                    // 2 //
    0,                    // 3 //
    0,                    // 4 //
    0                     // 5 //
};

// Em30_Damage: damage routines by Routine_1 (the weapon of the hit; Blast_ck stores Blast_rtn) and
// Routine_2 (the hit height: 0 aimed down, 1 level, 2 up; a blast stores 1). A hit that gets past
// Flinch_cnt where the entry is 0 calls address 0; there is no row for weapon 21
static CODE_PTR Em30_dm_tbl[21][8] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 0 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 1 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 2 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 3 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 4 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 5 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 6 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 7 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 8 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 9 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 10 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 11 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 12 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 13 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 14 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 15 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 16 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 17 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                // 18 //
    { &Em30_dm00, &Em30_dm00, &Em30_dm00, 0, 0, 0, 0, 0 },     // 19 //
    { 0, 0, 0, 0, 0, 0, 0, 0 }                                 // 20 //
};

// Em30_Die: death routines by Routine_1 and Routine_2, as Em30_dm_tbl
static CODE_PTR Em30_die_tbl[22][8] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 0 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 1 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 2 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 3 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 4 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 5 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 6 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 7 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 8 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 9 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 10 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 11 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 12 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 13 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 14 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 15 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 16 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 17 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 18 //
    { &Em30_die00, &Em30_die00, &Em30_die00, 0, 0, 0, 0, 0 },     // 19 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                                   // 20 //
    { 0, 0, 0, 0, 0, 0, 0, 0 }                                    // 21 //
};

// Pldamege_Em30: player routines by the player's Routine_1
static CODE_PTR Pldamage_Em30_tbl[3] = { &Em30_pldm00, &Em30_pldm01, &Em30_pldm02 };

// Pldie_Em30: player routines by the player's Routine_1
static CODE_PTR Pldie_Em30_tbl[1] = { &Em30_pldie00 };

static VOID Em30(VOID)
{
    VECTOR dest;       // route destination: the player, or Goal_x and Goal_z
    SHORT sign;        // 0 or -1, by the throb's phase

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
        {
            // the differences are taken as signed 16-bit values
            EM30_FREE(G.pEm)->Pl_dist = SquareRoot0((SHORT)(G.Player.Pos_x - G.pEm->Pos_x) *
                                                    (SHORT)(G.Player.Pos_x - G.pEm->Pos_x) +
                                                    (SHORT)(G.Player.Pos_z - G.pEm->Pos_z) *
                                                    (SHORT)(G.Player.Pos_z - G.pEm->Pos_z));
            Fall_move(-10, 20);
            dest = *(VECTOR*)&G.Player.Pos_x;
            if (EM30_FREE(G.pEm)->Etc_flg & EM30_FLG_GOAL)
            {
                dest.vx = EM30_FREE(G.pEm)->Goal_x;
                dest.vz = EM30_FREE(G.pEm)->Goal_z;
                EM30_FREE(G.pEm)->Pl_dist = SquareRoot0((SHORT)(dest.vx - G.pEm->Pos_x) *
                                                        (SHORT)(dest.vx - G.pEm->Pos_x) +
                                                        (SHORT)(dest.vz - G.pEm->Pos_z) *
                                                        (SHORT)(dest.vz - G.pEm->Pos_z));
            }
            // route search: when it sets Dest_x and Dest_z (it does not on every call), they are on
            // the way to the target
            Root_ck(&dest, 0, 0);
            if (EM30_FREE(G.pEm)->Dm_wait)
            {
                EM30_FREE(G.pEm)->Dm_wait--;
                if (EM30_FREE(G.pEm)->Dm_wait == 0)
                {
                    G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
                }
            }
            if (EM30_FREE(G.pEm)->At_timer)
            {
                EM30_FREE(G.pEm)->At_timer--;
            }
            Em30_routine_0[G.pEm->Routine_0]();
            Rot_neck_em();
            // a routine that wants the body-yaw lock sets it anew each frame; NECK_FLG_FREEZE_PITCH,
            // which is set with it, is not cleared here
            G.pEm->Neck_flg &= ~NECK_FLG_LOCK_BODY_YAW;
            Oba_set_ofs(G.pEm);
            Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
            Oba_ck_em();
            Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
            Em_seq_sound();
            if (!(G.pEm->Type & EM30_SC_CHANGED) && G.pEm->Life < 200)
            {
                // every other frame (sign -1) the weights go off 0x1000 by up to 765 or 510, to
                // opposite sides on different parts; on the frames between all show 0x1000
                sign = -((EM30_FREE(G.pEm)->Etc_flg & EM30_FLG_PHASE) != 0);
                EM30_FREE(G.pEm)->Etc_flg ^= EM30_FLG_PHASE;
                EM30_PARTS_THROB(10, 0x1000 - sign * Rnd() * 3, 0xFFF);
                EM30_PARTS_THROB(11, 0x1000 + sign * Rnd() * 3, 0xFFF);
                EM30_PARTS_THROB(12, 0x1000 - sign * Rnd() * 2, 0xFFF);
                EM30_PARTS_THROB(7, 0x1000 + sign * Rnd() * 3, 0xFFF);
                EM30_PARTS_THROB(8, 0x1000 - sign * Rnd() * 2, 0xFFF);
                if (G.pEm->Life < 100)
                {
                    // where Routine_0 to Routine_3 are written as one word, Routine_0 is the low
                    // byte, then Routine_1: 0x601 is Routine_0 1, Routine_1 6 (the change)
                    *(ULONG*)&G.pEm->Routine_0 = 0x601;
                }
            }
            EM30_FREE(G.pEm)->Routine_old = *(ULONG*)&G.pEm->Routine_0;
        }
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em30_Init(VOID)
{
    PARTS_W* neck;     // the body parts, for the neck part's turn limits
    PARTS_W* parts;    // the body parts, for the other arm's model

    G.pEm->Routine_0 = 1;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Be_flg |= 0x40000000;
    G.pEm->Timer0 = 20;
    G.pEm->pAt_size = Em30_at_size_tbl[0];
    G.pEm->Timer0 = 100;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 9;
    neck = G.pEm->pSin_parts_ptr;
    neck[9].Free.Neck.Add_dir_y = 96;
    neck[9].Free.Neck.Add_dir_z = 48;
    neck[9].Free.Neck.N_rot_y = 0;
    neck[9].Free.Neck.N_rot_z = 0;
    neck[9].Free.Neck.L_rot_y = 512;
    neck[9].Free.Neck.L_rot_z = 100;
    EM30_FREE(G.pEm)->Routine_old = 0;
    EM30_FREE(G.pEm)->Etc_flg = 0;
    EM30_FREE(G.pEm)->Flinch_cnt = 9;
    EM30_FREE(G.pEm)->Dm_wait = 0;
    Kage_work_set(0, 0, 600, 700, &G.pEm->Kage, 0x808080);
    G.pEm->Move_no = 0;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    if ((G.pEm->Type & 0xF) == 3)
    {
        G.pEm->Move_cnt = 16;
        G.pEm->Routine_1 = 9;
    }
    if ((G.pEm->Type & 0xF) == 1)
    {
        G.pEm->Routine_1 = 10;
        G.pEm->Be_flg |= 8;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x400);
    Joint_pos_trans(G.pEm);
    G.pEm->Life = 300;
    if ((G.pEm->Type & 0xF) != 4)
    {
        // part 16 is not drawn: it holds the other model for part 15
        G.pEm->pSin_parts_ptr[16].Be_flg = 0;
        EM30_PARTS_BLEND(15, 0xFFF);
        if (G.pEm->Type & EM30_SC_CHANGED)
        {
            parts = G.pEm->pSin_parts_ptr;
            G.pEm->pSin_parts_ptr[15].Model.pTmd = parts[16].Model.pTmd;
            G.pEm->pSin_parts_ptr[15].Model.pTmd2 = parts[16].Model.pTmd2;
            G.pEm->pSin_parts_ptr[15].Model.pPacket = parts[16].Model.pPacket;
            G.pEm->pSin_parts_ptr[15].Model.pPacket2 = parts[16].Model.pPacket2;
            EM30_PARTS_BLEND(12, 0);
            EM30_PARTS_BLEND(9, 0);
            EM30_PARTS_BLEND(10, 0);
            EM30_PARTS_BLEND(11, 0);
            EM30_PARTS_BLEND(7, 0);
            EM30_PARTS_BLEND(8, 0);
            EM30_PARTS_BLEND(13, 0);
            EM30_PARTS_BLEND(14, 0);
        }
        if (!(G.pEm->Type & EM30_SC_CHANGED))
        {
            EM30_PARTS_BLEND(12, 0xFFF);
            EM30_PARTS_BLEND(9, 0xFFF);
            EM30_PARTS_BLEND(10, 0xFFF);
            EM30_PARTS_BLEND(11, 0xFFF);
            EM30_PARTS_BLEND(7, 0xFFF);
            EM30_PARTS_BLEND(8, 0xFFF);
            EM30_PARTS_BLEND(13, 0xFFF);
            EM30_PARTS_BLEND(14, 0xFFF);
        }
        if (!(G.pEm->Type & 0xF))
        {
            parts = G.pEm->pSin_parts_ptr;
            G.pEm->pSin_parts_ptr[15].Model.pTmd = parts[16].Model.pTmd;
            G.pEm->pSin_parts_ptr[15].Model.pTmd2 = parts[16].Model.pTmd2;
            G.pEm->pSin_parts_ptr[15].Model.pPacket = parts[16].Model.pPacket;
            G.pEm->pSin_parts_ptr[15].Model.pPacket2 = parts[16].Model.pPacket2;
        }
    }
    else
    {
        EM30_PARTS_BLEND(8, 0xFFF);
        EM30_PARTS_BLEND(9, 0xFFF);
        EM30_PARTS_BLEND(13, 0xFFF);
        EM30_PARTS_BLEND(14, 0xFFF);
        EM30_PARTS_BLEND(15, 0xFFF);
    }
}

static VOID Em30_Move(VOID)
{
    // Be_flg bit 29 aim down, bit 30 level, bit 31 up: the weapon aims that can hit it
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->Be_flg |= 0x40000000;
    Em_atk_flg_set31(2000);
    Em_atk_flg_set29(4000);
    Em30_move_tbl[G.pEm->Type & 0xF]();
}

static VOID Em30_Move_type00(VOID)
{
    Em30_br_tbl00[G.pEm->Routine_1]();
    Em30_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em30_Move_type04(VOID)
{
    Em30_br_tbl04[G.pEm->Routine_1]();
    Em30_mv_tbl04[G.pEm->Routine_1]();
}

static VOID Em30_mv00_br(VOID)
{
    G.pEm->Routine_1 = 1;
}

static VOID Em30_mv00(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    }
}

static VOID Em30_mv01_br(VOID)
{
    SHORT front;     // Goto00_ck: 0 when the player is within 0x338 of the heading
    SHORT ahead;     // the same within 0x10
    SHORT narrow;    // within 0x1F4
    SHORT wide;      // within 0x464

    // each test that passes replaces the routine picked by those before it
    front = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x338);
    ahead = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x10);
    narrow = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x1F4);
    wide = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x464);
    if (!(G.pEm->Be_flg & 0x20))
    {
        if (EM30_FREE(G.pEm)->At_timer == 0 && EM30_FREE(G.pEm)->Pl_dist < 3200 && G.Player.Routine_0 != 5 &&
            front == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x301;
        }
        if (EM30_FREE(G.pEm)->Pl_dist < 2500 && G.Player.Routine_0 != 5 && narrow == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x401;
        }
        if (EM30_FREE(G.pEm)->Pl_dist < 3800 && ahead != 0 && G.Player.Routine_0 != 5 && wide == 0 &&
            G.Player.Spd_x > 100 && EM30_FREE(G.pEm)->At_timer == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x701;
        }
    }
    else
    {
        if (EM30_FREE(G.pEm)->Pl_dist < 2500 && G.Player.Routine_0 != 5 && narrow == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x401;
        }
    }
    if (G.Player.Routine_0 == 5)
    {
        if (EM30_FREE(G.pEm)->Pl_dist < 3000 && ahead == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x501;
        }
        if (EM30_FREE(G.pEm)->Pl_dist < 2000)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x801;
        }
        if (!(G.pEm->Type & EM30_SC_CHANGED) && (EM30_FREE(G.pEm)->Etc_flg & EM30_FLG_PHASE))
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x601;
        }
    }
}

static VOID Em30_mv01(VOID)
{
    INT count;    // the countdown before this step

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        // fall through
    case 1:
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x20);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        // Spd_x: how far foot 1 moves in the new pose, so that stepping by it keeps the foot
        // nearly still; the added amount speeds the walk up
        Em30_Foot_set(1, 1);
        G.pEm->Spd_x += 20;
        if (G.pEm->Type & EM30_SC_CHANGED)
        {
            G.pEm->Spd_x += 10;
        }
        if (Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x400) && G.pEm->Hokan_flg == 0)
        {
            G.pEm->Routine_2 = 2;
            EM30_SCNT(G.pEm) = 90;
        }
        break;
    case 2:
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x20);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Spd_x = 20;
        if (G.pEm->Type & EM30_SC_CHANGED)
        {
            G.pEm->Spd_x += 10;
        }
        count = G.pEm->unk09E;
        G.pEm->unk09E = count - 1;
        if (count == 0)
        {
            G.pEm->Routine_2 = 1;
        }
        break;
    }
    Add_speedXZ(0);
}

static VOID Em30_mv02_br(VOID)
{
}

static VOID Em30_mv02(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0xE;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x30);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    }
    Em30_Foot_set(1, 1);
    G.pEm->Spd_x /= 2;
    G.pEm->Spd_x += 160;
    Add_speedXZ(0);
}

static VOID Em30_mv03_br(VOID)
{
}

static VOID Em30_mv03(VOID)
{
    SVECTOR ofs = { 800, 337, 0 };    // offset of the hit point from part 15
    SVECTOR pos = { 900, 0, 0 };      // radius of the hit in vx, then the hit point
    VECTOR floor_pos;                 // the hit point, for the floor check
    UCHAR step;                       // set when the hit point is at a step
    INT dir;                          // direction from em30 to the player
    SHORT cdir_y;                     // heading of em30, kept across the facing check
    INT side;                         // 1 when the player faces within a quarter turn of dir - 0x400
    INT turn;                         // 0x400 or -0x400: dir - turn is the player's new heading

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        if (G.pEm->Type & EM30_SC_CHANGED)
        {
            G.pEm->Move_cnt = 20;
        }
        G.pEm->Hokan_flg = 0xF;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        if (Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x400) || EM30_FREE(G.pEm)->Pl_dist > 4000)
        {
            if (G.pEm->Move_cnt < 30)
            {
                G.pEm->Routine_2 = 2;
                Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
                return;
            }
        }
        if (G.pEm->Move_cnt >= 36 && G.pEm->Move_cnt < 44)
        {
            if (Parts_hit_ck(&G.pEm->pSin_parts_ptr[15], &ofs, &pos, (ENEMY_WORK*)&G.Player) &&
                !G.Player.Damage_flg)
            {
                // knocks the player toward dir - 0x400, a quarter turn off the line from em30 to
                // him: he is turned to face that way or its opposite, whichever is nearer (Cdir_ck,
                // with em30's heading set to it for the call). Damage routine 1 (he faces that way)
                // slides him forward and routine 0 backward
                dir = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
                cdir_y = G.pEm->Cdir_y;
                G.pEm->Cdir_y = dir - 0x400;
                side = Cdir_ck((ENEMY_WORK*)&G.Player) & 0xFF;
                G.pEm->Cdir_y = cdir_y;
                turn = (side << 11) - 0x400;
                G.Player.Cdir_y = dir - turn;
                G.Player.pEnemy_ptr = G.pEm;
                G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
                // his Routine_0 5 (an enemy's damage routine), Routine_1 = side
                *(ULONG*)&G.Player.Routine_0 = (side << 8) | 5;
                Snd_se_enem(7);
                G.Player.Life -= 10;
                if (G.Player.Life < 0)
                {
                    G.Player.Life = 1;
                }
            }
            // Parts_hit_ck has left the point tested in pos
            floor_pos.vx = pos.vx;
            floor_pos.vy = pos.vy;
            floor_pos.vz = pos.vz;
            Floor_high_ck(&floor_pos, 400, &step);
            if (step)
            {
                G.pEm->Routine_2 = 3;
            }
        }
        if (G.pEm->Move_cnt == 37)
        {
            Snd_se_enem(4);
        }
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        EM30_FREE(G.pEm)->At_timer = 30;
        break;
    case 3:
        G.pEm->Routine_2 = 4;
        G.pEm->Move_no = 0xA;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 3;
        Snd_se_enem(6);
        // fall through
    case 4:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x400);
        if ((G.pEm->Type & EM30_SC_CHANGED) && G.pEm->Move_cnt == 30)
        {
            G.pEm->Routine_2 = 5;
        }
        break;
    case 5:
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        EM30_FREE(G.pEm)->At_timer = 60;
        break;
    }
    Em30_Foot_set(0, 0);
}

static VOID Em30_mv04_br(VOID)
{
}

static VOID Em30_mv04(VOID)
{
    SVECTOR ofs = { 900, 337, 0 };    // offset of the hit point from part 15
    SVECTOR pos = { 500, 0, 0 };      // radius of the hit in vx, then the hit point

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 4;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        if (G.pEm->Type & EM30_SC_CHANGED)
        {
            G.pEm->Move_cnt = 20;
        }
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        // fall through
    case 1:
        if (Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x320) || EM30_FREE(G.pEm)->Pl_dist > 3500)
        {
            if (G.pEm->Move_cnt < 15)
            {
                G.pEm->Routine_2 = 2;
                Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
                return;
            }
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        if (G.pEm->Move_cnt >= 35 && G.pEm->Move_cnt < 43)
        {
            if (Parts_hit_ck(&G.pEm->pSin_parts_ptr[15], &ofs, &pos, (ENEMY_WORK*)&G.Player) &&
                !G.Player.Damage_flg)
            {
                // 0x205: em30's player damage routine 2; 0x202: his Routine_0 2, damage routine 2
                *(ULONG*)&G.Player.Routine_0 = 0x205;
                if (G.pEm->Move_cnt >= 38)
                {
                    *(ULONG*)&G.Player.Routine_0 = 0x202;
                }
                G.Player.pEnemy_ptr = G.pEm;
                G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
                Snd_se_enem(7);
                G.Player.Life -= 10;
                if (G.Player.Life < 0)
                {
                    G.Player.Life = 1;
                }
            }
        }
        if (G.pEm->Move_cnt == 37)
        {
            Snd_se_enem(4);
        }
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        break;
    }
    if (G.pEm->Move_cnt < 50)
    {
        Em30_Foot_set(0, 1);
    }
    else
    {
        Em30_Foot_set(0, 0);
    }
}

static VOID Em30_mv05_br(VOID)
{
}

static VOID Em30_mv05(VOID)
{
    SVECTOR ofs = { 1000, 337, 0 };    // offset of the hit point from part 15
    SVECTOR pos = { 700, 0, 0 };       // radius of the hit in vx, then the hit point

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0xB;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        Snd_se_enem(3);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        if (G.pEm->Move_cnt == 44)
        {
            if (Parts_hit_ck(&G.pEm->pSin_parts_ptr[15], &ofs, &pos, (ENEMY_WORK*)&G.Player))
            {
                *(ULONG*)&G.Player.Routine_0 = 6;    // his death by an enemy, routine 0
                G.Player.pEnemy_ptr = G.pEm;
                G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
                G.Player.Sce_free0 = pos.vx;
                G.Player.Sce_free1 = pos.vz;
                Snd_se_enem(2);
            }
            else
            {
                Snd_se_enem(6);
            }
        }
        if (G.pEm->Move_cnt == 37)
        {
            Snd_se_enem(4);
        }
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        break;
    }
    Em30_Foot_set(0, 1);
}

static VOID Em30_mv06_br(VOID)
{
}

static VOID Em30_mv06(VOID)
{
    PARTS_W* parts;    // the body parts, for part 7, which parts 8, 9, 13 and 14 follow
    PARTS_W* part;     // the part being blended

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    EM30_FREE(G.pEm)->Flinch_cnt = 9;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x14;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Type |= EM30_SC_CHANGED;
        G.pEm->Timer0 = 0xFFF;
        EM30_SCNT(G.pEm) = 1;
        Flg_on(G.SaveData.Room_flg, ROOM_EVENT_29);
        Snd_se_enem(1);
        Snd_se_enem(8);
        G.pEm->Life = 150;
        EM30_FREE(G.pEm)->Etc_flg |= EM30_FLG_CHANGING;
        // fall through
    case 1:
        // The weights of the changing parts throb: a random amount is added or taken off, by the
        // sign in EM30_SCNT, which flips every frame. By motion frame:
        // - to 109: parts 10-12 throb about Timer0, which falls from 0xFFF to 55 in three bursts
        //   (frames 11-20, 61-70 and 97-106); at 110 their weight is set to 0
        // - to 69: parts 7-9, 13 and 14 throb about 0xFFF
        // - 71-100: part 7's weight falls by 136 a frame (to 15) and parts 8, 9, 13 and 14 throb
        //   about it
        // - 101-150: those five weights are cleared after each throb, so from 102 they throb about 0
        //   (on 101 about what the frame before left)
        if (G.pEm->Move_cnt == 96 || G.pEm->Move_cnt == 60 || G.pEm->Move_cnt == 120)
        {
            Snd_se_enem(8);
        }
        if (G.pEm->Move_cnt == 150)
        {
            Snd_se_enem(9);
        }
        if (G.pEm->Move_cnt < 110)
        {
            part = &G.pEm->pSin_parts_ptr[10];
            part->Key_rot.pad = G.pEm->Timer0 + EM30_SCNT(G.pEm) * Rnd() * 3;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
            part = &G.pEm->pSin_parts_ptr[11];
            part->Key_rot.pad = G.pEm->Timer0 - EM30_SCNT(G.pEm) * Rnd() * 3;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
            part = &G.pEm->pSin_parts_ptr[12];
            part->Key_rot.pad = G.pEm->Timer0 + EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
            if (G.pEm->Move_cnt >= 11 && G.pEm->Move_cnt < 21)
            {
                G.pEm->Timer0 -= 101;
            }
            if (G.pEm->Move_cnt >= 61 && G.pEm->Move_cnt < 71)
            {
                G.pEm->Timer0 -= 101;
            }
            if (G.pEm->Move_cnt >= 97 && G.pEm->Move_cnt < 107)
            {
                G.pEm->Timer0 -= 202;
            }
        }
        if (G.pEm->Move_cnt == 110)
        {
            EM30_PARTS_BLEND(10, 0);
            EM30_PARTS_BLEND(11, 0);
            EM30_PARTS_BLEND(12, 0);
            G.pEm->Timer0 = 0xFFF;
        }
        if (G.pEm->Move_cnt < 70)
        {
            part = &G.pEm->pSin_parts_ptr[7];
            part->Key_rot.pad = part->Key_rot.pad + EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
            part = &G.pEm->pSin_parts_ptr[8];
            part->Key_rot.pad = part->Key_rot.pad - EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
            part = &G.pEm->pSin_parts_ptr[9];
            part->Key_rot.pad = part->Key_rot.pad + EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
            part = &G.pEm->pSin_parts_ptr[13];
            part->Key_rot.pad = part->Key_rot.pad - EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
            part = &G.pEm->pSin_parts_ptr[14];
            part->Key_rot.pad = part->Key_rot.pad + EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0xFFF;
        }
        if (G.pEm->Move_cnt >= 71 && G.pEm->Move_cnt < 101)
        {
            parts = G.pEm->pSin_parts_ptr;
            Sa_parts_mod(&parts[7], 1);
            part = &G.pEm->pSin_parts_ptr[8];
            part->Key_rot.pad = parts[7].Key_rot.pad - EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part = &G.pEm->pSin_parts_ptr[9];
            part->Key_rot.pad = parts[7].Key_rot.pad + EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part = &G.pEm->pSin_parts_ptr[13];
            part->Key_rot.pad = parts[7].Key_rot.pad - EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part = &G.pEm->pSin_parts_ptr[14];
            part->Key_rot.pad = parts[7].Key_rot.pad + EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            parts[7].Key_rot.pad -= 136;
        }
        if (G.pEm->Move_cnt >= 101 && G.pEm->Move_cnt < 151)
        {
            part = &G.pEm->pSin_parts_ptr[7];
            part->Key_rot.pad = part->Key_rot.pad + EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0;
            part = &G.pEm->pSin_parts_ptr[8];
            part->Key_rot.pad = part->Key_rot.pad - EM30_SCNT(G.pEm) * Rnd();
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0;
            part = &G.pEm->pSin_parts_ptr[9];
            part->Key_rot.pad = part->Key_rot.pad + EM30_SCNT(G.pEm) * Rnd();
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0;
            part = &G.pEm->pSin_parts_ptr[13];
            part->Key_rot.pad = part->Key_rot.pad - EM30_SCNT(G.pEm) * Rnd() * 2;
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0;
            part = &G.pEm->pSin_parts_ptr[14];
            part->Key_rot.pad = part->Key_rot.pad + EM30_SCNT(G.pEm) * Rnd();
            Sa_parts_mod(part, 1);
            part->Key_rot.pad = 0;
        }
        EM30_SCNT(G.pEm) *= -1;
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
        G.pEm->Type |= EM30_SC_CHANGED;
        EM30_FREE(G.pEm)->Etc_flg &= ~EM30_FLG_CHANGING;
        break;
    }
    Em30_Foot_set(0, 1);
}

static VOID Em30_mv07_br(VOID)
{
}

static VOID Em30_mv07(VOID)
{
    SVECTOR ofs = { 900, 337, 0 };    // offset of the hit point from part 15
    SVECTOR pos = { 900, 0, 0 };      // radius of the hit in vx, then the hit point
    PARTS_W* hand;                    // part 15

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    hand = &G.pEm->pSin_parts_ptr[15];
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        EM30_FREE(G.pEm)->At_timer = 10;
        break;
    }
    if (G.pEm->Move_cnt == 1 || G.pEm->Move_cnt == 18)
    {
        Snd_se_enem(4);
    }
    if ((G.pEm->Move_cnt >= 4 && G.pEm->Move_cnt < 14) || (G.pEm->Move_cnt >= 18 && G.pEm->Move_cnt < 28))
    {
        if (Parts_hit_ck(hand, &ofs, &pos, (ENEMY_WORK*)&G.Player) && !G.Player.Damage_flg)
        {
            *(ULONG*)&G.Player.Routine_0 = 0x202;
            Snd_se_enem(7);
            G.Player.Life -= 5;
            if (G.Player.Life < 0)
            {
                G.Player.Life = 1;
            }
        }
    }
}

static VOID Em30_mv08_br(VOID)
{
}

static VOID Em30_mv08(VOID)
{
    SHORT turn;    // turn toward the player, 0 when he is ahead

    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Timer0 = 120;
        // fall through
    case 1:
        turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x10);
        if (EM30_FREE(G.pEm)->Pl_dist > 2500 && turn == 0 && G.pEm->Timer0 < 100)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x501;
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x20);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        if (G.pEm->Timer0-- == 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x501;
        }
        break;
    }
    Em30_Foot_set(1, 1);
    G.pEm->Spd_x += 30;
    Add_speedXZ(0x800);
}

static VOID Em30_mv00_br_type04(VOID)
{
}

static VOID Em30_mv00_type04(VOID)
{
    PARTS_W* parts;    // the body parts, for part 15

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Snd_se_enem(3);
        Snd_se_enem(6);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    case 2:
        G.pEm->Timer0 = 10;
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 2;
        G.pEm->Hokan_flg = 0xF;
        Snd_se_enem(8);
        // fall through
    case 3:
        // the step taken off the weights starts at 10 and grows by 10 a frame
        EM30_PARTS_SHRINK(8, G.pEm->Timer0);
        EM30_PARTS_SHRINK(9, G.pEm->Timer0);
        EM30_PARTS_SHRINK(13, G.pEm->Timer0);
        EM30_PARTS_SHRINK(14, G.pEm->Timer0);
        parts = G.pEm->pSin_parts_ptr;
        parts[15].Key_rot.pad -= G.pEm->Timer0;
        if (parts[15].Key_rot.pad < 0)
        {
            parts[15].Key_rot.pad = 0;
        }
        Sa_parts_mod(&parts[15], 1);
        G.pEm->Timer0 += 10;
        if (parts[15].Key_rot.pad <= 0)
        {
            G.pEm->Routine_2 = 6;
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    case 4:
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no = 3;
        G.pEm->Hokan_flg = 0xF;
        Snd_se_enem(9);
        // fall through
    case 5:
        // the same, if step 3's motion ended first; only the weight ends this step
        EM30_PARTS_SHRINK(8, G.pEm->Timer0);
        EM30_PARTS_SHRINK(9, G.pEm->Timer0);
        EM30_PARTS_SHRINK(13, G.pEm->Timer0);
        EM30_PARTS_SHRINK(14, G.pEm->Timer0);
        parts = G.pEm->pSin_parts_ptr;
        parts[15].Key_rot.pad -= G.pEm->Timer0;
        if (parts[15].Key_rot.pad < 0)
        {
            parts[15].Key_rot.pad = 0;
        }
        Sa_parts_mod(&parts[15], 1);
        G.pEm->Timer0 += 10;
        if (parts[15].Key_rot.pad <= 0)
        {
            G.pEm->Routine_2 = 6;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    case 6:
        G.pEm->Routine_2 = 7;
        G.pEm->Move_no = 1;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Move_cnt = 0;
        Flg_on(G.SaveData.Room_flg, ROOM_EVENT_29);
        // fall through
    case 7:
        if (G.pEm->Move_cnt == 20)
        {
            Snd_se_enem(4);
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    case 8:
        G.pEm->Routine_2 = 9;
        G.pEm->Move_no = 4;
        G.pEm->Hokan_flg = 3;
        Flg_on(G.SaveData.Room_flg, ROOM_EVENT_31);
        Snd_se_enem(0);
        // fall through
    case 9:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x400);
        break;
    case 10:
        G.pEm->Routine_2 = 11;
        G.pEm->Hokan_flg = 3;
        Snd_se_enem(0);
        Snd_se_enem(1);
        // fall through
    case 11:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x400);
        break;
    case 12:
        G.pEm->Routine_2 = 13;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 20;
        G.pEm->Spd_x = 300;
        G.pEm->Hokan_flg = 3;
        Flg_on(G.SaveData.Room_flg, ROOM_EVENT_30);
        Snd_se_enem(6);
        // fall through
    case 13:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 1, 0x400);
        G.pEm->Spd_x += 50;
        Add_speedXZ(0x800);
        break;
    case 14:
        break;
    }
}

static VOID Em30_mv09_br(VOID)
{
}

static VOID Em30_mv09(VOID)
{
    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x10;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Snd_se_enem(3);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        break;
    case 2:
        G.pEm->Move_no = 0xD;
        G.pEm->Routine_2 = 3;
        G.pEm->Hokan_flg = 0xF;
        Snd_se_enem(10);
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        Em30_Foot_set(0, 1);
        break;
    case 4:
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Type &= 0xFC;
        break;
    }
}

static VOID Em30_mv0a_br(VOID)
{
}

static VOID Em30_mv0a(VOID)
{
    PARTS_W* parts;    // the body parts, for the other arm's model in part 16

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Timer0 = 120;
        // fall through
    case 1:    // walk while Timer0 is above 70, then stand with the motion going on until it runs out
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        if (G.pEm->Timer0 > 70)
        {
            Em30_Foot_set(1, 1);
            G.pEm->Spd_x += 10;
            Add_speedXZ(0);
        }
        if (G.pEm->Timer0 == 70)
        {
            Flg_on(G.SaveData.Room_flg, ROOM_EVENT_31);
        }
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 0xF;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Timer0 = 150;
        // fall through
    case 3:    // motion 0xF: at frame 91 part 15 takes the model and packets of part 16
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        if (G.pEm->Move_cnt == 91)
        {
            Snd_se_enem(6);
            parts = G.pEm->pSin_parts_ptr;
            G.pEm->pSin_parts_ptr[15].Model.pTmd = parts[16].Model.pTmd;
            G.pEm->pSin_parts_ptr[15].Model.pTmd2 = parts[16].Model.pTmd2;
            G.pEm->pSin_parts_ptr[15].Model.pPacket = parts[16].Model.pPacket;
            G.pEm->pSin_parts_ptr[15].Model.pPacket2 = parts[16].Model.pPacket2;
            Flg_on(G.SaveData.Room_flg, ROOM_EVENT_30);
        }
        break;
    case 4:
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Timer0 = 70;
        // fall through
    case 5:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        Em30_Foot_set(1, 1);
        G.pEm->Spd_x += 10;
        Add_speedXZ(0);
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 6;
            G.pEm->Timer0 = 40;
            Snd_se_enem(10);
        }
        break;
    case 6:
        // Routine_2 is stored as 6 again, not 7: while the motion runs this step repeats, which
        // restarts the easing every frame. When it first ends, step 7 plays it once more
        G.pEm->Move_no = 0xD;
        G.pEm->Routine_2 = 6;
        G.pEm->Hokan_flg = 0xF;
        if (G.pEm->Move_cnt == 60)
        {
            Snd_se_enem(3);
        }
        // fall through
    case 7:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        Em30_Foot_set(0, 1);
        break;
    case 8:
        G.pEm->Move_no = 0x13;
        G.pEm->Routine_2 = 9;
        G.pEm->Hokan_flg = 0xF;
        // fall through
    case 9:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        if (G.pEm->Move_cnt >= 18)
        {
            G.pEm->Routine_2 = 10;
            G.pEm->Timer0 = 2;
        }
        break;
    case 10:
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 11;
        }
        break;
    case 11:
        G.pEm->Routine_2 = 12;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        G.pEm->Timer0 = 30;
        // fall through
    case 12:    // walk again, turning toward the player, until Timer0 runs out
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x40);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        Em30_Foot_set(1, 1);
        G.pEm->Spd_x += 10;
        Add_speedXZ(0);
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 13;
        }
        break;
    case 13:
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Type &= 0xFE;
        G.pEm->Be_flg &= ~8;
        break;
    }
}

static VOID Em30_mv0b_br(VOID)
{
}

static VOID Em30_mv0b(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0xE;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        EM30_FREE(G.pEm)->Etc_flg |= EM30_FLG_GOAL;
        EM30_FREE(G.pEm)->Goal_x = -22000;
        EM30_FREE(G.pEm)->Goal_z = -12000;
        // fall through
    case 1:
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, 0x60);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (EM30_FREE(G.pEm)->Pl_dist < 500)
        {
            G.pEm->Routine_2 = 2;
        }
        Em30_Foot_set(1, 1);
        G.pEm->Spd_x /= 2;
        G.pEm->Spd_x += 160;
        Add_speedXZ(0);
        break;
    case 2:
        break;
    }
}

static VOID Em30_mv0c_br(VOID)
{
    SHORT turn;    // turn toward the player, 0 when he is ahead

    turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x2C8);
    if (EM30_FREE(G.pEm)->Pl_dist < 2000 && turn == 0)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x701;
    }
}

static VOID Em30_mv0c(VOID)
{
    INT count;    // the countdown before this step

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0xE;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        EM30_SCNT(G.pEm) = 20;
        // fall through
    case 1:
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x10);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em30_Foot_set(1, 1);
        G.pEm->Spd_x /= 2;
        G.pEm->Spd_x += 160;
        Add_speedXZ(0);
        if (G.pEm->Be_flg & 0x10)
        {
            count = G.pEm->unk09E;
            G.pEm->unk09E = count - 1;
            if (count == 0)
            {
                *(ULONG*)&G.pEm->Routine_0 = 0x701;
                G.pEm->Spd_x = 0;
            }
        }
        break;
    }
}

static VOID Em30_mv0d_br(VOID)
{
}

static VOID Em30_mv0d(VOID)
{
    SHORT turn;    // 0 when the player is within a quarter turn of the heading plus 0x400

    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x12;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        EM30_SCNT(G.pEm) = 8;
        G.pEm->Cdir_y += 0x400;
        turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x400);
        G.pEm->Cdir_y -= 0x400;
        if (turn != 0)
        {
            G.pEm->Move_no = 0x13;
            EM30_SCNT(G.pEm) = -8;
        }
        // fall through
    case 1:
        G.pEm->Cdir_y += EM30_SCNT(G.pEm);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Cdir_y += EM30_SCNT(G.pEm) << 5;
        // Routine_0 1, Routine_1 1, Routine_2 2: move 1's slow walk, with its set-up done here
        *(ULONG*)&G.pEm->Routine_0 = 0x20101;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        EM30_SCNT(G.pEm) = 90;
        break;
    }
}

static VOID Em30_Damage(VOID)
{
    VECTOR ofs = { 0, 0, 0 };    // offset of the blood from the part
    SHORT dir;                   // direction from em30 to the player
    ULONG effect;                // Esp_call code of the blood

    if (G.pEm->Routine_3 == 0)
    {
        EM30_FREE(G.pEm)->Dm_wait = 9;
        dir = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x20);
        Snd_se_enem(0);
        effect = 0x3000;
        if (EM30_FREE(G.pEm)->Pl_dist > 4000)
        {
            effect = 0x2400;
            G.pEm->Life += 5;
        }
        if (G.pEm->Routine_2 == 0)
        {
            Esp_call(effect, dir, &G.pEm->pSin_parts_ptr[2].Workm, &ofs);
        }
        if (G.pEm->Routine_2 == 1)
        {
            Esp_call(effect, dir, &G.pEm->pSin_parts_ptr[8].Workm, &ofs);
        }
        if (G.pEm->Routine_2 == 2)
        {
            Esp_call(effect, dir, &G.pEm->pSin_parts_ptr[9].Workm, &ofs);
        }
        // while the count lasts, the routine of the frame before is put back. At 0 the count wraps
        // to 255 and the damage routine runs; Em30_dm00 sets it anew
        if (EM30_FREE(G.pEm)->Flinch_cnt-- != 0)
        {
            *(ULONG*)&G.pEm->Routine_0 = EM30_FREE(G.pEm)->Routine_old;
            return;
        }
    }
    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    Em30_dm_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
}

static VOID Em30_dm00(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0xF;
        EM30_FREE(G.pEm)->Flinch_cnt = (Rnd() & 3) + 3;
        Snd_se_enem((Rnd() & 1) ? 3 : 1);
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x100);
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, 0x50);
        break;
    }
}

static VOID Em30_Die(VOID)
{
    VECTOR ofs = { 0, 0, 0 };    // offset of the blood from the part
    SHORT dir;                   // direction from em30 to the player

    if (G.pEm->Routine_3 == 0 && (EM30_FREE(G.pEm)->Etc_flg & EM30_FLG_CHANGING))
    {
        EM30_FREE(G.pEm)->Dm_wait = 9;
        dir = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
        if (G.pEm->Routine_2 == 0)
        {
            Esp_call(0x2000, dir, &G.pEm->pSin_parts_ptr[2].Workm, &ofs);
        }
        if (G.pEm->Routine_2 == 1)
        {
            Esp_call(0x2000, dir, &G.pEm->pSin_parts_ptr[8].Workm, &ofs);
        }
        if (G.pEm->Routine_2 == 2)
        {
            Esp_call(0x2000, dir, &G.pEm->pSin_parts_ptr[9].Workm, &ofs);
        }
        G.pEm->Life = 50;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        *(ULONG*)&G.pEm->Routine_0 = EM30_FREE(G.pEm)->Routine_old;
        return;
    }
    G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
    Em30_die_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
}

static VOID Em30_die00(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 9;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_enem(1);
        // fall through
    case 1:
        if (G.pEm->Move_cnt == 80)
        {
            Snd_se_enem(10);
        }
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Timer0 = 300;
        G.pEm->Routine_3 = 3;
        Flg_on(G.SaveData.Room_flg, ROOM_EVENT_28);
        // fall through
    case 3:
        // lies until the start type becomes 2; Timer0 is not counted
        if ((G.pEm->Type & 0xF) == 2)
        {
            G.pEm->Routine_3 = 4;
        }
        break;
    case 4:
        G.pEm->Routine_3 = 5;
        G.pEm->Move_no = 0xC;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        // fall through
    case 5:
        if (G.pEm->Move_cnt == 60)
        {
            Snd_se_enem(10);
        }
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        *(ULONG*)&G.pEm->Routine_0 = 0xB01;
        break;
    }
    Em30_Foot_set(0, 0);
}

static VOID Em30_Scenario(VOID)
{
}

static VOID Em30_Dead(VOID)
{
}

static VOID Pldamege_Em30(VOID)
{
    Pldamage_Em30_tbl[G.Player.Routine_1]();
}

static VOID Em30_pldm00(VOID)
{
    // steps 0-3 are the throw (Be_flg 0x10: the room collision acted on him last frame), 5-6 the
    // hit against the room, 7-8 lying, 9-12 getting up; 4 and 13 give control back. A throw that
    // meets nothing goes from step 3 to step 4
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 0xD;
        G.Player.Move_cnt = 6;
        G.Player.Hokan_flg = 3;
        G.Player.Spd_x = 1200;
        G.Player.Neck_flg = NECK_FLG_DISABLE;
        G.Status_flg |= STAT_PL_BUSY;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4010001, (VECTOR*)&G.Player.Pos_x);
        // fall through
    case 1:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x400);
        G.Player.Spd_x -= 150;
        if (G.Player.Spd_x < 400)
        {
            G.Player.Spd_x = 400;
        }
        if (G.Player.Be_flg & 0x10)
        {
            G.Player.Routine_2 = 5;
        }
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 0xE;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 3;
        // fall through
    case 3:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x400);
        G.Player.Spd_x -= 50;
        if (G.Player.Spd_x < 0)
        {
            G.Player.Spd_x = 0;
        }
        if ((G.Player.Be_flg & 0x10) && G.Player.Spd_x >= 300)
        {
            G.Player.Routine_2 = 5;
        }
        break;
    case 5:
        G.Player.Routine_2 = 6;
        G.Player.Move_no = 0xF;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        G.Player.Spd_x = 0;
        Snd_se_stad(0x4070001, (VECTOR*)&G.Player.Pos_x);
        Snd_se_stad(0x4020001, (VECTOR*)&G.Player.Pos_x);
        // fall through
    case 6:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x400);
        break;
    case 7:
        G.Player.Routine_2 = 8;
        G.Player.Move_no = 0;
        G.Player.Timer0 = 75;
        if (G.Player.Life < 30)
        {
            G.Player.Timer0 = 275;
        }
        if (G.Player.Life < 10)
        {
            G.Player.Timer0 += 380;
        }
        // fall through
    case 8:
        // lies, with motion 0 of the character's sub motion data; the wait loses 4 a frame and 9
        // more for a new button press
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x400);
        G.Player.Timer0 -= 4 + Gacha_ch() * 9;
        if (G.Player.Timer0 < 0)
        {
            G.Player.Routine_2 = 9;
        }
        break;
    case 9:
        G.Player.Routine_2 = 10;
        G.Player.Move_no = 0x10;
        G.Player.Move_cnt = 0;
        // fall through
    case 10:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x400);
        break;
    case 11:
        G.Player.Routine_2 = 12;
        G.Player.Move_no = 0xB;
        // fall through
    case 12:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x400);
        break;
    case 4:
    case 13:
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Player.Neck_flg = 0;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
    Add_speedXZ(0x800);
}

static VOID Em30_pldm01(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 0xC;
        G.Player.Hokan_flg = 3;
        G.Player.Spd_x = 400;
        G.Player.Neck_flg = NECK_FLG_DISABLE;
        G.Player.Move_cnt = 0;
        G.Status_flg |= STAT_PL_BUSY;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4020001, (VECTOR*)&G.Player.Pos_x);
        // fall through
    case 1:    // the slide: the speed, 400 at the start, falls by 40 a frame to 0
        if (G.Player.Hokan_flg == 1)
        {
            Snd_se_stad(0x4070001, (VECTOR*)&G.Player.Pos_x);
        }
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x400);
        G.Player.Spd_x -= 40;
        if (G.Player.Spd_x < 0)
        {
            G.Player.Spd_x = 0;
        }
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 0;
        G.Player.Timer0 = 25;
        if (G.Player.Life < 30)
        {
            G.Player.Timer0 = 225;
        }
        if (G.Player.Life < 10)
        {
            G.Player.Timer0 += 380;
        }
        // fall through
    case 3:    // lie until Timer0 is below 0: 4 a frame, 10 more when Gacha_ch returns 1
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x400);
        G.Player.Timer0 -= 4 + Gacha_ch() * 10;
        if (G.Player.Timer0 < 0)
        {
            G.Player.Routine_2 = 4;
        }
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = 0x10;
        G.Player.Move_cnt = 0;
        // fall through
    case 5:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x400);
        break;
    case 6:
        G.Player.Routine_2 = 7;
        G.Player.Move_no = 0xB;
        // fall through
    case 7:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x400);
        break;
    case 8:
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Player.Neck_flg = 0;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
    Add_speedXZ(0);
}

static VOID Em30_pldm02(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 2;
        G.Player.Hokan_flg = 3;
        G.Player.unk09E = 2;
        G.Player.Move_cnt = 0;
        G.Player.Neck_flg = NECK_FLG_DISABLE;
        G.Status_flg |= STAT_PL_BUSY;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Snd_se_stad(0x4000001, (VECTOR*)&G.Player.Pos_x);
        // fall through
    case 1:
        // the player's unk09E counts down the two ends of the motion
        if ((EM30_SCNT(&G.Player) -= Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x400)) == 0)
        {
            G.Player.Routine_2 = 2;
        }
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Timer0 = 50;
        G.Player.Move_no = 0;
        G.Player.Hokan_flg = 6;
        if (G.Player.Life < 30)
        {
            G.Player.Timer0 = 250;
        }
        if (G.Player.Life < 10)
        {
            G.Player.Timer0 += 380;
        }
        // fall through
    case 3:
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        G.Player.Timer0 -= 4 + Gacha_ch() * 10;
        if (G.Player.Timer0 < 0)
        {
            G.Player.Routine_2 = 4;
        }
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = 0x10;
        G.Player.Move_cnt = 0;
        // fall through
    case 5:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x400);
        break;
    case 6:
        G.Player.Routine_2 = 7;
        G.Player.Move_no = 0xB;
        // fall through
    case 7:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x400);
        break;
    case 8:
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Player.Neck_flg = 0;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
}

static VOID Pldie_Em30(VOID)
{
    Pldie_Em30_tbl[G.Player.Routine_1]();
}

static VOID Em30_pldie00(VOID)
{
    VECTOR ofs = { 0, 0, 0 };    // offset of the blood from the part
    INT dx;                      // x from a part to the hit point
    INT dz;                      // z from a part to the hit point
    PARTS_W* parts;              // the player's body parts
    PARTS_W* pair;               // the player's body parts, for the check of parts 2 and 5

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 3;
        G.Status_flg |= STAT_PL_BUSY;
        G.Player.Move_no = 1;
        G.Player.Neck_flg = NECK_FLG_DISABLE;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        G.Player.Move_cnt = 0;
        G.Player.Spd_x = 0;
        Snd_se_stad(0x4030001, (VECTOR*)&G.Player.Pos_x);
        // Sce_free0 and Sce_free1: x and z of the point Em30_mv05 tested. Each test measures a
        // part's distance from it
        parts = G.Player.pSin_parts_ptr;
        dx = G.Player.Sce_free0 - parts->Workm.t[0];
        dz = G.Player.Sce_free1 - parts->Workm.t[2];
        if (SquareRoot0(dx * dx + dz * dz) > 300)
        {
            EM30_PARTS_SWELL(parts, 5000);
            EM30_PARTS_REDDEN(parts);
            Esp_call(0x3000, 0, &parts->Workm, &ofs);
        }
        pair = G.Player.pSin_parts_ptr;
        dx = G.Player.Sce_free0 - pair[2].Workm.t[0];
        dz = G.Player.Sce_free1 - pair[2].Workm.t[2];
        if (SquareRoot0(dx * dx + dz * dz) > 300)
        {
            EM30_PARTS_REDDEN(&pair[2]);
            EM30_PARTS_SWELL(&pair[2], 5000);
            Esp_call(0x2800, 0, &pair[2].Workm, &ofs);
            EM30_PARTS_REDDEN(&pair[5]);
            EM30_PARTS_SWELL(&pair[5], 5000);
            Esp_call(0x2800, 0, &pair[5].Workm, &ofs);
        }
        parts = G.Player.pSin_parts_ptr;
        dx = G.Player.Sce_free0 - parts[1].Workm.t[0];
        dz = G.Player.Sce_free1 - parts[1].Workm.t[2];
        if (SquareRoot0(dx * dx + dz * dz) > 300)
        {
            EM30_PARTS_REDDEN(&parts[1]);
            EM30_PARTS_SWELL(&parts[1], 6000);
            Esp_call(0x3000, 0, &parts[1].Workm, &ofs);
        }
        parts = G.Player.pSin_parts_ptr;
        dx = G.Player.Sce_free0 - parts[8].Workm.t[0];
        dz = G.Player.Sce_free1 - parts[8].Workm.t[2];
        if (SquareRoot0(dx * dx + dz * dz) > 300)
        {
            EM30_PARTS_REDDEN(&parts[8]);
            EM30_PARTS_SWELL(&parts[8], 6000);
            Esp_call(0x3000, 0, &parts[8].Workm, &ofs);
        }
        // fall through
    case 1:
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x400);
        break;
    case 2:
        *(ULONG*)&G.Player.Routine_0 = 7;
        break;
    }
}

static VOID Em30_Foot_set(ULONG Mode, ULONG Foot_no)
{
    PARTS_W* parts;    // the body parts, then the last part of the chosen foot
    MATRIX mat;        // world matrix of the foot in the new pose

    // composes the foot's world matrix in the new pose from the work's matrix, the first part and
    // the three parts of the leg; the foot part's Workm is still last frame's
    parts = G.pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&G.pEm->Cdir_x, (MATRIX*)G.pEm->M);
    CompM((MATRIX*)G.pEm->M, &parts->M, &mat);
    parts += Foot_no * 3 + 3;
    CompM(&mat, &parts[-2].M, &mat);
    CompM(&mat, &parts[-1].M, &mat);
    CompM(&mat, &parts->M, &mat);
    if (Mode == 0)
    {
        G.pEm->Pos_x -= mat.t[0] - parts->Workm.t[0];
        G.pEm->Pos_z -= mat.t[2] - parts->Workm.t[2];
    }
    else
    {
        G.pEm->Spd_x = SquareRoot0((SHORT)(mat.t[0] - parts->Workm.t[0]) * (SHORT)(mat.t[0] - parts->Workm.t[0]) +
                                   (SHORT)(mat.t[2] - parts->Workm.t[2]) * (SHORT)(mat.t[2] - parts->Workm.t[2]));
    }
}
