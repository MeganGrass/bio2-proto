/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM23.C
 */

#define _EM23_C_
#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGTE.H>
#include <LIBGS.H>
#include "MAIN.H"
#include "ATTACK.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "MOJIDISP.H"
#include "ESP.H"
#include "OBA.H"
#include "SCA.H"
#include "SUB.H"
#include "EM23.H"
#include "DEF\FLAG.H"

static AT_SIZE Em23_at = { 1000, -720, 0, 2200, 720, 800 };           // hit size; Em23_climb changes its radii
static AT_SIZE Em23_down_at = { 1000, -630, 0, 800, 630, 400 };       // a smaller hit size, not selected
static AT_SIZE* Em23_at_size_tbl[2] = { &Em23_at, &Em23_down_at };    // Em23_Init gives pAt_size the first
static VECTOR Em23_esp_ofs = { 650, 0, 0 };                           // offset of the blood effect from part 15

// routines by Routine_0
static CODE_PTR Em23_routine_0[8] =
{
    &Em23_Init,        // 0 //
    &Em23_Move,        // 1 //
    &Em23_Damage,      // 2 //
    &Em23_Die,         // 3 //
    &Em23_Scenario,    // 4 //
    &Em23_Scenario,    // 5 //
    &Em23_routine6,    // 6 //
    &Em23_Dead         // 7 //
};

// Em23_Move: branch routines by Routine_1
static CODE_PTR Em23_br_tbl[16] =
{
    &Em23_stay_br,            // 0 //
    &Em23_threat_br,          // 1 //
    &Em23_walk_br,            // 2 //
    &Em23_jump_bite_br,       // 3 //
    &Em23_swim_br,            // 4 //
    &Em23_dive_br,            // 5 //
    &Em23_water_stay_br,      // 6 //
    &Em23_water_threat_br,    // 7 //
    &Em23_turn_br,            // 8 //
    &Em23_turn_attack_br,     // 9 //
    &Em23_climb_br,           // 10 //
    &Em23_mv0b_br,            // 11 //
    &Em23_mv0c_br,            // 12 //
    &Em23_mv0d_br,            // 13 //
    &Em23_mv0e_br,            // 14 //
    &Em23_mv0f_br             // 15 //
};

// Em23_Move: move routines by Routine_1
static CODE_PTR Em23_mv_tbl[16] =
{
    &Em23_stay,            // 0 //
    &Em23_threat,          // 1 //
    &Em23_walk,            // 2 //
    &Em23_jump_bite,       // 3 //
    &Em23_swim,            // 4 //
    &Em23_dive,            // 5 //
    &Em23_water_stay,      // 6 //
    &Em23_water_threat,    // 7 //
    &Em23_turn,            // 8 //
    &Em23_turn_attack,     // 9 //
    &Em23_climb,           // 10 //
    &Em23_mv0b,            // 11 //
    &Em23_mv0c,            // 12 //
    &Em23_mv0d,            // 13 //
    &Em23_mv0e,            // 14 //
    &Em23_mv0f             // 15 //
};

// motion frames of Em23_jump_bite that hit the player
static UCHAR Em23_bite_frame[3] = { 19, 20, 21 };

// Em23_Damage: reactions on land, by Routine_1 (the weapon of the hit; Blast_ck stores Blast_rtn)
static CODE_PTR Em23_dm_tbl[22] =
{
    &Em23_dm_flinch,    // 0 //
    &Em23_dm_flinch,    // 1 //
    &Em23_dm_flinch,    // 2 //
    &Em23_dm_flinch,    // 3 //
    &Em23_dm_flinch,    // 4 //
    &Em23_dm_flinch,    // 5 //
    &Em23_dm_flinch,    // 6 //
    &Em23_dm_blow,      // 7 //
    &Em23_dm_blow,      // 8 //
    &Em23_dm_blow,      // 9 //
    &Em23_dm_blow,      // 10 //
    &Em23_dm_blow,      // 11 //
    &Em23_dm_flinch,    // 12 //
    &Em23_dm_blow,      // 13 //
    &Em23_dm_flinch,    // 14 //
    &Em23_dm_blow,      // 15 //
    &Em23_dm_blow,      // 16 //
    &Em23_dm_blow,      // 17 //
    &Em23_dm_blow,      // 18 //
    &Em23_dm_flinch,    // 19 //
    &Em23_dm_flinch,    // 20 //
    &Em23_dm_blow       // 21 //
};

