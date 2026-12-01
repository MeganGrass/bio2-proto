/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM25.C
 */

#define _EM25_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGS.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "ATTACK.H"
#include "OBA.H"
#include "SCA.H"
#include "PL_WEP.H"
#include "SND.H"
#include "ESP.H"
#include "SUB.H"
#include "EM25.H"
#include "DEF\FLAG.H"

// hit sizes of the character: offset x, y, z, radius W, half height, radius D. The code selects
// 0, the usual one, and 2, narrow and tall, for climbing between floor, wall and ceiling
static AT_SIZE Em25_at[4] =
{
    { 0, -900, 0, 1000, 900, 1000 },    // 0 //
    { 0, -900, 0, 900, 900, 900 },      // 1 //
    { 0, -1440, 0, 200, 1440, 200 },    // 2 //
    { 0, 0, 0, 500, 0, 500 }            // 3 //
};

// the hit sizes given to pAt_size
static AT_SIZE* Em25_at_size_tbl[4] =
{
    &Em25_at[0],    // 0 //
    &Em25_at[1],    // 1 //
    &Em25_at[2],    // 2 //
    &Em25_at[3]     // 3 //
};

// not used
static UCHAR Em25_unused_tbl0[16] =
{
    99,     // 0 //
    99,     // 1 //
    99,     // 2 //
    99,     // 3 //
    119,    // 4 //
    99,     // 5 //
    99,     // 6 //
    119,    // 7 //
    99,     // 8 //
    99,     // 9 //
    99,     // 10 //
    119,    // 11 //
    99,     // 12 //
    89,     // 13 //
    99,     // 14 //
    99      // 15 //
};

// routines by Routine_0
static CODE_PTR Em25_routine_0[8] =
{
    &Em25_Init,        // 0 //
    &Em25_Move,        // 1 //
    &Em25_Damage,      // 2 //
    &Em25_Die,         // 3 //
    &Em25_Scenario,    // 4 //
    &Em25_Scenario,    // 5 //
    &Em25_Scenario,    // 6 //
    &Em25_Dead         // 7 //
};

// Em25_Move: decision routines by Type, run while Routine_1 is 0. A move started with Routine_1 1
// runs until a routine clears it
static CODE_PTR Em25_move_tbl[8] =
{
    &Em25_Move_type00,    // 0 //
    &Em25_Move_type01,    // 1 //
    &Em25_Move_type02,    // 2 //
    &Em25_Move_type03,    // 3 //
    &Em25_Move_type04,    // 4 //
    &Em25_Move_type01,    // 5 //
    &Em25_Move_type06,    // 6 //
    &Em25_Move_type07     // 7 //
};

// Em25_Move: move routines by Routine_2
static CODE_PTR Em25_mv_tbl[16] =
{
    &Em25_mv00,    // 0 //
    &Em25_mv01,    // 1 //
    &Em25_mv02,    // 2 //
    &Em25_mv03,    // 3 //
    &Em25_mv04,    // 4 //
    &Em25_mv05,    // 5 //
    &Em25_mv06,    // 6 //
    &Em25_mv07,    // 7 //
    &Em25_mv08,    // 8 //
    &Em25_mv09,    // 9 //
    &Em25_mv0a,    // 10 //
    &Em25_mv0b,    // 11 //
    &Em25_mv0c,    // 12 //
    &Em25_mv0d,    // 13 //
    &Em25_mv0e,    // 14 //
    &Em25_mv0f     // 15 //
};

// Em25_mv00_00: the move it starts next, by the sight flag (row) and a random number 0-7
static UCHAR Em25_mv00_next_tbl[2][8] =
{
    { 2, 1, 2, 2, 2, 1, 2, 5 },     // 0 //
    { 11, 4, 5, 11, 3, 5, 4, 4 }    // 1 //
};

// Em25_mv00: routines by Type
static CODE_PTR Em25_mv00_tbl[8] =
{
    &Em25_mv00_00,    // 0 //
    &Em25_mv00_01,    // 1 //
    &Em25_mv00_01,    // 2 //
    &Em25_mv00_01,    // 3 //
    &Em25_mv00_00,    // 4 //
    &Em25_mv00_01,    // 5 //
    &Em25_mv00_01,    // 6 //
    &Em25_mv00_01     // 7 //
};

// not used
static UCHAR Em25_unused_tbl1[2][8] =
{
    { 0, 1, 0, 0, 0, 0, 0, 1 },    // 0 //
    { 0, 0, 1, 0, 0, 0, 1, 0 }     // 1 //
};

// Em25_mv06: Pl_move_vram_add copy numbers, by the player damage routine (2 or 3) and at random
static UCHAR Em25_pl_blood_tbl[2][2] =
{
    { 5, 7 },
    { 4, 6 }
};

static VECTOR Em25_mv07_esp_ofs = { 500, 0, 0, 0 };    // offset Em25_mv07 gives to Esp_call

// Em25_Damage: damage routines by Routine_2 (Weapon_at_ck stores an Atk_rtn2_tbl value there)
static CODE_PTR Em25_dm_tbl[8] =
{
    &Em25_dm00,    // 0 //
    &Em25_dm00,    // 1 //
    &Em25_dm00,    // 2 //
    &Em25_dm00,    // 3 //
    &Em25_dm00,    // 4 //
    &Em25_dm00,    // 5 //
    &Em25_dm00,    // 6 //
    &Em25_dm00     // 7 //
};

// offset the damage and death routines give to Esp_call
static VECTOR Em25_esp_ofs = { 0, 0, 0, 0 };

// Em25_dm00: the parts it can blow off, each with the part after it
static UCHAR Em25_bomb_parts_tbl[8] =
{
    3,     // 0 //
    5,     // 1 //
    7,     // 2 //
    9,     // 3 //
    11,    // 4 //
    13,    // 5 //
    15,    // 6 //
    17     // 7 //
};

// Em25_dm00: the entries of Em25_bomb_parts_tbl blown off so far; written at run time
static UCHAR Em25_bombed_parts[8] =
{
    0,    // 0 //
    0,    // 1 //
    0,    // 2 //
    0,    // 3 //
    0,    // 4 //
    0,    // 5 //
    0,    // 6 //
    0     // 7 //
};

// Em25_Die: death routines by Routine_1 (the weapon of the hit; Blast_ck stores Blast_rtn)
static CODE_PTR Em25_die_tbl[22] =
{
    &Em25_die01,    // 0 //
    &Em25_die01,    // 1 //
    &Em25_die01,    // 2 //
    &Em25_die01,    // 3 //
    &Em25_die01,    // 4 //
    &Em25_die01,    // 5 //
    &Em25_die01,    // 6 //
    &Em25_die00,    // 7 //
    &Em25_die00,    // 8 //
    &Em25_die00,    // 9 //
    &Em25_die00,    // 10 //
    &Em25_die00,    // 11 //
    &Em25_die01,    // 12 //
    &Em25_die00,    // 13 //
    &Em25_die01,    // 14 //
    &Em25_die01,    // 15 //
    &Em25_die00,    // 16 //
    &Em25_die00,    // 17 //
    &Em25_die00,    // 18 //
    &Em25_die01,    // 19 //
    &Em25_die01,    // 20 //
    &Em25_die00     // 21 //
};

