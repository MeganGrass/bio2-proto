/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM20.C
 */

#define _EM20_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ATTACK.H"
#include "ESP.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "OBA.H"
#include "PL_WEP.H"
#include "PLAYER.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"
#include "EM20.H"
#include "DEF\FLAG.H"

static VECTOR Em20_esp_ofs = { 0, 0, 0 };    // offset of the effects spawned at the dog's parts

static AT_SIZE Em20_at = { 0, -720, 0, 900, 720, 450 };    // hit size of the dog: radii 900 and 450, half height 720
static AT_SIZE* Em20_at_size = &Em20_at;                   // the hit size given to pAt_size

// routines by Routine_0
static CODE_PTR Em20_routine_0[8] =
{
    &Em20_Init,        // 0 //
    &Em20_Move,        // 1 //
    &Em20_Damage,      // 2 //
    &Em20_Die,         // 3 //
    &Em20_Scenario,    // 4 //
    &Em20_Scenario,    // 5 //
    &Em20_Scenario,    // 6 //
    &Em20_Dead         // 7 //
};

// Em20_Move: branch routines by Routine_1. The moves are 0 waiting, 1 getting up, 2 walking,
// 3 running, 4 howling, 5 threatening, 6 barking, 7 backing off, 8 leaping, 9 and 10 holding the
// player, 11 killing him, 12 recovering, 13 climbing and 14 jumping down a step; 15 is empty
static CODE_PTR Em20_br_tbl[16] =
{
    &Em20_mv00_br,    // 0 //
    &Em20_mv01_br,    // 1 //
    &Em20_mv02_br,    // 2 //
    &Em20_mv03_br,    // 3 //
    &Em20_mv04_br,    // 4 //
    &Em20_mv05_br,    // 5 //
    &Em20_mv06_br,    // 6 //
    &Em20_mv07_br,    // 7 //
    &Em20_mv08_br,    // 8 //
    &Em20_mv09_br,    // 9 //
    &Em20_mv0a_br,    // 10 //
    &Em20_mv0b_br,    // 11 //
    &Em20_mv0c_br,    // 12 //
    &Em20_mv0d_br,    // 13 //
    &Em20_mv0e_br,    // 14 //
    &Em20_mv0f_br     // 15 //
};

// Em20_Move: move routines by Routine_1
static CODE_PTR Em20_mv_tbl[16] =
{
    &Em20_mv00,    // 0 //
    &Em20_mv01,    // 1 //
    &Em20_mv02,    // 2 //
    &Em20_mv03,    // 3 //
    &Em20_mv04,    // 4 //
    &Em20_mv05,    // 5 //
    &Em20_mv06,    // 6 //
    &Em20_mv07,    // 7 //
    &Em20_mv08,    // 8 //
    &Em20_mv09,    // 9 //
    &Em20_mv0a,    // 10 //
    &Em20_mv0b,    // 11 //
    &Em20_mv0c,    // 12 //
    &Em20_mv0d,    // 13 //
    &Em20_mv0e,    // 14 //
    &Em20_mv0f     // 15 //
};

// Em20_mv08: Pl_move_vram_add copy numbers, by the player damage routine (2 or 3) and at random
static UCHAR Em20_pl_blood_tbl[2][2] =
{
    { 5, 7 },
    { 4, 6 }
};

// Em20_Damage: damage routines by Routine_1, the weapon number or blast value of the hit: a flinch
// (Em20_dm00) or a knockdown (Em20_dm01)
static CODE_PTR Em20_dm_tbl[22] =
{
    &Em20_dm00,    // 0 //
    &Em20_dm00,    // 1 //
    &Em20_dm00,    // 2 //
    &Em20_dm00,    // 3 //
    &Em20_dm00,    // 4 //
    &Em20_dm00,    // 5 //
    &Em20_dm00,    // 6 //
    &Em20_dm01,    // 7 //
    &Em20_dm01,    // 8 //
    &Em20_dm01,    // 9 //
    &Em20_dm01,    // 10 //
    &Em20_dm01,    // 11 //
    &Em20_dm00,    // 12 //
    &Em20_dm01,    // 13 //
    &Em20_dm01,    // 14 //
    &Em20_dm01,    // 15 //
    &Em20_dm01,    // 16 //
    &Em20_dm01,    // 17 //
    &Em20_dm01,    // 18 //
    &Em20_dm00,    // 19 //
    &Em20_dm00,    // 20 //
    &Em20_dm01     // 21 //
};

// Em20_Die: death routines by Routine_1, indexed as Em20_dm_tbl is
static CODE_PTR Em20_die_tbl[22] =
{
    &Em20_die01,    // 0 //
    &Em20_die01,    // 1 //
    &Em20_die01,    // 2 //
    &Em20_die01,    // 3 //
    &Em20_die01,    // 4 //
    &Em20_die01,    // 5 //
    &Em20_die01,    // 6 //
    &Em20_die00,    // 7 //
    &Em20_die00,    // 8 //
    &Em20_die00,    // 9 //
    &Em20_die00,    // 10 //
    &Em20_die00,    // 11 //
    &Em20_die01,    // 12 //
    &Em20_die00,    // 13 //
    &Em20_die00,    // 14 //
    &Em20_die00,    // 15 //
    &Em20_die00,    // 16 //
    &Em20_die00,    // 17 //
    &Em20_die00,    // 18 //
    &Em20_die01,    // 19 //
    &Em20_die01,    // 20 //
    &Em20_die00     // 21 //
};

// Em20_Scenario: scripted routines by Routine_1
static CODE_PTR Em20_sce_tbl[4] =
{
    &Em20_sce00,    // 0 //
    &Em20_sce01,    // 1 //
    &Em20_sce02,    // 2 //
    &Em20_sce03     // 3 //
};

// Pldamege_Em20: player routines by the player's Routine_1
static CODE_PTR Pldamage_Em20_tbl[2] = { &Em20_pldm00, &Em20_pldm00 };