// death routines by Routine_1
static CODE_PTR Em23_die_tbl[22] =
{
    &Em23_die00,    // 0 //
    &Em23_die00,    // 1 //
    &Em23_die00,    // 2 //
    &Em23_die00,    // 3 //
    &Em23_die00,    // 4 //
    &Em23_die00,    // 5 //
    &Em23_die00,    // 6 //
    &Em23_die00,    // 7 //
    &Em23_die00,    // 8 //
    &Em23_die00,    // 9 //
    &Em23_die00,    // 10 //
    &Em23_die00,    // 11 //
    &Em23_die00,    // 12 //
    &Em23_die00,    // 13 //
    &Em23_die00,    // 14 //
    &Em23_die00,    // 15 //
    &Em23_die00,    // 16 //
    &Em23_die00,    // 17 //
    &Em23_die00,    // 18 //
    &Em23_die00,    // 19 //
    &Em23_die00,    // 20 //
    &Em23_die00     // 21 //
};

// Em23_Scenario: scripted routines by Routine_1
static CODE_PTR Em23_sce_tbl[4] =
{
    &Em23_sce00,    // 0 //
    &Em23_sce01,    // 1 //
    &Em23_sce02,    // 2 //
    &Em23_sce03     // 3 //
};

// player damage routines, by G.Player.Routine_1
static CODE_PTR Pldamage_Em23_tbl[4] =
{
    &Em23_pldm00,    // 0 //
    &Em23_pldm00,    // 1 //
    &Em23_pldm01,    // 2 //
    &Em23_pldm01     // 3 //
};

// player death routines, by G.Player.Routine_1
static CODE_PTR Pldie_Em23_tbl[2] = { &Em23_pldie00, &Em23_pldie00 };

// turn motions by kind of turn (Em23_turn_motion_set): for a negative, zero and positive turn; the
// fourth byte of a row is not read
static UCHAR Em23_turn_motion[3][4] =
{
    { 14, 14, 15 },
    { 8, 8, 9 },
    { 17, 16, 16 }
};

static VOID Em23(VOID)
{
    Print8(0x280010, 0, "R0:%x", *(ULONG*)&G.pEm->Routine_0);
    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
        {
            Em23_routine_0[G.pEm->Routine_0]();
            Oba_set_ofs(G.pEm);
            EM23_FREE(G.pEm)->Oba_hit = Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
            Oba_ck_em();
            EM23_FREE(G.pEm)->Sca_hit = Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
        }
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em23_Init(VOID)
{
    ULONG i;           // part number
    PARTS_W* parts;    // the part

    *(ULONG*)&G.pEm->Routine_0 = 0x601;    // Routine_0 1, Routine_1 6: waiting in the water
    G.pEm->Move_no = 4;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    G.pEm->Damage_flg = 0;
    G.pEm->Timer0 = 0;
    G.pEm->unk09E = 0;
    G.pEm->unk09F = 0;
    EM23_FREE(G.pEm)->Atck_wait = 0;
    EM23_FREE(G.pEm)->Stuck_cnt = 0;
    EM23_FREE(G.pEm)->Water = EM23_WATER_SWIM;
    EM23_FREE(G.pEm)->Rise_wait = 0;
    EM23_FREE(G.pEm)->Threat_wait = 0;
    EM23_FREE(G.pEm)->Turn_wait = 0;
    G.pEm->Pos_y = -1200;
    G.pEm->Ground = G.pEm->Pos_y;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    G.pEm->Life = Em_life_tbl[G.pEm->Id - 0x10][Rnd() & 0xF];
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->pAt_size = Em23_at_size_tbl[0];
    Kage_work_set(0, 0, G.pEm->pAt_size->W + 100, G.pEm->pAt_size->D + 200, &G.pEm->Kage, 0x808080);
    if (G.pEm->Type & 1)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x01000001;    // Routine_0 1, Routine_1 0, Routine_3 1
        G.pEm->Move_no = 0;
        EM23_FREE(G.pEm)->Water = EM23_WATER_LAND;
        G.pEm->Pos_y = G.pEm->nFloor * -1800;
        G.pEm->Ground = G.pEm->Pos_y;
    }
    i = 22;
    while (i--)
    {
        parts = &G.pEm->pSin_parts_ptr[i];
        parts->M.t[0] = parts->M.t[0] * 5 / 2;
        parts->M.t[1] = parts->M.t[1] * 5 / 2;
        parts->M.t[2] = parts->M.t[2] * 5 / 2;
    }
}

