/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM21.C
 */

#define _EM21_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "MAIN.H"
#include "ATTACK.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OBA.H"
#include "SCA.H"
#include "PL_WEP.H"
#include "SND.H"
#include "SUB.H"
#include "EM21.H"
#include "DEF\FLAG.H"

static AT_SIZE Em21_at = { 0, 0, 0, 200, 180, 200 };    // hit size of the crow: radius 200, half height 180
static AT_SIZE* Em21_at_size = &Em21_at;                // the hit size given to pAt_size
static VECTOR Em21_esp_pos = { 0, 0, 0, 0 };            // position given to the effects set on a matrix

// routines by Routine_0
static CODE_PTR Em21_routine_0[8] =
{
    &Em21_Init,        // 0 //
    &Em21_Move,        // 1 //
    &Em21_Damage,      // 2 //
    &Em21_Die,         // 3 //
    &Em21_Scenario,    // 4 //
    &Em21_Damage,      // 5 //
    &Em21_Damage,      // 6 //
    &Em21_Dead         // 7 //
};

// Em21_Move: branch routines by Routine_1. Moves 0-3 are perched, 4 take-off, 5 climb, 6 hover,
// 7 landing, 8 touchdown, 9 flight, 10 and 11 the swoop, 12 and 13 the grab, 14 flee, 15 and 16
// joining a grab and 17 flying to the dead player
static CODE_PTR Em21_br_tbl[18] =
{
    &Em21_mv_wait_br,         // 0 //
    &Em21_mv_wait_br,         // 1 //
    &Em21_mv_wait_br,         // 2 //
    &Em21_mv_wait_br,         // 3 //
    &Em21_mv_none_br,         // 4 //
    &Em21_mv_up_br,           // 5 //
    &Em21_mv_none_br,         // 6 //
    &Em21_mv_landing_br,      // 7 //
    &Em21_mv_touchdown_br,    // 8 //
    &Em21_mv_flight_br,       // 9 //
    &Em21_mv_crash_f_br,      // 10 //
    &Em21_mv_crash_br,        // 11 //
    &Em21_mv_peck_br,         // 12 //
    &Em21_mv_peck_br,         // 13 //
    &Em21_mv_flee_br,         // 14 //
    &Em21_mv_peck_br,         // 15 //
    &Em21_mv_peck_br,         // 16 //
    &Em21_mv_none_br          // 17 //
};

// Em21_Move: move routines by Routine_1
static CODE_PTR Em21_mv_tbl[18] =
{
    &Em21_mv_wait,         // 0 //
    &Em21_mv_idle01,       // 1 //
    &Em21_mv_idle02,       // 2 //
    &Em21_mv_caw,          // 3 //
    &Em21_mv_take_off,     // 4 //
    &Em21_mv_up,           // 5 //
    &Em21_mv_hover,        // 6 //
    &Em21_mv_landing,      // 7 //
    &Em21_mv_touchdown,    // 8 //
    &Em21_mv_flight,       // 9 //
    &Em21_mv_crash_f,      // 10 //
    &Em21_mv_crash,        // 11 //
    &Em21_mv_peck_f,       // 12 //
    &Em21_mv_peck,         // 13 //
    &Em21_mv_flee,         // 14 //
    &Em21_mv_join_f,       // 15 //
    &Em21_mv_join,         // 16 //
    &Em21_mv_feed          // 17 //
};

// Em21_Die: death routines by Routine_1, the weapon number or blast value of the hit
static CODE_PTR Em21_die_tbl[21] =
{
    &Em21_die_fall,       // 0 //
    &Em21_die_fall,       // 1 //
    &Em21_die_fall,       // 2 //
    &Em21_die_fall,       // 3 //
    &Em21_die_fall,       // 4 //
    &Em21_die_fall,       // 5 //
    &Em21_die_fall,       // 6 //
    &Em21_die_bomb,       // 7 //
    &Em21_die_bomb,       // 8 //
    &Em21_die_bomb,       // 9 //
    &Em21_die_bomb,       // 10 //
    &Em21_die_bomb,       // 11 //
    &Em21_die_fall,       // 12 //
    &Em21_die_bomb,       // 13 //
    &Em21_die_fall_ef,    // 14 //
    &Em21_die_bomb,       // 15 //
    &Em21_die_bomb,       // 16 //
    &Em21_die_bomb,       // 17 //
    &Em21_die_bomb,       // 18 //
    &Em21_die_fall,       // 19 //
    &Em21_die_fall        // 20 //
};

// Em21_Scenario: scripted routines by Routine_1
static CODE_PTR Em21_sce_tbl[5] =
{
    &Em21_sce_up,        // 0 //
    &Em21_sce_rush,      // 1 //
    &Em21_sce_cling,     // 2 //
    &Em21_sce_circle,    // 3 //
    &Em21_sce_crash      // 4 //
};

// Em21_Dead: dead routines by Routine_1
static CODE_PTR Em21_dead_tbl[2] = { &Em21_dead_normal, &Em21_dead_bomb };

// Pldamege_Em21: the player's damage routines by Routine_1
static CODE_PTR Pldamage_Em21_tbl[2] = { &Em21_pldm00, &Em21_pldm01 };

// Pldie_Em21: the player's death routines by Routine_1
static CODE_PTR Pldie_Em21_tbl[1] = { &Em21_pldie00 };

