/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM2B.C
 */

#define _EM2B_C_
#include "DEF\TYPES.H"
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
#include "EM2B.H"
#include "DEF\FLAG.H"

static AT_SIZE Em2b_at = { 0, -1710, 0, 800, 1710, 800 };      // hit size on the floor and the ceiling
static AT_SIZE Em2b_climb_at = { 0, -900, 0, 50, 900, 50 };    // hit size of a climb
static AT_SIZE* Em2b_at_size = &Em2b_at;                       // the hit size on the floor and the ceiling
static AT_SIZE* Em2b_climb_at_size = &Em2b_climb_at;           // from climb frame 10 until floor or ceiling

// routines by Routine_0
static CODE_PTR Em2b_routine_0[8] =
{
    &Em2b_Init,        // 0 //
    &Em2b_Move,        // 1 //
    &Em2b_Damage,      // 2 //
    &Em2b_Die,         // 3 //
    &Em2b_Scenario,    // 4 //
    &Em2b_Scenario,    // 5 //
    &Em2b_Scenario,    // 6 //
    &Em2b_Dead         // 7 //
};

// Em2b_Move: branch routines by Routine_1
static CODE_PTR Em2b_br_tbl[16] =
{
    &Em2b_mv00_br,    // 0 //
    &Em2b_mv01_br,    // 1 //
    &Em2b_mv02_br,    // 2 //
    &Em2b_mv03_br,    // 3 //
    &Em2b_mv04_br,    // 4 //
    &Em2b_mv05_br,    // 5 //
    &Em2b_mv06_br,    // 6 //
    &Em2b_mv07_br,    // 7 //
    &Em2b_mv08_br,    // 8 //
    &Em2b_mv09_br,    // 9 //
    &Em2b_mv0a_br,    // 10 //
    &Em2b_mv0b_br,    // 11 //
    &Em2b_mv0c_br,    // 12 //
    &Em2b_mv0d_br,    // 13 //
    &Em2b_mv0e_br,    // 14 //
    &Em2b_mv0f_br     // 15 //
};

// Em2b_Move: move routines by Routine_1
static CODE_PTR Em2b_mv_tbl[16] =
{
    &Em2b_mv00,    // 0 //
    &Em2b_mv01,    // 1 //
    &Em2b_mv02,    // 2 //
    &Em2b_mv03,    // 3 //
    &Em2b_mv04,    // 4 //
    &Em2b_mv05,    // 5 //
    &Em2b_mv06,    // 6 //
    &Em2b_mv07,    // 7 //
    &Em2b_mv08,    // 8 //
    &Em2b_mv09,    // 9 //
    &Em2b_mv0a,    // 10 //
    &Em2b_mv0b,    // 11 //
    &Em2b_mv0c,    // 12 //
    &Em2b_mv0d,    // 13 //
    &Em2b_mv0e,    // 14 //
    &Em2b_mv0f     // 15 //
};

// Em2b_mv04: Pl_move_vram_add copy numbers, by the player's Routine_1 - 2 and a random bit
static UCHAR Em2b_pl_blood_tbl[2][2] =
{
    { 5, 7 },
    { 4, 6 }
};

static VECTOR Em2b_mv07_esp_ofs = { 100, 0, 0, 0 };    // offset Em2b_mv07 gives to Esp_call

// offsets given to Esp_call; the damage and death routines take [Routine_2 & 1][0] (Routine_2 is the
// hit height: row 1 for a level hit, row 0 for one aimed down or up), the last step of Em2b_die00
// takes [1][0]. No routine takes column 1
static VECTOR Em2b_esp_ofs[2][2] =
{
    { { 200, 1000, 0, 0 }, { -200, 900, 0, 0 } },    // 0 //
    { { 200, -800, 0, 0 }, { -200, -500, 0, 0 } }     // 1 //
};

// by the damage number in Routine_1 (the weapon of the hit; Blast_ck stores Blast_rtn): nonzero when
// the guard can block the hit (Em2b_Damage)
static UCHAR Em2b_guard_dm_flg[22] =
{
    1,    // 0 //
    1,    // 1 //
    1,    // 2 //
    1,    // 3 //
    1,    // 4 //
    1,    // 5 //
    1,    // 6 //
    0,    // 7 //
    0,    // 8 //
    0,    // 9 //
    0,    // 10 //
    0,    // 11 //
    1,    // 12 //
    0,    // 13 //
    1,    // 14 //
    0,    // 15 //
    0,    // 16 //
    0,    // 17 //
    0,    // 18 //
    1,    // 19 //
    1,    // 20 //
    0     // 21 //
};

// Em2b_Damage: damage routines by Routine_1
static CODE_PTR Em2b_dm_tbl[22] =
{
    &Em2b_dm00,    // 0 //
    &Em2b_dm00,    // 1 //
    &Em2b_dm00,    // 2 //
    &Em2b_dm00,    // 3 //
    &Em2b_dm00,    // 4 //
    &Em2b_dm00,    // 5 //
    &Em2b_dm00,    // 6 //
    &Em2b_dm01,    // 7 //
    &Em2b_dm01,    // 8 //
    &Em2b_dm01,    // 9 //
    &Em2b_dm01,    // 10 //
    &Em2b_dm01,    // 11 //
    &Em2b_dm00,    // 12 //
    &Em2b_dm01,    // 13 //
    &Em2b_dm00,    // 14 //
    &Em2b_dm01,    // 15 //
    &Em2b_dm01,    // 16 //
    &Em2b_dm01,    // 17 //
    &Em2b_dm01,    // 18 //
    &Em2b_dm00,    // 19 //
    &Em2b_dm00,    // 20 //
    &Em2b_dm01     // 21 //
};

// Em2b_Die: death routines by Routine_1
static CODE_PTR Em2b_die_tbl[22] =
{
    &Em2b_die00,    // 0 //
    &Em2b_die00,    // 1 //
    &Em2b_die00,    // 2 //
    &Em2b_die00,    // 3 //
    &Em2b_die00,    // 4 //
    &Em2b_die00,    // 5 //
    &Em2b_die00,    // 6 //
    &Em2b_die00,    // 7 //
    &Em2b_die00,    // 8 //
    &Em2b_die00,    // 9 //
    &Em2b_die00,    // 10 //
    &Em2b_die00,    // 11 //
    &Em2b_die00,    // 12 //
    &Em2b_die00,    // 13 //
    &Em2b_die00,    // 14 //
    &Em2b_die00,    // 15 //
    &Em2b_die00,    // 16 //
    &Em2b_die00,    // 17 //
    &Em2b_die00,    // 18 //
    &Em2b_die00,    // 19 //
    &Em2b_die00,    // 20 //
    &Em2b_die00     // 21 //
};