static VOID Em23_Move(VOID)
{
    EM23_FREE(G.pEm)->Sight = Sight_ck_pl();
    // 0 or 1 ends a cycle of sight checks and updates the flag; 2 means no result this frame
    if (!((USHORT)EM23_FREE(G.pEm)->Sight >> 1))
    {
        EM23_FREE(G.pEm)->Sight_flg &= ~EM23_SIGHT_SEE_PL;
        EM23_FREE(G.pEm)->Sight_flg |= EM23_FREE(G.pEm)->Sight & EM23_SIGHT_SEE_PL;
    }
    EM23_FREE(G.pEm)->Pl_dist = SquareRoot0((G.Player.Pos_x - G.pEm->Pos_x) * (G.Player.Pos_x - G.pEm->Pos_x)
        + (G.Player.Pos_z - G.pEm->Pos_z) * (G.Player.Pos_z - G.pEm->Pos_z));
    Em23_br_tbl[G.pEm->Routine_1]();
    Em23_mv_tbl[G.pEm->Routine_1]();
    // Be_flg bits 29-31: the weapon aims that can hit it, down, level and up (Weapon_at_ck)
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->Be_flg |= 0x40000000;
    Em_atk_flg_set29(2500);
    if (EM23_FREE(G.pEm)->Atck_wait)
    {
        EM23_FREE(G.pEm)->Atck_wait--;
    }
    if (EM23_FREE(G.pEm)->Threat_wait)
    {
        EM23_FREE(G.pEm)->Threat_wait--;
    }
    if (EM23_FREE(G.pEm)->Turn_wait)
    {
        EM23_FREE(G.pEm)->Turn_wait--;
    }
    if (EM23_FREE(G.pEm)->Sca_hit)
    {
        EM23_FREE(G.pEm)->Stuck_cnt++;
    }
    else
    {
        EM23_FREE(G.pEm)->Stuck_cnt = 0;
    }
}

static VOID Em23_stay_br(VOID)
{
    if (!G.Player.Damage_flg && EM23_FREE(G.pEm)->Pl_dist < 4000)
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if (!G.Player.Damage_flg && EM23_FREE(G.pEm)->Pl_dist < 5000
        && (EM23_FREE(G.pEm)->Sight_flg & EM23_SIGHT_SEE_PL))
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
}

static VOID Em23_stay(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Timer0 = (Rnd() & 0x7F) + 59;
        G.pEm->Routine_2 = 1;
        G.pEm->Routine_3++;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3 & 1, 0x200);
        break;
    case 2:
        if (!(USHORT)G.pEm->Timer0--)
        {
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em23_threat_br(VOID)
{
}

static VOID Em23_threat(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        EM23_FREE(G.pEm)->Threat_wait = 120;
        break;
    }
}

