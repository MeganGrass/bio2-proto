/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM29.C
 */

#define _EM29_C_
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
#include "EM29.H"
#include "DEF\FLAG.H"

// hit sizes of the character, {offset x, y, z, radius, half height, radius}. y points down and the
// offset equals the half height, so each cylinder stands on the work's position
static AT_SIZE Em29_at[4] =
{
    { 0, -1080, 0, 1100, 1080, 1100 },    // 0 //
    { 0, -1530, 0, 800, 1530, 800 },      // 1 //
    { 0, -1080, 0, 800, 1080, 800 },      // 2 //
    { 0, -1530, 0, 800, 1530, 800 }       // 3 //
};

// the hit size by At_no; Em29_mv09 and Em29_sce01 take the entry after it
static AT_SIZE* Em29_at_size_tbl[8] =
{
    &Em29_at[0],    // 0 //
    &Em29_at[1],    // 1 //
    &Em29_at[0],    // 2 //
    &Em29_at[1],    // 3 //
    &Em29_at[2],    // 4 //
    &Em29_at[3],    // 5 //
    &Em29_at[2],    // 6 //
    &Em29_at[3]     // 7 //
};

// offsets given to Esp_call; the damage and death routines take [Routine_2 & 1][0], the others [1][0].
// [0][1] and [1][1] are not used
static VECTOR Em29_esp_ofs[2][2] =
{
    { { 200, 1000, 0, 0 }, { -200, 900, 0, 0 } },    // 0 //
    { { 200, -800, 0, 0 }, { -200, -500, 0, 0 } }     // 1 //
};

// routines by Routine_0
static CODE_PTR Em29_routine_0[8] =
{
    &Em29_Init,        // 0 //
    &Em29_Move,        // 1 //
    &Em29_Damage,      // 2 //
    &Em29_Die,         // 3 //
    &Em29_Scenario,    // 4 //
    &Em29_Scenario,    // 5 //
    &Em29_routine6,    // 6 //
    &Em29_Dead         // 7 //
};

// Em29_Move: branch routines by Routine_1
static CODE_PTR Em29_br_tbl[16] =
{
    &Em29_mv00_br,    // 0 //
    &Em29_mv01_br,    // 1 //
    &Em29_mv02_br,    // 2 //
    &Em29_mv03_br,    // 3 //
    &Em29_mv04_br,    // 4 //
    &Em29_mv05_br,    // 5 //
    &Em29_mv06_br,    // 6 //
    &Em29_mv07_br,    // 7 //
    &Em29_mv08_br,    // 8 //
    &Em29_mv09_br,    // 9 //
    &Em29_mv0a_br,    // 10 //
    &Em29_mv0b_br,    // 11 //
    &Em29_mv0c_br,    // 12 //
    &Em29_mv0d_br,    // 13 //
    &Em29_mv0e_br,    // 14 //
    &Em29_mv0f_br     // 15 //
};

// Em29_Move: move routines by Routine_1
static CODE_PTR Em29_mv_tbl[16] =
{
    &Em29_mv00,    // 0 //
    &Em29_mv01,    // 1 //
    &Em29_mv02,    // 2 //
    &Em29_mv03,    // 3 //
    &Em29_mv04,    // 4 //
    &Em29_mv05,    // 5 //
    &Em29_mv06,    // 6 //
    &Em29_mv07,    // 7 //
    &Em29_mv08,    // 8 //
    &Em29_mv09,    // 9 //
    &Em29_mv0a,    // 10 //
    &Em29_mv0b,    // 11 //
    &Em29_mv0c,    // 12 //
    &Em29_mv0d,    // 13 //
    &Em29_mv0e,    // 14 //
    &Em29_mv0f     // 15 //
};

// not used
static UCHAR Em29_pl_blood_tbl[2][2] =
{
    { 5, 7 },
    { 4, 6 }
};

// Em29_mv05: motion frames of its hit test
static UCHAR Em29_mv05_hit_frame[4] =
{
    12,    // 0 //
    13,    // 1 //
    14,    // 2 //
    15     // 3 //
};

// Em29_mv06: motion frames of its hit test
static UCHAR Em29_mv06_hit_frame[6] =
{
    21,    // 0 //
    22,    // 1 //
    23,    // 2 //
    24,    // 3 //
    33,    // 4 //
    34     // 5 //
};

// Em29_mv08: motion frames of its grab test
static UCHAR Em29_mv08_hit_frame[3] = { 8, 9, 10 };

// Em29_mv0d_br: motion frames of its two frame tests. The attack test takes entries 1 and 2, the test
// for leaving the crawl all three
static UCHAR Em29_mv0d_br_frame[3] = { 24, 49, 0 };

// Em29_mv0e: motion frames of the hit test of part 6
static UCHAR Em29_mv0e_hit_frame0[6] =
{
    8,     // 0 //
    9,     // 1 //
    10,    // 2 //
    11,    // 3 //
    12,    // 4 //
    13     // 5 //
};

// Em29_mv0e: motion frames of the hit test of part 10
static UCHAR Em29_mv0e_hit_frame1[6] =
{
    43,    // 0 //
    44,    // 1 //
    45,    // 2 //
    46,    // 3 //
    47,    // 4 //
    48     // 5 //
};

// not used; 1 at the numbers whose entry of Em29_dm_tbl is Em29_dm00
static UCHAR Em29_unused_dm_flg[22] =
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

// Em29_Damage: damage routines by Routine_1 (the weapon of the hit; Blast_ck stores Blast_rtn)
static CODE_PTR Em29_dm_tbl[22] =
{
    &Em29_dm00,    // 0 //
    &Em29_dm00,    // 1 //
    &Em29_dm00,    // 2 //
    &Em29_dm00,    // 3 //
    &Em29_dm00,    // 4 //
    &Em29_dm00,    // 5 //
    &Em29_dm00,    // 6 //
    &Em29_dm01,    // 7 //
    &Em29_dm01,    // 8 //
    &Em29_dm02,    // 9 //
    &Em29_dm02,    // 10 //
    &Em29_dm02,    // 11 //
    &Em29_dm00,    // 12 //
    &Em29_dm01,    // 13 //
    &Em29_dm00,    // 14 //
    &Em29_dm02,    // 15 //
    &Em29_dm02,    // 16 //
    &Em29_dm02,    // 17 //
    &Em29_dm02,    // 18 //
    &Em29_dm00,    // 19 //
    &Em29_dm00,    // 20 //
    &Em29_dm01     // 21 //
};