static VECTOR Em20_pl_esp_ofs = { 0, 0, 0 };    // offset of the effects spawned at the player's parts

// Pldie_Em20: player routines by the player's Routine_1
static CODE_PTR Pldie_Em20_tbl[2] = { &Em20_pldie00, &Em20_pldie00 };

// Em20_run_motion_set: running motion turning one way, straight on and turning the other way
static UCHAR Em20_run_mot_tbl[3] = { 5, 3, 4 };

static VOID Em20(VOID)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
        {
            Em20_routine_0[G.pEm->Routine_0]();
            // collisions with the player, the other enemies and the room
            Oba_set_ofs(G.pEm);
            EM20_FREE(G.pEm)->Oba_hit = Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
            Oba_ck_em();
            EM20_FREE(G.pEm)->Sca_hit = Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
            // the neck follows the player's neck only while getting up and walking; in the other
            // moves its yaw stays with the body, and from Routine_0 2 on it is not turned
            if (G.pEm->Routine_0 < 2)
            {
                if (G.pEm->Routine_1 == 1 || G.pEm->Routine_1 == 2)
                {
                    G.pEm->Neck_flg = NECK_FLG_FREEZE_PITCH;
                }
                else
                {
                    G.pEm->Neck_flg = NECK_FLG_FREEZE_PITCH | NECK_FLG_LOCK_BODY_YAW;
                }
            }
            else
            {
                G.pEm->Neck_flg = NECK_FLG_DISABLE;
            }
            Rot_neck_em();
        }
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em20_Init(VOID)
{
    PARTS_W* parts;    // the dog's body parts

    // one word for Routine_0 to Routine_3: Routine_0 1, the others 0
    *(ULONG*)&G.pEm->Routine_0 = 1;
    G.pEm->Move_no = 1;
    G.pEm->Move_cnt = 0;
    G.pEm->unk096 = 0;
    G.pEm->Hokan_flg = 0;
    G.pEm->Dest_x = G.Player.Pos_x;
    G.pEm->Dest_z = G.Player.Pos_z;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 3;
    parts = G.pEm->pSin_parts_ptr;
    // neck turn: steps per frame (Add_dir) and largest angles (L_rot), 4096 = one turn
    parts[3].Free.Neck.Add_dir_y = 72;
    parts[3].Free.Neck.Add_dir_z = 48;
    parts[3].Free.Neck.L_rot_y = 912;
    parts[3].Free.Neck.N_rot_y = 0;
    parts[3].Free.Neck.N_rot_z = 0;
    parts[3].Free.Neck.L_rot_z = 312;
    G.pEm->Timer0 = 0;
    G.pEm->unk09E = 0;
    G.pEm->unk09F = 0;
    G.pEm->Down_cnt = 0;
    G.pEm->pAt_size = Em20_at_size;
    G.pEm->Be_flg &= 0x1FFFFFFF;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Kage_work_set(0, 0, 1000, 500, &G.pEm->Kage, 0x808080);
    G.pEm->Life = Em_life_tbl[G.pEm->Id - 0x10][Rnd() & 0xF];
    EM20_FREE(G.pEm)->Atck_wait = 0;
    EM20_FREE(G.pEm)->unk08 = 0;
    EM20_FREE(G.pEm)->Stuck_cnt = 0;
    EM20_FREE(G.pEm)->unk0E = 0;
    EM20_FREE(G.pEm)->Grab_flg = 0;
    EM20_FREE(G.pEm)->Howl_wait = 0;
    G.Room_enemy_flg = 0;
    if (G.pEm->Type == 0x40)
    {
        *(ULONG*)&G.pEm->Routine_0 = 4;
    }
    if (G.pEm->Type == 0x41)
    {
        *(ULONG*)&G.pEm->Routine_0 = 0x104;
    }
}

static VOID Em20_Move(VOID)
{
    EM20_FREE(G.pEm)->Sight = Sight_ck_pl();
    // 0 or 1 is a finished check, which updates the flag; 2 means no result this frame
    if ((EM20_FREE(G.pEm)->Sight >> 1) == 0)
    {
        EM20_FREE(G.pEm)->Sight_flg &= ~EM20_SIGHT_SEE_PL;
        EM20_FREE(G.pEm)->Sight_flg |= EM20_FREE(G.pEm)->Sight & EM20_SIGHT_SEE_PL;
    }
    EM20_FREE(G.pEm)->Pl_dist = SquareRoot0((G.Player.Pos_x - G.pEm->Pos_x) * (G.Player.Pos_x - G.pEm->Pos_x) +
                                            (G.Player.Pos_z - G.pEm->Pos_z) * (G.Player.Pos_z - G.pEm->Pos_z));
    Em20_br_tbl[G.pEm->Routine_1]();
    Em20_mv_tbl[G.pEm->Routine_1]();
    // Be_flg bits 29-31 say which weapon aims can hit the dog: down, level, up
    G.pEm->Be_flg &= 0x1FFFFFFF;
    if (G.pEm->Move_no != 1 && G.pEm->Move_no != 0x13)
    {
        G.pEm->Be_flg |= 0x40000000;
    }
    Em_atk_flg_set29(4000);
    if (EM20_FREE(G.pEm)->Atck_wait)
    {
        EM20_FREE(G.pEm)->Atck_wait--;
    }
    if (EM20_FREE(G.pEm)->Sca_hit)
    {
        EM20_FREE(G.pEm)->Stuck_cnt++;
    }
    else
    {
        EM20_FREE(G.pEm)->Stuck_cnt = 0;
    }
}