static VOID Em23_walk_br(VOID)
{
    // Sca_info bits 0-1 are the step flags of the last entry hit, bits 4-7 the direction to it
    // (16 steps a turn): true when that is within 0x200, an eighth of a turn, of the heading
    if ((G.pEm->Sca_info & 3) && ((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y + 0x200) & 0xFFF) < 0x400)
    {
        G.pEm->unk09F = G.pEm->Sca_info;
        G.pEm->Routine_1 = 10;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if (G.Player.Damage_flg && EM23_FREE(G.pEm)->Pl_dist < 5000
        && (EM23_FREE(G.pEm)->Sight_flg & EM23_SIGHT_SEE_PL) && !EM23_FREE(G.pEm)->Threat_wait)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if (!G.Player.Damage_flg && Goto00_len_ck(6000, 0x180, (VECTOR*)&G.Player.Pos_x) < 0
        && !EM23_FREE(G.pEm)->Atck_wait)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
}

static VOID Em23_walk(VOID)
{
    if (!G.pEm->Routine_2)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 2;
        if (G.pEm->Routine_3)
        {
            G.pEm->Move_no = 1;
            G.pEm->unk09E = (Rnd() & 0x1F) + 2;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    // a new random speed and turn step every frame; the turn step set above is replaced before use
    G.pEm->Spd_x = (Rnd() & 0x3F) + 60;
    G.pEm->unk09E = (Rnd() & 0x1F) + 6;
    Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Add_speedXZ(0);
}

static VOID Em23_jump_bite_br(VOID)
{
}

static VOID Em23_jump_bite(VOID)
{
    USHORT hit = 0;    // set on a motion frame that can hit the player
    USHORT i;          // index into Em23_bite_frame
    PARTS_W* parts;    // the body parts

    // steps: 0-1 the start of the jump, 2 in the air, 3 landed. Steps that return skip the
    // movement at the end
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        EM23_FREE(G.pEm)->Turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x20);
        Em23_turn_motion_set(EM23_FREE(G.pEm)->Turn, 0);
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = 0;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 12)
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Spd_x = (Rnd() & 0x1F) + 120;
            G.pEm->Damage_flg |= DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
        }
        break;
    case 2:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // a parabola: this frame's rise is 100 - 10 * Timer0. Nonzero once it is back on the ground
        if (Jump_move(G.pEm->Spd_x, 100, -10, G.pEm->Ground))
        {
            G.pEm->Routine_2 = 3;
            G.pEm->Spd_x = 50;
            G.pEm->Damage_flg = 0;
            G.pEm->Move_cnt = 33;    // the landing continues the motion from frame 33
            return;
        }
        if (!G.Player.Damage_flg)
        {
            VECTOR ofs;    // point of the hit test from part 15

            parts = G.pEm->pSin_parts_ptr;
            ofs = *(VECTOR*)GsIDMATRIX.t;
            ofs.vx = 700;
            EM23_FREE(G.pEm)->Sight = L_box_ckXZM(&parts[15].Workm, &ofs, 800,
                (VECTOR*)&G.Player.Pos_x);
            i = 3;
            while (i--)
            {
                if (G.pEm->Move_cnt == Em23_bite_frame[i])
                {
                    hit = 1;
                }
            }
            if (hit && EM23_FREE(G.pEm)->Sight)
            {
                G.Player.Life -= 0;    // the hit takes no Life
                EM23_FREE(G.pEm)->Atck_wait = 100;
                G.Player.Routine_0 = 2;
                // damage routine 3 when the player faces within a quarter turn of this heading, else 2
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
        if (G.Player.Damage_flg)
        {
            parts = G.pEm->pSin_parts_ptr;
            Esp_call(0x2000, G.pEm->Cdir_y, &parts[15].Workm, &Em23_esp_ofs);
        }
        return;
    case 3:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            if (!EM23_FREE(G.pEm)->Atck_wait)
            {
                EM23_FREE(G.pEm)->Atck_wait = 45;
            }
            if (EM23_FREE(G.pEm)->Water)
            {
                G.pEm->Routine_1 = 4;
            }
            else
            {
                G.pEm->Routine_1 = 2;
            }
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            return;
        }
        break;
    default:
        return;
    }
    Add_speedXZ(0);
}