// Em25_Scenario: scripted routines by Routine_1
static CODE_PTR Em25_sce_tbl[4] =
{
    &Em25_sce00,    // 0 //
    &Em25_sce01,    // 1 //
    &Em25_sce02,    // 2 //
    &Em25_sce03     // 3 //
};

// Pldamege_Em25: player routines by the player's Routine_1
static CODE_PTR Pldamage_Em25_tbl[2] = { &Em25_pldm00, &Em25_pldm00 };

static VECTOR Em25_pl_esp_ofs = { 0, 0, 0, 0 };    // not used

// Pldie_Em25: player routines by the player's Routine_1
static CODE_PTR Pldie_Em25_tbl[2] = { &Em25_pldie00, &Em25_pldie01 };

static VOID Em25(VOID)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE) && !(G.pEm->Type & 0x20))
    {
        Em25_routine_0[G.pEm->Routine_0]();
        Oba_set_ofs(G.pEm);
        EM25_FREE(G.pEm)->Oba_hit = Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
        Oba_ck_em();
        EM25_FREE(G.pEm)->Sca_hit = Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
    }
    if (!(G.pEm->Be_flg & 2))
    {
        G.pEm->Kage.unk04 = G.pEm->pAt_size->W;
        G.pEm->Kage.unk06 = G.pEm->Kage.unk04 + 100;
    }
    if (G.pEm->Pos_y < G.pEm->Ground - 3000)
    {
        G.pEm->Kage.unk04 = 0;
        G.pEm->Kage.unk06 = 0;
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em25_Init(VOID)
{
    *(ULONG*)&G.pEm->Routine_0 = 1;
    G.pEm->Move_no = 0x10;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    G.pEm->Damage_flg = 0;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 0;
    if (G.pEm->Type < EM25_SC_CEILING)
    {
        G.pEm->Cdir_x = 0;
        G.pEm->Cdir_z = 0;
        G.pEm->Pos_y = G.pEm->nFloor * -1800;
    }
    if (G.pEm->Type >= EM25_SC_CEILING && G.pEm->Type < 0x20)
    {
        G.pEm->Cdir_x = 0;
        G.pEm->Cdir_z = 0x800;
        G.pEm->Pos_y = -10800;
        G.pEm->Type = EM25_SC_CEILING;
    }
    if (G.pEm->Type == EM25_SC_APPEAR0)
    {
        *(ULONG*)&G.pEm->Routine_0 = 4;
    }
    if (G.pEm->Type == EM25_SC_APPEAR1)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x104;
    }
    G.pEm->pAt_size = Em25_at_size_tbl[0];
    G.pEm->Be_flg &= 0x1FFFFFFF;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Kage_work_set(0, 0, 1300, 1400, &G.pEm->Kage, 0x808080);
    G.pEm->Life = Em_life_tbl[G.pEm->Id - 0x10][Rnd() & 0xF];
    G.pEm->Be_flg |= 0x800;    // draw the model scaled by Size
    G.pEm->Size = 0xCCC;    // about 0.8 (4096 = 1.0)
    EM25_FREE(G.pEm)->at_cnt = 0;
    EM25_FREE(G.pEm)->Die_flg = 0;
    EM25_FREE(G.pEm)->Stuck_cnt = 0;
    EM25_FREE(G.pEm)->Bomb_cnt = 0;
}

static VOID Em25_Move(VOID)
{
    EM25_FREE(G.pEm)->Work0 = Sight_ck_pl();
    // 0 or 1 ends a cycle of sight checks and updates the flag; 2 means no result this frame
    if (!((USHORT)EM25_FREE(G.pEm)->Work0 >> 1))
    {
        EM25_FREE(G.pEm)->Sight_flg &= ~EM25_SIGHT_SEE_PL;
        EM25_FREE(G.pEm)->Sight_flg |= EM25_FREE(G.pEm)->Work0 & EM25_SIGHT_SEE_PL;
    }
    EM25_FREE(G.pEm)->Pl_dist = SquareRoot0((G.Player.Pos_x - G.pEm->Pos_x) * (G.Player.Pos_x - G.pEm->Pos_x)
                                            + (G.Player.Pos_z - G.pEm->Pos_z) * (G.Player.Pos_z - G.pEm->Pos_z));
    if (G.pEm->Routine_1 == 0)
    {
        Em25_move_tbl[G.pEm->Type]();
    }
    Em25_mv_tbl[G.pEm->Routine_2]();
    // Be_flg bits 29-31: the weapon aims that can hit it (Weapon_at_ck); left clear off the floor
    G.pEm->Be_flg &= 0x1FFFFFFF;
    if (G.pEm->Type < EM25_SC_CEILING || G.pEm->Type == EM25_SC_WALL_FOOT)
    {
        Em_atk_flg_set(4000);
    }
    if (EM25_FREE(G.pEm)->at_cnt)
    {
        EM25_FREE(G.pEm)->at_cnt--;
    }
    if (EM25_FREE(G.pEm)->Sca_hit)
    {
        EM25_FREE(G.pEm)->Stuck_cnt++;
    }
    else
    {
        EM25_FREE(G.pEm)->Stuck_cnt = 0;
    }
}

static VOID Em25_Move_type00(VOID)
{
    if (EM25_FREE(G.pEm)->Pl_dist < 6000 && !(EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL))
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 3;    // the move in Routine_2, with Routine_3 (its step) 0
    }
    if (EM25_FREE(G.pEm)->at_cnt == 0)
    {
        if ((Rnd() & 0xFF) == 0 && (EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL))
        {
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 6;
        }
        // a larger floor number is higher
        if (EM25_FREE(G.pEm)->Pl_dist < 7000 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x80)
            && G.pEm->nFloor >= G.Player.nFloor)
        {
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 6 + (Rnd() & 1);
        }
    }
    // Routine_2 2 of the weapon routine is the step that fires or attacks
    if (*(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON && G.Player.Routine_2 == 2 && !(Rnd() & 1))
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 10;
    }
    if (EM25_FREE(G.pEm)->Stuck_cnt > 30)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 10;
    }
    if (G.Player.Damage_flg & DAMAGE_FLG_BUSY)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 11;
    }
}

static VOID Em25_Move_type01(VOID)
{
    EM25_FREE(G.pEm)->Work1 = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x80);
    EM25_FREE(G.pEm)->Work2 = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x100);
    if (*(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON && EM25_FREE(G.pEm)->Work1 && G.Player.Routine_2 == 2)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 3;
    }
    if (EM25_FREE(G.pEm)->Pl_dist < 8000 && EM25_FREE(G.pEm)->Work1)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 3;
    }
    if (EM25_FREE(G.pEm)->at_cnt == 0)
    {
        if (EM25_FREE(G.pEm)->Pl_dist < 7500 && (EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL))
        {
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 6 + (Rnd() & 1);
        }
        if (EM25_FREE(G.pEm)->Pl_dist < 6000 && !EM25_FREE(G.pEm)->Work1 && G.pEm->nFloor >= G.Player.nFloor)
        {
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 7;
        }
    }
    if (*(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON && G.Player.Routine_2 == 2 && !(Rnd() & 0xF))
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 10;
    }
    if (EM25_FREE(G.pEm)->Stuck_cnt > 30)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 10;
    }
}