// Em2b_Scenario: scripted routines by Routine_1
static CODE_PTR Em2b_sce_tbl[4] =
{
    &Em2b_sce00,    // 0 //
    &Em2b_sce01,    // 1 //
    &Em2b_sce02,    // 2 //
    &Em2b_sce03     // 3 //
};

// not used
static UCHAR Em2b_unused_tbl[8] =
{
    0,     // 0 //
    19,    // 1 //
    20,    // 2 //
    21,    // 3 //
    22,    // 4 //
    23,    // 5 //
    24,    // 6 //
    25     // 7 //
};

// Em2b_sce02: the parts its eight effects start at, by a random bit
static UCHAR Em2b_sce02_parts_tbl[2][8] =
{
    { 0, 5, 14, 25, 8, 17, 9, 12 },    // 0 //
    { 0, 5, 14, 25, 2, 11, 6, 4 }      // 1 //
};

// Pldamege_Em2b: player routines by the player's Routine_1
static CODE_PTR Pldamage_Em2b_tbl[4] =
{
    &Em2b_pldm00,    // 0 //
    &Em2b_pldm00,    // 1 //
    &Em2b_pldm01,    // 2 //
    &Em2b_pldm01     // 3 //
};

static VECTOR Em2b_pl_esp_ofs = { 0, 0, 0, 0 };    // zero offset the player routines give to Esp_call

// Pldie_Em2b: player routines by the player's Routine_1
static CODE_PTR Pldie_Em2b_tbl[2] = { &Em2b_pldie00, &Em2b_pldie01 };

static VOID Em2b(VOID)
{
    UCHAR attr = 4;    // collision attribute bits tested by Sca_ck_hit

    if (!(G.Stop_flg & STOP_ENEMY_MOVE) && !(G.pEm->Type & EM2B_SC_PAUSE))
    {
        Em2b_routine_0[G.pEm->Routine_0]();
        Oba_set_ofs(G.pEm);
        EM2B_FREE(G.pEm)->Oba_hit = Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
        Oba_ck_em();
        if (G.pEm->Type == EM2B_SC_CEILING)
        {
            attr = 8;
        }
        // collides with the entries that have one of the attribute bits of attr set
        EM2B_FREE(G.pEm)->Sca_hit = Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, attr);
    }
    if (!(G.pEm->Type & EM2B_SC_SCRIPT))
    {
        G.pEm->Kage.unk04 = 1000;
        G.pEm->Kage.unk06 = G.pEm->Kage.unk04 + 100;
        if (G.pEm->Pos_y < G.pEm->Ground)
        {
            G.pEm->Kage.unk04 = 0;
            G.pEm->Kage.unk06 = 0;
        }
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em2b_Init(VOID)
{
    // where Routine_0 to Routine_3 are written as one word, Routine_0 is the low byte, then
    // Routine_1: 0x101 is move 1 from its first step and 0x104 scripted routine 1
    *(ULONG*)&G.pEm->Routine_0 = 1;
    G.pEm->Move_no = 0;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    G.pEm->Damage_flg = 0;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 25;
    G.pEm->Timer0 = 0;
    G.pEm->unk09E = 0;
    G.pEm->unk09F = 0;
    if (G.pEm->Type == EM2B_SC_APPEAR0)
    {
        *(ULONG*)&G.pEm->Routine_0 = 4;
    }
    if (G.pEm->Type == EM2B_SC_APPEAR1)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x104;    // scripted routine 1
    }
    if (G.pEm->Type == EM2B_SC_BURST)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x204;    // scripted routine 2
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    G.pEm->Life = Em_life_tbl[G.pEm->Id - 0x10][Rnd() & 0xF];
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->pAt_size = Em2b_at_size;
    Kage_work_set(0, 0, 1000, 1100, &G.pEm->Kage, 0x808080);
    EM2B_FREE(G.pEm)->Atck_wait = 0;
    EM2B_FREE(G.pEm)->Stuck_cnt = 0;
    EM2B_FREE(G.pEm)->Guard_life = 0;
}

static VOID Em2b_Move(VOID)
{
    EM2B_FREE(G.pEm)->Work0 = Sight_ck_pl();
    // 0 or 1 ends a cycle of sight checks and updates the flag; 2 means no result this frame
    if (!((USHORT)EM2B_FREE(G.pEm)->Work0 >> 1))
    {
        EM2B_FREE(G.pEm)->Sight_flg &= ~EM2B_SIGHT_SEE_PL;
        EM2B_FREE(G.pEm)->Sight_flg |= EM2B_FREE(G.pEm)->Work0 & EM2B_SIGHT_SEE_PL;
    }
    EM2B_FREE(G.pEm)->Pl_dist = SquareRoot0((G.Player.Pos_x - G.pEm->Pos_x) * (G.Player.Pos_x - G.pEm->Pos_x)
                                            + (G.Player.Pos_z - G.pEm->Pos_z) * (G.Player.Pos_z - G.pEm->Pos_z));
    Em2b_br_tbl[G.pEm->Routine_1]();
    Em2b_mv_tbl[G.pEm->Routine_1]();
    // Be_flg bits 29-31: the weapon aims (down, level, up) that can hit it (Weapon_at_ck)
    G.pEm->Be_flg &= 0x1FFFFFFF;
    if (!(G.pEm->Type & (EM2B_SC_WALL | EM2B_SC_CEILING)))
    {
        // level aim from motion 2 on, so not in the waiting and walking motions 0 and 1;
        // aim down while the player is within 4000
        if (G.pEm->Move_no >= 2)
        {
            G.pEm->Be_flg |= 0x40000000;
        }
        Em_atk_flg_set29(4000);
    }
    if (EM2B_FREE(G.pEm)->Atck_wait)
    {
        EM2B_FREE(G.pEm)->Atck_wait--;
    }
    if (EM2B_FREE(G.pEm)->Sca_hit)
    {
        EM2B_FREE(G.pEm)->Stuck_cnt++;
    }
    else
    {
        EM2B_FREE(G.pEm)->Stuck_cnt = 0;
    }
}