static VOID Em20_mv00_br(VOID)
{
    if (EM20_FREE(G.pEm)->Pl_dist < 4000 && (EM20_FREE(G.pEm)->Sight_flg & EM20_SIGHT_SEE_PL))
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    else if (EM20_FREE(G.pEm)->Pl_dist < 5000 && *(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    else if (EM20_FREE(G.pEm)->Pl_dist < 6000 && *(USHORT*)&G.Player.Routine_0 == PL_STATE_RUN)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    else if (G.Room_enemy_flg & EM20_ROOM_ALERT)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
}

static VOID Em20_mv00(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Timer0 = Rnd() + 300;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 0;
    }
    if (G.pEm->Timer0-- == 0)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
}

static VOID Em20_mv01_br(VOID)
{
}

static VOID Em20_mv01(VOID)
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
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3, 0x200);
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
            G.pEm->Routine_1 = 2;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em20_mv02_br(VOID)
{
    if (!G.Player.Damage_flg && Goto00_len_ck(2500, 0xC0, (VECTOR*)&G.Player.Pos_x) < 0)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
    }
    else if (EM20_FREE(G.pEm)->Pl_dist < 5000 && *(USHORT*)&G.Player.Routine_0 == PL_STATE_WEAPON &&
             EM20_FREE(G.pEm)->Stuck_cnt == 0)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
    }
    else if (EM20_FREE(G.pEm)->Pl_dist < 6000 && *(USHORT*)&G.Player.Routine_0 == PL_STATE_RUN &&
             EM20_FREE(G.pEm)->Stuck_cnt == 0)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
    }
    else if (EM20_FREE(G.pEm)->Howl_wait == 0 && G.Player.Life > 80 && EM20_FREE(G.pEm)->Pl_dist > 7000 &&
             (EM20_FREE(G.pEm)->Sight_flg & EM20_SIGHT_SEE_PL) && (Rnd() & 1) * (Rnd() & 1))
    {
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 0;
    }
    else if (G.Room_enemy_flg & EM20_ROOM_ALERT)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
    }
    // a floor step (Type bit 0 or 1 of the entry touched) whose direction, bits 4-7 of Sca_info,
    // is within 0x200 (45 degrees) of the heading
    else if ((G.pEm->Sca_info & 3) &&
             (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y) + 0x200) & 0xFFF) < 0x400)
    {
        EM20_FREE(G.pEm)->Step_type = G.pEm->pSca_hit_data->Type;
        EM20_FREE(G.pEm)->Step_up = G.pEm->Sca_info & 1;
        G.pEm->Routine_1 = 0xE - EM20_FREE(G.pEm)->Step_up;    // climb (13) or jump down (14)
        *(USHORT*)&G.pEm->Routine_2 = 0;                       // clears Routine_2 and Routine_3
    }
}

static VOID Em20_mv02(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = (Rnd() & 7) + 10;
        G.pEm->Routine_2 = 1;
        G.pEm->Timer0 = 0;
        G.pEm->unk09E = 0;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    if (EM20_FREE(G.pEm)->Stuck_cnt > 30)
    {
        // picked again when Timer0 wraps. unk09F keeps only the low byte, which a quarter turn
        // either way leaves unchanged, and is read back signed
        if (G.pEm->Timer0 == 0)
        {
            G.pEm->unk09F = G.pEm->Cdir_y + ((Rnd() & 1) ? 0x400 : -0x400);
        }
        G.pEm->Cdir_y += Goto01_ck((SCHAR)G.pEm->unk09F, 0x20);
        if (G.pEm->Timer0++ > 90)
        {
            G.pEm->Timer0 = 0;
        }
    }
    else
    {
        EM20_FREE(G.pEm)->Turn = (Rnd() & 0xF) + 1;
        Goto00((VECTOR*)&G.Player.Pos_x, EM20_FREE(G.pEm)->Turn);
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (EM20_FREE(G.pEm)->Howl_wait)
    {
        EM20_FREE(G.pEm)->Howl_wait--;
    }
    if (G.pEm->Move_cnt == 0 || G.pEm->Move_cnt == 30)
    {
        Snd_se_enem(6);
    }
    // one foot stays planted in each half of the walk cycle; Add_speedXZ then adds Spd_x, turned
    // 8 (under a degree) off the heading
    if (G.pEm->Move_cnt < 30)
    {
        Em20_Foot_set(0, 1);
    }
    else
    {
        Em20_Foot_set(0, 0);
    }
    Add_speedXZ(8);
}

static VOID Em20_mv03_br(VOID)
{
    if (EM20_FREE(G.pEm)->Atck_wait == 0 && Goto00_len_ck(3000, 0x180, (VECTOR*)&G.Player.Pos_x) < 0)
    {
        G.pEm->Routine_1 = 8;
        G.pEm->Routine_2 = 0;
        if (G.Player.Damage_flg)
        {
            G.pEm->Routine_1 = 6;
            if (G.Player.Life < 50)
            {
                G.pEm->Routine_1 = 5;
                if (Rnd() & 1)
                {
                    G.pEm->Routine_1 = 7;
                }
            }
        }
    }
    // a floor step it touches and faces, tested as in Em20_mv02_br
    else if ((G.pEm->Sca_info & 3) &&
             (((((G.pEm->Sca_info & 0xF0) << 4) - G.pEm->Cdir_y) + 0x200) & 0xFFF) < 0x400)
    {
        EM20_FREE(G.pEm)->Step_type = G.pEm->pSca_hit_data->Type;
        EM20_FREE(G.pEm)->Step_up = G.pEm->Sca_info & 1;
        G.pEm->Routine_1 = 0xE - EM20_FREE(G.pEm)->Step_up;
        *(USHORT*)&G.pEm->Routine_2 = 0;
    }
}

static VOID Em20_mv03(VOID)
{
    INT turn;    // turn toward the player this frame

    Em20_speed_up(20, 240);
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = (Rnd() & 0x3F) + 240;
        G.pEm->Routine_2 = 1;
        G.pEm->Timer0 = 0;
        G.pEm->unk09E = (Rnd() & 0xF) + 0x40;    // turn step toward the player
        G.pEm->unk09F = 0;                       // frames in a row with Sight_flg 0
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
    }
    // free, ready to leap and at full speed: turn by the large step; else by 0x10, or 0x40
    // against a wall. turn also picks the running motion below
    if (EM20_FREE(G.pEm)->Stuck_cnt == 0 && EM20_FREE(G.pEm)->Atck_wait == 0 && G.pEm->Spd_x >= 240)
    {
        turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
        Goto00((VECTOR*)&G.Player.Pos_x, (SCHAR)G.pEm->unk09E);
    }
    else
    {
        turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x10);
        if (EM20_FREE(G.pEm)->Sca_hit)
        {
            turn = Goto00_ck((VECTOR*)&G.Player.Pos_x, 0x40);
        }
        G.pEm->Cdir_y = turn + G.pEm->Cdir_y;
    }
    // after more than 60 frames within 5000, counted since the move began, it turns a second
    // time each frame while that near
    if (EM20_FREE(G.pEm)->Pl_dist < 5000)
    {
        if (++G.pEm->Timer0 > 60)
        {
            Goto00((VECTOR*)&G.Player.Pos_x, 0x40);
        }
    }
    if (EM20_FREE(G.pEm)->Sight_flg == 0)
    {
        if ((SCHAR)++G.pEm->unk09F == 6)
        {
            Em20_speed_down(30, 200);
        }
        if (EM20_FREE(G.pEm)->Stuck_cnt > 30)
        {
            G.pEm->Routine_1 = 2;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            return;
        }
    }
    else
    {
        G.pEm->unk09F = 0;
        G.pEm->Spd_x = 240;
        G.pEm->Dest_x = G.Player.Pos_x;
        G.pEm->Dest_z = G.Player.Pos_z;
    }
    Em20_run_motion_set(turn);
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    if (G.pEm->Move_cnt % 7 == 6)
    {
        Snd_se_enem(6);
    }
    Add_speedXZ(0);
}