static VOID Em25_Move_type02(VOID)
{
    if (EM25_FREE(G.pEm)->Pl_dist < 3000 && EM25_FREE(G.pEm)->at_cnt == 0)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 8;
    }
    else if (*(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON && G.Player.Routine_2 == 2)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 8;
    }
    else if (EM25_FREE(G.pEm)->Pl_dist > 5000)
    {
        G.pEm->Routine_1 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 2;
        if (EM25_FREE(G.pEm)->Pl_dist > 5000 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x80))
        {
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 11;
        }
    }
}

static VOID Em25_Move_type03(VOID)
{
}

static VOID Em25_Move_type04(VOID)
{
}

static VOID Em25_Move_type05(VOID)
{
}

static VOID Em25_Move_type06(VOID)
{
}

static VOID Em25_Move_type07(VOID)
{
}

static VOID Em25_mv00(VOID)
{
    Em25_mv00_tbl[G.pEm->Type]();
}

static VOID Em25_mv00_00(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // 80 frames more while the player is not seen
        G.pEm->Timer0 = (Rnd() & 0x3F) - (SHORT)((EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL) * 80 - 80);
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = Em25_mv00_next_tbl[EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL][Rnd() & 7];
            G.pEm->Routine_3 = 0;
        }
        break;
    }
}

static VOID Em25_mv00_01(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    }
}

static VOID Em25_mv01(VOID)
{
    G.pEm->Move_no = 3;
    G.pEm->Cdir_y += (EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL) * Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x10);
    Em25_walk();
    G.pEm->Spd_x += 60;
    if (G.pEm->Type == EM25_SC_CEILING)
    {
        Add_speedXZ(0x800);
    }
    else
    {
        Add_speedXZ(0);
    }
}

static VOID Em25_walk(VOID)
{
    if (G.pEm->Type < EM25_SC_WALL_UP)
    {
        if ((G.pEm->Sca_info & 3) && G.pEm->Type < EM25_SC_CEILING
            && (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y) + 0x200) & 0xFFF) < 0x400)
        {
            EM25_FREE(G.pEm)->Step_up = G.pEm->Sca_info & 1;
            G.pEm->unk09F = G.pEm->Sca_info;
            *(USHORT*)&G.pEm->Routine_0 = 0x101;
            *(USHORT*)&G.pEm->Routine_2 = 9;
            return;
        }
        EM25_FREE(G.pEm)->Work1 = 0;
        if (G.pEm->Type == EM25_SC_CEILING)
        {
            EM25_FREE(G.pEm)->Work1 = 0x800;    // half a turn from the heading, as Em25_mv01 moves
        }
        // pSca_hit_data is not checked for 0, which the last collision pass leaves when it hit
        // nothing
        if ((G.pEm->pSca_hit_data->Type & 0xC)
            && (((((G.pEm->Sca_info & 0xF0) << 4) - (G.pEm->Cdir_y + EM25_FREE(G.pEm)->Work1))
                + 0x200) & 0xFFF) < 0x400)
        {
            G.pEm->unk09F = G.pEm->Sca_info;
            *(USHORT*)&G.pEm->Routine_0 = 0x101;
            *(USHORT*)&G.pEm->Routine_2 = 12;
            EM25_FREE(G.pEm)->Sca_x_side = 0;
            EM25_FREE(G.pEm)->Sca_min = G.pEm->pSca_hit_data->Z;
            EM25_FREE(G.pEm)->Sca_max = G.pEm->pSca_hit_data->D + G.pEm->pSca_hit_data->Z;
            if (G.pEm->Sca_info & 0x40)
            {
                EM25_FREE(G.pEm)->Sca_x_side = 1;
                EM25_FREE(G.pEm)->Sca_min = G.pEm->pSca_hit_data->X;
                EM25_FREE(G.pEm)->Sca_max = G.pEm->pSca_hit_data->W + G.pEm->pSca_hit_data->X;
            }
            return;
        }
    }
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // the move number scales the random part of the time; moves 0 and 1 get 80 frames more
        G.pEm->Timer0 = (Rnd() & 0x1F) * G.pEm->Routine_2 + 0x20;
        if (!(G.pEm->Routine_2 >> 1))
        {
            G.pEm->Timer0 += 0x50;
        }
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // foot 1 (part 12) gives the speed on motion frames 1-8, foot 0 (part 4) on the others
        if (G.pEm->Move_cnt != 0 && G.pEm->Move_cnt < 9)
        {
            Em25_Foot_spd_set(1, G.pEm->Size);
        }
        else
        {
            Em25_Foot_spd_set(0, G.pEm->Size);
        }
        G.pEm->Spd_x &= 0xFF;
        if (G.pEm->Timer0-- == 0)
        {
            *(USHORT*)&G.pEm->Routine_0 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 0;
            if (G.pEm->Type >= EM25_SC_WALL_UP && G.pEm->Type < EM25_SC_WALL_FOOT)
            {
                *(USHORT*)&G.pEm->Routine_2 = 13;
            }
        }
        break;
    }
}

static VOID Em25_mv02(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = Rnd() & 0x3F;
        EM25_FREE(G.pEm)->Turn = 0x18;
        if (G.pEm->Timer0 & 1)
        {
            EM25_FREE(G.pEm)->Turn = -0x18;
        }
        // fall through
    case 1:
        G.pEm->Cdir_y += EM25_FREE(G.pEm)->Turn;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // with a negative Turn, Goto00_ck never returns 0, so only the timer ends that turn
        if ((EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL)
            && !Goto00_ck((VECTOR*)&G.Player.Pos_x, EM25_FREE(G.pEm)->Turn))
        {
            G.pEm->Routine_2 = 4;
            G.pEm->Routine_3 = 0;
        }
        else if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = (EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL) * 4;
            G.pEm->Routine_3 = 0;
        }
        break;
    }
}

static VOID Em25_mv03(VOID)
{
    G.pEm->Move_no = 2;
    EM25_FREE(G.pEm)->Turn = 0x80;
    Em25_turn_pl();
}

static VOID Em25_turn_pl(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = (Rnd() & 0x1F) + 0x50;
        // fall through
    case 1:
        EM25_FREE(G.pEm)->Work0 = Goto00_ck((VECTOR*)&G.Player.Pos_x, EM25_FREE(G.pEm)->Turn);
        if (G.pEm->Timer0-- == 0 || !EM25_FREE(G.pEm)->Work0)
        {
            G.pEm->Routine_3 = 2;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Cdir_y += EM25_FREE(G.pEm)->Work0;
        break;
    case 2:
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = (EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL) * 11;
        G.pEm->Routine_3 = 0;
        G.pEm->Dest_x = G.Player.Pos_x;
        G.pEm->Dest_z = G.Player.Pos_z;
        break;
    }
}