static VOID Em2b_mv00_br(VOID)
{
    if (!G.Player.Damage_flg && (EM2B_FREE(G.pEm)->Sight_flg & EM2B_SIGHT_SEE_PL))
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em2b_mv00(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Timer0 = Rnd() + 59;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    if (G.pEm->Timer0-- == 0)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (G.pEm->Timer0 % 12 == 11)
    {
        Snd_se_enem(6);
    }
}

static VOID Em2b_mv01_br(VOID)
{
    if (!G.Player.Damage_flg && (Goto00_len_ck(8000, 0xC0, (VECTOR*)&G.Player.Pos_x) & 0x80000000)
        && (EM2B_FREE(G.pEm)->Sight_flg & EM2B_SIGHT_SEE_PL))
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
    }
    else if ((G.pEm->pSca_hit_data->Type & 0xC) && !(G.pEm->Type & EM2B_SC_NO_CLIMB))
    {
        // Sca_info bits 4-7 are the top four bits of the 12-bit direction toward the entry, so
        // shifted up by 4 they give an angle (4096 = one turn). True from 0x200 below the heading
        // to just under 0x200 above it
        if (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y + 0x200) & 0xFFF) < 0x400)
        {
            G.pEm->unk09F = G.pEm->Sca_info;    // the wall's direction, for Em2b_mv0b
            G.pEm->Routine_1 = 11;
            *(USHORT*)&G.pEm->Routine_2 = 0;    // Routine_2 and Routine_3
        }
    }
}

static VOID Em2b_mv01(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
    }
    G.pEm->Spd_x = (Rnd() & 0x3F) + 12;
    G.pEm->unk09E = (Rnd() & 0x1F) + 8;
    Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (G.pEm->Move_cnt % 12 == 11)
    {
        Snd_se_enem(5);
    }
    Add_speedXZ(0);
    // the planted foot changes at motion frame 18; planting it replaces the x and z of the step
    // just made
    if (G.pEm->Move_cnt >= 18)
    {
        Em2b_Foot_set(0, 1);
    }
    else
    {
        Em2b_Foot_set(0, 0);
    }
}

static VOID Em2b_mv02_br(VOID)
{
}

static VOID Em2b_mv02(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 2;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        if (G.pEm->Move_cnt == 20)
        {
            Snd_se_enem(1);
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3, 0x200);
        Em2b_Foot_set(0, 0);
        break;
    case 2:
        if (G.pEm->Routine_3)
        {
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        else
        {
            G.pEm->Routine_1 = 3;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em2b_mv03_br(VOID)
{
    if (!G.Player.Damage_flg && (Goto00_len_ck(3000, 0x100, (VECTOR*)&G.Player.Pos_x) & 0x80000000)
        && !EM2B_FREE(G.pEm)->Atck_wait && G.Player.Life >= 81 && EM2B_FREE(G.pEm)->Pl_dist > 2500)
    {
        EM2B_FREE(G.pEm)->Guard_life = 100;
        G.pEm->Routine_1 = 7;
        G.pEm->Routine_2 = 0;
    }
    else if (!G.Player.Damage_flg && (Goto00_len_ck(1800, 0x180, (VECTOR*)&G.Player.Pos_x) & 0x80000000)
             && !EM2B_FREE(G.pEm)->Atck_wait)
    {
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 0;
    }
    else if (!G.Player.Damage_flg && !(EM2B_FREE(G.pEm)->Sight_flg & EM2B_SIGHT_SEE_PL)
             && EM2B_FREE(G.pEm)->Pl_dist > 7000)
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 1;
    }
    else if ((G.pEm->pSca_hit_data->Type & 0xC) && !(G.pEm->Type & EM2B_SC_NO_CLIMB))
    {
        if (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y + 0x200) & 0xFFF) < 0x400)
        {
            G.pEm->unk09F = G.pEm->Sca_info;
            G.pEm->Routine_1 = 11;
            *(USHORT*)&G.pEm->Routine_2 = 0;
        }
    }
}

static VOID Em2b_mv03(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = (Rnd() & 0x3F) + 130;
        G.pEm->Routine_2 = 1;
        G.pEm->unk09E = (Rnd() & 0x1F) + 64;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
    }
    Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (G.pEm->Move_cnt % 7 == 6)
    {
        Snd_se_enem(5);
    }
    if (G.pEm->Move_cnt < 2 || G.pEm->Move_cnt > 8)
    {
        Em2b_Foot_set(0, 1);
    }
    else
    {
        Em2b_Foot_set(0, 0);
    }
}

static VOID Em2b_mv04_br(VOID)
{
}