static VOID Em20_mv04_br(VOID)
{
}

static VOID Em20_mv04(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0xB;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        EM20_FREE(G.pEm)->Howl_wait = 60;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        // the howl itself, motion 0xC
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no++;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        Snd_se_enem(2);
        G.Room_enemy_flg |= EM20_ROOM_ALERT;
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.Room_enemy_flg &= ~EM20_ROOM_ALERT;
        if (G.pEm->Life < 0)
        {
            // death routine 0 (Em20_die01) from step 1, the fall
            G.pEm->Routine_0 = 3;
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 1;
            Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[4].Workm, &Em20_esp_ofs);
            break;
        }
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no++;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 5:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em20_mv05_br(VOID)
{
}

static VOID Em20_mv05(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0xF;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        EM20_FREE(G.pEm)->Grab_flg = 1;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no++;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        Snd_se_enem(8);
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no++;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 5:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em20_mv06_br(VOID)
{
}

static VOID Em20_mv06(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x12;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 0;
        // fall through
    case 1:
        if (G.pEm->Move_cnt == 10 || G.pEm->Move_cnt == 25 || G.pEm->Move_cnt == 45)
        {
            Snd_se_enem(0);
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em20_mv07_br(VOID)
{
}

static VOID Em20_mv07(VOID)
{
    if (G.pEm->Move_cnt == 0 || G.pEm->Move_cnt == 27)
    {
        Snd_se_enem(6);
    }
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x13;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Spd_x = 20;
        // fall through
    case 1:
        EM20_FREE(G.pEm)->Turn = (Rnd() & 0xF) + 1;
        Goto00((VECTOR*)&G.Player.Pos_x, EM20_FREE(G.pEm)->Turn);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt < 13)
        {
            Em20_Foot_set(0, 1);
        }
        else
        {
            Em20_Foot_set(0, 0);
        }
        Add_speedXZ(0x800);
        break;
    case 2:
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em20_mv08_br(VOID)
{
}

static VOID Em20_mv08(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x14;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 240;
        Snd_se_enem(5);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3, 0x200);
        // from motion frame 13 the dog rises and speeds up
        if (G.pEm->Move_cnt >= 13)
        {
            G.pEm->Spd_x += 6;
            Add_speedXZ(0);
            G.pEm->Pos_y -= 220;
            // reaches him: within 2000 and 0x180 (about 34 degrees) of the heading. Cdir_ck is 1
            // when they head the same way, which picks hold 10 rather than 9 or, without a hold,
            // his damage routine 3 rather than 2
            if (!G.Player.Damage_flg && Goto00_len_ck(2000, 0x180, (VECTOR*)&G.Player.Pos_x) < 0)
            {
                G.Player.Life -= 10;
                if (EM20_FREE(G.pEm)->Grab_flg != 0 || G.Player.Life < 0)
                {
                    G.pEm->Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 9;
                    G.pEm->Routine_2 = 0;
                    G.pEm->Pos_y = G.pEm->Ground;
                    EM20_FREE(G.pEm)->Grab_flg = 0;
                }
                else
                {
                    Snd_se_enem(3);
                    G.pEm->Routine_2 = 5;
                    G.Player.Routine_0 = 2;
                    G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
                    G.Player.Routine_2 = 0;
                    G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
                    Pl_move_vram_add(Em20_pl_blood_tbl[G.Player.Routine_1 - 2][Rnd() & 1], 50);
                }
            }
        }
        break;
    case 2:
        // the descent; Timer0 is the height to lose
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 0x15;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = G.pEm->Ground - G.pEm->Pos_y;
        // fall through
    case 3:
        if (G.pEm->Move_cnt < 2)
        {
            Add_speedXZ(0);
            if (!G.Player.Damage_flg && Goto00_len_ck(2000, 0x180, (VECTOR*)&G.Player.Pos_x) < 0)
            {
                G.Player.Life -= 10;
                if (EM20_FREE(G.pEm)->Grab_flg != 0 || G.Player.Life < 0)
                {
                    G.pEm->Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 9;
                    G.pEm->Routine_2 = 0;
                    G.pEm->Pos_y = G.pEm->Ground;
                    EM20_FREE(G.pEm)->Grab_flg = 0;
                    break;
                }
                Snd_se_enem(3);
                G.pEm->Routine_2 = 5;
                G.Player.Routine_0 = 2;
                G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
                G.Player.Routine_2 = 0;
                G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
            }
        }
        else
        {
            G.pEm->Spd_x -= 3;
            Add_speedXZ(8);
            G.pEm->Pos_y += (SHORT)(G.pEm->Timer0 / 11);
            if (G.pEm->Ground < G.pEm->Pos_y)
            {
                G.pEm->Pos_y = G.pEm->Ground;
                G.pEm->Routine_2 = 4;
            }
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3, 0x200);
        break;
    case 4:
        EM20_FREE(G.pEm)->Atck_wait = 10;
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
        G.pEm->Pos_y = G.pEm->Ground;
        break;
    case 5:
        // the bounce off the player
        G.pEm->Routine_2 = 6;
        G.pEm->Move_no = 0x16;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Spd_x = 120;
        G.pEm->Timer0 = G.pEm->Ground - G.pEm->Pos_y;
        // fall through
    case 6:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3, 0x200);
        if (G.pEm->Move_cnt < 17)
        {
            G.pEm->Spd_x -= 3;
            Add_speedXZ(0x800);
            G.pEm->Pos_y += (SHORT)(G.pEm->Timer0 / 14);
            if (G.pEm->Ground < G.pEm->Pos_y)
            {
                G.pEm->Pos_y = G.pEm->Ground;
            }
        }
        break;
    case 7:
        EM20_FREE(G.pEm)->Atck_wait = 20;
        G.pEm->Routine_1 = 7;
        if (G.Player.Life < 50)
        {
            G.pEm->Routine_1 = 5;
        }
        if (Rnd() & 1)
        {
            G.pEm->Routine_1 = 6;
        }
        G.pEm->Routine_2 = 0;
        G.pEm->Pos_y = G.pEm->Ground;
        break;
    }
}

