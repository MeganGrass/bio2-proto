/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SPL_SCE.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "SPL_SCE.H"
#include "SPL_AUTO.H"
#include "MD_SUB.H"
#include "SND.H"
#include "SUB.H"
#include "OM.H"
#include "OMA.H"
#include "PL_WEP.H"
#include "JOINT.H"

// scripted routines, by Routine_1. Plc_dest sends a work to the walking and turning routines
// 4, 5, 7, 8 and 9 (PLC_*, SCENARIO.H). The walking routines 4 and 5 start the climbs 0x12 and
// 0x16, and a climb that finds a drop starts 0x18 or 0x17
static VOID (*Spl_sce[25])(VOID) =
{
    Spl_sce00,        // 0 //
    Spl_sce01,        // 1 //
    Spl_sce02,        // 2 //
    Spl_sce03,        // 3 //
    Spl_sce04,        // 4 //
    Spl_sce05,        // 5 //
    Spl_sce06,        // 6 //
    Spl_sce07,        // 7 //
    Spl_sce08,        // 8 //
    Spl_sce09,        // 9 //
    Spl_sce_m13,      // 10 //
    Spl_sce_m15_loop, // 11 //
    Spl_sce_m14,      // 12 //
    Spl_sce_m13_rev,  // 13 //
    Spl_sce_m17_loop, // 14 //
    Spl_sce_m16,      // 15 //
    Spl_sce_m19_loop, // 16 //
    Spl_sce_m18,      // 17 //
    Spl_sce_climb,    // 18 //
    Spl_sce_push,     // 19 //
    Spl_sce_none14,   // 20 //
    Spl_sce_none15,   // 21 //
    Spl_sce_climb,    // 22 //
    Spl_sce_drop,     // 23 //
    Spl_sce_drop // 24 //
};

VOID Spl_Scenario(VOID)
{
    if (G.pEm->Sce_flg & 0x10)
    {
        if (!(G.pEm->Sce_flg & 0x20))
        {
            Spl_sce[G.pEm->Routine_1]();
        }
    }
    else
    {
        Spl_sce[G.pEm->Routine_1]();
    }
    G.pEm->Sce_flg ^= 0x20;
    if (G.pEm->Sce_flg & 1)
    {
        Foot_set_pl(0, 0);
    }
    if (G.pEm->Sce_flg & 2)
    {
        Foot_set_pl(0, 1);
    }
}

VOID Spl_sce00(VOID)
{
    INT rev;                        // 1 to play backwards

    // steps: 0 set up, 1 play, 2 stopped at the end. Spl_sce01 to 03 are the same with
    // other motion data
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_cnt = 0;
        if (G.pEm->Sce_flg & 0x40)
        {
            G.pEm->Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(G.pEm->pRoom_kan_t_ptr, G.pEm->pRoom_seq_t_ptr, (UCHAR)G.pEm->Sce_flg >> 7, 0x200))
        {
            G.pEm->Routine_2 = 2;
            if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
            {
                G.pEm->Routine_2 = 1;
            }
        }
        else if (G.pEm->Sce_flg & SCE_FLG_DUAL_MOVE)
        {
            if (G.pEm->Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.pEm->pRoom_kan_t_ptr, G.pEm->pRoom_seq_t_ptr, rev, 0x200))
            {
                G.pEm->Routine_2 = 2;
                if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
                {
                    G.pEm->Routine_2 = 1;
                }
            }
        }
        break;
    case 2:
        break;
    }
}

VOID Spl_sce01(VOID)
{
    INT rev;                        // 1 to play backwards

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_cnt = 0;
        if (G.pEm->Sce_flg & 0x40)
        {
            G.pEm->Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, (UCHAR)G.pEm->Sce_flg >> 7, 0x200))
        {
            G.pEm->Routine_2 = 2;
            if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
            {
                G.pEm->Routine_2 = 1;
            }
        }
        else if (G.pEm->Sce_flg & SCE_FLG_DUAL_MOVE)
        {
            if (G.pEm->Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, rev, 0x200))
            {
                G.pEm->Routine_2 = 2;
                if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
                {
                    G.pEm->Routine_2 = 1;
                }
            }
        }
        break;
    case 2:
        break;
    }
}

VOID Spl_sce02(VOID)
{
    INT rev;                        // 1 to play backwards

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_cnt = 0;
        if (G.pEm->Sce_flg & 0x40)
        {
            G.pEm->Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, (UCHAR)G.pEm->Sce_flg >> 7, 0x200))
        {
            G.pEm->Routine_2 = 2;
            if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
            {
                G.pEm->Routine_2 = 1;
            }
        }
        else if (G.pEm->Sce_flg & SCE_FLG_DUAL_MOVE)
        {
            if (G.pEm->Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, rev, 0x200))
            {
                G.pEm->Routine_2 = 2;
                if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
                {
                    G.pEm->Routine_2 = 1;
                }
            }
        }
        break;
    case 2:
        break;
    }
}