// Em29_Die: death routines by Routine_1
static CODE_PTR Em29_die_tbl[22] =
{
    &Em29_die00,    // 0 //
    &Em29_die00,    // 1 //
    &Em29_die00,    // 2 //
    &Em29_die00,    // 3 //
    &Em29_die00,    // 4 //
    &Em29_die00,    // 5 //
    &Em29_die00,    // 6 //
    &Em29_die01,    // 7 //
    &Em29_die01,    // 8 //
    &Em29_die02,    // 9 //
    &Em29_die02,    // 10 //
    &Em29_die02,    // 11 //
    &Em29_die00,    // 12 //
    &Em29_die01,    // 13 //
    &Em29_die00,    // 14 //
    &Em29_die02,    // 15 //
    &Em29_die02,    // 16 //
    &Em29_die02,    // 17 //
    &Em29_die02,    // 18 //
    &Em29_die00,    // 19 //
    &Em29_die00,    // 20 //
    &Em29_die00     // 21 //
};

// Em29_Scenario: scripted routines by Routine_1
static CODE_PTR Em29_sce_tbl[4] =
{
    &Em29_sce00,    // 0 //
    &Em29_sce01,    // 1 //
    &Em29_sce02,    // 2 //
    &Em29_sce03     // 3 //
};

// Pldamege_Em29: player routines by the player's Routine_1
static CODE_PTR Pldamage_Em29_tbl[2] = { &Em29_pldm00, &Em29_pldm01 };

static VECTOR Em29_pl_esp_ofs = { 0, 0, 0, 0 };    // offset Em29_pldm00 and Em29_pldie00 give to Esp_call

// Pldie_Em29: player routines by the player's Routine_1
static CODE_PTR Pldie_Em29_tbl[2] = { &Em29_pldie00, &Em29_pldie00 };

static VOID Em29(VOID)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE) && !(G.pEm->Type & 0x20))
    {
        Em29_routine_0[G.pEm->Routine_0]();
        Oba_set_ofs(G.pEm);
        EM29_FREE(G.pEm)->Oba_hit = Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
        Oba_ck_em();
        EM29_FREE(G.pEm)->Sca_hit = Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
    }
    if (!(G.pEm->Type & 0x40))
    {
        // y points down, so Pos_y - Ground is minus the height: the higher the work, the smaller the size
        EM29_FREE(G.pEm)->Work0 = G.pEm->pAt_size->W + 100 + ((G.pEm->Pos_y - G.pEm->Ground) >> 3);
        if (EM29_FREE(G.pEm)->Work0 < 0)
        {
            EM29_FREE(G.pEm)->Work0 = 100;
        }
        G.pEm->Kage.unk04 = EM29_FREE(G.pEm)->Work0;
        G.pEm->Kage.unk06 = G.pEm->Kage.unk04 + 100;
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em29_Init(VOID)
{
    PARTS_W* parts;    // the character's body parts

    // the four routine numbers as one word, Routine_0 in the low byte: 1 is move 0, 0x101 move 1, and
    // below, 4 and 0x104 are scripted routines 0 and 1
    *(ULONG*)&G.pEm->Routine_0 = 1;
    if (G.pEm->Type & 1)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x101;
    }
    G.pEm->Move_no = 0;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    G.pEm->Damage_flg = 0;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 2;
    G.pEm->Timer0 = 0;
    G.pEm->unk09E = 0;
    G.pEm->unk09F = 0;
    EM29_FREE(G.pEm)->Atck_wait = 0;
    EM29_FREE(G.pEm)->Stuck_cnt = 0;
    EM29_FREE(G.pEm)->Jump_flg = 0;
    EM29_FREE(G.pEm)->unk11 = 1;
    EM29_FREE(G.pEm)->Dm_attack_flg = 0;
    if (G.pEm->Type & 2)
    {
        EM29_FREE(G.pEm)->Dm_attack_flg = 1;
    }
    EM29_FREE(G.pEm)->Dm_rise_flg = 1;
    if (G.pEm->Type & 4)
    {
        EM29_FREE(G.pEm)->Dm_rise_flg = 0;
    }
    EM29_FREE(G.pEm)->At_no = 0;
    if (G.pEm->Type & 8)
    {
        EM29_FREE(G.pEm)->At_no = 4;
    }
    if (G.pEm->Type == 0x40)
    {
        *(ULONG*)&G.pEm->Routine_0 = 4;
    }
    if (G.pEm->Type == 0x41)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x104;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    G.pEm->Life = Em_life_tbl[G.pEm->Id - 0x10][Rnd() & 0xF];
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->Be_flg |= 0x800;     // draw the model scaled by Size
    G.pEm->Size = 0x14CC;
    G.pEm->pAt_size = Em29_at_size_tbl[EM29_FREE(G.pEm)->At_no];
    Kage_work_set(0, 0, G.pEm->pAt_size->W + 100, G.pEm->pAt_size->W + 200, &G.pEm->Kage, 0x808080);
    // part 18 hangs on part 1, at a fixed offset and unrotated
    parts = G.pEm->pSin_parts_ptr;
    parts[18].pSuper = &parts[1].Workm;
    parts[18].pOya_parts = &parts[1];
    parts[18].M.t[0] = 102;
    parts[18].M.t[1] = -810;
    parts[18].M.t[2] = 0;
    parts[18].Cdir.vx = 0;
    parts[18].Cdir.vy = 0;
    parts[18].Cdir.vz = 0;
    RotMatrix(&parts[18].Cdir, &parts[18].M);
}

static VOID Em29_Move(VOID)
{
    EM29_FREE(G.pEm)->Work0 = Sight_ck_pl();
    // a result is 0 or 1; 2 means the sight check has not finished its cycle
    if (!((USHORT)EM29_FREE(G.pEm)->Work0 >> 1))
    {
        EM29_FREE(G.pEm)->Sight_flg &= ~EM29_SIGHT_SEE_PL;
        EM29_FREE(G.pEm)->Sight_flg |= EM29_FREE(G.pEm)->Work0 & EM29_SIGHT_SEE_PL;
    }
    EM29_FREE(G.pEm)->Pl_dist = SquareRoot0((G.Player.Pos_x - G.pEm->Pos_x) * (G.Player.Pos_x - G.pEm->Pos_x)
                                            + (G.Player.Pos_z - G.pEm->Pos_z) * (G.Player.Pos_z - G.pEm->Pos_z));
    Em29_br_tbl[G.pEm->Routine_1]();
    Em29_mv_tbl[G.pEm->Routine_1]();
    // Be_flg bits 29-31 are the weapon aims (down, level, up) that can hit the work
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->Be_flg |= 0x40000000;
    Em_atk_flg_set29(4000);
    if (EM29_FREE(G.pEm)->Jump_flg)
    {
        G.pEm->Be_flg &= 0x1FFFFFFF;
        Em_atk_flg_set31(5000);
    }
    if (EM29_FREE(G.pEm)->Atck_wait)
    {
        EM29_FREE(G.pEm)->Atck_wait--;
    }
    if (EM29_FREE(G.pEm)->Sca_hit)
    {
        EM29_FREE(G.pEm)->Stuck_cnt++;
    }
    else
    {
        EM29_FREE(G.pEm)->Stuck_cnt = 0;
    }
}

