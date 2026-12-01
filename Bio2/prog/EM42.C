/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM42.C
 */

#define _EM42_C_
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "ROOT_CK.H"
#include "OBA.H"
#include "SCA.H"
#include "PL_WEP.H"
#include "SPL_AUTO.H"
#include "SPL_SCE.H"
#include "EM42.H"
#include "DEF\FLAG.H"

static AT_SIZE Em42_at = { 0, -1530, 0, 450, 1530, 450 };    // hit size: centre 1530 up, radius 450, half height 1530
static AT_SIZE* Em42_at_size = &Em42_at;                     // the hit size given to pAt_size

// routines by Routine_0
static CODE_PTR Em42_routine_0[5] =
{
    &Em42_Init,      // 0 //
    &Em42_Move,      // 1 //
    &Em42_Damage,    // 2 //
    &Em42_Die,       // 3 //
    &Spl_Scenario    // 4 //
};

// move types by the work's Type & 0xF. Em42_Move also sets Type to 1 while it finds an enemy. That reads past this
// table: entry 1 is the word that follows it, the first of Em42_br_tbl00, so only Spl_auto_mv00_br runs, and no
// move routine
static CODE_PTR Em42_move_tbl[1] = { &Em42_Move_type00 };

// Routine_1 is the character's state in a move type. Each frame the state's branch routine may choose another state,
// then the move routine of the state now in Routine_1 runs. The states: 0 wait, 1 walk, 2 turn to the player,
// 3 walk at half speed, 4 turn (Spl_auto_mv04: to the player's heading; Spl_auto_mv04_1: toward the player), 5 run,
// 6 play motions 6 and 7, 7 walk backward

// Em42_Move_type00: branch routines by Routine_1
static CODE_PTR Em42_br_tbl00[8] =
{
    &Spl_auto_mv00_br,    // 0 //
    &Spl_auto_mv01_br,    // 1 //
    &Spl_auto_mv02_br,    // 2 //
    &Spl_auto_mv03_br,    // 3 //
    &Spl_auto_mv04_br,    // 4 //
    &Spl_auto_mv05_br,    // 5 //
    &Spl_auto_mv06_br,    // 6 //
    &Spl_auto_mv07_br     // 7 //
};

// Em42_Move_type00: move routines by Routine_1
static CODE_PTR Em42_mv_tbl00[8] =
{
    &Spl_auto_mv00,    // 0 //
    &Spl_auto_mv01,    // 1 //
    &Spl_auto_mv02,    // 2 //
    &Spl_auto_mv03,    // 3 //
    &Spl_auto_mv04,    // 4 //
    &Spl_auto_mv05,    // 5 //
    &Spl_auto_mv06,    // 6 //
    &Spl_auto_mv07     // 7 //
};

// Em42_Move_type01: branch routines by Routine_1
static CODE_PTR Em42_br_tbl01[8] =
{
    &Spl_auto_mv00_br_1,    // 0 //
    &Spl_auto_mv01_br,      // 1 //
    &Spl_auto_mv02_br,      // 2 //
    &Spl_auto_mv03_br,      // 3 //
    &Spl_auto_mv04_br_1,    // 4 //
    &Spl_auto_mv05_br,      // 5 //
    &Spl_auto_mv06_br,      // 6 //
    &Spl_auto_mv07_br       // 7 //
};

// Em42_Move_type01: move routines by Routine_1
static CODE_PTR Em42_mv_tbl01[8] =
{
    &Spl_auto_mv00,      // 0 //
    &Spl_auto_mv01,      // 1 //
    &Spl_auto_mv02,      // 2 //
    &Spl_auto_mv03,      // 3 //
    &Spl_auto_mv04_1,    // 4 //
    &Spl_auto_mv05,      // 5 //
    &Spl_auto_mv06,      // 6 //
    &Spl_auto_mv07       // 7 //
};

// scripted routines, by Routine_2 in Em42_Damage and Em42_Die, by Routine_1 in Em42_Scenario
static CODE_PTR Em42_sce_tbl[10] =
{
    &Spl_sce00,    // 0 //
    &Spl_sce01,    // 1 //
    &Spl_sce02,    // 2 //
    &Spl_sce03,    // 3 //
    &Spl_sce04,    // 4 //
    &Spl_sce05,    // 5 //
    &Spl_sce06,    // 6 //
    &Spl_sce07,    // 7 //
    &Spl_sce08,    // 8 //
    &Spl_sce09     // 9 //
};

