/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM45.C
 */

#define _EM45_C_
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
#include "ATTACK.H"
#include "SPL_AUTO.H"
#include "SPL_SCE.H"
#include "EM45.H"
#include "DEF\FLAG.H"

static AT_SIZE Em45_at = { 0, -1440, 0, 500, 1440, 500 };    // hit size: centre 1440 up, radius 500, half height 1440
static AT_SIZE* Em45_at_size = &Em45_at;                     // the hit size given to pAt_size

// routines by Routine_0
static CODE_PTR Em45_routine_0[5] =
{
    &Em45_Init,      // 0 //
    &Em45_Move,      // 1 //
    &Em45_Damage,    // 2 //
    &Em45_Die,       // 3 //
    &Spl_Scenario    // 4 //
};

// move types by the work's Type & 0xF
static CODE_PTR Em45_move_tbl[1] = { &Em45_Move_type00 };

// Routine_1 is the character's state: its branch routine may choose another state, then the move routine of the state
// now in Routine_1 runs. The states: 0 wait, 1 walk, 2 turn to the player. Only these have entries, but
// Spl_auto_mv01_br can also choose 3 and 5, and all three branch routines choose 6 while G.Player.Damage_flg is not
// 0. For those states the index runs on into the tables that follow

// Em45_Move_type00: branch routines by Routine_1
static CODE_PTR Em45_br_tbl00[3] =
{
    &Spl_auto_mv00_br,    // 0 //
    &Spl_auto_mv01_br,    // 1 //
    &Spl_auto_mv02_br     // 2 //
};

// Em45_Move_type00: move routines by Routine_1
static CODE_PTR Em45_mv_tbl00[3] =
{
    &Spl_auto_mv00,    // 0 //
    &Spl_auto_mv01,    // 1 //
    &Spl_auto_mv02     // 2 //
};

// the tables of Em45_Move_type01 have no entries: both stand at the start of Em45_sce_tbl
static CODE_PTR Em45_br_tbl01[] = { };    // branch routines by Routine_1
static CODE_PTR Em45_mv_tbl01[] = { };    // move routines by Routine_1

// scripted routines, by Routine_2 in Em45_Damage and Em45_Die, by Routine_1 in Em45_Scenario
static CODE_PTR Em45_sce_tbl[10] =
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

static VOID Em45(VOID)
{
    SHORT dx;    // x from the character to the player, cut to 16 bits
    SHORT dz;    // z from the character to the player, cut to 16 bits

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Type & 0x20))
        {
            dx = G.Player.Pos_x - G.pEm->Pos_x;
            dz = G.Player.Pos_z - G.pEm->Pos_z;
            SPL_DIST(G.pEm) = SquareRoot0(dx * dx + dz * dz);
            // in a fall, y (downward) changes each frame by -10 + 20 * the frames fallen before it
            Fall_move(-10, 20);
            // the route search toward the player updates Dest_x / Dest_z, the point state 1 walks to
            Root_ck((VECTOR*)&G.Player.Pos_x, 0, 0);
            Em45_routine_0[G.pEm->Routine_0]();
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

static VOID Em45_Init(VOID)
{
    PARTS_W* parts;    // the character's body parts

    G.pEm->Routine_0 = 1;
    // for an Id of 0x40 or more, as here, Weapon_at_ck still returns 0 and does no damage
    G.pEm->Be_flg |= 0x40000000;    // one of bits 29-31: Weapon_at_ck needs one of them shared with the player
    G.pEm->pAt_size = Em45_at_size;
    G.pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;    // the work Rot_neck looks at
    G.pEm->Life = -1;
    G.pEm->unk09E = 0x78;    // Spl_auto_mv06's hold count; this character's tables do not name that routine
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

static VOID Em45_Move(VOID)
{
    Em45_move_tbl[G.pEm->Type & 0xF]();
    Em_atk_flg_set(3000);
}

static VOID Em45_Move_type00(VOID)
{
    Em45_br_tbl00[G.pEm->Routine_1]();
    Em45_mv_tbl00[G.pEm->Routine_1]();
}

static VOID Em45_Move_type01(VOID)
{
    Em45_br_tbl01[G.pEm->Routine_1]();
    Em45_mv_tbl01[G.pEm->Routine_1]();
}

static VOID Em45_Damage(VOID)
{
    Em45_sce_tbl[G.pEm->Routine_2]();
}

static VOID Em45_Die(VOID)
{
    Em45_sce_tbl[G.pEm->Routine_2]();
}

static VOID Em45_Scenario(VOID)
{
    Em45_sce_tbl[G.pEm->Routine_1]();
    if (G.pEm->Sce_flg & 1)
    {
        Foot_set_pl(0, 0);
    }
    if (G.pEm->Sce_flg & 2)
    {
        Foot_set_pl(0, 1);
    }
}