static VOID Em29_mv00_br(VOID)
{
    if (EM29_FREE(G.pEm)->Atck_wait == 0)
    {
        if (EM29_FREE(G.pEm)->Pl_dist < 5000 && (EM29_FREE(G.pEm)->Sight_flg & EM29_SIGHT_SEE_PL))
        {
            G.pEm->Routine_1 = 3;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        else if (EM29_FREE(G.pEm)->Pl_dist < 6000 && *(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON)
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        else if (EM29_FREE(G.pEm)->Pl_dist < 3000)
        {
            G.pEm->Routine_1 = 3;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 1;
        }
    }
}

static VOID Em29_mv00(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Timer0 = Rnd() + 59;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x16;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    if (G.pEm->Timer0-- == 0)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 1;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
}

static VOID Em29_mv01_br(VOID)
{
    if (EM29_FREE(G.pEm)->Pl_dist < 5000 && (EM29_FREE(G.pEm)->Sight_flg & EM29_SIGHT_SEE_PL))
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if (EM29_FREE(G.pEm)->Pl_dist < 6000 && *(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON)
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 1;
    }
    else if (EM29_FREE(G.pEm)->Pl_dist < 3000)
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 2;
    }
}

static VOID Em29_mv01(VOID)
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
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 2;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
}

static VOID Em29_mv02_br(VOID)
{
}

static VOID Em29_mv02(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        switch (G.pEm->Routine_3)
        {
        case 0:
            G.pEm->Move_no = 3;
            break;
        case 1:
            G.pEm->Move_no = 2;
            break;
        case 2:
            G.pEm->Move_no = 1;
            break;
        }
        // fall through
    case 1:
        if (G.pEm->Routine_3 == 0 && G.pEm->Move_cnt == 29)
        {
            Snd_se_enem(3);
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em29_Foot_set(0, 0);
        break;
    case 2:
        switch (G.pEm->Routine_3)
        {
        case 0:
            G.pEm->Routine_1 = 3;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            break;
        case 1:
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            break;
        case 2:
            G.pEm->Routine_1 = 3;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 1;
            break;
        }
        break;
    }
}