static VOID Em42(VOID)
{
    VECTOR dest;    // route destination, from Goal_x and Goal_z

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
        {
            // in a fall, y (downward) changes each frame by -10 + 20 * the frames fallen before it
            Fall_move(-10, 20);
            dest.vx = SPL_FREE(G.pEm)->Goal_x;
            dest.vz = SPL_FREE(G.pEm)->Goal_z;
            dest.vy = 0;
            // the route search updates Dest_x / Dest_z, the point states 1, 3 and 5 head for
            Root_ck(&dest, 0, 0);
            Em42_routine_0[G.pEm->Routine_0]();
            // push the character out of the player, the other enemies and the room's collision entries (pass 4)
            Oba_set_ofs(G.pEm);
            Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm);
            Oba_ck_em();
            Sca_ck_hit((VECTOR*)&G.pEm->Pos_x, G.pEm->pAt_size->W, 4);
            Rot_neck();
            Em_seq_sound();
        }
    }
    MulKage(&G.pEm->Kage, G.pEm->Ground);
}

static VOID Em42_Init(VOID)
{
    PARTS_W* parts;    // the character's body parts

    G.pEm->Routine_0 = 1;
    // for an Id of 0x40 or more, as here, Weapon_at_ck still returns 0 and does no damage
    G.pEm->Be_flg |= 0x40000000;    // one of bits 29-31: Weapon_at_ck needs one of them shared with the player
    G.pEm->pAt_size = Em42_at_size;
    G.pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;    // the work Rot_neck looks at
    G.pEm->Life = -1;
    G.pEm->unk09E = 0x78;    // Spl_auto_mv06's hold count, which that routine sets again when it starts
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 8;
    parts = G.pEm->pSin_parts_ptr;
    // how Rot_neck turns the neck, part 8: turn per frame (Add_dir) and largest turn (L_rot) about y and z, 4096 =
    // one turn. N_rot is the turn it has added so far
    parts[8].Free.Neck.Add_dir_y = 64;
    parts[8].Free.Neck.Add_dir_z = 48;
    parts[8].Free.Neck.L_rot_y = 712;
    parts[8].Free.Neck.N_rot_y = 0;
    parts[8].Free.Neck.N_rot_z = 0;
    parts[8].Free.Neck.L_rot_z = 312;
    G.pEm->Move_no = 2;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    G.pEm->Damage_flg = 0;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Kage_work_set(0, 0, 600, 700, &G.pEm->Kage, 0x808080);
    // Type bit 6: start in the scripted routine Spl_sce06 (motion 1, then motion 2 over and over)
    if (G.pEm->Type & 0x40)
    {
        G.pEm->Routine_0 = 4;
        G.pEm->Routine_1 = 6;
    }
}

static VOID Em42_Move(VOID)
{
    SHORT dir;    // angle of the first candidate point from the player's heading

    // the two candidates are at dir and -dir, mirror images across the player's line of heading, and the one nearer
    // to the character is taken. With an enemy found, dir points from it to the player, so the first is on the
    // player's far side from the enemy. With none, dir is half a turn: both are straight behind the player
    if (Spl_near_em_ck(15000, &dir, 0x800, 0))
    {
        SPL_DIST(G.pEm) = Spl_soba_pos_set(1500, dir, -dir);
        G.pEm->Type = 1;
    }
    else
    {
        SPL_DIST(G.pEm) = Spl_soba_pos_set(1500, dir, -dir);
        G.pEm->Type = 0;
    }
    Em42_move_tbl[G.pEm->Type & 0xF]();
}

static VOID Em42_Move_type00(VOID)
{
    Em42_br_tbl00[G.pEm->Routine_1]();
    Em42_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em42_Move_type01(VOID)
{
    Em42_br_tbl01[G.pEm->Routine_1]();
    Em42_mv_tbl01[G.pEm->Routine_1]();
}

static VOID Em42_Damage(VOID)
{
    Em42_sce_tbl[G.pEm->Routine_2]();
}

static VOID Em42_Die(VOID)
{
    Em42_sce_tbl[G.pEm->Routine_2]();
}

static VOID Em42_Scenario(VOID)
{
    Em42_sce_tbl[G.pEm->Routine_1]();
    if (G.pEm->Sce_flg & 1)
    {
        Foot_set_pl(0, 0);
    }
    if (G.pEm->Sce_flg & 2)
    {
        Foot_set_pl(0, 1);
    }
}