static VOID Em21(VOID)
{
    EM21_FREE(G.pEm)->Rnd = Rnd();
    if (Flg_ck(G.SaveData.Room_flg, ROOM_EVENT_31) && G.pEm->Routine_0 == 4 && (G.pEm->Type & 0x40))
    {
        G.pEm->Routine_0 = 3;
        Em21_r1_set(0);
        Flg_off(G.SaveData.Room_flg, ROOM_EVENT_31);
    }
    if (Flg_ck(G.SaveData.Room_flg, ROOM_EVENT_29) && G.Player.Routine_0 == 5 && G.Player.Routine_2 < 3)
    {
        G.Player.Routine_2 = 3;
    }
    if (!(G.Stop_flg & STOP_ENEMY_MOVE) || (G.pEm->Type & 0x20))
    {
        // floors are 1800 apart and up is negative y; the ground is searched from floor 7 down
        G.pEm->nFloor = G.pEm->Pos_y / -1800;
        G.pEm->Ground = Sca_get_ground((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 8, 0x400);
        Em21_routine_0[G.pEm->Routine_0]();
        // collisions with the player, the other enemies and the room
        Oba_set_ofs(G.pEm);
        EM21_FREE(G.pEm)->Oba_hit = Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
        Oba_ck_em();
        EM21_FREE(G.pEm)->Sca_hit = Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em21_Init(VOID)
{
    UCHAR i;    // word of the work area being cleared

    G.Player.Neck_flg = NECK_FLG_DISABLE;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 0;
    G.pEm->Damage_flg = 0;
    G.pEm->Life = 0;
    G.pEm->Ground = 0;
    G.Room_enemy_flg = Em_id_count(0x21) << 4;
    G.pEm->Base_pos_x = G.pEm->Pos_x;
    G.pEm->Base_pos_z = G.pEm->Pos_z;
    Em21_motion_set(0);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    G.pEm->pAt_size = Em21_at_size;
    Kage_work_set(0, 0, 400, 400, &G.pEm->Kage, 0xA0A0A0);
    for (i = 0; i < 8; i++)
    {
        G.pEm->Free[i] = 0;
    }
    *(ULONG*)&G.pEm->Routine_0 = 1;
    EM21_FREE(G.pEm)->Base_y = G.pEm->Pos_y;
    G.pEm->Pos_y -= 400;
    if (G.pEm->Type & 0x10)
    {
        EM21_FREE(G.pEm)->Atk_flg = 0;
    }
    else
    {
        EM21_FREE(G.pEm)->Atk_flg = 1;
    }
    if (G.pEm->Type & 0x40)
    {
        *(ULONG*)&G.pEm->Routine_0 = 4;
    }
}

static VOID Em21_Move(VOID)
{
    INT dx;    // distance to the player, x
    INT dz;    // distance to the player, z

    EM21_FREE(G.pEm)->Sight_flg = Sight_ck_pl();
    // the 2 of a frame without a result clears the flag too
    EM21_FREE(G.pEm)->Sight_flg &= EM21_SIGHT_SEE_PL;
    dx = G.Player.Pos_x - G.pEm->Pos_x;
    dz = G.Player.Pos_z - G.pEm->Pos_z;
    EM21_FREE(G.pEm)->Pl_dist = SquareRoot0(dx * dx + dz * dz);
    EM21_FREE(G.pEm)->Pl_dy = G.Player.Pos_y - G.pEm->Pos_y;
    if (G.Room_enemy_flg & 0xFF00)
    {
        Em21_signal_ck();
    }
    Em21_br_tbl[G.pEm->Routine_1]();
    Em21_mv_tbl[G.pEm->Routine_1]();
    // Be_flg bits 29-31 say which weapon aims can hit the crow: down, level, up
    G.pEm->Be_flg &= 0x1FFFFFFF;
    if (EM21_FREE(G.pEm)->Pl_dy > 4000)
    {
        Em_atk_flg_set31(6000);
    }
    else if (EM21_FREE(G.pEm)->Pl_dy < 800)
    {
        Em_atk_flg_set29(6000);
    }
    else
    {
        G.pEm->Be_flg |= 0x40000000;
    }
    Em21_kage_set();
    if ((G.Room_enemy_flg & EM21_SIG_NEW_ATK) && !EM21_FREE(G.pEm)->Atk_flg)
    {
        G.Room_enemy_flg &= 0xF0FF;
        EM21_FREE(G.pEm)->Atk_flg = 1;
    }
}

static VOID Em21_mv_wait_br(VOID)
{
    ENEMY_WORK* pEm;    // the crow
    INT near_pl;        // the player is within take-off range

    if (EM21_FREE(G.pEm)->Mot_end)
    {
        EM21_FREE(G.pEm)->Mot_end = 0;
        if (EM21_FREE(G.pEm)->Rnd & 1)
        {
            G.pEm->Cdir_y += 0x28;
        }
        else
        {
            G.pEm->Cdir_y -= 0x28;
        }
        Em21_r1_set(EM21_FREE(G.pEm)->Rnd & 3);
    }
    pEm = G.pEm;
    if (pEm->Type < 0x80)
    {
        near_pl = EM21_FREE(pEm)->Pl_dist < 5000;
    }
    else
    {
        near_pl = EM21_FREE(pEm)->Pl_dist < 10000;
    }
    if (near_pl && EM21_FREE(pEm)->Pl_dy < 5400)
    {
        Em21_r1_set(4);
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && EM21_FREE(G.pEm)->Pl_dy < 5400)
    {
        Em21_r1_set(4);
    }
    if (G.Room_enemy_flg & EM21_SIG_FEED)
    {
        Em21_r1_set(EM21_FREE(G.pEm)->Rnd % 3 + 1);
    }
}

static VOID Em21_mv_wait(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        EM21_FREE(G.pEm)->Cnt = EM21_FREE(G.pEm)->Rnd % 60;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            EM21_FREE(G.pEm)->Mot_end++;
        }
    }
}

static VOID Em21_mv_idle01(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(1);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        EM21_FREE(G.pEm)->Mot_end = Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    }
}

static VOID Em21_mv_idle02(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(2);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        EM21_FREE(G.pEm)->Mot_end = Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    }
}

static VOID Em21_mv_caw(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(0);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        EM21_FREE(G.pEm)->Mot_end = Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (EM21_FREE(G.pEm)->Mot_end)
        {
            Snd_se_enem(6);
        }
    }
}

static VOID Em21_mv_none_br(VOID)
{
}