VOID Spl_sce03(VOID)
{
    INT rev;                        // 1 to play backwards

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Hokan_flg = 7;
        G.pEm->Move_cnt = 0;
        if (G.pEm->Sce_flg & 0x40)
        {
            G.pEm->Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(G.pEm->pSub1_kan_t_ptr, G.pEm->pSub1_seq_t_ptr, (UCHAR)G.pEm->Sce_flg >> 7, 0x200))
        {
            G.pEm->Routine_2 = 2;
            if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
            {
                G.pEm->Routine_2 = 1;
            }
        }
        else if (G.pEm->Sce_flg & SCE_FLG_DUAL_MOVE)
        {
            if (G.pEm->Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.pEm->pSub1_kan_t_ptr, G.pEm->pSub1_seq_t_ptr, rev, 0x200))
            {
                G.pEm->Routine_2 = 2;
                if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
                {
                    G.pEm->Routine_2 = 1;
                }
            }
        }
        break;
    case 2:
        break;
    }
}

VOID Spl_sce04(VOID)
{
    LONG dx;                        // x from the destination
    LONG dz;                        // z from the destination

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Spd_x = Subpl_walk2[G.pEm->Id - 0x40][0];
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:    // turn on the spot until the destination is within 0x15E of the heading
        if (Goto00_xz_ck(G.pEm->Dest_x, G.pEm->Dest_z, 0x15E) == 0)
        {
            G.pEm->Routine_2 = 2;
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_dir2[G.pEm->Id - 0x40][1]);
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:    // walk
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_walk2[G.pEm->Id - 0x40][1]);
        Add_speedXZ(0);
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        // OMA's work type is the room object's; the check looks ahead of this work for a step
        // up or a drop
        if ((*(SCHAR*)&G.pEm->unk09F = Oma_Spl_updown_ck((OBJ_MODEL_WORK*)G.pEm)) != 0)
        {
            G.pEm->Routine_1 = 0x12;
            G.pEm->Routine_2 = 0;
            return;
        }
        dx = G.pEm->Pos_x - G.pEm->Dest_x;
        dz = G.pEm->Pos_z - G.pEm->Dest_z;
        if (SquareRoot0(dx * dx + dz * dz) < 100)
        {
            Flg_on(G.SaveData.Room_flg, G.pEm->Set_flg_no);
            G.pEm->Routine_1 = 6;
            G.pEm->Routine_2 = 0;
            if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
            {
                G.pEm->Routine_1 = 4;
                G.pEm->Routine_2 = 2;
            }
        }
        break;
    }
}

VOID Spl_sce05(VOID)
{
    LONG dx;                        // x from the destination
    LONG dz;                        // z from the destination

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Spd_x = Subpl_run2[G.pEm->Id - 0x40][0];
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        if (Goto00_xz_ck(G.pEm->Dest_x, G.pEm->Dest_z, 0x15E) == 0)
        {
            G.pEm->Routine_2 = 2;
            G.pEm->Move_no = 0;
            G.pEm->Move_cnt = 0;
            G.pEm->Hokan_flg = 7;
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_dir2[G.pEm->Id - 0x40][1]);
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(1, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:    // run. This step uses footstep 0, as walking does, and step 1 footstep 1
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_walk2[G.pEm->Id - 0x40][1]);
        Add_speedXZ(0);
        if ((*(SCHAR*)&G.pEm->unk09F = Oma_Spl_updown_ck((OBJ_MODEL_WORK*)G.pEm)) != 0)
        {
            G.pEm->Routine_1 = 0x16;
            G.pEm->Routine_2 = 0;
            return;
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        dx = G.pEm->Pos_x - G.pEm->Dest_x;
        dz = G.pEm->Pos_z - G.pEm->Dest_z;
        if (SquareRoot0(dx * dx + dz * dz) < 300)
        {
            Flg_on(G.SaveData.Room_flg, G.pEm->Set_flg_no);
            G.pEm->Routine_1 = 6;
            G.pEm->Routine_2 = 0;
            if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
            {
                G.pEm->Routine_1 = 5;
                G.pEm->Routine_2 = 2;
            }
        }
        break;
    }
}

VOID Spl_sce06(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        // Joint_move returns 1 at the end of the motion, which goes to the next step; the
        // routines below that add its result work the same way
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 2;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 3:
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}