static VOID Em23_swim_br(VOID)
{
    SHORT turn;    // turn toward the player

    if (EM23_FREE(G.pEm)->Water == EM23_WATER_SWIM)
    {
        if (!G.Player.Damage_flg && Goto00_len_ck(6000, 0x180, (VECTOR*)&G.Player.Pos_x) < 0
            && !EM23_FREE(G.pEm)->Atck_wait)
        {
            G.pEm->Routine_1 = 3;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            return;
        }
        if (EM23_FREE(G.pEm)->Pl_dist > 5000 && (EM23_FREE(G.pEm)->Sight_flg & EM23_SIGHT_SEE_PL)
            && (Rnd() & 1) * (Rnd() & 1))    // 1 when both random bits are set: one time in four
        {
            G.pEm->Routine_1 = 6;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 1;
            return;
        }
        if (EM23_FREE(G.pEm)->Pl_dist < 3000 && !(EM23_FREE(G.pEm)->Sight_flg & EM23_SIGHT_SEE_PL))
        {
            G.pEm->Routine_1 = 5;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Ground = G.pEm->nFloor * -1800;
            return;
        }
        // a floor step ahead, tested as in Em23_walk_br
        if ((G.pEm->Sca_info & 3) && ((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y + 0x200) & 0xFFF) < 0x400)
        {
            G.pEm->unk09F = G.pEm->Sca_info;
            G.pEm->Routine_1 = 10;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 1;
            return;
        }
    }
    // not 0: the player is more than 1000 (about 88 degrees) off the heading. The turn routines
    // get its sign in Timer0
    turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 1000);
    EM23_FREE(G.pEm)->Turn = turn;
    if (turn)
    {
        if (!EM23_FREE(G.pEm)->Atck_wait)
        {
            G.pEm->Routine_1 = 9;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Timer0 = EM23_FREE(G.pEm)->Turn;
            return;
        }
        if (!EM23_FREE(G.pEm)->Turn_wait)
        {
            G.pEm->Routine_1 = 8;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Timer0 = EM23_FREE(G.pEm)->Turn;
            return;
        }
    }
    if (EM23_FREE(G.pEm)->Pl_dist < 3000 && (EM23_FREE(G.pEm)->Sight_flg & EM23_SIGHT_SEE_PL))
    {
        EM23_FREE(G.pEm)->Rise_wait = 0;
    }
}

static VOID Em23_swim(VOID)
{
    if (!G.pEm->Routine_2)
    {
        G.pEm->Timer0 = 0;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 4;
        if (G.pEm->Routine_3)
        {
            G.pEm->Move_no = 3;
            G.pEm->unk09E = (Rnd() & 0x1F) + 2;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    // speed and turn step as in Em23_walk
    G.pEm->Spd_x = (Rnd() & 0x3F) + 60;
    G.pEm->unk09E = (Rnd() & 0x1F) + 6;
    Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (EM23_FREE(G.pEm)->Water == EM23_WATER_UNDER)
    {
        if (!EM23_FREE(G.pEm)->Rise_wait--)
        {
            EM23_FREE(G.pEm)->Rise_wait = 0;    // the decrement took it below 0
            G.pEm->Pos_y -= 50;    // y grows downward
            if (G.pEm->Pos_y < -1200)
            {
                G.pEm->Pos_y = -1200;
                G.pEm->Ground = G.pEm->Pos_y;
                EM23_FREE(G.pEm)->Water = EM23_WATER_SWIM;
                G.pEm->Damage_flg = 0;
            }
        }
    }
    Add_speedXZ(0);
}

static VOID Em23_dive_br(VOID)
{
}

static VOID Em23_dive(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Timer0 = 0;
        G.pEm->Routine_2 = 1;
        G.pEm->Routine_3 = 0;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 20;
        // with both bits set Weapon_at_ck passes over it
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3 & 1, 0x200);
        if (G.pEm->Move_cnt >= 4)
        {
            // sinks 70 a frame faster each frame until it reaches the floor
            if (Jump_move(G.pEm->Spd_x, 0, -70, G.pEm->Ground))
            {
                G.pEm->Routine_2 = 2;
            }
        }
        break;
    case 2:
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        EM23_FREE(G.pEm)->Water = EM23_WATER_UNDER;
        EM23_FREE(G.pEm)->Rise_wait = 100;
        break;
    }
}