static VOID Em2b_mv04(VOID)
{
    INT cnt;    // frames left, before this one is counted

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 12;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        Snd_se_enem(3);
        G.pEm->Type = EM2B_SC_FLOOR;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em2b_Foot_set(0, 0);
        if (G.pEm->Move_cnt >= 10 && !G.Player.Damage_flg
            && (Goto00_len_ck(2200, 0x180, (VECTOR*)&G.Player.Pos_x) & 0x80000000))
        {
            G.Player.Life -= 10;
            if (G.Player.Life < 50)
            {
                // move 5 (front) or move 9 (Cdir_ck 1: from behind)
                G.pEm->Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) * 4 + 5;
                G.pEm->Routine_2 = 0;
            }
            else
            {
                Snd_se_enem(9);
                G.pEm->Routine_2 = 2;
                G.Player.Routine_0 = 2;
                G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
                G.Player.Routine_2 = 0;
                G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
                Pl_move_vram_add(Em2b_pl_blood_tbl[G.Player.Routine_1 - 2][Rnd() & 1], 50);
            }
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 13;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09E = 10;
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em2b_Foot_set(0, 0);
        break;
    case 4:
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (cnt == 0)
        {
            EM2B_FREE(G.pEm)->Atck_wait = 45;
            G.pEm->Routine_1 = 3;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em2b_mv05_br(VOID)
{
}

static VOID Em2b_mv05(VOID)
{
    INT cnt;    // frames left, before this one is counted

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 14;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        Set_base_pos((ENEMY_WORK*)&G.Player);
        G.pEm->Be_flg |= 0x1000;
        G.Player.Routine_0 = 5;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.Be_flg |= 0x1000;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x800);    // half a turn at most: faces him at once
        goto motion;    // the first frame of step 1
    case 2:
        // the hold: Timer0 falls toward the release while unk09E counts the frames to the death
        G.pEm->Move_no = 15;
        G.pEm->Routine_2 = 3;
        G.pEm->Timer0 = 100;
        G.pEm->unk09E = 50;
        // fall through
    case 3:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (cnt == 0 || G.Player.Life < 0)
        {
            G.pEm->Routine_1 = 8;
            G.pEm->Routine_2 = 0;
        }
        else
        {
            G.pEm->Timer0 -= Gacha_ch() * 100 + 1;
            if (G.pEm->Timer0 < 0)
            {
                // freed: step 4 is the release in both the character's and the player's routine
                G.pEm->Routine_2 = 4;
                G.Player.Routine_2 = 4;
            }
        }
        break;
    case 4:
        G.pEm->Move_no = 16;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 5:
        if (G.pEm->Move_cnt == 24)
        {
            Snd_se_enem(0);
        }
        // fall through
    case 1:
    motion:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        EM2B_FREE(G.pEm)->Atck_wait = 60;
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Be_flg &= ~0x1000;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em2b_mv08_br(VOID)
{
}

static VOID Em2b_mv08(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 17;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.Routine_0 = 6;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.pEnemy_ptr = G.pEm;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        Snd_se_enem(8);
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        break;
    }
}

static VOID Em2b_mv09_br(VOID)
{
}

static VOID Em2b_mv09(VOID)
{
    INT cnt;    // frames left, before this one is counted

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 18;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        Set_base_pos((ENEMY_WORK*)&G.Player);
        G.pEm->Be_flg |= 0x1000;
        G.Player.Routine_0 = 5;
        G.Player.Routine_1 = 1;
        G.Player.Routine_2 = 0;
        G.Player.Be_flg |= 0x1000;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x800);
        goto motion;    // the first frame of step 1
    case 2:
        // the hold, as in Em2b_mv05
        G.pEm->Move_no = 19;
        G.pEm->Routine_2 = 3;
        G.pEm->Timer0 = 100;
        G.pEm->unk09E = 50;
        // fall through
    case 3:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Timer0 -= Gacha_ch() * 100 + 1;
        if (G.pEm->Timer0 < 0)
        {
            G.pEm->Routine_2 = 4;
            G.Player.Routine_2 = 4;
        }
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (cnt == 0)
        {
            G.pEm->Routine_1 = 10;
            G.pEm->Routine_2 = 0;
        }
        break;
    case 4:
        G.pEm->Move_no = 20;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 5:
        if (G.pEm->Move_cnt == 24)
        {
            Snd_se_enem(0);
        }
        // fall through
    case 1:
    motion:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        EM2B_FREE(G.pEm)->Atck_wait = 60;
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Be_flg &= ~0x1000;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em2b_mv0a_br(VOID)
{
}

static VOID Em2b_mv0a(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 21;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.Routine_0 = 6;
        G.Player.Routine_1 = 1;
        G.Player.Routine_2 = 0;
        G.Player.pEnemy_ptr = G.pEm;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        Snd_se_enem(8);
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        break;
    }
}

static VOID Em2b_mv0b_br(VOID)
{
}

static VOID Em2b_mv0b(VOID)
{
    SHORT turn;    // turn toward the wall in this frame

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        // turns by 0x10 a frame until within 0x10 of the wall's direction (from unk09F, as in
        // Em2b_mv01_br). On the ceiling the front points against the heading, so the heading
        // turns away from the wall
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Type & EM2B_SC_CEILING)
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
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 22;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        // fall through
    case 3:
        // the first part of motion 22, moving by the surface being left: up or down a wall, or
        // along the floor or ceiling the way the front points
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        switch (G.pEm->Type)
        {
        case EM2B_SC_WALL_UP:
            G.pEm->Pos_y -= 47;
            break;
        case EM2B_SC_WALL_DOWN:
            G.pEm->Pos_y += 47;
            G.pEm->Kage.unk00 = 1600;
            break;
        case EM2B_SC_CEILING:
            G.pEm->Spd_x = 47;
            Add_speedXZ(0x800);
            break;
        case EM2B_SC_FLOOR:
            G.pEm->Spd_x = 45;
            Add_speedXZ(0);
            break;
        }
        if (G.pEm->Move_cnt == 10)
        {
            G.pEm->pAt_size = Em2b_climb_at_size;
        }
        if (G.pEm->Move_cnt == 35)
        {
            G.pEm->Routine_2 = 4;
        }
        if (G.pEm->Move_cnt >= 18)
        {
            Em2b_Foot_set(0, 1);
        }
        else
        {
            Em2b_Foot_set(0, 0);
        }
        break;
    case 4:
        G.pEm->Move_no = 22;
        G.pEm->Move_cnt = 35;
        G.pEm->Hokan_flg = 0;
        G.pEm->Routine_2 = 5;
        // the change of surface: Cdir_z is the pitch, and each stage takes a quarter turn off it
        // (floor 0, going up -0x400, ceiling -0x800, going down -0xC00, back on the floor a full
        // turn). The position is moved with it: onto a wall only in y; off a wall also away from
        // the wall, on the axis that the heading's quadrant selects (heading 0 is +x, 0x400 -z,
        // 0x800 -x, 0xC00 +z). The quadrant is cut from Cdir_y, not rounded, while step 1 stops
        // anywhere within 0x10 of the wall's direction: a heading just below a quarter turn gives
        // the quadrant before it
        G.pEm->Cdir_z -= 0x400;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        switch (G.pEm->Type)
        {
        case EM2B_SC_FLOOR:
            G.pEm->Type = EM2B_SC_WALL_UP;
            G.pEm->Pos_y -= 2014;
            break;
        case EM2B_SC_CEILING:
            G.pEm->Type = EM2B_SC_WALL_DOWN;
            G.pEm->Pos_y += 1649;
            break;
        case EM2B_SC_WALL_UP:
            G.pEm->pAt_size = Em2b_at_size;
            G.pEm->Type = EM2B_SC_CEILING;
            G.pEm->Pos_y = -5400;
            switch ((G.pEm->Cdir_y & 0xC00) >> 10)
            {
            case 0:
                G.pEm->Pos_x -= 1649;
                break;
            case 1:
                G.pEm->Pos_z += 1649;
                break;
            case 2:
                G.pEm->Pos_x += 1649;
                break;
            case 3:
                G.pEm->Pos_z -= 1649;
                break;
            }
            break;
        case EM2B_SC_WALL_DOWN:
            G.pEm->pAt_size = Em2b_at_size;
            G.pEm->Type = EM2B_SC_CAME_DOWN;
            G.pEm->Pos_y = 0;
            G.pEm->Kage.unk00 = 0;
            switch ((G.pEm->Cdir_y & 0xC00) >> 10)
            {
            case 0:
                G.pEm->Pos_x += 1649;
                break;
            case 1:
                G.pEm->Pos_z -= 1649;
                break;
            case 2:
                G.pEm->Pos_x -= 1649;
                break;
            case 3:
                G.pEm->Pos_z += 1649;
                break;
            }
            break;
        }
        break;
    case 5:
        G.pEm->Damage_flg = 0;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        switch (G.pEm->Type)
        {
        case EM2B_SC_FLOOR:
        case EM2B_SC_CAME_DOWN:
            G.pEm->Routine_1 = 1;
            *(USHORT*)&G.pEm->Routine_2 = 0;
            break;
        case EM2B_SC_WALL_UP:
        case EM2B_SC_WALL_DOWN:
            G.pEm->Routine_1 = 12;
            *(USHORT*)&G.pEm->Routine_2 = 0;
            break;
        case EM2B_SC_CEILING:
            G.pEm->Routine_1 = 13;
            *(USHORT*)&G.pEm->Routine_2 = 0;
            break;
        }
        break;
    }
}