static VOID Em20_mv09_br(VOID)
{
}

static VOID Em20_mv09(VOID)
{
    UCHAR count;    // the down counter before this step

    switch (G.pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(3);
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x17;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // both play motions placed from the player's position (Null_pos_set), with the dog's
        // second sub motion data for the player
        G.Player.pEnemy_ptr = G.pEm;
        G.pEm->Base_pos_x = G.Player.Pos_x;
        G.pEm->Base_pos_z = G.Player.Pos_z;
        G.Player.Base_pos_x = G.Player.Pos_x;
        G.Player.Base_pos_z = G.Player.Pos_z;
        G.pEm->Be_flg |= 0x1000;    // Oba_ck_hit leaves a pair with bit 12 on both alone
        G.Player.Routine_0 = 5;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.Be_flg |= 0x1000;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x800);
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        // the struggle: unk09E counts down to the kill, Timer0 to the release
        G.pEm->Move_no = 0x18;
        G.pEm->Routine_2 = 3;
        G.pEm->Timer0 = 100;
        G.pEm->unk09E = 50;
        // fall through
    case 3:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0 || G.Player.Life < 0)
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 0;
        }
        else
        {
            G.pEm->Timer0 -= 1 + Gacha_ch() * 100;
            if (G.pEm->Timer0 < 0)
            {
                G.pEm->Routine_2 = 4;
                G.Player.Routine_2 = 4;    // starts the throw in Em20_pldm00
            }
        }
        break;
    case 4:
        // thrown off
        G.pEm->Move_no = 0x19;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09E = (Rnd() + 30) & 0x3F;    // frames to stay down
        // fall through
    case 5:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Routine_2 == 6)
        {
            Snd_se_enem(7);
        }
        break;
    case 6:
        G.pEm->Be_flg &= ~0x1000;
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0)
        {
            G.pEm->Routine_1 = 0xC;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em20_mv0a_br(VOID)
{
}

static VOID Em20_mv0a(VOID)
{
    UCHAR count;    // the down counter before this step

    switch (G.pEm->Routine_2)
    {
    case 0:
        Snd_se_enem(3);
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x1A;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.pEnemy_ptr = G.pEm;
        G.pEm->Base_pos_x = G.Player.Pos_x;
        G.pEm->Base_pos_z = G.Player.Pos_z;
        G.Player.Base_pos_x = G.Player.Pos_x;
        G.Player.Base_pos_z = G.Player.Pos_z;
        G.pEm->Be_flg |= 0x1000;
        G.Player.Routine_0 = 5;
        G.Player.Routine_1 = 1;
        G.Player.Routine_2 = 0;
        G.Player.Be_flg |= 0x1000;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        G.Player.Damage_flg |= DAMAGE_FLG_BUSY;
        Goto00((VECTOR*)&G.Player.Pos_x, 0x800);
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Move_no = 0x18;
        G.pEm->Routine_2 = 3;
        G.pEm->Timer0 = 100;
        G.pEm->unk09E = 50;
        // fall through
    case 3:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0 || G.Player.Life < 0)
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 0;
        }
        else
        {
            G.pEm->Timer0 -= 1 + Gacha_ch() * 100;
            if (G.pEm->Timer0 < 0)
            {
                G.pEm->Routine_2 = 4;
                G.Player.Routine_2 = 4;
            }
        }
        break;
    case 4:
        G.pEm->Move_no = 0x19;
        G.pEm->Routine_2 = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09E = (Rnd() + 30) & 0x3F;
        // fall through
    case 5:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Routine_2 == 6)
        {
            Snd_se_enem(7);
        }
        break;
    case 6:
        G.pEm->Be_flg &= ~0x1000;
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0)
        {
            G.pEm->Routine_1 = 0xC;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em20_mv0b_br(VOID)
{
}

static VOID Em20_mv0b(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x1B;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.Player.Routine_0 = 6;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Player.pEnemy_ptr = G.pEm;
        G.Player.pSub1_kan_t_ptr = G.pEm->pSub1_kan_t_ptr;
        G.Player.pSub1_seq_t_ptr = G.pEm->pSub1_seq_t_ptr;
        // fall through
    case 1:
        Null_pos_set(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr);
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        break;
    }
}