VOID Spl_sce07(VOID)
{
    LONG dx;                        // x from the destination
    LONG dz;                        // z from the destination

    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = Subpl_back2[G.pEm->Id - 0x40][0];
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    // the negative turn rate turns the back to the destination; the work then moves
    // backwards, half a turn from its heading
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, -Subpl_back2[G.pEm->Id - 0x40][1]);
    Add_speedXZ(0x800);
    if (*G.pEm->pNow_seq & 0x4000)
    {
        Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    dx = G.pEm->Pos_x - G.pEm->Dest_x;
    dz = G.pEm->Pos_z - G.pEm->Dest_z;
    if (SquareRoot0(dx * dx + dz * dz) < 100)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
        Flg_on(G.SaveData.Room_flg, G.pEm->Set_flg_no);
        if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
        {
            G.pEm->Routine_1 = 7;
            G.pEm->Routine_2 = 2;
        }
    }
}

VOID Spl_sce08(VOID)
{
    LONG dx;                        // x from the destination
    LONG dz;                        // z from the destination

    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Spd_x = Subpl_ato2[G.pEm->Id - 0x40][0];
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 1;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, -Subpl_walk2[G.pEm->Id - 0x40][1]);
    Add_speedXZ(0x800);
    if (*G.pEm->pNow_seq & 0x4000)
    {
        Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    dx = G.pEm->Pos_x - G.pEm->Dest_x;
    dz = G.pEm->Pos_z - G.pEm->Dest_z;
    if (SquareRoot0(dx * dx + dz * dz) < 100)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
        Flg_on(G.SaveData.Room_flg, G.pEm->Set_flg_no);
        if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
        {
            G.pEm->Routine_1 = 8;
            G.pEm->Routine_2 = 2;
        }
    }
}

VOID Spl_sce09(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        if (Goto00_xz_ck(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_dir2[G.pEm->Id - 0x40][1]) == 0)
        {
            G.pEm->Routine_1 = 6;
            G.pEm->Routine_2 = 0;
            Flg_on(G.SaveData.Room_flg, G.pEm->Set_flg_no);
            if (G.pEm->Sce_flg & SCE_FLG_HOLD_STEP)
            {
                G.pEm->Routine_1 = 9;
                G.pEm->Routine_2 = 2;
            }
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_dir2[G.pEm->Id - 0x40][1]);
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}

VOID Spl_sce_m13(VOID)
{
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
        break;
    case 2:
        G.pEm->Routine_1 = 11;
        G.pEm->Routine_2 = 0;
        break;
    }
    Foot_set_pl(0, 1);
}

VOID Spl_sce_m15_loop(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x15;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Foot_set_pl(0, 1);
}

VOID Spl_sce_m14(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x14;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 11;
        G.pEm->Routine_2 = 0;
        break;
    }
    Foot_set_pl(0, 1);
}

VOID Spl_sce_m13_rev(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x13;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 1, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
        break;
    }
    Foot_set_pl(0, 1);
}

VOID Spl_sce_m17_loop(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x17;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Foot_set_pl(0, 1);
}

VOID Spl_sce_m16(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x16;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 14;
        G.pEm->Routine_2 = 0;
        break;
    }
    Foot_set_pl(0, 1);
}

VOID Spl_sce_m19_loop(VOID)
{
    if (G.pEm->Routine_2 == 0)
    {
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x19;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
    }
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    Foot_set_pl(0, 1);
}

VOID Spl_sce_m18(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0x18;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_1 = 16;
        G.pEm->Routine_2 = 0;
        break;
    }
    Foot_set_pl(0, 1);
}