static VOID Em21_mv_take_off(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(1);
        EM21_FREE(G.pEm)->unk0A = 1;
        Em21_motion_set(6);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        // a wing beat: upward speed again, which gravity (6 a frame) takes away; motion frame 8
        // starts the next beat
        EM21_FREE(G.pEm)->Spd_y = -80;
        G.pEm->Spd_x = 60;
        G.pEm->Routine_2++;
        // fall through
    case 2:
        if (G.pEm->Move_cnt == 8)
        {
            Snd_se_enem(1);
            G.pEm->Routine_2 = 1;
        }
        EM21_FREE(G.pEm)->Spd_y += 6;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Em21_near_turn();
        Add_speedXZ(0);
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            Em21_r1_set(5);
        }
    }
}

static VOID Em21_mv_up_br(VOID)
{
    if (G.pEm->Pos_y < EM21_FREE(G.pEm)->Base_y - 3600)
    {
        Em21_r1_set(9);
    }
}

static VOID Em21_mv_up(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(0);
        Em21_motion_set(4);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        // wing beats as in Em21_mv_take_off, stronger
        EM21_FREE(G.pEm)->Spd_y = -120;
        G.pEm->Spd_x = 160;
        G.pEm->Routine_2++;
        // fall through
    case 2:
        if (G.pEm->Move_cnt == 8)
        {
            G.pEm->Routine_2 = 1;
        }
        EM21_FREE(G.pEm)->Spd_y += 6;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Em21_near_turn();
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    }
}

static VOID Em21_mv_hover(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        EM21_FREE(G.pEm)->Cnt = EM21_FREE(G.pEm)->Rnd & 0x32;
        Em21_motion_set(6);
        Snd_se_enem(0);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            Em21_r1_set(9);
        }
        Goto00((VECTOR*)&G.Player.Pos_x, 0x32);
        EM21_FREE(G.pEm)->Spd_y = (EM21_FREE(G.pEm)->Rnd & 0x3F) * Em21_updown_dir();
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    }
}

static VOID Em21_mv_landing_br(VOID)
{
    if (G.pEm->Ground != EM21_FREE(G.pEm)->Base_y)
    {
        Em21_r1_set(5);
    }
}

static VOID Em21_mv_landing(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Spd_x = 140;
        EM21_FREE(G.pEm)->Spd_y = 0;
        EM21_FREE(G.pEm)->Cnt = 21;
        Em21_motion_set(5);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        // glide: forward and downward, both speeding up
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            G.pEm->Routine_2++;
        }
        G.pEm->Spd_x += 3;
        EM21_FREE(G.pEm)->Spd_y += 8;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        EM21_FREE(G.pEm)->Spd_y += 3;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        if (G.pEm->Ground - 750 < G.pEm->Pos_y)
        {
            G.pEm->Routine_2++;
            EM21_FREE(G.pEm)->Spd_y = 0;
            EM21_FREE(G.pEm)->Cnt = 12;
        }
        Em21_near_turn();
        Add_speedXZ(0);
        break;
    case 3:
        // brake the fall (this adds to the forward speed too)
        G.pEm->Spd_x += 9;
        EM21_FREE(G.pEm)->Spd_y -= 9;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            Em21_r1_set(8);
        }
        Add_speedXZ(0);
        break;
    }
}

static VOID Em21_mv_touchdown_br(VOID)
{
    if (G.pEm->Ground != EM21_FREE(G.pEm)->Base_y)
    {
        Em21_r1_set(5);
    }
}

static VOID Em21_mv_touchdown(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(7);
        EM21_FREE(G.pEm)->Spd_y = 0;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        EM21_FREE(G.pEm)->Spd_y += 10;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        if (G.pEm->Pos_y >= G.pEm->Ground - 400)
        {
            G.pEm->Pos_y = G.pEm->Ground - 400;
        }
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            Em21_r1_set(0);
            EM21_FREE(G.pEm)->unk0A = 0;
            EM21_FREE(G.pEm)->Atk_cnt = 0;
        }
    }
}

static VOID Em21_mv_flight_br(VOID)
{
    if (EM21_FREE(G.pEm)->Mot_end)
    {
        EM21_FREE(G.pEm)->Mot_end = 0;
        if (EM21_FREE(G.pEm)->Rnd & 0xF)
        {
            Em21_r1_set(9);
        }
        // this branch routine runs only in move 9, so the test for move 6 does not succeed here
        else if ((EM21_FREE(G.pEm)->Rnd & 0x80) || G.pEm->Routine_1 == 6)
        {
            Em21_land_ck();
        }
        else
        {
            Em21_r1_set(6);
        }
        if (EM21_FREE(G.pEm)->Atk_cnt >= 3)
        {
            Em21_land_ck();
        }
    }
    if (EM21_FREE(G.pEm)->Sight_flg && EM21_FREE(G.pEm)->Atk_flg && EM21_FREE(G.pEm)->Pl_dist < 10000
        && EM21_FREE(G.pEm)->Atk_cnt < 3)
    {
        Em21_r1_set(G.pEm->Type < 0x80 ? 12 : 10);
    }
}

static VOID Em21_mv_flight(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        if (EM21_FREE(G.pEm)->Rnd & 1)
        {
            G.pEm->Spd_x = 160;
            Em21_motion_set(3);
        }
        else
        {
            G.pEm->Spd_x = 180;
            Em21_motion_set(4);
        }
        EM21_FREE(G.pEm)->Spd_y = (EM21_FREE(G.pEm)->Rnd & 0x3F) * Em21_updown_dir();
        G.pEm->Routine_2++;
        // fall through
    case 1:
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        if (EM21_FREE(G.pEm)->Atk_cnt < 3)
        {
            Goto00((VECTOR*)&G.Player.Pos_x, 0x1E);
            Em21_near_turn();
        }
        else if (EM21_FREE(G.pEm)->Rnd & 4)
        {
            Goto00((VECTOR*)&G.Player.Pos_x, 0x1E);
        }
        Add_speedXZ(0);
        EM21_FREE(G.pEm)->Mot_end = Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    }
}