static VOID Em29_mv03_br(VOID)
{
    // bit 31 of Goto00_len_ck: the player is within the distance and within the angle of the heading
    // (4096 = one turn)
    if (!G.Player.Damage_flg && (Goto00_len_ck(3000, 0x180, (VECTOR*)&G.Player.Pos_x) & 0x80000000)
        && EM29_FREE(G.pEm)->Atck_wait == 0)
    {
        G.pEm->Routine_1 = 5;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if (!G.Player.Damage_flg)
    {
        if (EM29_FREE(G.pEm)->Pl_dist <= 6000 && (EM29_FREE(G.pEm)->Sight_flg & EM29_SIGHT_SEE_PL) && G.pEm->Routine_3)
        {
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        if (!G.Player.Damage_flg && EM29_FREE(G.pEm)->Pl_dist > 6000
            && (EM29_FREE(G.pEm)->Sight_flg & EM29_SIGHT_SEE_PL))
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
    }
}

static VOID Em29_mv03(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 4;
        if (G.pEm->Routine_3 == 0)
        {
            G.pEm->Move_no = 5;
            G.pEm->unk09E = (Rnd() & 0x1F) + 2;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    G.pEm->unk09E = (Rnd() & 0x1F) + 6;    // this frame's turn
    Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    // the work moves around a held foot, which changes part way through each motion. A sound plays at
    // motion frame 1 and at the change
    if (G.pEm->Routine_3 == 0)
    {
        if (G.pEm->Move_cnt >= 24)
        {
            Em29_Foot_set(0, 0);
        }
        else
        {
            Em29_Foot_set(0, 1);
        }
        if (G.pEm->Move_cnt == 1 || G.pEm->Move_cnt == 24)
        {
            Snd_se_enem(8);
        }
    }
    else
    {
        if (G.pEm->Move_cnt >= 41)
        {
            Em29_Foot_set(0, 0);
        }
        else
        {
            Em29_Foot_set(0, 1);
        }
        if (G.pEm->Move_cnt == 1 || G.pEm->Move_cnt == 41)
        {
            Snd_se_enem(8);
        }
    }
}

static VOID Em29_mv04_br(VOID)
{
    if (!G.Player.Damage_flg && (Goto00_len_ck(4000, 0xC0, (VECTOR*)&G.Player.Pos_x) & 0x80000000)
        && EM29_FREE(G.pEm)->Atck_wait == 0)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if ((EM29_FREE(G.pEm)->Sight_flg & EM29_SIGHT_SEE_PL) && !EM29_FREE(G.pEm)->Dm_attack_flg
             && !EM29_FREE(G.pEm)->Sca_hit && EM29_FREE(G.pEm)->Pl_dist > 6000
             && !Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x20)
             && (*(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON || (Rnd() & 1))
             && !Cdir_ck((ENEMY_WORK*)&G.Player))
    {
        G.pEm->Routine_1 = 7;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
}

static VOID Em29_mv04(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 6;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    G.pEm->Spd_x = (Rnd() & 0x1F) + 180;
    G.pEm->unk09E = (Rnd() & 0x1F) + 0x40;
    if (EM29_FREE(G.pEm)->Pl_dist < 2000)
    {
        G.pEm->unk09E += 24;
    }
    Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (G.pEm->Move_cnt % 13 == 1)
    {
        Snd_se_enem(8);
    }
    Add_speedXZ(0);
}

static VOID Em29_mv05_br(VOID)
{
}

static VOID Em29_mv05(VOID)
{
    VECTOR ofs;        // offset of the hit test from the part
    PARTS_W* parts;    // the character's body parts
    USHORT i;          // frame table index
    USHORT hit;        // 1 at a frame of the hit test

    hit = 0;
    i = 4;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x12;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em29_Foot_set(0, 0);
        parts = G.pEm->pSin_parts_ptr;
        ofs = *(VECTOR*)GsIDMATRIX.t;   // the identity matrix's translation: a zero vector
        ofs.vx = 100;
        if (G.pEm->Move_cnt == 11)
        {
            Snd_se_enem(9);
        }
        if (!G.Player.Damage_flg)
        {
            EM29_FREE(G.pEm)->Work1 = L_box_ckXZM(&parts[9].Workm, &ofs, 1000, (VECTOR*)&G.Player.Pos_x);
            while (i--)
            {
                if (G.pEm->Move_cnt == Em29_mv05_hit_frame[i])
                {
                    hit = 1;
                }
            }
            if (hit && EM29_FREE(G.pEm)->Work1)
            {
                G.Player.Life -= 5;
                EM29_FREE(G.pEm)->Atck_wait = 45;
                Snd_se_enem(5);
                // damage routine 2 or 3: knocked back, or forward when he faces the way the character does
                G.Player.Routine_0 = 2;
                G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
                G.Player.Routine_2 = 0;
                if (G.Player.Life < 0)
                {
                    G.Player.Routine_0 = 3;
                    G.Player.Routine_1 = 0;
                }
                G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
            }
        }
        break;
    case 2:
        if (EM29_FREE(G.pEm)->Atck_wait == 0)
        {
            EM29_FREE(G.pEm)->Atck_wait = 20;
        }
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        break;
    }
}

static VOID Em29_mv06_br(VOID)
{
}

static VOID Em29_mv06(VOID)
{
    VECTOR ofs;        // offset of the hit tests from the parts
    PARTS_W* parts;    // the character's body parts
    USHORT i;          // frame table index
    USHORT hit;        // 1 at a frame of the hit test

    hit = 0;
    i = 6;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x13;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt < 6)
        {
            Em29_Foot_set2(0, 0);
        }
        else if (G.pEm->Move_cnt >= 21)
        {
            Em29_Foot_set(0, 0);
        }
        else
        {
            Em29_Foot_set(0, 1);
        }
        if (G.pEm->Move_cnt == 20)
        {
            Snd_se_enem(9);
        }
        if (!G.Player.Damage_flg)
        {
            parts = G.pEm->pSin_parts_ptr;
            ofs = *(VECTOR*)GsIDMATRIX.t;
            EM29_FREE(G.pEm)->Work0 = L_box_ckXZM(&parts[6].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
            EM29_FREE(G.pEm)->Work1 = L_box_ckXZM(&parts[10].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
            while (i--)
            {
                if (G.pEm->Move_cnt == Em29_mv06_hit_frame[i])
                {
                    hit = 1;
                }
            }
            if (hit && (EM29_FREE(G.pEm)->Work0 || EM29_FREE(G.pEm)->Work1))
            {
                G.Player.Life -= 10;
                EM29_FREE(G.pEm)->Atck_wait = 45;
                Snd_se_enem(4);
                // damage routine 4 or 5: thrown back, or pushed forward when he faces the way the character does
                G.Player.Routine_0 = 2;
                G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 4;
                G.Player.Routine_2 = 0;
                if (G.Player.Life < 0)
                {
                    G.Player.Routine_0 = 3;
                    G.Player.Routine_1 = 0;
                }
                G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
            }
        }
        break;
    case 2:
        if (!G.Player.Damage_flg && (Goto00_len_ck(4000, 0x180, (VECTOR*)&G.Player.Pos_x) & 0x80000000))
        {
            if (EM29_FREE(G.pEm)->Atck_wait)
            {
                G.pEm->Routine_1 = 3;
            }
            else
            {
                G.pEm->Routine_1 = 5;
            }
        }
        else
        {
            if (EM29_FREE(G.pEm)->Atck_wait == 0)
            {
                EM29_FREE(G.pEm)->Atck_wait = 20;
            }
            G.pEm->Routine_1 = 3;
        }
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        break;
    }
}

static VOID Em29_mv07_br(VOID)
{
}

static VOID Em29_mv07(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    VECTOR unused;     // not used

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x14;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = (Rnd() & 0x1F) + 180;
        G.pEm->Timer0 = 0;
        // fall through
    case 1:
        // on the ground until motion frame 10
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 10)
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Spd_x = (Rnd() & 0x1F) + 200;
            EM29_FREE(G.pEm)->Jump_flg = 1;
            G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        }
        Add_speedXZ(0);
        break;
    case 2:
        // in the air: a further hit
        if (G.pEm->Damage_flg & DAMAGE_FLG_REHIT)
        {
            if (G.pEm->Damage_flg & DAMAGE_FLG_HEAVY)
            {
                G.pEm->Timer0 = 0;
                G.pEm->Routine_0 = 2;
                G.pEm->Routine_1 = 9;
                G.pEm->Routine_2 = 3;
                G.pEm->Routine_3 = 0;
                break;
            }
            G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
            esp_ofs = Em29_esp_ofs[1][0];
            Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        EM29_FREE(G.pEm)->Work0 = 600;
        // each frame the work rises by Work0 - 60 * Timer0, so the path is a parabola; Jump_move
        // returns non-zero once it is back below Ground
        if (Jump_move(G.pEm->Spd_x, EM29_FREE(G.pEm)->Work0, -60, G.pEm->Ground))
        {
            G.pEm->Routine_2 = 3;
            G.pEm->Spd_x = 100;
            Snd_se_enem(1);
            EM29_FREE(G.pEm)->Jump_flg = 0;
            G.pEm->Damage_flg = 0;
        }
        else if (G.pEm->Move_cnt == 19 && G.Player.Life < 50 && !G.Player.Damage_flg
                 && (Goto00_len_ck(5000, 0xC0, (VECTOR*)&G.Player.Pos_x) & 0x80000000)
                 && EM29_FREE(G.pEm)->Atck_wait == 0)
        {
            G.pEm->Routine_1 = 8;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            Snd_se_enem(6);
        }
        break;
    case 3:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        else
        {
            Add_speedXZ(0);
        }
        break;
    }
}

static VOID Em29_mv08_br(VOID)
{
}

static VOID Em29_mv08(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    VECTOR ofs;        // offset of the grab tests from the parts
    VECTOR unused;     // not used
    PARTS_W* parts;    // the character's body parts
    USHORT i;          // frame table index
    USHORT hit;        // 1 at a frame of the grab test

    hit = 0;
    i = 3;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x15;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        EM29_FREE(G.pEm)->Jump_flg = 1;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        // fall through
    case 1:
        if (G.pEm->Damage_flg & DAMAGE_FLG_REHIT)
        {
            if (G.pEm->Damage_flg & DAMAGE_FLG_HEAVY)
            {
                G.pEm->Timer0 = 0;
                G.pEm->Routine_0 = 3;
                G.pEm->Routine_1 = 9;
                G.pEm->Routine_2 = 3;
                G.pEm->Routine_3 = 0;
                break;
            }
            G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
            esp_ofs = Em29_esp_ofs[1][0];
            parts = G.pEm->pSin_parts_ptr;
            Esp_call(0x2000, G.pEm->Cdir_y, &parts->Workm, &esp_ofs);
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // the same arc as in move 7: Spd_x and Timer0 are not reset
        EM29_FREE(G.pEm)->Work0 = 600;
        if (Jump_move(G.pEm->Spd_x, EM29_FREE(G.pEm)->Work0, -60, G.pEm->Ground))
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Spd_x = 100;
            Snd_se_enem(1);
            EM29_FREE(G.pEm)->Jump_flg = 0;
            G.pEm->nFloor = 0;
            G.pEm->Damage_flg = 0;
        }
        else
        {
            if (G.pEm->Move_cnt == 7)
            {
                Snd_se_enem(9);
            }
            if (!G.Player.Damage_flg)
            {
                parts = G.pEm->pSin_parts_ptr;
                ofs = *(VECTOR*)GsIDMATRIX.t;
                EM29_FREE(G.pEm)->Work0 = L_box_ckXZM(&parts[6].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
                EM29_FREE(G.pEm)->Work1 = L_box_ckXZM(&parts[10].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
                while (i--)
                {
                    if (G.pEm->Move_cnt == Em29_mv08_hit_frame[i])
                    {
                        hit = 1;
                    }
                }
                if (hit && (EM29_FREE(G.pEm)->Work0 || EM29_FREE(G.pEm)->Work1))
                {
                    G.Player.Life -= 500;
                    EM29_FREE(G.pEm)->Atck_wait = 300;
                    Snd_se_enem(0);
                    *(ULONG*)&G.Player.Routine_0 = 6;
                    G.Player.pEnemy_ptr = G.pEm;
                    G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
                    G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
                    G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
                    Pl_move_vram_add(0, 50);
                }
            }
        }
        break;
    case 2:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            if (G.Player.Life < 0)
            {
                G.pEm->Routine_1 = 2;
                G.pEm->Routine_2 = 1;
                G.pEm->Routine_3 = 0;
                G.pEm->Move_cnt = 29;
                G.pEm->Hokan_flg = 7;
                G.pEm->Move_no = 3;
            }
        }
        else
        {
            Add_speedXZ(0);
        }
        break;
    }
}

static VOID Em29_mv09_br(VOID)
{
    EM29_AIR_HIT_BR(G.pEm->Routine_2 >= 2);
}

static VOID Em29_mv09(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 12;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 16)  // take off; further hits are answered from here on
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Spd_x = 0;
            EM29_FREE(G.pEm)->Jump_flg = 1;
            G.pEm->pAt_size = Em29_at_size_tbl[EM29_FREE(G.pEm)->At_no + 1];
            G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
        }
        break;
    case 2:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Jump_move(G.pEm->Spd_x, 400, -20, G.pEm->Ground);
        if (G.pEm->Pos_y < G.pEm->Ground - 2700)    // stop 2700 up; Jump_flg stays set
        {
            G.pEm->Pos_y = G.pEm->Ground - 2700;
            G.pEm->Routine_2 = 3;
            G.pEm->Spd_x = 0;
        }
        break;
    case 3:
        G.pEm->Routine_2 = 4;
        G.pEm->Move_no = 12;
        G.pEm->Move_cnt = 28;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        // fall through
    case 4:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_1 = 12;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        break;
    }
}

