/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM40.C
 */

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
#include "EM40.H"
#include "DEF\FLAG.H"

VOID Em40(VOID)
{
    VECTOR dest;                    // destination from Goal_x / Goal_z

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        if (!(G.pEm->Sc_id & 0x20))
        {
            Fall_move(-10, 20);
            dest.vx = SPL_FREE(G.pEm)->Goal_x;
            dest.vz = SPL_FREE(G.pEm)->Goal_z;
            dest.vy = 0;
            Root_ck(&dest, 0, 0);
            Em40_rtn0_tbl[G.pEm->Routine_0]();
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

VOID Em40_init(VOID)
{
    PARTS_W* parts;                // the character's body parts

    G.pEm->Routine_0 = 1;
    G.pEm->Be_flg |= 0x40000000;
    G.pEm->pAt_size = Em40_at_size;
    G.pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
    G.pEm->Life = -1;
    G.pEm->unk09E = 0x78;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 8;
    parts = G.pEm->pSin_parts_ptr;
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
    if (G.pEm->Sc_id & 0x40)
    {
        G.pEm->Routine_0 = 4;
        G.pEm->Routine_1 = 6;
    }
}

VOID Em40_near_ck(VOID)
{
    SHORT dir;                      // direction found by the enemy search

    if (Spl_near_em_ck(15000, &dir, 1500, 0))
    {
        SPL_DIST(G.pEm) = Spl_soba_pos_set(1500, dir, dir);
        G.pEm->Sc_id = 1;
    }
    else
    {
        SPL_DIST(G.pEm) = Spl_soba_pos_set(1500, dir, dir);
        G.pEm->Sc_id = 0;
    }
    Em40_think_tbl[G.pEm->Sc_id & 0xF]();
}

VOID Em40_r1(VOID)
{
    Em40_br_tbl[G.pEm->Routine_1]();
    Em40_mv_tbl[G.pEm->Routine_1]();
}

VOID Em40_r1b(VOID)
{
    Em40_br2_tbl[G.pEm->Routine_1]();
    Em40_mv2_tbl[G.pEm->Routine_1]();
}

VOID Em40_r2(VOID)
{
    Em40_step_tbl[G.pEm->Routine_2]();
}

VOID Em40_r2b(VOID)
{
    Em40_step_tbl[G.pEm->Routine_2]();
}

VOID Em40_sce(VOID)
{
    Em40_step_tbl[G.pEm->Routine_1]();
    if (G.pEm->Sce_flg & 1)
    {
        Foot_set_pl(0, 0);
    }
    if (G.pEm->Sce_flg & 2)
    {
        Foot_set_pl(0, 1);
    }
}