static VOID Em23_water_stay_br(VOID)
{
    if (!G.Player.Damage_flg && (EM23_FREE(G.pEm)->Pl_dist < 4000 || EM23_FREE(G.pEm)->Pl_dist > 6000
        || !(EM23_FREE(G.pEm)->Sight_flg & EM23_SIGHT_SEE_PL)))
    {
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if (!G.Player.Damage_flg && EM23_FREE(G.pEm)->Pl_dist < 6000
        && (EM23_FREE(G.pEm)->Sight_flg & EM23_SIGHT_SEE_PL) && !EM23_FREE(G.pEm)->Threat_wait)
    {
        G.pEm->Routine_1 = 7;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
    }
    else if (*(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON)
    {
        G.pEm->Routine_1 = 5;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        G.pEm->Ground = G.pEm->nFloor * -1800;
    }
}

static VOID Em23_water_stay(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Timer0 = (Rnd() & 0x7F) + 59;
        G.pEm->Routine_2 = 1;
        G.pEm->Routine_3++;
        G.pEm->Move_no = 6;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3 & 1, 0x200);
        break;
    case 2:
        if (!(USHORT)G.pEm->Timer0--)
        {
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em23_water_threat_br(VOID)
{
}

static VOID Em23_water_threat(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 20;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        EM23_FREE(G.pEm)->Threat_wait = 120;
        break;
    }
}

static VOID Em23_turn_br(VOID)
{
}

static VOID Em23_turn(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        Em23_turn_motion_set(G.pEm->Timer0, 1);
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3 & 1, 0x200))
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Cdir_y += 0x800;
            EM23_FREE(G.pEm)->Turn_wait = 150;
            if (G.pEm->Damage_flg && EM23_FREE(G.pEm)->Water != EM23_WATER_UNDER)
            {
                G.pEm->Routine_1 = 5;
                G.pEm->Routine_2 = 0;
                G.pEm->Routine_3 = 0;
                G.pEm->Ground = G.pEm->nFloor * -1800;
                G.pEm->Damage_flg = 0;
            }
        }
        break;
    }
}

static VOID Em23_turn_attack_br(VOID)
{
}

static VOID Em23_turn_attack(VOID)
{
    USHORT hit = 0;    // set on a motion frame that can hit the player
    VECTOR ofs;        // point of the hit test from part 9
    PARTS_W* parts;    // the body parts

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        Em23_turn_motion_set(G.pEm->Timer0, 2);
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3 & 1, 0x200))
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Cdir_y += 0x800;
            if (!EM23_FREE(G.pEm)->Atck_wait)
            {
                EM23_FREE(G.pEm)->Atck_wait = 60;
            }
        }
        if (!G.Player.Damage_flg)
        {
            parts = G.pEm->pSin_parts_ptr;
            ofs = *(VECTOR*)GsIDMATRIX.t;
            EM23_FREE(G.pEm)->Sight = L_box_ckXZM(&parts[9].Workm, &ofs, 800,
                (VECTOR*)&G.Player.Pos_x);
            if (G.pEm->Move_cnt >= 7 && G.pEm->Move_cnt <= 15)
            {
                hit = 1;
            }
            if (hit && EM23_FREE(G.pEm)->Sight)
            {
                G.Player.Life -= 0;    // the hit takes no Life
                EM23_FREE(G.pEm)->Atck_wait = 120;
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
        if (G.Player.Damage_flg)
        {
            parts = G.pEm->pSin_parts_ptr;
            Esp_call(0x2000, G.pEm->Cdir_y, &parts[9].Workm, &ofs);
        }
        break;
    }
}