VOID Spl_sce_climb(VOID)
{
    USHORT c;                       // the heading before this step toward a multiple of 0x400

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Spd_x = 75;
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        // square up. (UCHAR)(c >> 2) is a quarter of r = c & 0x3FF, the heading past a
        // multiple of a quarter turn. It is added when r is 0x200 or more and subtracted
        // below that; adding can carry past the next multiple, from where r shrinks again.
        // Done when r is below 0x20
        c = G.pEm->Cdir_y;
        G.pEm->Cdir_y = (c & 0x200) ? c + (UCHAR)(c >> 2) : c - (UCHAR)(c >> 2);
        if (!(G.pEm->Cdir_y & 0x3E0))
        {
            G.pEm->Routine_2 = 2;
            if (*(SCHAR*)&G.pEm->unk09F == 2)
            {
                if (G.pEm->Routine_1 == 0x12)
                {
                    G.pEm->Routine_1 = 0x18;
                    G.pEm->Routine_2 = 0;
                }
                else
                {
                    G.pEm->Routine_1 = 0x17;
                    G.pEm->Routine_2 = 0;
                }
            }
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 2;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 3:
        if (G.pEm->Move_cnt == 0x11)
        {
            G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        }
        // at frame 0x1D, move the work up to the next floor and forward, and set Old_x, Old_y
        // and Old_z too, so that this does not count as movement
        if (G.pEm->Move_cnt == 0x1D)
        {
            G.pEm->Spd_x = 1148;
            Add_speedXZ(0);
            G.pEm->Pos_y -= 1800;
            G.pEm->Ground -= 1800;
            G.pEm->nFloor++;
            G.pEm->Old_x = G.pEm->Pos_x;
            G.pEm->Old_z = G.pEm->Pos_z;
            G.pEm->Old_y = G.pEm->Pos_y;
        }
        if (G.pEm->Move_cnt == 0x25)
        {
            G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 4:
        if (G.pEm->Routine_1 == 0x12)
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
        }
        else
        {
            G.pEm->Routine_1 = 5;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

VOID Spl_sce_push(VOID)
{
    USHORT c;                       // the heading before this step toward a multiple of 0x400

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 0;
        // fall through
    case 1:
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        // square up, as in Spl_sce_climb
        c = G.pEm->Cdir_y;
        G.pEm->Cdir_y = (c & 0x200) ? c + (UCHAR)(c >> 2) : c - (UCHAR)(c >> 2);
        if (!(G.pEm->Cdir_y & 0x3E0))
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 0x11;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // go on squaring up during motion 0x11
        c = G.pEm->Cdir_y;
        if (c & 0x3E0)
        {
            if (c & 0x200)
            {
                G.pEm->Cdir_y = c + (UCHAR)(c >> 2);
            }
            else
            {
                G.pEm->Cdir_y = c - (UCHAR)(c >> 2);
            }
        }
        break;
    case 4:
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no = 0x12;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 5:
        if (G.pEm->Move_cnt == 1)
        {
            Snd_se_stad(0x2070000, (VECTOR*)&G.pEm->Pos_x);
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (*G.pEm->pNow_seq & 0x2000)
        {
            Foot_set_pl(0, 0);
        }
        if (Flg_ck(G.SaveData.Room_flg, G.pEm->Set_flg_no))
        {
            G.pEm->Routine_2 = 6;
            G.pEm->Move_no = 0x11;
            G.pEm->Move_cnt = 0;
        }
        break;
    case 6:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 1, 0x200);
        break;
    case 7:
        Snd_se_stad(0x2070000, (VECTOR*)&G.pEm->Pos_x);
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
        break;
    }
}

VOID Spl_sce_none14(VOID)
{
}

VOID Spl_sce_none15(VOID)
{
}

VOID Spl_sce_drop(VOID)
{
    SHORT n;                        // counter of an empty count-down
    SHORT m;                        // its value before the step

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 3;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Move_cnt == 0xD)
        {
            G.pEm->Routine_2 = 2;
        }
        break;
    case 2:    // leave the ledge: 800 forward and 500 down, then find the ground below
        G.pEm->Damage_flg |= DAMAGE_FLG_BUSY;
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 4;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Timer0 = 0;
        G.pEm->Spd_x = 800;
        Add_speedXZ(0);
        G.pEm->Pos_y += 500;
        G.pEm->Ground = Sca_get_ground(&G.pEm->Pos_x, 0, G.pEm->nFloor, 0x100);
        G.pEm->nFloor = G.pEm->Ground / -1800;
        G.pEm->Old_x = G.pEm->Pos_x;
        G.pEm->Old_z = G.pEm->Pos_z;
        G.pEm->Old_y = G.pEm->Pos_y;
        // fall through
    case 3:    // fall 90 in the first call and 50 more each next one
        G.pEm->Pos_y += 0x5A + G.pEm->Timer0++ * 50;
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        if (G.pEm->Ground - 800 < G.pEm->Pos_y)
        {
            G.pEm->Routine_2 = 4;
        }
        break;
    case 4:    // land
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 0;
        G.pEm->Pos_y = G.pEm->Ground;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        if (G.pEm->Water < G.pEm->Pos_y)
        {
            // an empty count-down
            n = 4;
            do
            {
                m = n;
                n--;
            } while (m != 0);
        }
        // fall through
    case 5:
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        break;
    case 6:
        if (G.pEm->Routine_1 == 0x18)
        {
            G.pEm->Routine_1 = 4;
            G.pEm->Routine_2 = 0;
        }
        else
        {
            G.pEm->Routine_1 = 5;
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}