static VOID Em21_mv_crash_f_br(VOID)
{
    if (!EM21_FREE(G.pEm)->Atk_flg)
    {
        Em21_r1_set(5);
    }
    if (EM21_FREE(G.pEm)->Pl_dist < 2500)
    {
        Em21_r1_set(14);
    }
    if (EM21_FREE(G.pEm)->Pl_dy > 5400)
    {
        Em21_r1_set(5);
        EM21_FREE(G.pEm)->Atk_cnt = 4;
    }
}

static VOID Em21_mv_crash_f(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(6);
        Snd_se_enem(1);
        G.pEm->Spd_x = 0;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        // rise or sink by a random step until 3600-5400 above Base_y
        Goto00((VECTOR*)&G.Player.Pos_x, 0x32);
        if (EM21_FREE(G.pEm)->Base_y - 3600 < G.pEm->Pos_y)
        {
            EM21_FREE(G.pEm)->Spd_y = EM21_FREE(G.pEm)->Rnd & 0x3F;
            EM21_FREE(G.pEm)->Spd_y *= -1;
            G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        }
        else if (G.pEm->Pos_y < EM21_FREE(G.pEm)->Base_y - 5400)
        {
            EM21_FREE(G.pEm)->Spd_y = EM21_FREE(G.pEm)->Rnd & 0x3F;
            G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        }
        else
        {
            G.pEm->Spd_x = 50;
            G.pEm->Routine_2++;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        Goto00((VECTOR*)&G.Player.Pos_x, 0x32);
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (Goto00_len_ck(9000, 100, (VECTOR*)&G.Player.Pos_x) < 0)
        {
            Em21_r1_set(11);
        }
        break;
    }
}

static VOID Em21_mv_crash_br(VOID)
{
    if (EM21_FREE(G.pEm)->Sca_hit)
    {
        Em21_r1_set(14);
    }
    if (Line_ck_pos((VECTOR*)&G.Player.Pos_x))
    {
        Em21_r1_set(14);
    }
    if (EM21_FREE(G.pEm)->Pl_dy > 5400)
    {
        Em21_r1_set(5);
        EM21_FREE(G.pEm)->Atk_cnt = 4;
    }
}

static VOID Em21_mv_crash(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(4);
        G.pEm->Spd_x = 80;
        EM21_FREE(G.pEm)->Acc_y = 20;
        EM21_FREE(G.pEm)->Spd_y = 200;
        EM21_FREE(G.pEm)->Turn = 5;
        EM21_FREE(G.pEm)->Cnt = 9;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        // the first part of the dive, without a hit test. Be_flg bits 1 and 6 take the crow out
        // of the collisions between works and with room objects
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            EM21_FREE(G.pEm)->Cnt = 30;
            G.pEm->Routine_2++;
        }
        Goto00((VECTOR*)&G.Player.Pos_x, EM21_FREE(G.pEm)->Turn);
        G.pEm->Spd_x += 20;
        EM21_FREE(G.pEm)->Spd_y -= 7;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            Em21_r1_set(5);
            G.pEm->Be_flg &= ~2;
            G.pEm->Be_flg &= ~0x40;
        }
        EM21_FREE(G.pEm)->Turn += 2;
        Goto00((VECTOR*)&G.Player.Pos_x, EM21_FREE(G.pEm)->Turn);
        G.pEm->Spd_x += EM21_FREE(G.pEm)->Acc_y;
        EM21_FREE(G.pEm)->Spd_y -= 7;
        if (EM21_FREE(G.pEm)->Pl_dist < 600 && EM21_FREE(G.pEm)->Pl_dy > 0 && EM21_FREE(G.pEm)->Pl_dy < 3600
            && !G.Player.Damage_flg)
        {
            EM21_FREE(G.pEm)->Cnt2 = 6;
            EM21_FREE(G.pEm)->Acc_y = -20;
            Snd_se_enem(4);
            G.Player.Routine_0 = 2;
            G.Player.Life -= 4;
            G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
            *(USHORT*)&G.Player.Routine_2 = 0;
            if (G.Player.Life < 0)
            {
                G.Player.Routine_0 = 3;
                G.Room_enemy_flg = (G.Room_enemy_flg & 0xFFF) | EM21_SIG_PL_DEAD;
                G.Player.Routine_1 = 0;
                *(USHORT*)&G.Player.Routine_2 = 0;
                EM21_FREE(G.pEm)->Sig_sent = 1;
            }
            Em21_pl_blood_set();
        }
        // one effect a frame, its magnification shrinking. A 1 or 2 that Em21_near_turn left in
        // Cnt2 spawns effects here too, without a hit
        if (EM21_FREE(G.pEm)->Cnt2)
        {
            Esp_call(EM21_FREE(G.pEm)->Cnt2 << 11, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm,
                     &Em21_esp_pos);
            EM21_FREE(G.pEm)->Cnt2--;
        }
        break;
    }
    G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
    Add_speedXZ(0);
}

static VOID Em21_mv_peck_br(VOID)
{
    if (!EM21_FREE(G.pEm)->Atk_flg)
    {
        Em21_r1_set(14);
    }
    if (EM21_FREE(G.pEm)->Pl_dy > 5400)
    {
        Em21_r1_set(5);
        EM21_FREE(G.pEm)->Atk_cnt = 4;
    }
}

static VOID Em21_mv_peck_f(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        if (EM21_FREE(G.pEm)->Rnd & 1)
        {
            Em21_motion_set(3);
            G.pEm->Spd_x = 160;
        }
        else
        {
            Em21_motion_set(4);
            G.pEm->Spd_x = 180;
        }
        // up while less than 2000 above the player, else down
        EM21_FREE(G.pEm)->Spd_y = EM21_FREE(G.pEm)->Rnd & 0x3F;
        if (EM21_FREE(G.pEm)->Pl_dy < 2000)
        {
            EM21_FREE(G.pEm)->Spd_y *= -1;
        }
        G.pEm->Routine_2++;
        break;
    case 1:
        // at the end of each motion step 0 picks the motion and speeds anew
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_2--;
        }
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x32);
        Add_speedXZ(0);
        // the collision of the last frame touched the player: grab him
        if (EM21_FREE(G.pEm)->Oba_hit)
        {
            EM21_FREE(G.pEm)->Sig_sent = 1;
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xFFF) | EM21_SIG_GRAB;
            G.Player.pEnemy_ptr = G.pEm;
            G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
            G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
            G.Player.Life -= 8;
            G.Player.Routine_0 = 5;
            G.Player.Routine_1 = 0;
            *(USHORT*)&G.Player.Routine_2 = 0;
            Em21_r1_set(13);
        }
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            Em21_r1_set(5);
        }
        break;
    }
}

