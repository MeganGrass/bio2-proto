/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM1A.C
 */

#define _EM1A_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "OBA.H"
#include "SCA.H"
#include "ESP.H"
#include "PL_WEP.H"
#include "MD_SUB.H"
#include "EM1A.H"
#include "DEF\FLAG.H"

static AT_SIZE Em1a_at = { 0, -1440, 0, 300, 1440, 300 };       // the hit size in use: radius 300, half height 1440
static AT_SIZE Em1a_down_at = { 0, -180, 0, 300, 180, 300 };    // a low hit size; not used

// the hit sizes; only the first is used, which Em1a_Init gives to pAt_size
static AT_SIZE* Em1a_at_size_tbl[2] = { &Em1a_at, &Em1a_down_at };

// routines by Routine_0
static CODE_PTR Em1a_routine_0[8] =
{
    &Em1a_Init,        // 0 //
    &Em1a_Move,        // 1 //
    &Em1a_Damage,      // 2 //
    &Em1a_Die,         // 3 //
    &Em1a_Scenario,    // 4 //
    0,                 // 5 //
    0,                 // 6 //
    &Em1a_Dead         // 7 //
};

// move types by the work's Type & 0xF; the index is not checked
static CODE_PTR Em1a_move_tbl[3] = { &Em1a_Move_type00, &Em1a_Move_type01, &Em1a_Move_type01 };

// Em1a_Move_type00 and Em1a_Move_type01: branch routines by Routine_1. The moves are 0 standing,
// 1 and 2 stepping forward and backward, 3 stretching, 4 falling down, 5 lying and 6 getting up
static CODE_PTR Em1a_br_tbl00[7] =
{
    &Em1a_mv00_br,    // 0 //
    &Em1a_mv01_br,    // 1 //
    &Em1a_mv02_br,    // 2 //
    &Em1a_mv03_br,    // 3 //
    &Em1a_mv04_br,    // 4 //
    &Em1a_mv05_br,    // 5 //
    &Em1a_mv04_br     // 6 //
};

// Em1a_Move_type00 and Em1a_Move_type01: move routines by Routine_1
static CODE_PTR Em1a_mv_tbl00[7] =
{
    &Em1a_mv00,    // 0 //
    &Em1a_mv01,    // 1 //
    &Em1a_mv02,    // 2 //
    &Em1a_mv03,    // 3 //
    &Em1a_mv04,    // 4 //
    &Em1a_mv05,    // 5 //
    &Em1a_mv04     // 6 //
};

// Em1a_Damage: damage routines by Routine_1 and Routine_2. A weapon hit stores the weapon number
// in Routine_1 and, from the aim and the heights, 0 (down), 1 (level) or 2 (up) in Routine_2; a
// blast stores its Blast_rtn entry and 1. The table is not checked, and many entries are 0
static CODE_PTR Em1a_dm_tbl[21][8] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 0 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 1 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 2 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 3 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 4 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 5 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 6 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 7 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 8 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 9 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 10 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 11 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 12 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 13 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 14 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 15 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 16 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },                      // 17 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 18 //
    { &Em1a_dm00, &Em1a_dm00, 0, 0, 0, 0, 0, 0 },    // 19 //
    { 0, 0, 0, 0, 0, 0, 0, 0 }                       // 20 //
};

// Em1a_dm00: damage subroutines by Routine_1; each takes 0, 1 or 2 from Down_life
static CODE_PTR Em1a_dm_sub_tbl[21] =
{
    &Em1a_dm_sub00,    // 0 //
    &Em1a_dm_sub02,    // 1 //
    &Em1a_dm_sub02,    // 2 //
    &Em1a_dm_sub01,    // 3 //
    &Em1a_dm_sub01,    // 4 //
    &Em1a_dm_sub02,    // 5 //
    &Em1a_dm_sub02,    // 6 //
    &Em1a_dm_sub00,    // 7 //
    &Em1a_dm_sub00,    // 8 //
    &Em1a_dm_sub00,    // 9 //
    &Em1a_dm_sub00,    // 10 //
    &Em1a_dm_sub00,    // 11 //
    &Em1a_dm_sub00,    // 12 //
    &Em1a_dm_sub00,    // 13 //
    &Em1a_dm_sub00,    // 14 //
    &Em1a_dm_sub00,    // 15 //
    &Em1a_dm_sub00,    // 16 //
    &Em1a_dm_sub00,    // 17 //
    &Em1a_dm_sub00,    // 18 //
    &Em1a_dm_sub01,    // 19 //
    &Em1a_dm_sub00     // 20 //
};