static VOID Em29_mv0a_br(VOID)
{
    EM29_AIR_HIT_BR(G.pEm->Routine_2 < 3);
}

static VOID Em29_mv0a(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 13;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 20)
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Spd_x = 0;
        }
        break;
    case 2:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 24)  // hold frame 23 until the landing
        {
            G.pEm->Move_cnt = 23;
        }
        // no upward speed: a fall that gains 70 a frame
        if (Jump_move(G.pEm->Spd_x, 0, -70, G.pEm->Ground))
        {
            G.pEm->Routine_2 = 3;
            G.pEm->Spd_x = 0;
        }
        break;
    case 3:
        G.pEm->Routine_2 = 4;
        G.pEm->Move_no = 13;
        G.pEm->Move_cnt = 24;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        Snd_se_enem(1);
        EM29_FREE(G.pEm)->Jump_flg = 0;
        G.pEm->pAt_size = Em29_at_size_tbl[EM29_FREE(G.pEm)->At_no];
        G.pEm->Damage_flg = 0;
        // fall through
    case 4:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        break;
    }
}

static VOID Em29_mv0b_br(VOID)
{
    EM29_AIR_HIT_BR(1);
}

static VOID Em29_mv0b(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 27;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = 120;
    }
    // Work1 is the turn made; it stays 1 outside the turning frames, and 0 means the player is faced
    EM29_FREE(G.pEm)->Work1 = 1;
    EM29_FREE(G.pEm)->Work0 = G.pEm->Move_cnt;
    if (IN_RANGE((USHORT)EM29_FREE(G.pEm)->Work0, 1, 7)
        || IN_RANGE((USHORT)EM29_FREE(G.pEm)->Work0, 17, 20))
    {
        G.pEm->unk09E = (Rnd() & 0x1F) + 80;
        EM29_FREE(G.pEm)->Work1 = Goto00_ck((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
        G.pEm->Cdir_y += EM29_FREE(G.pEm)->Work1;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (EM29_FREE(G.pEm)->Work1 == 0)
    {
        G.pEm->Routine_1 = 12;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        if (!(EM29_FREE(G.pEm)->Sight_flg & EM29_SIGHT_SEE_PL) || EM29_FREE(G.pEm)->Pl_dist > 5000)
        {
            G.pEm->Routine_1 = 10;
        }
    }
}

static VOID Em29_mv0c_br(VOID)
{
    EM29_AIR_HIT_BR(1);
}

static VOID Em29_mv0c(VOID)
{
    // steps 0-1: motion 15 into the crawl. Em29_mv0d_br enters at 2 (steps 2-4: the rest of motion 15) or
    // at 5 (steps 5-7: motion 25); steps 4 and 7 start move 11
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 15;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em29_Foot_set2(0, 0);
        if (G.pEm->Move_cnt == 50)
        {
            G.pEm->Routine_1 = 13;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 15;
        G.pEm->Move_cnt = 50;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em29_Foot_set2(0, 1);
        break;
    case 5:
        G.pEm->Routine_2 = 6;
        G.pEm->Move_no = 25;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        // fall through
    case 6:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em29_Foot_set2(0, 0);
        break;
    case 4:
    case 7:
        G.pEm->Routine_1 = 11;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        break;
    }
}

static VOID Em29_mv0d_br(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    VECTOR unused;     // not used
    UCHAR i;           // frame table index of the attack test
    UCHAR j;           // frame table index of the second test
    UCHAR atck;        // 1 at a frame of the attack test
    UCHAR lost;        // 1 at a frame of the second test

    atck = 0;
    i = 2;
    lost = 0;
    j = 3;
    // as EM29_AIR_HIT_BR, but a heavy hit also ends this routine
    if (G.pEm->Damage_flg & DAMAGE_FLG_REHIT)
    {
        if (G.pEm->Damage_flg & DAMAGE_FLG_HEAVY)
        {
            G.pEm->Timer0 = 0;
            G.pEm->Routine_0 = 2;
            G.pEm->Routine_1 = 9;
            G.pEm->Routine_2 = 3;
            G.pEm->Routine_3 = 0;
            return;
        }
        G.pEm->Damage_flg &= ~DAMAGE_FLG_REHIT;
        esp_ofs = Em29_esp_ofs[1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
    }
    // the grab of move 15, tested on every frame of the crawl
    if (!G.Player.Damage_flg && EM29_FREE(G.pEm)->Pl_dist < 2000 && Cdir_ck((ENEMY_WORK*)&G.Player)
        && EM29_FREE(G.pEm)->Atck_wait == 0)
    {
        G.pEm->Routine_1 = 15;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        return;
    }
    // the attack test: frames 49 and 0 (entries 1 and 2)
    while (i--)
    {
        if (G.pEm->Move_cnt == Em29_mv0d_br_frame[i + 1])
        {
            atck = 1;
        }
    }
    if (atck && !G.Player.Damage_flg && (Goto00_len_ck(5000, 0x180, (VECTOR*)&G.Player.Pos_x) & 0x80000000)
        && EM29_FREE(G.pEm)->Atck_wait == 0)
    {
        G.pEm->Routine_1 = 14;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        return;
    }
    while (j--)
    {
        if (G.pEm->Move_cnt == Em29_mv0d_br_frame[j])
        {
            lost = 1;
        }
    }
    if (lost && EM29_FREE(G.pEm)->Pl_dist > 4000 && !(EM29_FREE(G.pEm)->Sight_flg & EM29_SIGHT_SEE_PL))
    {
        // back into move 12, at the step that matches the part of the crawl cycle reached
        G.pEm->Routine_1 = 12;
        G.pEm->Routine_2 = 2;
        if (IN_RANGE(G.pEm->Move_cnt, 1, 25))
        {
            G.pEm->Routine_2 = 5;
        }
        G.pEm->Routine_3 = 0;
    }
}

static VOID Em29_mv0d(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 24;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    EM29_FREE(G.pEm)->Work0 = G.pEm->Move_cnt;
    if (IN_RANGE((USHORT)EM29_FREE(G.pEm)->Work0, 5, 12)
        || IN_RANGE((USHORT)EM29_FREE(G.pEm)->Work0, 33, 37))
    {
        G.pEm->Spd_x = (Rnd() & 0x3F) + 80;
        G.pEm->unk09E = (Rnd() & 0x30) + 48;
        if (EM29_FREE(G.pEm)->Pl_dist < 2000)
        {
            G.pEm->unk09E += 24;
        }
        Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    // the crawl: the work is moved around the held foot, which changes at frame 25
    if (G.pEm->Move_cnt >= 25)
    {
        Em29_Foot_set2(0, 0);
    }
    else
    {
        Em29_Foot_set2(0, 1);
    }
}

static VOID Em29_mv0e_br(VOID)
{
    EM29_AIR_HIT_BR(1);
}

static VOID Em29_mv0e(VOID)
{
    VECTOR ofs;        // offset of the hit tests from the parts
    PARTS_W* parts;    // the character's body parts
    UCHAR i;           // frame table index of part 6
    UCHAR j;           // frame table index of part 10
    UCHAR hit0;        // 1 when the test of part 6 hit
    UCHAR hit1;        // 1 when the test of part 10 hit

    hit0 = 0;
    i = 6;
    hit1 = 0;
    j = 6;
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 26;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = 0;
        Snd_se_enem(9);
        // fall through
    case 1:
        G.pEm->Spd_x = (Rnd() & 0x3F) + 100;
        G.pEm->unk09E = (Rnd() & 0x10) + 0x40;
        EM29_FREE(G.pEm)->Work0 = G.pEm->Move_cnt;
        if (IN_RANGE((USHORT)EM29_FREE(G.pEm)->Work0, 5, 17)
            || IN_RANGE((USHORT)EM29_FREE(G.pEm)->Work0, 40, 52))
        {
            Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt >= 40)
        {
            Em29_Foot_set2(0, 0);
        }
        else
        {
            Em29_Foot_set2(0, 1);
        }
        if (G.pEm->Move_cnt == 40)
        {
            Snd_se_enem(9);
        }
        if (!G.Player.Damage_flg)
        {
            parts = G.pEm->pSin_parts_ptr;
            ofs = *(VECTOR*)GsIDMATRIX.t;
            while (i--)
            {
                if (G.pEm->Move_cnt == Em29_mv0e_hit_frame0[i])
                {
                    EM29_FREE(G.pEm)->Work0 = L_box_ckXZM(&parts[6].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
                    if (EM29_FREE(G.pEm)->Work0)
                    {
                        hit0 = 1;
                    }
                }
            }
            while (j--)
            {
                if (G.pEm->Move_cnt == Em29_mv0e_hit_frame1[j])
                {
                    EM29_FREE(G.pEm)->Work1 = L_box_ckXZM(&parts[10].Workm, &ofs, 800, (VECTOR*)&G.Player.Pos_x);
                    if (EM29_FREE(G.pEm)->Work1)
                    {
                        hit1 = 1;
                    }
                }
            }
            if (hit0 || hit1)
            {
                G.Player.Life -= 10;
                EM29_FREE(G.pEm)->Atck_wait = 45;
                Snd_se_enem(5);
                G.Player.Routine_0 = 2;
                G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
                G.Player.Routine_2 = 0;
                if (G.Player.Life < 0)
                {
                    G.Player.Routine_0 = 3;
                    G.Player.Routine_1 = 0;
                }
                G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
            }
        }
        break;
    case 2:
        G.pEm->Routine_1 = 13;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        break;
    }
}

static VOID Em29_mv0f_br(VOID)
{
}

static VOID Em29_mv0f(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        // the catch. Both works get Be_flg bit 12, so that they do not push each other (Oba_ck_hit)
        G.pEm->Pos_y = G.pEm->Ground + 400;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 28;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        G.Player.pEnemy_ptr = G.pEm;
        G.pEm->Base_pos_x = G.Player.Pos_x;
        G.pEm->Base_pos_z = G.Player.Pos_z;
        G.Player.Base_pos_x = G.Player.Pos_x;
        G.Player.Base_pos_z = G.Player.Pos_z;
        G.pEm->Be_flg |= 0x1000;
        G.Player.Be_flg |= 0x1000;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        *(ULONG*)&G.Player.Routine_0 = 5;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Cdir_y = G.Player.Cdir_y;
        Snd_se_enem(6);
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Move_no = 29;
        G.pEm->Routine_2 = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Timer0 = 100;
        G.pEm->unk09E = 50;
        // fall through
    case 3:
        if (G.pEm->Move_cnt == 0)
        {
            Snd_se_enem(10);
        }
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Timer0 -= Gacha_ch() * 100 + 1;     // a new press ends the hold at once
        if (G.pEm->Timer0 < 0)
        {
            G.pEm->Routine_2 = 4;
            G.Player.Routine_2 = 4;     // release: Em29_pldm00 goes on
        }
        break;
    case 4:
        G.pEm->Move_no = 30;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        // fall through
    case 5:
        if (G.pEm->Move_cnt == 29)
        {
            Snd_se_enem(5);
        }
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        G.pEm->Pos_y = G.pEm->Ground;
        G.pEm->Routine_2 = 7;
        G.pEm->Move_cnt = 29;
        G.pEm->Hokan_flg = 0;
        G.pEm->Move_no = 3;
        Snd_se_enem(3);
        G.pEm->Be_flg &= ~0x1000;
        EM29_FREE(G.pEm)->Jump_flg = 0;
        G.pEm->pAt_size = Em29_at_size_tbl[EM29_FREE(G.pEm)->At_no];
        G.pEm->Damage_flg = 0;
        // fall through
    case 7:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 49)
        {
            G.pEm->Routine_2 = 8;
        }
        break;
    case 8:
        EM29_FREE(G.pEm)->Atck_wait = 60;
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 1;
        G.pEm->Routine_3 = 0;
        G.pEm->Move_cnt = 29;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_no = 3;
        break;
    }
}

static VOID Em29_Damage(VOID)
{
    // the fall of a character hit off the ground. Jump_move counts Timer0, which Em29_dm02 reads
    if (EM29_FREE(G.pEm)->Jump_flg)
    {
        if (Jump_move(0, 0, -50, G.pEm->Ground))
        {
            EM29_FREE(G.pEm)->Jump_flg = 0;
            G.pEm->pAt_size = Em29_at_size_tbl[EM29_FREE(G.pEm)->At_no];
            Snd_se_enem(1);
        }
    }
    Em29_dm_tbl[G.pEm->Routine_1]();
}

static VOID Em29_dm00(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        // REHIT on top of BUSY, which a weapon or blast hit has set: with both, weapons and blasts pass
        // over the character. The damage and death routines all set REHIT here
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        esp_ofs = Em29_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(2);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Damage_flg = 0;
        G.pEm->Routine_0 = 1;
        G.pEm->Routine_1 = 7;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        if (EM29_FREE(G.pEm)->Dm_attack_flg)
        {
            G.pEm->Routine_1 = 5;
        }
        if (EM29_FREE(G.pEm)->Dm_rise_flg)
        {
            G.pEm->Routine_1 = 9;
        }
        break;
    }
}

static VOID Em29_dm01(VOID)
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
        esp_ofs = Em29_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(2);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_no == 8)
        {
            Em29_Foot_set(0, 0);
        }
        else
        {
            Em29_Foot_set(0, 1);
        }
        break;
    case 2:
        G.pEm->Damage_flg = 0;
        G.pEm->Routine_0 = 1;
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        if (G.pEm->Life < 50)
        {
            G.pEm->Routine_1 = 7;
            if (EM29_FREE(G.pEm)->Dm_attack_flg)
            {
                G.pEm->Routine_1 = 5;
            }
            if (EM29_FREE(G.pEm)->Dm_rise_flg)
            {
                G.pEm->Routine_1 = 9;
            }
        }
        break;
    }
}