static VOID Em21_mv_peck(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(8);
        EM21_FREE(G.pEm)->Atk_cnt++;
        G.pEm->Timer0 = 100;
        Em21_pl_blood_set();
        if (G.Player.Life < 0)
        {
            G.Player.Routine_0 = 3;
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xFFF) | EM21_SIG_PL_DEAD;
            G.Player.Routine_1 = 0;
            *(USHORT*)&G.Player.Routine_2 = 0;
            EM21_FREE(G.pEm)->Sig_sent = 1;
        }
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em21_esp_pos);
        Snd_se_enem(2);
        EM21_FREE(G.pEm)->Cnt = 30;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em21_esp_pos);
        }
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            Snd_se_enem(2);
            EM21_FREE(G.pEm)->Cnt = 30;
        }
        if (EM21_FREE(G.pEm)->Cnt % 10 == 0)
        {
            Snd_se_enem(0);
        }
        G.pEm->Timer0 -= Gacha_ch() * 3 + 1;
        if (G.pEm->Timer0 < 0)
        {
            // Em21_pldm00 goes on from its looping step 2 to step 3, the release
            G.Player.Routine_2++;
            EM21_FREE(G.pEm)->Sig_sent = 1;
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xFFF) | EM21_SIG_RELEASE;
            Em21_r1_set(14);
        }
    }
}

static VOID Em21_mv_flee_br(VOID)
{
    if (EM21_FREE(G.pEm)->Pl_dist > 12000)
    {
        Em21_r1_set(9);
    }
}

static VOID Em21_mv_flee(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(0);
        Em21_motion_set(4);
        G.pEm->Spd_x = 180;
        EM21_FREE(G.pEm)->Cnt = 32;
        EM21_FREE(G.pEm)->Turn = 60;
        if (EM21_FREE(G.pEm)->Rnd & 0x80)
        {
            EM21_FREE(G.pEm)->Turn = -EM21_FREE(G.pEm)->Turn;
        }
        G.pEm->Routine_2++;
        // fall through
    case 1:
        G.pEm->Cdir_y += EM21_FREE(G.pEm)->Turn;
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            G.pEm->Routine_2++;
            EM21_FREE(G.pEm)->Cnt = 90;
        }
        EM21_FREE(G.pEm)->Spd_y = (EM21_FREE(G.pEm)->Rnd & 0x3F) * Em21_updown_dir();
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            Em21_r1_set(9);
        }
        EM21_FREE(G.pEm)->Spd_y = (EM21_FREE(G.pEm)->Rnd & 0x3F) * Em21_updown_dir();
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    }
}

static VOID Em21_mv_join_f(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(4);
        G.pEm->Spd_x = 180;
        EM21_FREE(G.pEm)->Atk_cnt++;
        EM21_FREE(G.pEm)->Spd_y = EM21_FREE(G.pEm)->Rnd & 0x3F;
        if (EM21_FREE(G.pEm)->Pl_dy < 2000)
        {
            EM21_FREE(G.pEm)->Spd_y *= -1;
        }
        G.pEm->Routine_2++;
        break;
    case 1:
        // a finished motion goes back to step 0, which counts Atk_cnt again
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_2--;
        }
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x32);
        if (EM21_FREE(G.pEm)->Oba_hit)
        {
            Em21_r1_set(16);
        }
        Add_speedXZ(0);
        break;
    }
}

static VOID Em21_mv_join(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(8);
        Em21_pl_blood_set();
        Esp_call(0x1000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em21_esp_pos);
        if ((G.Player.Life -= 4) < 0)
        {
            G.Player.Routine_0 = 3;
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xFFF) | EM21_SIG_PL_DEAD;
            G.Player.Routine_1 = 0;
            *(USHORT*)&G.Player.Routine_2 = 0;
            EM21_FREE(G.pEm)->Sig_sent = 1;
        }
        G.pEm->Routine_2++;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    }
}

static VOID Em21_mv_feed(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(3);
        G.pEm->Spd_x = 100;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        Goto00((VECTOR*)&G.Player.Pos_x, 100);
        EM21_FREE(G.pEm)->Spd_y = (EM21_FREE(G.pEm)->Rnd & 0x3F) + 0x30;
        if (G.pEm->Pos_y < G.pEm->Ground - 750)
        {
            G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        }
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (EM21_FREE(G.pEm)->Pl_dist < 1000 && G.pEm->Ground - 750 < G.pEm->Pos_y)
        {
            Em21_r1_set(8);
        }
    }
}

static VOID Em21_Die(VOID)
{
    Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
    Em21_die_tbl[G.pEm->Routine_1]();
}

static VOID Em21_die_fall(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        Snd_se_enem(3);
        G.pEm->Life = -1;
        EM21_FREE(G.pEm)->Spd_y = 0;
        EM21_FREE(G.pEm)->Fall_acc = 38;
        G.pEm->Routine_3++;
        G.pEm->Spd_x = 0;
        G.pEm->Cdir_z = 0;
        G.Room_enemy_flg++;    // one more for each crow death (FLAG.H)
        if (EM21_FREE(G.pEm)->Atk_flg)
        {
            // let another crow attack in this one's place; clears bits 8-11
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xF0FF) | EM21_SIG_NEW_ATK;
        }
        // fall through
    case 1:
        // roll up to a quarter turn while falling, drifting forward
        G.pEm->Cdir_z += 140;
        if (G.pEm->Cdir_z > 1024)
        {
            G.pEm->Cdir_z = 1024;
        }
        G.pEm->Spd_x = 60;
        EM21_FREE(G.pEm)->Spd_y += EM21_FREE(G.pEm)->Fall_acc;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Add_speedXZ(0);
        if (G.pEm->Pos_y >= G.pEm->Ground - 400)
        {
            G.pEm->Pos_y = G.pEm->Ground - 400;
            G.pEm->Cdir_z = 0;
            Em21_motion_set(10);
            EM21_FREE(G.pEm)->Cnt = 11;
            Snd_se_enem(5);
            G.pEm->Routine_3++;
        }
        break;
    case 2:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            G.pEm->Routine_0 = 7;
            Em21_r1_set(0);
            // out of the collisions between works and with room objects
            G.pEm->Be_flg |= 2;
            G.pEm->Be_flg |= 0x40;
        }
        break;
    }
}