// Em1a_Die: death routines by Routine_1 and Routine_2, as in Em1a_dm_tbl; only entry 1 of a row is
// filled
static CODE_PTR Em1a_die_tbl[22][8] =
{
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 0 //
    { 0, &Em1a_die00, 0, 0, 0, 0, 0, 0 },    // 1 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 2 //
    { 0, &Em1a_die00, 0, 0, 0, 0, 0, 0 },    // 3 //
    { 0, &Em1a_die00, 0, 0, 0, 0, 0, 0 },    // 4 //
    { 0, &Em1a_die00, 0, 0, 0, 0, 0, 0 },    // 5 //
    { 0, &Em1a_die00, 0, 0, 0, 0, 0, 0 },    // 6 //
    { 0, &Em1a_die01, 0, 0, 0, 0, 0, 0 },    // 7 //
    { 0, &Em1a_die01, 0, 0, 0, 0, 0, 0 },    // 8 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 9 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 10 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 11 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 12 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 13 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 14 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 15 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 16 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 17 //
    { 0, &Em1a_die01, 0, 0, 0, 0, 0, 0 },    // 18 //
    { 0, &Em1a_die01, 0, 0, 0, 0, 0, 0 },    // 19 //
    { 0, 0, 0, 0, 0, 0, 0, 0 },              // 20 //
    { 0, 0, 0, 0, 0, 0, 0, 0 }               // 21 //
};

// the player tables have no entries
static CODE_PTR Pldamage_Em1a_tbl[] = { };    // by the player's Routine_1
static CODE_PTR Pldie_Em1a_tbl[] = { };       // by the player's Routine_1

static VOID Em1a(VOID)
{
    SHORT dx;    // x offset to the player
    SHORT dz;    // z offset to the player

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
        {
            dx = G.Player.Pos_x - G.pEm->Pos_x;
            dz = G.Player.Pos_z - G.pEm->Pos_z;
            SquareRoot0(dx * dx + dz * dz);    // the distance to the player; the result is not used
            Fall_move(-10, 20);    // while falling, y moves by -10 + 20 * frames fallen
            Em1a_routine_0[G.pEm->Routine_0]();
            G.pEm->Neck_flg |= NECK_FLG_LOCK_BODY_YAW | NECK_FLG_FREEZE_PITCH;
            // collisions with the player, the other enemies and the room
            Oba_set_ofs(G.pEm);
            Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
            Oba_ck_em();
            Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
        }
    }
}

static VOID Em1a_Init(VOID)
{
    PARTS_W* parts;    // the character's body parts

    G.pEm->Routine_0 = 1;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Be_flg |= 0x40000000;
    G.pEm->Timer0 = 20;
    G.pEm->pAt_size = Em1a_at_size_tbl[0];
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 1;
    EM1A_FREE(G.pEm)->Mv02_cnt = (Rnd() & 0x1F) + 30;
    EM1A_FREE(G.pEm)->Down_life = (Rnd() & 3) + 1;
    parts = G.pEm->pSin_parts_ptr;
    // neck turn: steps per frame (Add_dir) and largest angles (L_rot), 4096 = one turn
    parts[9].Free.Neck.Add_dir_y = 96;
    parts[9].Free.Neck.Add_dir_z = 48;
    parts[9].Free.Neck.L_rot_y = 912;
    parts[9].Free.Neck.N_rot_y = 0;
    parts[9].Free.Neck.N_rot_z = 0;
    parts[9].Free.Neck.L_rot_z = 312;
    Kage_work_set(0, 0, 600, 700, &G.pEm->Kage, 0x808080);
}

static VOID Em1a_Move(VOID)
{
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->Be_flg |= 0x40000000;
    Em1a_move_tbl[G.pEm->Type & 0xF]();
}

static VOID Em1a_Move_type00(VOID)
{
    Em1a_br_tbl00[G.pEm->Routine_1]();
    Em1a_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em1a_Move_type01(VOID)
{
    Em1a_br_tbl00[G.pEm->Routine_1]();
    Em1a_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em1a_mv00_br(VOID)
{
    if ((G.pEm->Type & 0x1F) == 1)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    if ((G.pEm->Type & 0x1F) == 2)
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em1a_mv00(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    }
}

static VOID Em1a_mv01_br(VOID)
{
}

static VOID Em1a_mv01(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = 3;
        G.pEm->Spd_x = 800;
        // fall through
    case 1:
        // forward; the frame that ends a step already moves at the next step's speed, in the
        // old direction
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Spd_x = 20;
            G.pEm->Timer0 = 30;
            G.pEm->Move_no = 2;
            G.pEm->Hokan_flg = 7;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        break;
    case 2:
        // backward: 0x800 is half a turn off the heading
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 3;
            G.pEm->Spd_x = 200;
            G.pEm->Timer0 = 3;
            G.pEm->Move_no = 0;
            G.pEm->Hokan_flg = 7;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0x800);
        break;
    case 3:
        // forward again
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_1 = (Rnd() & 1) + 2;
            G.pEm->Routine_2 = 0;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        break;
    }
}