static VOID Em25_mv04(VOID)
{
    G.pEm->Move_no = 2;
    G.pEm->Cdir_y += Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x30);
    Em25_walk();
    G.pEm->Spd_x += 100;
    Add_speedXZ(0);
}

static VOID Em25_mv05(VOID)
{
    G.pEm->Move_no = 3;
    EM25_FREE(G.pEm)->Turn = 0x20;
    Em25_turn_pl();
}

static VOID Em25_mv06(VOID)
{
    SHORT turn;    // turn toward the wall

    if (G.pEm->Type < EM25_SC_CEILING)
    {
        if ((G.pEm->Sca_info & 3)
            && (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y) + 0x200) & 0xFFF) < 0x400)
        {
            EM25_FREE(G.pEm)->Step_up = G.pEm->Sca_info & 1;
            G.pEm->unk09F = G.pEm->Sca_info;
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 9;
            return;
        }
        if ((G.pEm->pSca_hit_data->Type & 0xC)
            && (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y) + 0x200) & 0xFFF) < 0x400)
        {
            G.pEm->unk09F = G.pEm->Sca_info;
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 12;
            EM25_FREE(G.pEm)->Sca_x_side = 0;
            EM25_FREE(G.pEm)->Sca_min = G.pEm->pSca_hit_data->Z;
            EM25_FREE(G.pEm)->Sca_max = G.pEm->pSca_hit_data->D + G.pEm->pSca_hit_data->Z;
            if (G.pEm->Sca_info & 0x40)
            {
                EM25_FREE(G.pEm)->Sca_x_side = 1;
                EM25_FREE(G.pEm)->Sca_min = G.pEm->pSca_hit_data->X;
                EM25_FREE(G.pEm)->Sca_max = G.pEm->pSca_hit_data->W + G.pEm->pSca_hit_data->X;
            }
            return;
        }
    }
    // steps: 0-1 motion 8; 2-3 turn to the player, on a timer of 20-51; 4-5 run, on a timer of
    // 10-41; 6-7 motion 9; 8 end
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 8;
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Spd_x = 100;
        Add_speedXZ(0);
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 11;
        G.pEm->Timer0 = (Rnd() & 0x1F) + 20;
        // fall through
    case 3:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        EM25_FREE(G.pEm)->Work0 = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x40);
        G.pEm->Cdir_y += EM25_FREE(G.pEm)->Work0;
        if (!EM25_FREE(G.pEm)->Work0)
        {
            G.pEm->Routine_3 = 4;
        }
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_3 = 6;
        }
        break;
    case 4:
        G.pEm->Routine_3 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 11;
        G.pEm->Timer0 = (Rnd() & 0x1F) + 10;
        // fall through
    case 5:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Cdir_y += Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x10);
        G.pEm->Spd_x = 300;
        Add_speedXZ(0);
        // the run also ends when the player is more than 0x200 (45 degrees) off the heading
        if (G.pEm->Timer0-- == 0 || Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x200))
        {
            G.pEm->Routine_3 = 6;
        }
        if (EM25_FREE(G.pEm)->Oba_hit && !G.Player.Damage_flg)
        {
            G.pEm->Routine_3 = 6;
            Snd_se_enem(2);
            G.Player.Routine_0 = 2;
            // damage routine 3 when the player faces within a quarter turn of this heading, else 2
            G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
            G.Player.Routine_2 = 0;
            G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
            if (G.Player.Life < 0)
            {
                G.Player.Life = 1;
            }
            Pl_move_vram_add(Em25_pl_blood_tbl[G.Player.Routine_1 - 2][Rnd() & 1], 50);
        }
        break;
    case 6:
        G.pEm->Routine_3 = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 9;
        G.pEm->Timer0 = 7;
        // fall through
    case 1:
    case 7:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Spd_x = 100;
        Add_speedXZ(0);
        break;
    case 8:
        G.pEm->Routine_1 = 0;
        *(USHORT*)&G.pEm->Routine_2 = 0;
        EM25_FREE(G.pEm)->at_cnt = 15;
        G.pEm->Type = EM25_SC_FLOOR;
        break;
    }
}

static VOID Em25_mv07(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 12;
        Esp_call(0x0D002000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[0].Workm, &Em25_mv07_esp_ofs);
        Snd_se_enem(4);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(USHORT*)&G.pEm->Routine_0 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 11;
        EM25_FREE(G.pEm)->at_cnt = 15;
        break;
    }
}