static VOID Em29_dm02(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 10;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 11;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = (Rnd() & 0x1F) + 80;
        G.pEm->Timer0 = 0;
        esp_ofs = Em29_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(2);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // slide backward (0x800 = half a turn). This replaces the random Spd_x set above. From behind,
        // the second step cancels the first, apart from rounding
        G.pEm->Spd_x = 80 - G.pEm->Timer0 * 4;
        Add_speedXZ(0x800);
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            Add_speedXZ(0);
        }
        break;
    case 2:
        G.pEm->Routine_3 = 3;
        G.pEm->Move_no = 16;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 17;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 3:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.pEm->Damage_flg = 0;
        G.pEm->Routine_0 = 1;
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        break;
    }
}

static VOID Em29_Die(VOID)
{
    if (EM29_FREE(G.pEm)->Jump_flg)
    {
        if (Jump_move(0, 0, -50, G.pEm->Ground))
        {
            EM29_FREE(G.pEm)->Jump_flg = 0;
            G.pEm->pAt_size = Em29_at_size_tbl[EM29_FREE(G.pEm)->At_no];
            Snd_se_enem(1);
        }
    }
    Em29_die_tbl[G.pEm->Routine_1]();
}

static VOID Em29_die00(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 14;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        esp_ofs = Em29_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(7);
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
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Em29_Foot_set(0, 0);
        if (G.pEm->Move_cnt == 61)
        {
            Snd_se_enem(1);
        }
        break;
    case 2:
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, 0);
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em29_die01(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 10;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 11;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        esp_ofs = Em29_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(7);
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
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 19)
        {
            Snd_se_enem(1);
        }
        break;
    case 2:
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[3].Workm, 0);
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em29_die02(VOID)
{
    VECTOR esp_ofs;    // offset of the effect
    SVECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 10;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 11;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = (Rnd() & 0x1F) + 80;
        G.pEm->Timer0 = 0;
        esp_ofs = Em29_esp_ofs[G.pEm->Routine_2 & 1][0];
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &esp_ofs);
        Snd_se_enem(7);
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
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Spd_x = 80 - G.pEm->Timer0 * 4;
        Add_speedXZ(0x800);
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            Add_speedXZ(0);
        }
        break;
    case 2:
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[3].Workm, 0);
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em29_Scenario(VOID)
{
    Em29_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em29_sce00(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 31;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Type &= ~0x40;
        G.pEm->Routine_0 = 1;
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 1;
        G.pEm->Routine_3 = 0;
        G.pEm->Move_cnt = 29;
        G.pEm->Hokan_flg = 0;
        G.pEm->Move_no = 3;
        break;
    }
}