static VOID Em21_die_bomb(VOID)
{
    PARTS_W* parts;    // body part being blown apart or removed
    USHORT i;          // part number

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.Room_enemy_flg++;
        if (EM21_FREE(G.pEm)->Atk_flg)
        {
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xF0FF) | EM21_SIG_NEW_ATK;
        }
        Snd_se_enem(3);
        G.pEm->Life = -1;
        // blow parts 0-12 apart (Be_flg 0x8, with 0x40 to keep the world matrix, JOINT.H) and
        // set up the work of Parts_bomb: speed along y (up is negative), gravity, blast frame
        for (i = 0; i < 13; i++)
        {
            parts = &G.pEm->pSin_parts_ptr[i];
            parts->Be_flg |= 0x4A;
            parts->Poly_rgb = 0x8F;
            parts->Free.Bomb.unk00 = 0;
            parts->Free.Bomb.V0_y = -50;
            parts->Free.Bomb.unk04 = 0;
            parts->Free.Bomb.G = 3;
            parts->Free.Bomb.Cnt0 = 0;
            parts->Free.Bomb.unk0A = 0;
            EM21_FREE(G.pEm)->Cnt = 50;
            G.pEm->Be_flg |= 2;
            G.pEm->Be_flg |= 0x40;
        }
        G.pEm->Routine_3++;
        break;
    case 1:
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            for (i = 0; i < 13; i++)
            {
                parts = &G.pEm->pSin_parts_ptr[i];
                parts->Be_flg = 0;
            }
            G.pEm->Routine_0 = 7;
            Em21_r1_set(1);
        }
        break;
    }
}

static VOID Em21_die_fall_ef(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        Snd_se_enem(3);
        G.pEm->Life = -1;
        EM21_FREE(G.pEm)->Spd_y = 0;
        EM21_FREE(G.pEm)->Fall_acc = 38;
        G.pEm->Routine_3++;
        G.pEm->Spd_x = 0;
        G.pEm->Cdir_z = 0;
        G.Room_enemy_flg++;
        if (EM21_FREE(G.pEm)->Atk_flg)
        {
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xF0FF) | EM21_SIG_NEW_ATK;
        }
        Esp_call(0x8032000, G.pEm->Cdir_y, (MATRIX*)G.pEm->M, &Em21_esp_pos);
        // fall through
    case 1:
        G.pEm->Cdir_z += 140;
        if (G.pEm->Cdir_z > 1024)
        {
            G.pEm->Cdir_z = 1024;
        }
        G.pEm->Spd_x = 60;
        EM21_FREE(G.pEm)->Spd_y += EM21_FREE(G.pEm)->Fall_acc;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Add_speedXZ(0);
        if (G.pEm->Pos_y >= G.pEm->Ground - 400)
        {
            G.pEm->Pos_y = G.pEm->Ground - 400;
            G.pEm->Cdir_z = 0;
            Em21_motion_set(10);
            EM21_FREE(G.pEm)->Cnt = 11;
            Snd_se_enem(5);
            G.pEm->Routine_3++;
        }
        break;
    case 2:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            G.pEm->Routine_0 = 7;
            Em21_r1_set(0);
            G.pEm->Be_flg |= 2;
            G.pEm->Be_flg |= 0x40;
        }
        break;
    }
}

static VOID Em21_Damage(VOID)
{
}

static VOID Em21_Scenario(VOID)
{
    INT dx;    // distance to the player, x
    INT dz;    // distance to the player, z

    G.pEm->nFloor = G.pEm->Pos_y / -1800;
    G.pEm->Ground = Sca_get_ground((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 8, 0x400);
    dx = G.Player.Pos_x - G.pEm->Pos_x;
    dz = G.Player.Pos_z - G.pEm->Pos_z;
    EM21_FREE(G.pEm)->Pl_dist = SquareRoot0(dx * dx + dz * dz);
    EM21_FREE(G.pEm)->Pl_dy = G.Player.Pos_y - G.pEm->Pos_y;
    if (Flg_ck(G.SaveData.Room_flg, ROOM_EVENT_29) && G.pEm->Routine_1 != 3)
    {
        Em21_r1_set(3);
    }
    Em21_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em21_sce_up(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(0);
        Em21_motion_set(4);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        EM21_FREE(G.pEm)->Spd_y = -120;
        G.pEm->Spd_x = 160;
        G.pEm->Routine_2++;
        // fall through
    case 2:
        if (G.pEm->Move_cnt == 8)
        {
            G.pEm->Routine_2 = 1;
        }
        EM21_FREE(G.pEm)->Spd_y += 6;
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x14);
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    }
    if (EM21_FREE(G.pEm)->Pl_dy > 2000)
    {
        Em21_r1_set(1);
    }
}

static VOID Em21_sce_rush(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Spd_x = 180;
        Em21_motion_set(4);
        EM21_FREE(G.pEm)->Spd_y = EM21_FREE(G.pEm)->Rnd & 0x3F;
        if (EM21_FREE(G.pEm)->Pl_dy < 2000)
        {
            EM21_FREE(G.pEm)->Spd_y *= -1;
        }
        G.pEm->Routine_2++;
        break;
    case 1:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_2--;
        }
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x32);
        Add_speedXZ(0);
        if (EM21_FREE(G.pEm)->Oba_hit)
        {
            if (G.Player.Routine_0 != 5)
            {
                G.Player.pEnemy_ptr = G.pEm;
                G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
                G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
                G.Player.Routine_0 = 5;
                G.Player.Routine_1 = 1;
                *(USHORT*)&G.Player.Routine_2 = 0;
            }
            Em21_r1_set(2);
            Flg_on(G.SaveData.Room_flg, ROOM_EVENT_28);
        }
        break;
    }
}