static VOID Em20_mv0c_br(VOID)
{
}

static VOID Em20_mv0c(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 8;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em20_mv0d_br(VOID)
{
}

static VOID Em20_mv0d(VOID)
{
    SHORT turn;    // turn toward the step this frame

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
        turn = Goto01_ck((G.pEm->Sca_info & 0xF0) << 4, 0x10);
        G.pEm->Cdir_y += turn;
        if (turn == 0)
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 9;
        G.pEm->Move_cnt = 0;
        G.pEm->Cdir_y = (G.pEm->Sca_info & 0xF0) << 4;
        // fall through
    case 3:
        // the motion carries the model up the step. The ground moves up a floor (1800, y points
        // down) at frame 18; at the end the work is moved up and 3100 forward, and Old_ is set
        // to the new position so the move does not count as movement
        if (G.pEm->Move_cnt == 18)
        {
            G.pEm->Kage.unk00 = 0xC1C;
            G.pEm->Ground -= 1800;
        }
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->nFloor++;
            G.pEm->Pos_y -= 1800;
            G.pEm->Spd_x = 0xC1C;
            G.pEm->Kage.unk00 = 0;
            Add_speedXZ(0);
            G.pEm->Old_x = G.pEm->Pos_x;
            G.pEm->Old_z = G.pEm->Pos_z;
            G.pEm->Old_y = G.pEm->Pos_y;
            G.pEm->Routine_2 = 4;
        }
        break;
    case 4:
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
        break;
    }
}

static VOID Em20_mv0e_br(VOID)
{
}

static VOID Em20_mv0e(VOID)
{
    SHORT turn;    // turn toward the step this frame
    UCHAR cnt;     // floors still to drop below the next one

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09F = G.pEm->Sca_info;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        turn = Goto01_ck(((SCHAR)G.pEm->unk09F & 0xF0) << 4, 0x10);
        G.pEm->Cdir_y += turn;
        if (turn == 0)
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 0xA;
        G.pEm->Move_cnt = 0;
        G.pEm->Cdir_y = (G.pEm->unk09F & 0xF0) << 4;
        G.pEm->Hokan_flg = 0;
        // fall through
    case 3:
        // at motion frame 10 skip to frame 14: the ground drops the floors, the work moves 1289
        // forward and 1016 down, and Timer0 takes the height left. Frames 14-19 then each lose
        // 1/8 of it, and frame 20 puts the dog on the ground
        if (G.pEm->Move_cnt == 10)
        {
            G.pEm->Hokan_flg = 7;
            G.pEm->Move_cnt = 14;
            cnt = (EM20_FREE(G.pEm)->Step_type & 0xC) >> 2;
            do
            {
                G.pEm->Ground += 1800;
                G.pEm->nFloor--;
            } while (cnt--);
            G.pEm->Spd_x = 1289;
            Add_speedXZ(0);
            G.pEm->Pos_y += 1016;
            G.pEm->Timer0 = G.pEm->Ground - G.pEm->Pos_y;
        }
        if (G.pEm->Move_cnt >= 14 && G.pEm->Move_cnt < 20)
        {
            G.pEm->Pos_y += G.pEm->Timer0 / 8;
            G.pEm->Spd_x = 300;
            Add_speedXZ(0);
        }
        if (G.pEm->Move_cnt == 20)
        {
            G.pEm->Pos_y = G.pEm->Ground;
        }
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200))
        {
            G.pEm->Routine_1 = 2;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

static VOID Em20_mv0f_br(VOID)
{
}

static VOID Em20_mv0f(VOID)
{
}

static VOID Em20_Damage(VOID)
{
    // in the air (y points down): fall by 1/12 of the starting height, kept in Timer0, a frame
    if (G.pEm->Pos_y < G.pEm->Ground)
    {
        if (G.pEm->Routine_3 == 0)
        {
            G.pEm->Routine_1 = 7;
            G.pEm->Timer0 = G.pEm->Ground - G.pEm->Pos_y;
        }
        G.pEm->Pos_y += (SHORT)(G.pEm->Timer0 / 12);
    }
    else
    {
        G.pEm->Pos_y = G.pEm->Ground;
    }
    Em20_dm_tbl[G.pEm->Routine_1]();
}

static VOID Em20_dm00(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 6;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Down_cnt = 0x8000;    // the falling bit of Fall_move, which the dog does not call
        Snd_se_enem(1);
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[1].Workm, &Em20_esp_ofs);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Pos_y = G.pEm->Ground;
        if (G.pEm->Life < 0)
        {
            G.pEm->Routine_0 = 3;
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 1;
        }
        else
        {
            G.pEm->Routine_0 = 1;
            G.pEm->Routine_1 = 7;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Damage_flg = 0;
        }
        break;
    }
}

static VOID Em20_dm01(VOID)
{
    UCHAR count;    // the down counter before this step

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Spd_x = 150;
        G.pEm->Down_cnt = 0x8000;
        G.pEm->unk09E = (Rnd() + 45) & 0x3F;
        Snd_se_enem(1);
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[0].Workm, &Em20_esp_ofs);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Spd_x -= 2;
        // the mask gives 0 or 0x80 (not 0 or 1), so the factor is 1 or -127; either gives half a
        // turn, and the dog slides backward whichever side the hit came from
        Add_speedXZ((1 - (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)) << 11);
        if (G.pEm->Routine_3 == 2)
        {
            Snd_se_enem(7);
        }
        break;
    case 2:
        G.pEm->Pos_y = G.pEm->Ground;
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0)
        {
            G.pEm->Routine_0 = 1;
            G.pEm->Routine_1 = 0xC;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
            G.pEm->Damage_flg = 0;
        }
        break;
    }
}