static VOID Em23_climb_br(VOID)
{
}

static VOID Em23_climb(VOID)
{
    SHORT turn;    // turn toward the wall in this frame

    // steps: 0 face the floor step, 1-2 climb, 3 end on the new floor
    switch (G.pEm->Routine_2)
    {
    case 0:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // unk09F holds the Sca_info of the step: its high four bits are the direction
        turn = Goto01_ck(((SCHAR)G.pEm->unk09F & 0xF0) << 4, 0x10);
        G.pEm->Cdir_y += turn;
        if (!turn)
        {
            G.pEm->Routine_2 = 1;
        }
        break;
    case 1:
        G.pEm->Routine_2 = 2;
        G.pEm->Move_no = 2;
        if (G.pEm->Routine_3)
        {
            G.pEm->Move_no = 4;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 100;
        // fall through
    case 2:
        if (G.pEm->Routine_3)
        {
            // out of the water. At_size_move changes Em23_at itself, which every character with
            // this id shares, and returns 1 once the radii are 800 and 400: that ends the step
            G.pEm->Routine_2 += At_size_move(800, 400, -10);
            G.pEm->Pos_y -= 50;
            if (G.pEm->Pos_y < (G.pEm->nFloor + 1) * -1800)
            {
                G.pEm->Pos_y = (G.pEm->nFloor + 1) * -1800;
            }
        }
        else
        {
            G.pEm->Pos_y += 50;
            if (G.pEm->Pos_y >= -1199)
            {
                G.pEm->Pos_y = -1200;
                G.pEm->Routine_2++;
            }
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        break;
    case 3:
        if (G.pEm->Routine_3)
        {
            G.pEm->nFloor++;
            G.pEm->Routine_1 = 2;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Ground = G.pEm->nFloor * -1800;
            EM23_FREE(G.pEm)->Water = EM23_WATER_LAND;
        }
        else
        {
            // a step of 3000 passes both targets, so one call sets the radii to 2200 and 800
            At_size_move(2200, 800, 3000);
            G.pEm->nFloor--;
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Ground = -1200;
            EM23_FREE(G.pEm)->Water = EM23_WATER_SWIM;
        }
        break;
    }
}

static VOID Em23_mv0b_br(VOID)
{
}

static VOID Em23_mv0b(VOID)
{
}

static VOID Em23_mv0c_br(VOID)
{
}

static VOID Em23_mv0c(VOID)
{
}

static VOID Em23_mv0d_br(VOID)
{
}

static VOID Em23_mv0d(VOID)
{
}

static VOID Em23_mv0e_br(VOID)
{
}

static VOID Em23_mv0e(VOID)
{
}

static VOID Em23_mv0f_br(VOID)
{
}

static VOID Em23_mv0f(VOID)
{
}

static VOID Em23_Damage(VOID)
{
    if (EM23_FREE(G.pEm)->Water)
    {
        Em23_dm_water();
    }
    else
    {
        Em23_dm_tbl[G.pEm->Routine_1]();
    }
}

static VOID Em23_dm_flinch(VOID)
{
    VECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        // the hit left DAMAGE_FLG_BUSY set; with REHIT too, weapons pass over it during the reaction
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 10;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[15].Workm, &Em23_esp_ofs);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Damage_flg = 0;
        if (!EM23_FREE(G.pEm)->Water)
        {
            G.pEm->Routine_0 = 1;
            G.pEm->Routine_1 = 2;
        }
        else
        {
            G.pEm->Routine_0 = 1;
            G.pEm->Routine_1 = 4;
        }
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        break;
    }
}