static VOID Em2b_mv0c_br(VOID)
{
    // y points down: going up lowers Pos_y. Step 2 of move 11 skips the turn to the wall
    if (G.pEm->Type == EM2B_SC_WALL_UP)
    {
        G.pEm->Pos_y -= (Rnd() & 0xF) + 60;
        if (G.pEm->Pos_y < -3600)
        {
            G.pEm->Routine_1 = 11;
            G.pEm->Routine_2 = 2;
            G.pEm->Routine_3 = 0;
        }
    }
    if (G.pEm->Type == EM2B_SC_WALL_DOWN)
    {
        G.pEm->Pos_y += (Rnd() & 0xF) + 60;
        if (G.pEm->Pos_y >= -1799)
        {
            G.pEm->Routine_1 = 11;
            G.pEm->Routine_2 = 2;
            G.pEm->Routine_3 = 0;
        }
    }
}

static VOID Em2b_mv0c(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = 0;
        G.pEm->Routine_2 = 1;
        G.pEm->unk09E = 0;
        G.pEm->Move_no = 1;
        G.pEm->Hokan_flg = 7;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (G.pEm->Move_cnt % 12 == 11)
    {
        Snd_se_enem(5);
    }
}

static VOID Em2b_mv0d_br(VOID)
{
    if (EM2B_FREE(G.pEm)->Pl_dist < 2000 && !EM2B_FREE(G.pEm)->Atck_wait && !G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 14;
        *(USHORT*)&G.pEm->Routine_2 = 0;
    }
    else if (G.pEm->pSca_hit_data->Type & 0xC)
    {
        // the window of Em2b_mv01_br turned half a turn: the entry is behind the heading, which
        // on the ceiling is where the front points
        if (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y - 0x600) & 0xFFF) < 0x400)
        {
            G.pEm->unk09F = G.pEm->Sca_info;
            G.pEm->Routine_1 = 11;
            *(USHORT*)&G.pEm->Routine_2 = 0;
        }
    }
}

static VOID Em2b_mv0d(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    G.pEm->Spd_x = (Rnd() & 0x3F) + 12;
    G.pEm->unk09E = (Rnd() & 0x1F) + 8;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (G.pEm->Move_cnt % 12 == 11)
    {
        Snd_se_enem(6);
    }
    Add_speedXZ(0x800);
}

static VOID Em2b_mv0e_br(VOID)
{
}