static VOID Em20_Die(VOID)
{
    if (G.pEm->Pos_y < G.pEm->Ground)
    {
        if (G.pEm->Routine_3 == 0)
        {
            G.pEm->Routine_1 = 7;
            G.pEm->Timer0 = G.pEm->Ground - G.pEm->Pos_y;
        }
        G.pEm->Pos_y += (SHORT)(G.pEm->Timer0 / 12);
    }
    else
    {
        G.pEm->Pos_y = G.pEm->Ground;
    }
    Em20_die_tbl[G.pEm->Routine_1]();
}

static VOID Em20_die00(VOID)
{
    KAGE_WORK* kage;    // the shadow
    UCHAR count;        // the down counter before this step

    switch (G.pEm->Routine_3)
    {
    case 0:
        // DAMAGE_FLG_REHIT on top of the hit's DAMAGE_FLG_BUSY: attacks skip the work from now on
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_3 = 1;
        G.pEm->Move_no = 7;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Spd_x = 150;
        G.pEm->Down_cnt = 0x8000;
        Snd_se_enem(4);
        Esp_call(0x2000, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr[0].Workm, &Em20_esp_ofs);
        Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        // fall through
    case 1:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        G.pEm->Spd_x -= 2;
        // always backward, as in Em20_dm01
        Add_speedXZ((1 - (G.pEm->Damage_flg & DAMAGE_FLG_BEHIND)) << 11);
        if (G.pEm->Routine_3 == 2)
        {
            Snd_se_enem(7);
        }
        break;
    case 2:
        G.pEm->Pos_y = G.pEm->Ground;
        *(ULONG*)&G.pEm->Routine_0 = 7;    // Routine_0 7, the others 0
        break;
    case 3:
        kage = &G.pEm->Kage;
        kage->Half_x += 8;
        kage->Half_z += 8;
        KAGE_RGB(kage->Prim[0]) = (KAGE_RGB(kage->Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(kage->Prim[1]) = (KAGE_RGB(kage->Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0)
        {
            G.pEm->Routine_3 = 4;
        }
        break;
    case 4:
        break;
    }
}

static VOID Em20_die01(VOID)
{
    KAGE_WORK* kage;    // the shadow
    UCHAR count;        // the down counter before this step

    switch (G.pEm->Routine_3)
    {
    case 0:
        // attacks skip the work from now on; run damage routine 0 first
        G.pEm->Damage_flg |= DAMAGE_FLG_REHIT;
        G.pEm->Routine_0 = 2;
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        Flg_on(G.SaveData.Enemy_flg, G.pEm->Em_set_flg);
        break;
    case 1:
        G.pEm->Pos_y = G.pEm->Ground;
        G.pEm->Routine_3 = 2;
        G.pEm->Move_no = 0xE;
        G.pEm->Move_cnt = 0;
        G.pEm->unk096 = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 2:
        G.pEm->Routine_3 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Routine_3 == 3)
        {
            Snd_se_enem(7);
        }
        break;
    case 3:
        *(ULONG*)&G.pEm->Routine_0 = 7;
        break;
    case 4:
        kage = &G.pEm->Kage;
        kage->Half_x += 8;
        kage->Half_z += 8;
        KAGE_RGB(kage->Prim[0]) = (KAGE_RGB(kage->Prim[0]) & 0xFF000000) | KAGE_BLOOD_RGB;
        KAGE_RGB(kage->Prim[1]) = (KAGE_RGB(kage->Prim[1]) & 0xFF000000) | KAGE_BLOOD_RGB;
        count = G.pEm->unk09E;
        G.pEm->unk09E--;
        if (count == 0)
        {
            G.pEm->Routine_3 = 5;
        }
        break;
    case 5:
        break;
    }
}

static VOID Em20_Scenario(VOID)
{
    Em20_sce_tbl[G.pEm->Routine_1]();
}

static VOID Em20_sce00(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        if (G.pEm->Type != 0x43)
        {
            break;
        }
        // busy and hit again: attacks skip the dog during the leap
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x14;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 240;
        Snd_se_enem(5);
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3, 0x200);
        if (G.pEm->Move_cnt >= 13)
        {
            G.pEm->Spd_x += 6;
            Add_speedXZ(0);
            G.pEm->Pos_y -= 20;
            G.pEm->Ground = 0;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 0x15;
        G.pEm->Move_cnt = 5;
        G.pEm->Hokan_flg = 7;
        G.pEm->Timer0 = 0;
        // fall through
    case 3:
        // fall, 30 faster each frame, to the ground; the motion loops from frame 5
        if (G.pEm->Move_cnt < 2)
        {
            Add_speedXZ(0);
        }
        else if (Jump_move(G.pEm->Spd_x, 0, -30, G.pEm->Ground))
        {
            G.pEm->Routine_2 = 4;
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, G.pEm->Routine_3, 0x200);
        if (G.pEm->Move_cnt == 0)
        {
            G.pEm->Move_cnt = 5;
        }
        break;
    case 4:
        EM20_FREE(G.pEm)->Atck_wait = 120;
        G.pEm->nFloor = 0;
        G.pEm->Damage_flg = 0;
        G.pEm->Type = 0;
        *(ULONG*)&G.pEm->Routine_0 = 0x201;    // Routine_0 1, Routine_1 2: walking
        G.pEm->Pos_y = G.pEm->Ground;
        break;
    }
}

static VOID Em20_sce01(VOID)
{
    KAGE_WORK* kage;    // the shadow

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 8;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        kage = &G.pEm->Kage;
        kage->Half_x += 300;
        kage->Half_z += 300;
        // fall through
    case 1:
        if (G.pEm->Type == 0x42)
        {
            G.pEm->Type = 0;
            *(ULONG*)&G.pEm->Routine_0 = 0xC01;    // Routine_0 1, Routine_1 0xC: recovering
            kage = &G.pEm->Kage;
            kage->Half_x -= 300;
            kage->Half_z -= 300;
        }
        break;
    }
}