static VOID Em23_dm_blow(VOID)
{
    VECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[15].Workm, 0);
        // the player's heading relative to this one, for Add_speedXZ below
        G.pEm->Timer0 = (G.Player.Cdir_y - G.pEm->Cdir_y) & 0xFFF;
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 11;
        if (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)
        {
            G.pEm->Move_no = 12;
        }
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 200;
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt < 18)
        {
            Add_speedXZ(G.pEm->Timer0);
        }
        break;
    case 2:
        G.pEm->Damage_flg = 0;
        G.pEm->Routine_0 = 1;
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        break;
    }
}

static VOID Em23_dm_water(VOID)
{
    Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[15].Workm, 0);
    G.pEm->Timer0 = (G.Player.Cdir_y - G.pEm->Cdir_y) & 0xFFF;    // replaced below
    G.pEm->Routine_0 = 1;
    G.pEm->Routine_1 = 8;
    G.pEm->Routine_2 = 0;
    G.pEm->Routine_3 = 0;
    EM23_FREE(G.pEm)->Turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x20);
    G.pEm->Timer0 = EM23_FREE(G.pEm)->Turn;
}

static VOID Em23_Die(VOID)
{
    Em23_die_tbl[G.pEm->Routine_1]();
}

static VOID Em23_die00(VOID)
{
    VECTOR unused;    // not used

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 13;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        G.pEm->Timer0 = 0;
        G.pEm->Ground = G.pEm->nFloor * -1800;
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[15].Workm, 0);
        Flg_on(G.SaveData.Enemy_flg2, G.pEm->Em_set_flg);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (!EM23_FREE(G.pEm)->Water && G.pEm->Move_cnt == 20)
        {
            G.pEm->Routine_3 = 2;
        }
        if (G.pEm->Move_cnt >= 21)
        {
            // falls 80 a frame faster each frame until it reaches the floor
            Jump_move(G.pEm->Spd_x, 0, -80, G.pEm->Ground);
        }
        break;
    case 2:
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[15].Workm, 0);
        *(ULONG*)&G.pEm->Routine_0 = 7;    // Routine_0 7, the other three 0
        break;
    }
}

static VOID Em23_die01(VOID)
{
}

static VOID Em23_die02(VOID)
{
}

static VOID Em23_Scenario(VOID)
{
    Em23_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em23_sce00(VOID)
{
}

static VOID Em23_sce01(VOID)
{
}

static VOID Em23_sce02(VOID)
{
}

static VOID Em23_sce03(VOID)
{
}

static VOID Em23_Dead(VOID)
{
    KAGE_WORK* pKage;    // the character's shadow
    INT cnt;             // frames left before this step

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->unk09E = 90;
        G.pEm->Routine_3 = 1;
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        // fall through
    case 1:
        pKage = &G.pEm->Kage;
        // both buffers' quads take the blood colour; the top byte, the packet code, is kept
        KAGE_RGB(pKage->Prim[0]) = (KAGE_RGB(pKage->Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(pKage->Prim[1]) = (KAGE_RGB(pKage->Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        pKage->Half_x += 8;
        pKage->Half_z += 8;
        cnt = G.pEm->unk09E;
        G.pEm->unk09E = cnt - 1;
        if (!cnt)
        {
            G.pEm->Routine_3 = 2;
        }
        break;
    case 2:
        break;
    }
}

static VOID Pldamege_Em23(VOID)
{
    Pldamage_Em23_tbl[G.Player.Routine_1]();
}

static VOID Em23_pldm00(VOID)
{
}

static VOID Em23_pldm01(VOID)
{
}

static VOID Pldie_Em23(VOID)
{
    Pldie_Em23_tbl[G.Player.Routine_1]();
}

static VOID Em23_pldie00(VOID)
{
}

static VOID Em23_routine6(VOID)
{
}

static VOID Em23_turn_motion_set(SHORT turn, UCHAR kind)
{
    UCHAR motion;    // the motion of this kind for the side of the turn

    // column 0 for a negative turn, 1 for none, 2 for a positive one
    motion = Em23_turn_motion[kind][turn == 0 ? 1 : (turn > 0 ? 2 : 0)];
    if (G.pEm->Move_no != motion)
    {
        G.pEm->Move_no = motion;
    }
}