static VOID Em25_mv08(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 0;
        G.pEm->Timer0 = 0;
        // fall through
    case 1:
        // this frame's drop is 8 times the square of Timer0, the frames fallen before it
        G.pEm->Pos_y += G.pEm->Timer0 * G.pEm->Timer0++ * 8;
        // rolls upright, 0x155 (about 30 degrees) a frame, from the negative Cdir_z that Em25_mv0c
        // leaves on the ceiling. From the positive 0x800 of Em25_Init, one step ends the roll
        G.pEm->Cdir_z += 0x155;
        if (G.pEm->Cdir_z >= 0)
        {
            G.pEm->Cdir_z = 0;
        }
        if (G.pEm->Ground < G.pEm->Pos_y)
        {
            G.pEm->Pos_y = G.pEm->Ground;
            G.pEm->Cdir_z = 0;
            G.pEm->Routine_3 = 2;
            G.pEm->nFloor = G.pEm->Ground / -1800;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (EM25_FREE(G.pEm)->Oba_hit && !G.Player.Damage_flg)
        {
            Snd_se_enem(2);
            G.Player.Routine_0 = 2;
            G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
            G.Player.Routine_2 = 0;
            G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
            if (G.Player.Life < 0)
            {
                G.Player.Life = 1;
            }
            Pl_move_vram_add(0, 10);
        }
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Move_no = 7;
        Snd_se_enem(6);
        G.pEm->Type = Rnd() & 1;    // EM25_SC_FLOOR or EM25_SC_FLOOR2
        // fall through
    case 3:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.pEm->Routine_1 = 0;
        *(USHORT*)&G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em25_mv09(VOID)
{
    SHORT turn;    // turn toward the wall

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        turn = Goto01_ck(((SCHAR)G.pEm->unk09F & 0xF0) << 4, 0x10);
        G.pEm->Cdir_y += turn;
        if (!turn)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        G.pEm->Move_no = 15;
        if (EM25_FREE(G.pEm)->Step_up)
        {
            G.pEm->Move_no = 14;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Cdir_y = (G.pEm->unk09F & 0xF0) << 4;
        // fall through
    case 3:
        // part-way through the motion the ground, and the shadow with it, moves to the new floor
        if (!EM25_FREE(G.pEm)->Step_up && G.pEm->Move_cnt == 21)
        {
            G.pEm->Kage.unk00 = 2700;
            G.pEm->Ground += 1800;
        }
        if (EM25_FREE(G.pEm)->Step_up && G.pEm->Move_cnt == 26)
        {
            G.pEm->Kage.unk00 = 2308;
            G.pEm->Ground -= 1800;
        }
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            // moves the work to where the motion ended: a floor down or up and 3000 or 2800 forward.
            // Old_x, Old_y and Old_z follow, so the collision pass sees no movement
            G.pEm->nFloor -= 1;
            G.pEm->Pos_y += 1800;
            G.pEm->Spd_x = 3000;
            if (EM25_FREE(G.pEm)->Step_up)
            {
                G.pEm->nFloor += 2;
                G.pEm->Pos_y -= 3600;
                G.pEm->Spd_x -= 200;
            }
            G.pEm->Kage.unk00 = 0;
            Add_speedXZ(0);
            G.pEm->Old_x = G.pEm->Pos_x;
            G.pEm->Old_z = G.pEm->Pos_z;
            G.pEm->Old_y = G.pEm->Pos_y;
            G.pEm->Routine_1 = 0;
            *(USHORT*)&G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em25_mv0a(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 6;
        EM25_FREE(G.pEm)->Turn = 812 - (Rnd() & 1) * 1624;
        // up to 255 more while the player is not seen
        EM25_FREE(G.pEm)->Turn += (Rnd() & 0xFF) * !(EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL);
        G.pEm->Spd_x = (Rnd() & 0x3F) + 200;
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(EM25_FREE(G.pEm)->Turn);
        break;
    case 2:
        G.pEm->Damage_flg = 0;
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = (EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL) * 4;
        G.pEm->Routine_3 = 0;
        EM25_FREE(G.pEm)->Stuck_cnt = 0;
        break;
    }
}

static VOID Em25_mv0b(VOID)
{
    G.pEm->Move_no = 3;
    G.pEm->Cdir_y += Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x10);
    Em25_walk();
    G.pEm->Spd_x -= 20;
    Add_speedXZ(0);
}

static VOID Em25_mv0c(VOID)
{
    SHORT turn;    // turn toward the wall

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->pAt_size = Em25_at_size_tbl[2];
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Type == EM25_SC_CEILING)
        {
            turn = Goto01_ck((((SCHAR)G.pEm->unk09F & 0xF0) << 4) + 0x800, 0x10);
        }
        else
        {
            turn = Goto01_ck(((SCHAR)G.pEm->unk09F & 0xF0) << 4, 0x10);
        }
        G.pEm->Cdir_y += turn;
        if (!turn)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        // with both bits set Weapon_at_ck passes over it
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 3;
        G.pEm->Move_no = 13;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Cdir_y = (G.pEm->unk09F & 0xF0) << 4;
        // fall through
    case 3:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        switch (G.pEm->Type)
        {
        case EM25_SC_FLOOR:
        case EM25_SC_FLOOR2:
            Add_speedXZ(0);
            break;
        case EM25_SC_CEILING:
            Add_speedXZ(0x800);
            break;
        case EM25_SC_WALL_UP:
            if (G.pEm->Pos_y > -10800)
            {
                G.pEm->Pos_y -= 100 + (Rnd() & 0xF);
            }
            break;
        case EM25_SC_WALL_DOWN:
            if (G.pEm->Pos_y < G.pEm->Ground - 500)
            {
                G.pEm->Pos_y += 100 + (Rnd() & 0xF);
            }
            break;
        }
        if (G.pEm->Move_cnt == 31)
        {
            G.pEm->Routine_3 = 4;
        }
        break;
    case 4:
        // onto the new surface: the work moves 1488 and rolls a quarter turn about z. For the
        // horizontal moves the heading's quarter picks the axis: 0 is +x, 0x400 -z, 0x800 -x and
        // 0xC00 +z; off a wall onto the ceiling it moves backward, onto the floor forward
        switch (G.pEm->Type)
        {
        case EM25_SC_FLOOR:
        case EM25_SC_FLOOR2:
            G.pEm->Type = EM25_SC_WALL_UP;
            G.pEm->Pos_y -= 1488;
            break;
        case EM25_SC_CEILING:
            G.pEm->Type = EM25_SC_WALL_DOWN;
            G.pEm->Pos_y += 1488;
            break;
        case EM25_SC_WALL_UP:
            G.pEm->pAt_size = Em25_at_size_tbl[0];
            G.pEm->Type = EM25_SC_CEILING;
            G.pEm->Pos_y = -10800;
            switch ((G.pEm->Cdir_y & 0xC00) >> 10)
            {
            case 0:
                G.pEm->Pos_x -= 1488;
                break;
            case 1:
                G.pEm->Pos_z += 1488;
                break;
            case 2:
                G.pEm->Pos_x += 1488;
                break;
            case 3:
                G.pEm->Pos_z -= 1488;
                break;
            }
            EM25_FREE(G.pEm)->at_cnt = 60;
            break;
        case EM25_SC_WALL_DOWN:
            G.pEm->pAt_size = Em25_at_size_tbl[0];
            G.pEm->Type = EM25_SC_WALL_FOOT;
            G.pEm->Pos_y = G.pEm->Ground;
            switch ((G.pEm->Cdir_y & 0xC00) >> 10)
            {
            case 0:
                G.pEm->Pos_x += 1488;
                break;
            case 1:
                G.pEm->Pos_z -= 1488;
                break;
            case 2:
                G.pEm->Pos_x -= 1488;
                break;
            case 3:
                G.pEm->Pos_z += 1488;
                break;
            }
            break;
        }
        G.pEm->Hokan_flg = 0;
        G.pEm->Routine_3 = 5;
        G.pEm->Cdir_z -= 0x400;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 5:
        G.pEm->Damage_flg = 0;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        switch (G.pEm->Type)
        {
        case EM25_SC_FLOOR:
        case EM25_SC_FLOOR2:
        case EM25_SC_CEILING:
        case EM25_SC_WALL_FOOT:
            G.pEm->Routine_1 = 0;
            *(USHORT*)&G.pEm->Routine_2 = 0;
            break;
        case EM25_SC_WALL_UP:
        case EM25_SC_WALL_DOWN:
            G.pEm->Routine_1 = 0;
            *(USHORT*)&G.pEm->Routine_2 = 13;
            break;
        }
        break;
    }
}

static VOID Em25_mv0d(VOID)
{
    G.pEm->Move_no = 2;
    Em25_walk();
    if (G.pEm->Type == EM25_SC_WALL_UP)
    {
        G.pEm->Pos_y -= 100 + (Rnd() & 0xF);
        if (G.pEm->Pos_y < -9000)
        {
            G.pEm->Routine_1 = 1;
            G.pEm->Routine_2 = 12;
            G.pEm->Routine_3 = 2;
        }
    }
    if (G.pEm->Type == EM25_SC_WALL_DOWN)
    {
        G.pEm->Pos_y += 100 + (Rnd() & 0xF);
        if (G.pEm->Pos_y > G.pEm->Ground - 1800)
        {
            G.pEm->Routine_1 = 1;
            G.pEm->Routine_2 = 12;
            G.pEm->Routine_3 = 2;
        }
    }
}

static VOID Em25_mv0e(VOID)
{
}

static VOID Em25_mv0f(VOID)
{
}