static VOID Em29_sce01(VOID)
{
    // off the ground as after Em29_mv09, except that REHIT is set here; then into Em29_mv0a at its fall
    G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
    G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
    EM29_FREE(G.pEm)->Jump_flg = 1;
    G.pEm->pAt_size = Em29_at_size_tbl[EM29_FREE(G.pEm)->At_no + 1];
    G.pEm->Type &= ~0x40;
    G.pEm->Routine_0 = 1;
    G.pEm->Routine_1 = 10;
    G.pEm->Routine_2 = 2;
    G.pEm->Routine_3 = 0;
    // pose frame 19 of motion 13 once, and leave the counter at 20
    G.pEm->Move_no = 13;
    G.pEm->Move_cnt = 19;
    G.pEm->Hokan_flg = 0;
    G.pEm->Spd_x = 0;
    G.pEm->Timer0 = 0;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    G.pEm->Move_cnt = 20;
    G.pEm->Hokan_flg = 0;
}

static VOID Em29_sce02(VOID)
{
}

static VOID Em29_sce03(VOID)
{
}

static VOID Em29_Dead(VOID)
{
    KAGE_WORK* kage;    // the shadow
    UCHAR count;        // the down counter before this step

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->unk09E = 90;     // counts the frames of the growing pool
        G.pEm->Routine_3 = 1;
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        // fall through
    case 1:
        kage = &G.pEm->Kage;
        // the colour of each shadow quad, keeping the code byte above it
        KAGE_RGB(kage->Prim[0]) = (KAGE_RGB(kage->Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(kage->Prim[1]) = (KAGE_RGB(kage->Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        kage->Half_x += 8;
        kage->Half_z += 8;
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        break;
    }
}

static VOID Em29_Foot_set(ULONG Mode, ULONG Foot_no)
{
    PARTS_W* parts;    // the character's body parts, then the last part of the foot
    MATRIX mat;        // matrix of the foot in the current pose

    // compose the foot's matrix down its chain from the new pose. Its Workm still holds where it was
    // drawn last, so moving the work back by the difference keeps the foot where it was
    parts = G.pEm->pSin_parts_ptr;
    CompM((MATRIX*)G.pEm->M, &parts->M, &mat);
    parts += Foot_no * 3 + 14;
    CompM(&mat, &parts[-2].M, &mat);
    CompM(&mat, &parts[-1].M, &mat);
    CompM(&mat, &parts->M, &mat);
    G.pEm->Pos_x -= mat.t[0] - parts->Workm.t[0];
    G.pEm->Pos_z -= mat.t[2] - parts->Workm.t[2];
}

static VOID Em29_Foot_set2(ULONG Mode, ULONG Foot_no)
{
    PARTS_W* parts;    // the character's body parts, then the last part of the foot
    MATRIX mat;        // matrix of the foot in the current pose

    parts = G.pEm->pSin_parts_ptr;
    CompM((MATRIX*)G.pEm->M, &parts->M, &mat);
    CompM(&mat, &parts[1].M, &mat);
    parts += Foot_no * 4 + 6;
    CompM(&mat, &parts[-2].M, &mat);
    CompM(&mat, &parts[-1].M, &mat);
    CompM(&mat, &parts->M, &mat);
    G.pEm->Pos_x -= mat.t[0] - parts->Workm.t[0];
    G.pEm->Pos_z -= mat.t[2] - parts->Workm.t[2];
}

static VOID Pldamege_Em29(VOID)
{
    Pldamage_Em29_tbl[G.Player.Routine_1]();
}

static VOID Em29_pldm00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 1;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        Snd_se_stad(0x4000001, (VECTOR*)&G.pEm->Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        // motion 2 repeats until Em29_mv0f puts the player in step 4
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 2;
        G.Player.Move_cnt = 0;
        // fall through
    case 3:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.Player.Routine_2 = 5;
        G.Player.Move_no = 3;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        Esp_call(0x1500, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em29_pl_esp_ofs);
        break;
    case 5:
        if (G.Player.Move_cnt == 29)
        {
            Snd_se_stad(0x4000001, (VECTOR*)&G.pEm->Pos_x);
        }
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            G.Player.Routine_2 = 6;
            G.Player.Be_flg &= ~0x1000;
        }
        break;
    case 6:
        G.Player.Routine_2 = 7;
        G.Player.Move_no = 16;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 0;
        // fall through
    case 7:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
        break;
    case 8:
        G.Player.Routine_2 = 9;
        G.Player.Move_no = 11;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        // fall through
    case 9:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x200);
        break;
    case 10:
        *(ULONG*)&G.Player.Routine_0 = 1;
        G.Player.Damage_flg = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
}

static VOID Em29_pldm01(VOID)
{
}

static VOID Pldie_Em29(VOID)
{
    Pldie_Em29_tbl[G.Player.Routine_1]();
}

static VOID Em29_pldie00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 7;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em29_pl_esp_ofs);
        Snd_se_stad(0x4030001, (VECTOR*)&G.pEm->Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        if (G.Player.Move_cnt == 60)
        {
            Snd_se_walk(2, 0);
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em29_pl_esp_ofs);
        }
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        Pl_move_vram_add(0, 10);
        Pl_move_vram_add(5, 50);
        Pl_move_vram_add(7, 50);
        *(ULONG*)&G.Player.Routine_0 = 7;
        break;
    }
}

static VOID Em29_routine6(VOID)
{
}