static VOID Em21_sce_cling(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Em21_motion_set(8);
        Esp_call(0x1000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em21_esp_pos);
        G.pEm->Routine_2++;
        // fall through
    case 1:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            Esp_call(0x1000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[2].Workm, &Em21_esp_pos);
        }
    }
}

static VOID Em21_sce_circle(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(0);
        G.pEm->Spd_x = 180;
        Em21_motion_set(4);
        EM21_FREE(G.pEm)->Spd_y = -30;
        EM21_FREE(G.pEm)->Cnt = 32;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        G.pEm->Cdir_y += 60;
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            G.pEm->Routine_2++;
            EM21_FREE(G.pEm)->Spd_y = 10;
            EM21_FREE(G.pEm)->Cnt = 40;
        }
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            Em21_r1_set(1);
        }
        G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
        Add_speedXZ(0);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    }
}

static VOID Em21_sce_crash(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        // set up again every frame until ROOM_EVENT_30 lets the step advance. Step 1 runs right
        // after, so the speeds applied below are 100 and 193
        Em21_motion_set(4);
        G.pEm->Spd_x = 80;
        EM21_FREE(G.pEm)->Acc_y = 20;
        EM21_FREE(G.pEm)->Spd_y = 200;
        EM21_FREE(G.pEm)->Turn = 5;
        EM21_FREE(G.pEm)->Cnt = 9;
        if (Flg_ck(G.SaveData.Room_flg, ROOM_EVENT_30))
        {
            G.pEm->Routine_2++;
        }
        // fall through
    case 1:
        // bits 1 and 6: no collisions between works or with room objects; bit 3: Sca_ck_hit
        // skips the room
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        G.pEm->Be_flg |= 8;
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            EM21_FREE(G.pEm)->Cnt = 30;
            G.pEm->Routine_2++;
        }
        G.pEm->Spd_x += 20;
        EM21_FREE(G.pEm)->Spd_y -= 7;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            G.pEm->Be_flg &= ~2;
            G.pEm->Be_flg &= ~0x40;
            G.pEm->Be_flg &= ~8;
        }
        G.pEm->Spd_x += EM21_FREE(G.pEm)->Acc_y;
        EM21_FREE(G.pEm)->Spd_y -= 7;
        break;
    }
    G.pEm->Pos_y += EM21_FREE(G.pEm)->Spd_y;
    Add_speedXZ(0);
}

static VOID Em21_Dead(VOID)
{
    Em21_dead_tbl[G.pEm->Routine_1]();
}

static VOID Em21_dead_normal(VOID)
{
    ENEMY_WORK* pEm;    // the crow, for the shadow writes

    switch (G.pEm->Routine_2)
    {
    case 0:
        EM21_FREE(G.pEm)->Cnt = 50;
        G.pEm->Routine_2++;
        // fall through
    case 1:
        pEm = G.pEm;
        pEm->Kage.Half_x += 10;
        pEm->Kage.Half_z += 10;
        KAGE_RGB(pEm->Kage.Prim[0]) = (KAGE_RGB(pEm->Kage.Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(pEm->Kage.Prim[1]) = (KAGE_RGB(pEm->Kage.Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        if (EM21_FREE(G.pEm)->Cnt-- == 0)
        {
            G.pEm->Routine_2++;
        }
    }
}

static VOID Em21_dead_bomb(VOID)
{
    ENEMY_WORK* pEm;    // the crow, for the shadow writes

    if (G.pEm->Routine_2 == 0)
    {
        pEm = G.pEm;
        pEm->Kage.Half_x = 1;
        pEm->Kage.Half_z = 1;
        KAGE_RGB(pEm->Kage.Prim[0]) &= 0xFF000000;
        KAGE_RGB(pEm->Kage.Prim[1]) &= 0xFF000000;
        G.pEm->Routine_2++;
    }
}

static VOID Pldamege_Em21(VOID)
{
    Pldamage_Em21_tbl[G.Player.Routine_1]();
}

static VOID Em21_pldm00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        // steps: 0-1 caught (sub motion 0), 2 held (motion 1, until the crow or Em21 moves
        // Routine_2 on), 3-4 release (motion 2)
        G.Status_flg |= STAT_BG_HOLD | STAT_PL_BUSY;
        G.Player.Neck_flg = NECK_FLG_DISABLE;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        G.Player.Routine_2++;
        // fall through
    case 1:
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            G.Player.Move_no = 1;
            G.Player.Move_cnt = 0;
            G.Player.Routine_2++;
        }
        break;
    case 2:
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 3:
        G.Player.Move_no = 2;
        G.Player.Move_cnt = 0;
        G.Player.Routine_2++;
        // fall through
    case 4:
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            G.Player.Routine_0 = 1;
            G.Player.Routine_1 = 0;
            *(USHORT*)&G.Player.Routine_2 = 0;
            *(ULONG*)&G.Player.Routine_0 = 1;
            G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
            G.Status_flg &= ~STAT_BG_HOLD;
            G.Status_flg &= ~STAT_PL_BUSY;
        }
        break;
    }
}

static VOID Em21_pldm01(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Neck_flg = NECK_FLG_DISABLE;
        G.Player.Hokan_flg = 7;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Player.Routine_2++;
        Snd_se_stad(0x3020001, (VECTOR*)&G.pEm->Pos_x);
        // fall through
    case 1:
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            Snd_se_stad(0x3020001, (VECTOR*)&G.pEm->Pos_x);
            G.Player.Move_no = 1;
            G.Player.Move_cnt = 0;
            G.Player.Routine_2++;
        }
        break;
    case 2:
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            Snd_se_stad(0x3020001, (VECTOR*)&G.pEm->Pos_x);
        }
        break;
    case 3:
        G.Player.Move_no = 2;
        G.Player.Move_cnt = 0;
        G.Player.Routine_2++;
        // fall through
    case 4:
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            G.Player.Routine_0 = 4;
            G.Player.Routine_1 = 6;
            *(USHORT*)&G.Player.Routine_2 = 0;
        }
        break;
    }
}