static VOID Em20_sce02(VOID)
{
}

static VOID Em20_sce03(VOID)
{
}

static VOID Em20_Dead(VOID)
{
    KAGE_WORK* kage;    // the shadow
    UCHAR count;        // the down counter before this step

    switch (G.pEm->Routine_3)
    {
    case 0:
        G.pEm->unk09E = 90;
        G.pEm->Routine_3 = 1;
        G.pEm->Be_flg |= 2;
        G.pEm->Be_flg |= 0x40;
        // fall through
    case 1:
        kage = &G.pEm->Kage;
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

static VOID Em20_Foot_set(ULONG Mode, ULONG Foot_no)
{
    PARTS_W* parts;    // the dog's body parts, then the last part of the chosen foot
    MATRIX mat;        // world matrix of the foot in the new pose

    // compose the new pose down the leg (work, part 0, parts 9-11 or 12-14); Workm still holds
    // the foot's matrix of last frame, so moving the work by the difference keeps it in place
    parts = G.pEm->pSin_parts_ptr;
    CompM((MATRIX*)G.pEm->M, &parts->M, &mat);
    parts += Foot_no * 3 + 11;
    CompM(&mat, &parts[-2].M, &mat);
    CompM(&mat, &parts[-1].M, &mat);
    CompM(&mat, &parts->M, &mat);
    G.pEm->Pos_x -= mat.t[0] - parts->Workm.t[0];
    G.pEm->Pos_z -= mat.t[2] - parts->Workm.t[2];
}

static VOID Pldamege_Em20(VOID)
{
    Pldamage_Em20_tbl[G.Player.Routine_1]();
}

static VOID Em20_pldm00(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 0;
        G.Player.Move_no = G.Player.Routine_1 * 3;
        // snap his heading (G.pEm is the player here): Routine_1 0 turns toward the dog and then
        // adds half a turn, Routine_1 1 turns away with a negative step; both end facing away
        Goto00((VECTOR*)&G.Player.pEnemy_ptr->Pos_x, 0x800 - (G.Player.Routine_1 << 12));
        if (G.Player.Routine_1 == 0)
        {
            G.Player.Cdir_y += 0x800;
        }
        Snd_se_stad(0x04000001, (VECTOR*)&G.pEm->Pos_x);
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        G.Player.Routine_2 += Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 1;
        // fall through
    case 3:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        // set by the dog's release: throw it off
        G.Player.Routine_2 = 5;
        G.Player.Move_no = 2;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        Esp_call(0x1500, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em20_pl_esp_ofs);
        Pl_move_vram_add(0, 10);
        // fall through
    case 5:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, 0, 0x200))
        {
            G.Player.Routine_2 = 6;
            G.Player.Cdir_y += 0x800;
            G.Player.Be_flg &= ~0x1000;
        }
        break;
    case 6:
        // motion 0xB of his own motion data, played backwards
        G.Player.Routine_2 = 7;
        G.Player.Move_no = 0xB;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 7;
        // fall through
    case 7:
        G.Player.Routine_2 += Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 1, 0x200);
        break;
    case 8:
        G.Player.Damage_flg &= ~DAMAGE_FLG_BUSY;
        G.Player.Routine_0 = 1;
        G.Player.Routine_1 = 0;
        G.Player.Routine_2 = 0;
        G.Status_flg &= ~STAT_BG_HOLD;
        G.Status_flg &= ~STAT_PL_BUSY;
        break;
    }
}

static VOID Pldie_Em20(VOID)
{
    Pldie_Em20_tbl[G.Player.Routine_1]();
}

static VOID Em20_pldie00(VOID)
{
    KAGE_WORK* kage;    // the player's shadow
    INT count;          // the down counter before this step

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 4;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 0;
        G.Status_flg |= STAT_PL_BUSY | STAT_BG_HOLD;
        // fall through
    case 1:
        Null_pos_set((ENEMY_WORK*)&G.Player, (UCHAR*)G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr);
        if (G.Player.Move_cnt == 79)
        {
            Snd_se_walk(2, 0);
        }
        if (G.Player.Move_cnt == 58)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em20_pl_esp_ofs);
            Snd_se_stad(0x04030001, (VECTOR*)&G.pEm->Pos_x);
        }
        if (G.Player.Move_cnt == 41)
        {
            Esp_call(0x2000, G.pEm->Cdir_y, &G.Player.pSin_parts_ptr[8].Workm, &Em20_pl_esp_ofs);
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
        count = G.Player.unk09E;
        G.Player.unk09E = count - 1;
        if (count == 0)
        {
            G.Player.Routine_2 = 4;
        }
        break;
    case 4:
        break;
    }
}

static VOID Em20_speed_up(SHORT Add, SHORT Max)
{
    if (G.pEm->Spd_x < Max)
    {
        G.pEm->Spd_x += Add;
        if (G.pEm->Spd_x > Max)
        {
            G.pEm->Spd_x = Max;
        }
    }
}

static VOID Em20_speed_down(SHORT Sub, SHORT Min)
{
    if (G.pEm->Spd_x > Min)
    {
        G.pEm->Spd_x -= Sub;
        if (G.pEm->Spd_x < Min)
        {
            G.pEm->Spd_x = Min;
        }
    }
}

static VOID Em20_run_motion_set(SHORT Turn)
{
    UCHAR mot;    // the running motion for the way of the turn

    mot = Em20_run_mot_tbl[Turn ? ((Turn > 0) ? 2 : 0) : 1];
    if (G.pEm->Move_no != mot)
    {
        G.pEm->Move_no = mot;
    }
}