static VOID Em2b_mv0e(VOID)
{
    PARTS_W* parts;    // the character's body parts
    VECTOR ofs;        // point in the space of a part
    INT cnt;           // frames left, before this one is counted

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 23;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        Snd_se_enem(3);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        parts = G.pEm->pSin_parts_ptr;
        ofs = *(VECTOR*)GsIDMATRIX.t;    // zero
        ofs.vx = 100;
        EM2B_FREE(G.pEm)->Work0 = L_box_ckXZM(&parts[3].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
        EM2B_FREE(G.pEm)->Work1 = L_box_ckXZM(&parts[14].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
        if (G.pEm->Move_cnt >= 11 && !G.Player.Damage_flg
            && (EM2B_FREE(G.pEm)->Work0 || EM2B_FREE(G.pEm)->Work1))
        {
            G.Player.Life -= 10;
            G.pEm->Routine_1 = 15;
            G.pEm->Routine_2 = 0;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 23;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09E = 10;
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 1, 0x200);
        break;
    case 4:
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (cnt == 0)
        {
            EM2B_FREE(G.pEm)->Atck_wait = 30;
            G.pEm->Routine_1 = 13;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em2b_mv0f_br(VOID)
{
}

static VOID Em2b_mv0f(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 24;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        // places the player 1644 from the character: the character is stepped there, its position
        // copied to him and then restored (Base_pos_x and z are only the save here)
        G.pEm->Base_pos_x = G.pEm->Pos_x;
        G.pEm->Base_pos_z = G.pEm->Pos_z;
        G.pEm->Spd_x = 1644;
        Add_speedXZ(0x800);
        G.Player.Pos_x = G.pEm->Pos_x;
        G.Player.Pos_z = G.pEm->Pos_z;
        G.pEm->Pos_x = G.pEm->Base_pos_x;
        G.pEm->Pos_z = G.pEm->Base_pos_z;
        G.pEm->Be_flg |= 0x1000;
        G.Player.Be_flg |= 0x1000;
        G.Player.Routine_0 = 5;
        G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
        G.Player.Routine_2 = 0;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        goto motion;    // the first frame of step 1
    case 2:
        G.pEm->Move_no = 25;
        G.pEm->Routine_2 = 3;
        G.pEm->Timer0 = 100;
        // fall through
    case 3:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.Player.Life < 0)
        {
            G.Player.Life = 0;
            G.pEm->Routine_2 = 4;
            G.Player.Routine_2 = 4;
        }
        else
        {
            G.pEm->Timer0 -= Gacha_ch() * 8 + 1;
            if (G.pEm->Timer0 < 0)
            {
                G.pEm->Routine_2 = 4;
                G.Player.Routine_2 = 4;
            }
        }
        break;
    case 4:
        G.pEm->Move_no = 26;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
    case 5:
    motion:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        EM2B_FREE(G.pEm)->Atck_wait = 30;
        G.pEm->Routine_1 = 13;
        G.pEm->Routine_2 = 0;
        G.pEm->Be_flg &= ~0x1000;
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em2b_mv06_br(VOID)
{
}

static VOID Em2b_mv06(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 6;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = (Rnd() & 0xF) + 120;
        EM2B_FREE(G.pEm)->Guard_life = G.pEm->Life;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Timer0-- == 0 || Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x400))
        {
            G.pEm->Routine_1 = 7;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em2b_mv07_br(VOID)
{
}

static VOID Em2b_mv07(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 4;
        G.pEm->unk09E = 1;
        if (EM2B_FREE(G.pEm)->Guard_life == 100 && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x400))
        {
            G.pEm->Move_no = 5;
            G.pEm->unk09E = 0;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        EM2B_FREE(G.pEm)->Guard_life = 0;
        if (G.pEm->Move_no == 5)
        {
            Esp_call(0x0D002000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &Em2b_mv07_esp_ofs);
            EM2B_FREE(G.pEm)->Atck_wait = 45;
        }
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, (SCHAR)G.pEm->unk09E, 0x200);
        Em2b_Foot_set(0, 1);
        break;
    case 2:
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em2b_Damage(VOID)
{
    // Routine_2 1 is a level hit
    if (EM2B_FREE(G.pEm)->Guard_life && Em2b_guard_dm_flg[G.pEm->Routine_1] && G.pEm->Routine_2 == 1
        && !(G.pEm->Damage_flg & DAMAGE_FLG_BEHIND))
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x601;    // move 6
        Snd_se_enem(11);
        G.pEm->Life = EM2B_FREE(G.pEm)->Guard_life;
        G.pEm->Damage_flg = 0;
    }
    else
    {
        Em2b_dm_tbl[G.pEm->Routine_1]();
    }
}

static VOID Em2b_dm00(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    // the steps of the damage and death routines are in Routine_3, as Routine_2 holds the hit height
    switch (G.pEm->Routine_3)
    {
    case 0:
        // Weapon_at_ck and Blast_ck have set DAMAGE_FLG_BUSY; with REHIT as well they skip it
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 4;
        if (EM2B_FREE(G.pEm)->Guard_life)
        {
            G.pEm->Move_no = 7;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        esp_ofs = Em2b_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(0);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em2b_Foot_set(0, 1);
        break;
    case 2:
        G.pEm->Damage_flg = 0;
        *(ULONG*)&G.pEm->Routine_0 = 0x601;    // move 6
        if (EM2B_FREE(G.pEm)->Guard_life)
        {
            EM2B_FREE(G.pEm)->Guard_life = 100;
            G.pEm->Routine_1 = 7;
        }
        break;
    }
}

static VOID Em2b_dm01(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 8;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 9;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        esp_ofs = Em2b_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(0);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // the planted foot changes at frame 15 of motion 8, 17 of motion 9
        if ((G.pEm->Move_cnt >= 15 && G.pEm->Move_no == 8) || (G.pEm->Move_cnt >= 17 && G.pEm->Move_no == 9))
        {
            Em2b_Foot_set(0, 0);
        }
        else
        {
            Em2b_Foot_set(0, 1);
        }
        break;
    case 2:
        G.pEm->Damage_flg = 0;
        *(ULONG*)&G.pEm->Routine_0 = 0x701;    // move 7
        EM2B_FREE(G.pEm)->Guard_life = 100;
        break;
    }
}

static VOID Em2b_Die(VOID)
{
    Em2b_die_tbl[G.pEm->Routine_1]();
}

static VOID Em2b_die00(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 8;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 9;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 0;
        esp_ofs = Em2b_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(2);
        Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if ((G.pEm->Move_cnt >= 15 && G.pEm->Move_no == 8) || (G.pEm->Move_cnt >= 17 && G.pEm->Move_no == 9))
        {
            Em2b_Foot_set(0, 0);
        }
        else
        {
            Em2b_Foot_set(0, 1);
        }
        if (G.pEm->Move_cnt == 24)
        {
            Snd_se_enem(7);
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        G.pEm->Move_no = 10;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 11;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 3:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &Em2b_esp_ofs[1][0]);
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em2b_Scenario(VOID)
{
    Em2b_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em2b_sce00(VOID)
{
    ENEMY_WORK* pEm;    // the character
    PARTS_W* parts;     // the part being hidden or shown
    UCHAR i;            // part number

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        G.pEm->Kage.Half_z = G.pEm->Kage.Half_x = 0;
        G.pEm->Move_no = 28;
        if (G.pEm->Type == EM2B_SC_APPEAR1)
        {
            G.pEm->Move_no = 29;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Routine_2 = 1;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // hides parts 25 down to 0: part flag 1 draws a part
        i = 25;
        do
        {
            parts = &G.pEm->pSin_parts_ptr[i];
            parts->Be_flg &= ~1;
        } while (i--);
        // fall through
    case 1:
        if (G.pEm->Type != EM2B_SC_APPEAR_GO)
        {
            break;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Routine_2 = 2;
        // fall through
    case 2:
        if (G.pEm->Move_cnt == 6)
        {
            i = 25;
            do
            {
                parts = &G.pEm->pSin_parts_ptr[i];
                parts->Be_flg |= 1;
            } while (i--);
        }
        if (G.pEm->Move_cnt == 50)
        {
            G.pEm->Be_flg &= ~2;
            G.pEm->Be_flg &= ~0x40;
            pEm = G.pEm;
            pEm->Kage.Half_x = 1000;
            pEm->Kage.Half_z = 1100;
            G.pEm->Type = EM2B_SC_FLOOR;
        }
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x101;    // move 1
        }
        break;
    }
}

static VOID Em2b_sce01(VOID)
{
    ENEMY_WORK* pEm;    // the character
    PARTS_W* parts;     // the part being hidden or shown
    UCHAR i;            // part number

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        G.pEm->Kage.Half_z = G.pEm->Kage.Half_x = 0;
        G.pEm->Move_no = 28;
        if (G.pEm->Type == EM2B_SC_APPEAR1)
        {
            G.pEm->Move_no = 29;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Routine_2 = 1;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        i = 25;
        do
        {
            parts = &G.pEm->pSin_parts_ptr[i];
            parts->Be_flg &= ~1;
        } while (i--);
        // fall through
    case 1:
        if (G.pEm->Type != EM2B_SC_APPEAR_GO)
        {
            break;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Routine_2 = 2;
        // fall through
    case 2:
        if (G.pEm->Move_cnt == 6)
        {
            i = 25;
            do
            {
                parts = &G.pEm->pSin_parts_ptr[i];
                parts->Be_flg |= 1;
            } while (i--);
        }
        if (G.pEm->Move_cnt == 33)
        {
            G.pEm->Be_flg &= ~2;
            G.pEm->Be_flg &= ~0x40;
            pEm = G.pEm;
            pEm->Kage.Half_x = 1000;
            pEm->Kage.Half_z = 1100;
            G.pEm->Type = EM2B_SC_FLOOR;
        }
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            *(ULONG*)&G.pEm->Routine_0 = 0x101;    // move 1
        }
        break;
    }
}

static VOID Em2b_sce02(VOID)
{
    VECTOR up_ofs = { 100, -1000, 0 };    // offset of the fourth effect
    VECTOR down_ofs = { 100, 800, 0 };    // offset of the second effect
    VECTOR ofs = { 0, 100, 0 };           // offset of the other effects
    UCHAR set;                            // row of Em2b_sce02_parts_tbl

    G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
    G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
    G.pEm->Routine_3 = 1;
    G.pEm->Hokan_flg = 0;
    G.pEm->Move_no = 10;
    G.pEm->Move_cnt = 0;
    set = Rnd() & 1;
    // Esp_call codes: effect id 8, type 3, at magnifications 0x1000 to 0x2000
    Esp_call(0x08031800, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][0]].Workm, &ofs);
    Esp_call(0x08032000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][1]].Workm, &down_ofs);
    Esp_call(0x08031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][2]].Workm, &ofs);
    Esp_call(0x08031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][3]].Workm, &up_ofs);
    Esp_call(0x08031500, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][4]].Workm, &ofs);
    Esp_call(0x08031500, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][5]].Workm, &ofs);
    Esp_call(0x08031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][6]].Workm, &ofs);
    Esp_call(0x08031000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[Em2b_sce02_parts_tbl[set][7]].Workm, &ofs);
    EM2B_PARTS_CLEAR_COLOR(0);
    EM2B_PARTS_CLEAR_COLOR(5);
    EM2B_PARTS_CLEAR_COLOR(19);
    EM2B_PARTS_CLEAR_COLOR(17);
    EM2B_PARTS_CLEAR_COLOR(12);
    EM2B_PARTS_CLEAR_COLOR(9);
    EM2B_PARTS_CLEAR_COLOR(22);
    EM2B_PARTS_CLEAR_COLOR(25);
    // frame 0 counted from the end: poses the last frame of motion 10
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 1, 0x200);
    *(ULONG*)&G.pEm->Routine_0 = 7;
}