static VOID Pldie_Em21(VOID)
{
    Pldie_Em21_tbl[G.Player.Routine_1]();
}

static VOID Em21_pldie00(VOID)
{
}

static VOID Em21_r1_set(UCHAR r1)
{
    G.pEm->Routine_1 = r1;
    *(USHORT*)&G.pEm->Routine_2 = 0;
}

static VOID Em21_motion_set(UCHAR no)
{
    G.pEm->Move_no = no;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 7;
}

static SCHAR Em21_updown_dir(VOID)
{
    if (G.pEm->Pos_y < EM21_FREE(G.pEm)->Base_y - 5400)
    {
        return 1;
    }
    if (EM21_FREE(G.pEm)->Base_y - 1800 < G.pEm->Pos_y)
    {
        return -1;
    }
    if (EM21_FREE(G.pEm)->Rnd & 0x80)
    {
        return -1;
    }
    return 1;
}

static VOID Em21_near_turn(VOID)
{
    if (EM21_FREE(G.pEm)->Pl_dist < 2000)
    {
        if (!EM21_FREE(G.pEm)->Cnt2)
        {
            switch (EM21_FREE(G.pEm)->Rnd & 1)
            {
            case 0:
                EM21_FREE(G.pEm)->Cnt2 |= 1;
                break;
            case 1:
                EM21_FREE(G.pEm)->Cnt2 |= 2;
                break;
            }
        }
    }
    else
    {
        EM21_FREE(G.pEm)->Cnt2 &= 0xFC;
    }
    switch (EM21_FREE(G.pEm)->Cnt2)
    {
    case 0:
        break;
    case 1:
        G.pEm->Cdir_y += 0x50;
        break;
    case 2:
        G.pEm->Cdir_y -= 0x50;
        break;
    }
}

static VOID Em21_land_ck(VOID)
{
    if (G.pEm->Pos_y < EM21_FREE(G.pEm)->Base_y - 1800 && G.pEm->Ground == EM21_FREE(G.pEm)->Base_y)
    {
        Em21_r1_set(7);
    }
    else if (EM21_FREE(G.pEm)->Atk_cnt < 3)
    {
        Em21_r1_set(5);
    }
}

static VOID Em21_kage_set(VOID)
{
    ENEMY_WORK* pEm = G.pEm;    // the crow, for the shadow writes
    SHORT size;                 // half size of the shadow
    SHORT col;                  // grey level of the shadow
    ULONG rgb;                  // the shadow's colour word

    if (EM21_FREE(G.pEm)->Pl_dy >= 5200)
    {
        G.pEm->Life = -1;
    }
    else
    {
        G.pEm->Life = 0;
        // Pos_y - Ground is minus the height over the ground, so size and grey level fall as the
        // crow rises. The shadow is drawn subtractively: a lower grey darkens the floor less
        size = ((G.pEm->Pos_y - G.pEm->Ground) >> 4) + 400;
        if (size < 50)
        {
            size = 100;
        }
        pEm->Kage.Half_x = pEm->Kage.Half_z = size;
        col = ((G.pEm->Pos_y - G.pEm->Ground) >> 5) + 0x80;
        if (col < 0x20)
        {
            col = 0x20;
        }
        rgb = col << 16 | col << 8 | col;
        KAGE_RGB(pEm->Kage.Prim[0]) = rgb | (KAGE_RGB(pEm->Kage.Prim[0]) & 0xFF000000);
        KAGE_RGB(pEm->Kage.Prim[1]) = rgb | (KAGE_RGB(pEm->Kage.Prim[1]) & 0xFF000000);
    }
}

static VOID Em21_signal_ck(VOID)
{
    if ((G.Room_enemy_flg & EM21_SIG_GRAB) && G.pEm->Type < 0x80)
    {
        if (EM21_FREE(G.pEm)->Sig_sent)
        {
            G.Room_enemy_flg &= 0xFFF;
        }
        else if (G.pEm->Routine_1 >= 5)
        {
            Em21_r1_set(15);
        }
        EM21_FREE(G.pEm)->Sig_sent = 0;
    }
    if (G.Room_enemy_flg & EM21_SIG_RELEASE)
    {
        if (EM21_FREE(G.pEm)->Sig_sent)
        {
            G.Room_enemy_flg &= 0xFFF;
            Em21_r1_set(14);
        }
        else if (G.pEm->Routine_1 >= 4)
        {
            Em21_r1_set(14);
        }
        EM21_FREE(G.pEm)->Sig_sent = 0;
    }
    if (G.Room_enemy_flg & EM21_SIG_PL_DEAD)
    {
        if (EM21_FREE(G.pEm)->Sig_sent)
        {
            G.Room_enemy_flg = (G.Room_enemy_flg & 0xFFF) | EM21_SIG_FEED;
        }
        EM21_FREE(G.pEm)->Sig_sent = 0;
        if (G.pEm->Routine_1 >= 4 && G.pEm->Type != 0x80)
        {
            Em21_r1_set(17);
        }
    }
}

static VOID Em21_pl_blood_set(VOID)
{
    if (EM21_FREE(G.pEm)->Pl_dy < 1500)
    {
        Pl_move_vram_add(1, 10);
        Pl_move_vram_add(2, 10);
    }
    else if (EM21_FREE(G.pEm)->Pl_dy < 3000)
    {
        Pl_move_vram_add(3, 10);
        Pl_move_vram_add(4, 40);
        Pl_move_vram_add(6, 40);
        Pl_move_vram_add(5, 40);
    }
    else if (EM21_FREE(G.pEm)->Pl_dy < 3600)
    {
        Pl_move_vram_add(0, 8);
        Pl_move_vram_add(7, 40);
    }
}