static VOID Em25_Foot_spd_set(UCHAR Foot_no, LONG Scale)
{
    PARTS_W* parts;    // the first part of the foot
    VECTOR v;          // the scale, then the squared displacement
    MATRIX m;          // transform of the foot from the current pose
    UCHAR i;           // parts of the chain left

    parts = G.pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&G.pEm->Cdir_x, (MATRIX*)G.pEm->M);
    CompM((MATRIX*)G.pEm->M, &parts[0].M, &m);
    if (Scale)
    {
        v.vx = v.vy = v.vz = Scale;
        ScaleMatrix(&m, &v);
    }
    parts += Foot_no * 8 + 4;    // the part whose movement is measured
    if (!(parts[-1].Be_flg & 1))
    {
        G.pEm->Spd_x = 0;
        return;
    }
    // m goes on from part 0 through the part before the foot to the foot
    for (i = 2; i; i--)
    {
        CompM(&m, &(parts - i + 1)->M, &m);
    }
    m.t[0] -= parts->Workm.t[0];
    m.t[1] = 0;
    m.t[2] -= parts->Workm.t[2];
    Square0((VECTOR*)m.t, &v);
    G.pEm->Spd_x = SquareRoot0(v.vx + v.vz);
}

static VOID Em25_Damage(VOID)
{
    if (G.pEm->Routine_3 == 0)
    {
        G.pEm->Kage.unk00 = 0;
        G.pEm->Ground = G.pEm->nFloor * -1800;
    }
    Em25_dm_tbl[G.pEm->Routine_2]();
}

static VOID Em25_dm00(VOID)
{
    PARTS_W* parts;    // the part the effect is placed by
    PARTS_W* pair;     // the blown off part, for the one after it

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Spd_x = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 1;
        parts = G.pEm->pSin_parts_ptr;
        Esp_call(0x82000, G.pEm->Cdir_y, &parts->Workm, &Em25_esp_ofs);
        Snd_se_enem(2);
        if (G.pEm->Damage_flg & DAMAGE_FLG_HEAVY)
        {
            // Work0 the entry picked, Work1 set when its part is already recorded
            EM25_FREE(G.pEm)->Work0 = Rnd() & 7;
            EM25_FREE(G.pEm)->Work2 = 8;
            EM25_FREE(G.pEm)->Work1 = 0;
            while (EM25_FREE(G.pEm)->Work2--)
            {
                if (Em25_bomb_parts_tbl[EM25_FREE(G.pEm)->Work0] == Em25_bombed_parts[EM25_FREE(G.pEm)->Work2])
                {
                    EM25_FREE(G.pEm)->Work1 = 1;
                }
            }
            if (!EM25_FREE(G.pEm)->Work1)
            {
                Em25_bombed_parts[EM25_FREE(G.pEm)->Bomb_cnt] = Em25_bomb_parts_tbl[EM25_FREE(G.pEm)->Work0];
                parts = &G.pEm->pSin_parts_ptr[Em25_bomb_parts_tbl[EM25_FREE(G.pEm)->Work0]];
                // 0x4A: drawn blown apart (8), world matrix kept (0x40), and bit 1. It starts up at
                // 50 a frame and gains 3 a frame downward (Parts_bomb)
                parts->Be_flg |= 0x4A;
                parts->Poly_rgb = EM25_BOMB_RGB;
                parts->Free.Bomb.unk00 = 0;
                parts->Free.Bomb.V0_y = -50;
                parts->Free.Bomb.unk04 = 0;
                parts->Free.Bomb.G = 3;
                parts->Free.Bomb.Cnt0 = 0;
                parts->Free.Bomb.unk0A = 0;
                pair = &G.pEm->pSin_parts_ptr[Em25_bomb_parts_tbl[EM25_FREE(G.pEm)->Work0]];
                pair[1].Be_flg |= 0x4A;
                pair[1].Poly_rgb = EM25_BOMB_RGB;
                pair[1].Free.Bomb.unk00 = 0;
                pair[1].Free.Bomb.V0_y = -50;
                pair[1].Free.Bomb.unk04 = 0;
                pair[1].Free.Bomb.G = 3;
                pair[1].Free.Bomb.Cnt0 = 0;
                pair[1].Free.Bomb.unk0A = 0;
                // the effect is spawned twice, at the second part after the one picked
                parts = &G.pEm->pSin_parts_ptr[2];
                Esp_call(0x82000, 0, &parts[Em25_bomb_parts_tbl[EM25_FREE(G.pEm)->Work0]].Workm,
                         &Em25_esp_ofs);
                parts = &G.pEm->pSin_parts_ptr[2];
                Esp_call(0x82000, 0, &parts[Em25_bomb_parts_tbl[EM25_FREE(G.pEm)->Work0]].Workm,
                         &Em25_esp_ofs);
                Snd_se_enem(5);
                EM25_FREE(G.pEm)->Bomb_cnt++;
            }
        }
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(USHORT*)&G.pEm->Routine_0 = 1;
        G.pEm->Routine_2 = (G.pEm->Type & 1) + 3;
        G.pEm->Routine_3 = 0;
        G.pEm->Dest_x = G.Player.Pos_x;
        G.pEm->Dest_z = G.Player.Pos_z;
        G.pEm->Damage_flg = 0;
        if (EM25_FREE(G.pEm)->Sight_flg & EM25_SIGHT_SEE_PL)
        {
            G.pEm->Routine_1 = 1;
            G.pEm->Routine_2 = 10;
        }
        break;
    }
}

static VOID Em25_Die(VOID)
{
    if (G.pEm->Routine_3 == 0)
    {
        G.pEm->Kage.unk00 = 0;
        G.pEm->Ground = G.pEm->nFloor * -1800;
        Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
    }
    Em25_die_tbl[G.pEm->Routine_1]();
}