static VOID Em1a_mv02_br(VOID)
{
}

static VOID Em1a_mv02(VOID)
{
    INT back;       // frames left of the step backward, before this one
    INT forward;    // frames left of the step forward, before this one

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Move_cnt = 0;
        // fall through
    case 1:
        // a new round: unk09E and unk09F count the backward and the forward step
        G.pEm->unk09E = G.pEm->unk09F = (Rnd() & 3) + 1;
        G.pEm->Spd_x = (Rnd() & 0x7F) + 50;
        G.pEm->Routine_2 = 2;
        G.pEm->Move_no = 0;
        G.pEm->Hokan_flg = 7;
        if (Rnd() & 1)
        {
            G.pEm->Move_no = 1;
            G.pEm->Move_cnt = 0;
        }
        // fall through
    case 2:
        back = G.pEm->unk09E;
        G.pEm->unk09E = back - 1;
        if (back == 0)
        {
            G.pEm->Routine_2 = 3;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0x800);
        break;
    case 3:
        forward = G.pEm->unk09F;
        G.pEm->unk09F = forward - 1;
        if (forward == 0)
        {
            G.pEm->Routine_2 = 1;
            if (EM1A_FREE(G.pEm)->Mv02_cnt-- == 0)
            {
                G.pEm->Routine_1 = 3;
                G.pEm->Routine_2 = 0;
                EM1A_FREE(G.pEm)->Mv02_cnt = (Rnd() & 0x1F) + 30;
            }
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        break;
    }
}

static VOID Em1a_mv03_br(VOID)
{
}

static VOID Em1a_mv03(VOID)
{
    PARTS_W* parts;     // the body parts, while part 2 is set up
    PARTS_W* parts3;    // the body parts, while part 3 is set up
    PARTS_W* swell;     // the body parts, while part 2 swells
    PARTS_W* shrink;    // the body parts, while part 2 shrinks

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = Rnd() & 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09E = 5;              // signed y offset of the shake
        G.pEm->Timer0 = G.pEm->Pos_y;   // the y position the shake is around
        // Be_flg 0x400 draws a part scaled by Size (4096 = 1.0). Per part, unk76 is the y growth
        // per frame; in part 2, unk82 counts the swelling frames and Spd_x, with the same start,
        // times the shrinking
        parts = G.pEm->pSin_parts_ptr;
        parts[2].Be_flg |= 0x400;
        parts[2].Size_x = 0x1000;
        parts[2].Size_y = 0x1000;
        parts[2].Size_z = 0x1000;
        parts[2].unk82 = parts[2].Spd_x = (Rnd() & 0xFF) + 100;
        parts[2].unk76 = (Rnd() & 7) + 5;
        parts3 = G.pEm->pSin_parts_ptr;
        parts3[3].Be_flg |= 0x400;
        parts3[3].Size_x = 0x1000;
        parts3[3].Size_y = 0x1000;
        parts3[3].Size_z = 0x1000;
        parts3[3].unk76 = Rnd() & 7;
        // fall through
    case 1:
        // swell; the shake offset changes sign every frame
        G.pEm->Pos_y = G.pEm->Timer0 + (SCHAR)G.pEm->unk09E;
        *(SCHAR*)&G.pEm->unk09E *= -1;
        G.pEm->pSin_parts_ptr[3].Size_y += G.pEm->pSin_parts_ptr[3].unk76;
        swell = G.pEm->pSin_parts_ptr;
        swell[2].Size_y += swell[2].unk76;
        if (swell[2].unk82-- == 0)
        {
            G.pEm->Routine_2 = 2;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        // shrink twice as fast; Spd_x falls by 2 a frame, so this takes about half as long
        G.pEm->pSin_parts_ptr[3].Size_y -= G.pEm->pSin_parts_ptr[3].unk76 * 2;
        shrink = G.pEm->pSin_parts_ptr;
        shrink[2].Size_y -= shrink[2].unk76 * 2;
        if (shrink[2].Spd_x < 0)
        {
            G.pEm->Routine_2 = 3;
        }
        shrink[2].Spd_x -= 2;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 3:
        G.pEm->pSin_parts_ptr[2].Be_flg &= ~0x400;
        G.pEm->pSin_parts_ptr[3].Be_flg &= ~0x400;
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        EM1A_FREE(G.pEm)->Mv02_cnt = (Rnd() & 0x1F) + 30;
        break;
    }
}