static VOID Em2b_sce03(VOID)
{
}

static VOID Em2b_Dead(VOID)
{
    ENEMY_WORK* pEm;    // the dead enemy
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
        KAGE_RGB(pEm->Kage.Prim[0]) = (KAGE_RGB(pEm->Kage.Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(pEm->Kage.Prim[1]) = (KAGE_RGB(pEm->Kage.Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        pEm->Kage.Half_x += 8;
        pEm->Kage.Half_z += 8;
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (cnt == 0)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        break;
    }
}

static VOID Em2b_Foot_set(ULONG Mode, ULONG Foot_no)
{
    PARTS_W* parts;    // the character's body parts, then the last part of the foot
    MATRIX mat;        // matrix of the foot in the current pose

    // mat: the world matrix the foot gets in the new pose, from the work's matrix, the first part
    // and the three parts of the leg (19-21 or 22-24). The foot part's Workm is still last frame's.
    // Taking the difference off Pos_x and Pos_z puts the foot back there
    parts = G.pEm->pSin_parts_ptr;
    CompM((MATRIX*)G.pEm->M, &parts->M, &mat);
    parts += Foot_no * 3 + 21;
    CompM(&mat, &parts[-2].M, &mat);
    CompM(&mat, &parts[-1].M, &mat);
    CompM(&mat, &parts->M, &mat);
    G.pEm->Pos_x -= mat.t[0] - parts->Workm.t[0];
    G.pEm->Pos_z -= mat.t[2] - parts->Workm.t[2];
}

static VOID Pldamege_Em2b(VOID)
{
    Pldamage_Em2b_tbl[G.Player.Routine_1]();
}

static VOID Em2b_pldm00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 0;
        // sub motions 0-2 for Routine_1 0, 4-6 for Routine_1 1
        G.Player.Move_no = G.Player.Routine_1 * 4;
        // in a player routine G.pEm is the player. Turns him at once to face the character (0x800,
        // then half a turn more) or away from it (-0x800): either way he ends up facing away
        Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 0x800 - (G.Player.Routine_1 << 12));
        if (G.Player.Routine_1 == 0)
        {
            G.Player.Cdir_y += 0x800;
        }
        Snd_se_stad(0x4000001, (VECTOR*)&G.pEm->Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = G.Player.Routine_1 * 4 + 1;
        // fall through
    case 3:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = G.Player.Routine_1 * 4 + 2;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 7;
        Esp_call(0x1500, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em2b_pl_esp_ofs);
        Pl_move_vram_add(0, 10);
        // fall through
    case 5:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            if (G.Player.Routine_1 == 0)
            {
                G.Player.Cdir_y += 0x800;
            }
            G.Player.Routine_0 = 1;
            G.Player.Routine_1 = 0;
            G.Player.Routine_2 = 0;
            G.Player.Be_flg &= ~0x1000;
            G.Status_flg &= ~STAT_BG_HOLD;
            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;
    }
}

static VOID Em2b_pldm01(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 8;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        Snd_se_stad(0x4000001, (VECTOR*)&G.pEm->Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 9;
        // fall through
    case 3:
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = 10;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        Esp_call(0x1500, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em2b_pl_esp_ofs);
        Pl_move_vram_add(0, 10);
        // fall through
    case 5:
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            G.Player.Routine_0 = 1;
            G.Player.Routine_1 = 0;
            G.Player.Routine_2 = 0;
            G.Player.Be_flg &= ~0x1000;
            G.Status_flg &= ~STAT_BG_HOLD;
            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;
    }
}

static VOID Pldie_Em2b(VOID)
{
    Pldie_Em2b_tbl[G.Player.Routine_1]();
}

static VOID Em2b_pldie00(VOID)
{
    PARTS_W* parts;     // the player's first part
    KAGE_WORK* kage;    // the player's shadow
    INT cnt;            // frames left, before this one is counted

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 0;
        G.Player.Move_no = G.Player.Routine_1 * 4 + 3;
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (G.Player.Move_cnt == 90)
        {
            Snd_se_walk(2, 0);
        }
        if (G.Player.Move_cnt == 29)
        {
            Esp_call(0x1500, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[12].Workm, &Em2b_pl_esp_ofs);
            Snd_se_stad(0x4010001, (VECTOR*)&G.pEm->Pos_x);
            // a part comes off: the XOR sets the part flags for falling (0x20), keeping its own
            // world matrix (0x40), own lighting (0x1000) and 0x2. It starts upward with gravity
            // 20 and turns about z as it falls (unk82, unk76). Flag 0x200 freezes the poses of
            // parts 13 and 14
            G.Player.pSin_parts_ptr[12].Be_flg ^= 0x1062;
            G.Player.pSin_parts_ptr[13].Be_flg ^= 0x200;
            G.Player.pSin_parts_ptr[14].Be_flg ^= 0x200;
            G.Player.pSin_parts_ptr[12].Timer1 = 20;
            G.Player.pSin_parts_ptr[12].unk82 = -128;
            G.Player.pSin_parts_ptr[12].unk76 = 8;
            G.Player.pSin_parts_ptr[12].Spd_x = 0;
            G.Player.pSin_parts_ptr[12].Spd_y = -100;
            G.Player.pSin_parts_ptr[12].Spd_z = 0;
        }
        if (G.Player.Move_cnt == 60)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em2b_pl_esp_ofs);
            Snd_se_stad(0x4030001, (VECTOR*)&G.pEm->Pos_x);
            G.Player.pSin_parts_ptr[8].Be_flg ^= 0x1062;
            G.Player.pSin_parts_ptr[8].Timer1 = 20;
            G.Player.pSin_parts_ptr[8].unk82 = -128;
            G.Player.pSin_parts_ptr[8].unk76 = 8;
            G.Player.pSin_parts_ptr[8].Spd_x = 0;
            G.Player.pSin_parts_ptr[8].Spd_y = -100;
            G.Player.pSin_parts_ptr[8].Spd_z = 0;
            // reddens the player's first part (G.pEm is the player)
            parts = G.pEm->pSin_parts_ptr;
            parts->Free.Color.Color1 = 0x80;
            parts->Free.Color.Color2 = 0x20;
            parts->Be_flg |= 0x80;
        }
        if (G.Player.Move_cnt == 61)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em2b_pl_esp_ofs);
        }
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        Pl_move_vram_add(0, 10);
        Pl_move_vram_add(5, 50);
        Pl_move_vram_add(7, 50);
        *(ULONG*)&G.Player.Routine_0 = 7;
        break;
    case 3:
        kage = &G.Player.Kage;
        kage->Half_x += 8;
        kage->Half_z += 8;
        cnt = G.Player.unk09E;
        G.Player.unk09E = cnt - 1;
        if (cnt == 0)
        {
            G.Player.Routine_2 = 4;
        }
        break;
    case 4:
        break;
    }
}