static VOID Em25_die00(VOID)
{
    PARTS_W* parts;    // the body parts
    PARTS_W* parts2;   // the body parts, for part 19
    ENEMY_WORK* pEm;   // the dead body, for its shadow

    switch (G.pEm->Routine_3)
    {
    case 0:
        EM25_FREE(G.pEm)->Die_flg = 1;
        G.pEm->Move_no = 1;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 30;
        parts = G.pEm->pSin_parts_ptr;
        Esp_call(0x82000, G.pEm->Cdir_y, &parts[0].Workm, &Em25_esp_ofs);
        parts = G.pEm->pSin_parts_ptr;
        parts[0].Be_flg |= 0x4A;
        parts[0].Poly_rgb = EM25_BOMB_RGB;
        parts[0].Free.Bomb.unk00 = 0;
        parts[0].Free.Bomb.V0_y = -50;
        parts[0].Free.Bomb.unk04 = 0;
        parts[0].Free.Bomb.G = 3;
        parts[0].Free.Bomb.Cnt0 = 0;
        parts[0].Free.Bomb.unk0A = 0;
        parts2 = G.pEm->pSin_parts_ptr;
        parts2[19].Be_flg |= 0x4A;
        parts2[19].Poly_rgb = EM25_BOMB_RGB;
        parts2[19].Free.Bomb.unk00 = 0;
        parts2[19].Free.Bomb.V0_y = -50;
        parts2[19].Free.Bomb.unk04 = 0;
        parts2[19].Free.Bomb.G = 3;
        parts2[19].Free.Bomb.Cnt0 = 0;
        parts2[19].Free.Bomb.unk0A = 0;
        parts = G.pEm->pSin_parts_ptr;
        Esp_call(0x82000, G.pEm->Cdir_y, &parts[0].Workm, &Em25_esp_ofs);
        Esp_call(0x82000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[19].Workm, &Em25_esp_ofs);
        Snd_se_enem(5);
        parts = G.pEm->pSin_parts_ptr;
        EM25_FREE(G.pEm)->Work0 = 9;
        while (--EM25_FREE(G.pEm)->Work0)    // pairs 8 to 1: parts 17 and 18 down to 3 and 4
        {
            // only a pair still whole (first part drawn, world matrix not kept) starts to fall
            if ((EM25_LOOP_PART(parts, 1).Be_flg & 0x41) == 1)
            {
                // 0x1062: falling (0x20), world matrix kept (0x40), lit from its own position
                // (0x1000), and bit 1. Parts_down adds Timer1 to Spd_y each frame and turns the
                // part about z by unk82, which unk76 steps toward 0
                EM25_LOOP_PART(parts, 1).Be_flg |= 0x1062;
                EM25_LOOP_PART(parts, 2).Be_flg |= 0x1062;
                EM25_LOOP_PART(parts, 1).Timer1 = 20;
                EM25_LOOP_PART(parts, 1).unk82 = -128;
                EM25_LOOP_PART(parts, 1).unk76 = 8;
                EM25_LOOP_PART(parts, 1).Spd_x = 0;
                EM25_LOOP_PART(parts, 1).Spd_y = -100;
                EM25_LOOP_PART(parts, 1).Spd_z = 0;
                EM25_LOOP_PART(parts, 2).Timer1 = 20;
                EM25_LOOP_PART(parts, 2).unk82 = -128;
                EM25_LOOP_PART(parts, 2).unk76 = 8;
                EM25_LOOP_PART(parts, 2).Spd_x = 0;
                EM25_LOOP_PART(parts, 2).Spd_y = -100;
                EM25_LOOP_PART(parts, 2).Spd_z = 0;
            }
        }
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    case 3:
        pEm = G.pEm;
        pEm->Kage.Half_x += 8;
        pEm->Kage.Half_z += 8;
        KAGE_RGB(pEm->Kage.Prim[0]) = (KAGE_RGB(pEm->Kage.Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(pEm->Kage.Prim[1]) = (KAGE_RGB(pEm->Kage.Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        if (--G.pEm->Timer0 == 0)
        {
            G.pEm->Routine_3 = 6;
        }
        break;
    case 6:
        break;
    }
}

static VOID Em25_die01(VOID)
{
    PARTS_W* parts;    // the body parts
    PARTS_W* parts2;   // the body parts, for part 19
    ENEMY_WORK* pEm;   // the dead body, for its shadow

    if (G.pEm->Routine_3 == 0)
    {
        parts = G.pEm->pSin_parts_ptr;
        Esp_call(0x82000, G.pEm->Cdir_y, &parts[0].Workm, &Em25_esp_ofs);
        if (EM25_FREE(G.pEm)->Die_flg)
        {
            G.pEm->Routine_3 = 3;
        }
    }
    if (G.pEm->Routine_3 == 1 || G.pEm->Routine_3 == 3)
    {
        // steps 0 and 2 clear Damage_flg, so BUSY here means the body was hit again
        if (G.pEm->Damage_flg & DAMAGE_FLG_BUSY)
        {
            if (G.pEm->Damage_flg & DAMAGE_FLG_HEAVY)
            {
                parts = G.pEm->pSin_parts_ptr;
                parts[0].Be_flg |= 0x4A;
                parts[0].Poly_rgb = EM25_BOMB_RGB;
                parts[0].Free.Bomb.unk00 = 0;
                parts[0].Free.Bomb.V0_y = -50;
                parts[0].Free.Bomb.unk04 = 0;
                parts[0].Free.Bomb.G = 3;
                parts[0].Free.Bomb.Cnt0 = 0;
                parts[0].Free.Bomb.unk0A = 0;
                parts2 = G.pEm->pSin_parts_ptr;
                parts2[19].Be_flg |= 0x4A;
                parts2[19].Poly_rgb = EM25_BOMB_RGB;
                parts2[19].Free.Bomb.unk00 = 0;
                parts2[19].Free.Bomb.V0_y = -50;
                parts2[19].Free.Bomb.unk04 = 0;
                parts2[19].Free.Bomb.G = 3;
                parts2[19].Free.Bomb.Cnt0 = 0;
                parts2[19].Free.Bomb.unk0A = 0;
                parts = G.pEm->pSin_parts_ptr;
                Esp_call(0x82000, G.pEm->Cdir_y, &parts[0].Workm, &Em25_esp_ofs);
                Esp_call(0x82000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[19].Workm, &Em25_esp_ofs);
                parts = G.pEm->pSin_parts_ptr;
                EM25_FREE(G.pEm)->Work0 = 9;
                while (--EM25_FREE(G.pEm)->Work0)    // as in Em25_die00
                {
                    if ((EM25_LOOP_PART(parts, 1).Be_flg & 0x41) == 1)
                    {
                        EM25_LOOP_PART(parts, 1).Be_flg |= 0x1062;
                        EM25_LOOP_PART(parts, 2).Be_flg |= 0x1062;
                        EM25_LOOP_PART(parts, 1).Timer1 = 20;
                        EM25_LOOP_PART(parts, 1).unk82 = -128;
                        EM25_LOOP_PART(parts, 1).unk76 = 8;
                        EM25_LOOP_PART(parts, 1).Spd_x = 0;
                        EM25_LOOP_PART(parts, 1).Spd_y = -100;
                        EM25_LOOP_PART(parts, 1).Spd_z = 0;
                        EM25_LOOP_PART(parts, 2).Timer1 = 20;
                        EM25_LOOP_PART(parts, 2).unk82 = -128;
                        EM25_LOOP_PART(parts, 2).unk76 = 8;
                        EM25_LOOP_PART(parts, 2).Spd_x = 0;
                        EM25_LOOP_PART(parts, 2).Spd_y = -100;
                        EM25_LOOP_PART(parts, 2).Spd_z = 0;
                    }
                }
                G.pEm->Routine_1 = 7;    // Em25_die_tbl[7] is Em25_die00
                G.pEm->Routine_3 = 2;
                return;
            }
            G.pEm->Routine_3 = 4;
        }
    }
    switch (G.pEm->Routine_3)
    {
    case 0:
        EM25_FREE(G.pEm)->Die_flg = 1;
        G.pEm->Move_no = 4;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Damage_flg = 0;
        G.pEm->Spd_x = 0;
        // fall through
    case 1:
        G.pEm->Be_flg &= 0x1FFFFFFF;
        if (G.pEm->Move_cnt >= 14)
        {
            G.pEm->Be_flg |= 0x20000000;
        }
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        G.pEm->Move_no = 5;
        G.pEm->Routine_3 = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Damage_flg = 0;
        // fall through
    case 3:
        G.pEm->Be_flg &= 0x1FFFFFFF;
        G.pEm->Be_flg |= 0x20000000;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        Snd_se_enem(7);
        *(ULONG*)&G.pEm->Routine_0 = 0x03000007;    // Routine_0 7, Routine_3 3
        break;
    case 5:
        pEm = G.pEm;
        pEm->Kage.Half_x += 8;
        pEm->Kage.Half_z += 8;
        KAGE_RGB(pEm->Kage.Prim[0]) = (KAGE_RGB(pEm->Kage.Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(pEm->Kage.Prim[1]) = (KAGE_RGB(pEm->Kage.Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (--G.pEm->Timer0 == 0)
        {
            G.pEm->Routine_3 = 6;
        }
        break;
    case 6:
        break;
    }
}

static VOID Em25_Scenario(VOID)
{
    Em25_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em25_sce00(VOID)
{
    if (G.pEm->Type != EM25_SC_APPEAR0)
    {
        G.pEm->Type = EM25_SC_FLOOR;
        EM25_FREE(G.pEm)->Step_up = 0;
        G.pEm->unk09F = 0;
        *(USHORT*)&G.pEm->Routine_0 = 0x101;
        *(USHORT*)&G.pEm->Routine_2 = 9;
    }
}

static VOID Em25_sce01(VOID)
{
    // steps: 0 wait; 1 crawl forward; 2 tip over the edge; 3-4 climb down the wall; 5-6 motion 13
    // onto the floor; 7-8 end there
    switch (G.pEm->Routine_3)
    {
    case 0:
        if (G.pEm->Type == EM25_SC_APPEAR1)
        {
            break;
        }
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 0x10;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->pAt_size = Em25_at_size_tbl[2];
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
        // fall through
    case 1:
        if (G.pEm->Move_cnt < 11)
        {
            G.pEm->Spd_x = 200;
            Add_speedXZ(0);
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 31)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        G.pEm->Pos_y += 1000;
        G.pEm->Spd_x = 300;
        Add_speedXZ(0x800);
        G.pEm->Ground = 0;
        G.pEm->Cdir_z += 0x400;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 3:
        G.pEm->Move_no = 2;
        G.pEm->Routine_3 = 4;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 4:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Pos_y += 100 + (Rnd() & 0xF);
        if (G.pEm->Pos_y > G.pEm->Ground - 1800)
        {
            G.pEm->Routine_3 = 5;
        }
        break;
    case 5:
        G.pEm->Routine_3 = 6;
        G.pEm->Move_no = 13;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 6:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Pos_y < G.pEm->Ground - 500)
        {
            G.pEm->Pos_y += 100 + (Rnd() & 0xF);
        }
        if (G.pEm->Move_cnt == 31)
        {
            G.pEm->Routine_3 = 7;
        }
        break;
    case 7:
        G.pEm->Routine_3 = 8;
        G.pEm->Hokan_flg = 0;
        // onto the floor as in step 4 of Em25_mv0c
        G.pEm->Cdir_z -= 0x400;
        G.pEm->pAt_size = Em25_at_size_tbl[0];
        G.pEm->nFloor = 0;
        G.pEm->Type = EM25_SC_WALL_FOOT;
        G.pEm->Pos_y = G.pEm->Ground;
        switch ((G.pEm->Cdir_y & 0xC00) >> 10)
        {
        case 0:
            G.pEm->Pos_x += 1488;
            break;
        case 1:
            G.pEm->Pos_z -= 1488;
            break;
        case 2:
            G.pEm->Pos_x -= 1488;
            break;
        case 3:
            G.pEm->Pos_z += 1488;
            break;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 8:
        G.pEm->Damage_flg = 0;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        *(USHORT*)&G.pEm->Routine_0 = 1;
        *(USHORT*)&G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em25_sce02(VOID)
{
}

static VOID Em25_sce03(VOID)
{
}

static VOID Em25_Dead(VOID)
{
    ENEMY_WORK* pEm;    // the dead enemy, in Routine_3 steps 0 and 1
    ENEMY_WORK* pEm2;   // the dead enemy, in Routine_3 steps 3 and 4
    INT cnt;            // frames left, before this one is counted

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->unk09E = 90;
        G.pEm->Routine_3 = 1;
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        // fall through
    case 1:
        pEm = G.pEm;
        KAGE_RGB(pEm->Kage.Prim[0]) = (KAGE_RGB(pEm->Kage.Prim[0]) & 0xFF000000) | EM25_KAGE_RGB;
        KAGE_RGB(pEm->Kage.Prim[1]) = (KAGE_RGB(pEm->Kage.Prim[1]) & 0xFF000000) | EM25_KAGE_RGB;
        pEm->Kage.Half_x += 8;
        pEm->Kage.Half_z += 8;
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (cnt == 0)
        {
            G.pEm->Routine_3 = 2;
            Snd_se_enem(9);
        }
        break;
    case 3:
        G.pEm->unk09E = 120;
        G.pEm->Routine_3 = 4;
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        // fall through
    case 4:
        pEm2 = G.pEm;
        KAGE_RGB(pEm2->Kage.Prim[0]) = (KAGE_RGB(pEm2->Kage.Prim[0]) & 0xFF000000) | EM25_KAGE_RGB;
        KAGE_RGB(pEm2->Kage.Prim[1]) = (KAGE_RGB(pEm2->Kage.Prim[1]) & 0xFF000000) | EM25_KAGE_RGB;
        pEm2->Kage.Half_x += 8;
        pEm2->Kage.Half_z += 8;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (cnt == 0)
        {
            G.pEm->Routine_3 = 2;
            Snd_se_enem(9);
        }
        break;
    case 2:
        break;
    }
}

static VOID Em25_Foot_set(ULONG Mode, ULONG Foot_no)
{
    PARTS_W* parts;    // the body parts, then the end of the foot's chain
    MATRIX m;          // transform of the foot from the current pose

    parts = G.pEm->pSin_parts_ptr;
    CompM((MATRIX*)G.pEm->M, &parts[0].M, &m);
    parts += Foot_no * 3 + 21;
    CompM(&m, &parts[-2].M, &m);
    CompM(&m, &parts[-1].M, &m);
    CompM(&m, &parts[0].M, &m);
    G.pEm->Pos_x -= m.t[0] - parts->Workm.t[0];
    G.pEm->Pos_z -= m.t[2] - parts->Workm.t[2];
}

static VOID Pldamege_Em25(VOID)
{
    Pldamage_Em25_tbl[G.Player.Routine_1]();
}

static VOID Em25_pldm00(VOID)
{
}

static VOID Pldie_Em25(VOID)
{
    Pldie_Em25_tbl[G.Player.Routine_1]();
}

static VOID Em25_pldie00(VOID)
{
}

static VOID Em25_pldie01(VOID)
{
}