static VOID Em1a_mv04_br(VOID)
{
}

static VOID Em1a_mv04(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09E = 1;    // play the motion backwards (getting up)
        if (G.pEm->Routine_1 == 4)
        {
            G.pEm->unk09E = 0;
        }
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        // fall through
    case 1:
        // Joint_move returns 1 when the motion has finished, which goes to the next step
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, (SCHAR)G.pEm->unk09E, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 5;
        G.pEm->Routine_2 = 0;
        if (*(SCHAR*)&G.pEm->unk09E)
        {
            G.pEm->Routine_1 = 2;
            EM1A_FREE(G.pEm)->Down_life = (Rnd() & 3) + 1;
            G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        }
        break;
    }
}

static VOID Em1a_mv05_br(VOID)
{
}

static VOID Em1a_mv05(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = (UCHAR)Rnd() + 30;
        // fall through
    case 1:
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em1a_dm_sub00(VOID)
{
}

static VOID Em1a_dm_sub01(VOID)
{
    EM1A_FREE(G.pEm)->Down_life--;
}

static VOID Em1a_dm_sub02(VOID)
{
    EM1A_FREE(G.pEm)->Down_life -= 2;
}

static VOID Em1a_Damage(VOID)
{
    Em1a_dm_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
    if (EM1A_FREE(G.pEm)->Down_life < 0)
    {
        G.pEm->Routine_0 = 1;
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em1a_dm00(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->unk09F = G.pEm->Damage_flg >> 7;    // DAMAGE_FLG_BEHIND; this routine does not read it
        G.pEm->Move_no = 2;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 3;
        G.pEm->Spd_x = 200;
        G.pEm->unk09E = 12;    // not read by this routine
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Timer0 = 0;     // distance slid so far
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[1].Workm, &Em10_dm_blood_ofs);
        Em1a_dm_sub_tbl[G.pEm->Routine_1]();
        // fall through
    case 1:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x400))
        {
            G.pEm->Routine_3 = 2;
        }
        Add_speedXZ(0x800);
        G.pEm->Timer0 += G.pEm->Spd_x;
        G.pEm->Spd_x -= 20;
        if (G.pEm->Spd_x < 0)
        {
            G.pEm->Spd_x = 0;
        }
        break;
    case 2:
        G.pEm->Spd_x = G.pEm->Timer0 / 4;
        G.pEm->Timer0 = 4;
        G.pEm->Move_no = Rnd() & 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Routine_3 = 3;
        // fall through
    case 3:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Timer0-- == 0)
        {
            G.pEm->Routine_3 = 4;
        }
        Add_speedXZ(0);
        break;
    case 4:
        // one word for Routine_0 to Routine_3: Routine_0 1, Routine_1 2
        *(ULONG*)&G.pEm->Routine_0 = 0x201;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

static VOID Em1a_Die(VOID)
{
    Em1a_die_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
}

static VOID Em1a_die00(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[1].Workm, &Em10_dm_blood_ofs);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em1a_die01(VOID)
{
    PARTS_W* parts;    // the character's body parts

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        parts = G.pEm->pSin_parts_ptr;
        Esp_call(0x2000, G.pEm->Cdir_y, &parts[1].Workm, &Em10_dm_blood_ofs);
        G.pEm->Spd_x = 300;
        // blow part 1 apart (Be_flg 0x8, with 0x40 to keep its world matrix, JOINT.H) and set up
        // the work of Parts_bomb: speed along y (up is negative), gravity, blast frame
        parts[1].Be_flg |= 0x4A;
        parts[1].Poly_rgb = 0x8F;
        parts[1].Free.Bomb.unk00 = 0;
        parts[1].Free.Bomb.V0_y = -50;
        parts[1].Free.Bomb.unk04 = 0;
        parts[1].Free.Bomb.G = 3;
        parts[1].Free.Bomb.Cnt0 = 0;
        parts[1].Free.Bomb.unk0A = 0;
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0x800);
        G.pEm->Spd_x -= 30;
        if (G.pEm->Spd_x < 0)
        {
            G.pEm->Spd_x = 0;
        }
        break;
    case 2:
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    }
}

static VOID Em1a_Scenario(VOID)
{
}

static VOID Em1a_Dead(VOID)
{
}

static VOID Pldamege_Em1a(VOID)
{
    Pldamage_Em1a_tbl[G.Player.Routine_1]();
}

static VOID Pldie_Em1a(VOID)
{
    Pldie_Em1a_tbl[G.Player.Routine_1]();
}