static VOID Em2b_pldie01(VOID)
{
    PARTS_W* parts;     // the player's first part
    KAGE_WORK* kage;    // the player's shadow
    INT cnt;            // frames left, before this one is counted

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 0;
        G.Player.Move_no = G.Player.Routine_1 * 4 + 3;
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (G.Player.Move_cnt == 56)
        {
            Snd_se_walk(2, 0);
        }
        if (G.Player.Move_cnt == 40)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em2b_pl_esp_ofs);
            Snd_se_stad(0x4030001, (VECTOR*)&G.pEm->Pos_x);
            G.Player.pSin_parts_ptr[8].Be_flg ^= 0x1062;
            G.Player.pSin_parts_ptr[8].Timer1 = 20;
            G.Player.pSin_parts_ptr[8].unk82 = -128;
            G.Player.pSin_parts_ptr[8].unk76 = 8;
            G.Player.pSin_parts_ptr[8].Spd_x = 0;
            G.Player.pSin_parts_ptr[8].Spd_y = -100;
            G.Player.pSin_parts_ptr[8].Spd_z = 0;
            parts = G.pEm->pSin_parts_ptr;
            parts->Free.Color.Color1 = 0x80;
            parts->Free.Color.Color2 = 0x20;
            parts->Be_flg |= 0x80;
        }
        if (G.Player.Move_cnt == 41)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em2b_pl_esp_ofs);
        }
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        Pl_move_vram_add(0, 10);
        Pl_move_vram_add(5, 50);
        Pl_move_vram_add(7, 50);
        *(ULONG*)&G.Player.Routine_0 = 7;
        break;
    case 3:
        kage = &G.Player.Kage;
        kage->Half_x += 8;
        kage->Half_z += 8;
        cnt = G.Player.unk09E;
        G.Player.unk09E = cnt - 1;
        if (cnt == 0)
        {
            G.Player.Routine_2 = 4;
        }
        break;
    case 4:
        break;
    }
}
