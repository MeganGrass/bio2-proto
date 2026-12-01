/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PL_SCE.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "MAIN.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "SPL_SCE.H"
#include "SND.H"
#include "SUB.H"
#include "PL_SCE.H"

// the player's script routines, by G.Player.Routine_1. Entries 4, 5 and 7-9 are this file's
// own; the others are SPL_SCE routines, which act on G.pEm (the player while Player_move runs).
// Pl_sce00 to Pl_sce03 and Pl_sce06 are not in the table, and nothing calls them
CODE_PTR Plc_rtn_tbl[25] =
{
    (CODE_PTR)Spl_sce00,           // 0 //
    (CODE_PTR)Spl_sce01,           // 1 //
    (CODE_PTR)Spl_sce02,           // 2 //
    (CODE_PTR)Spl_sce03,           // 3 //
    (CODE_PTR)Pl_sce04,            // 4 //
    (CODE_PTR)Pl_sce05,            // 5 //
    (CODE_PTR)Spl_sce06,           // 6 //
    (CODE_PTR)Pl_sce07,            // 7 //
    (CODE_PTR)Pl_sce08,            // 8 //
    (CODE_PTR)Pl_sce09,            // 9 //
    (CODE_PTR)Spl_sce_m13,         // 10 //
    (CODE_PTR)Spl_sce_m15_loop,    // 11 //
    (CODE_PTR)Spl_sce_m14,         // 12 //
    (CODE_PTR)Spl_sce_m13_rev,     // 13 //
    (CODE_PTR)Spl_sce_m17_loop,    // 14 //
    (CODE_PTR)Spl_sce_m16,         // 15 //
    (CODE_PTR)Spl_sce_m19_loop,    // 16 //
    (CODE_PTR)Spl_sce_m18,         // 17 //
    (CODE_PTR)Spl_sce_climb,       // 18 //
    (CODE_PTR)Spl_sce_push,        // 19 //
    (CODE_PTR)Spl_sce_none14,      // 20 //
    (CODE_PTR)Spl_sce_none15,      // 21 //
    (CODE_PTR)Spl_sce_climb,       // 22 //
    (CODE_PTR)Spl_sce_drop,        // 23 //
    (CODE_PTR)Spl_sce_drop         // 24 //
};

VOID Pl_Scenario(VOID)
{
    // bit 0x10 halves the speed: bit 0x20, toggled below, lets every other call through. The
    // feet are held on every call
    if (G.Player.Sce_flg & 0x10)
    {
        if (!(G.Player.Sce_flg & 0x20))
        {
            Plc_rtn_tbl[G.Player.Routine_1]();
        }
    }
    else
    {
        Plc_rtn_tbl[G.Player.Routine_1]();
    }
    G.Player.Sce_flg ^= 0x20;
    if (G.Player.Sce_flg & 1)
    {
        Foot_set_pl(0, 0);
    }
    if (G.Player.Sce_flg & 2)
    {
        Foot_set_pl(0, 1);
    }
}

VOID Pl_sce00(VOID)
{
    INT rev;                        // the advance direction, 1 when Sce_flg bit 0x80 is set

    switch (G.Player.Routine_2)
    {
    case 0:     // start, easing in unless Sce_flg bit 0x40 is set
        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        if (G.Player.Sce_flg & 0x40)
        {
            G.Player.Hokan_flg = 0;
        }
        // fall through
    case 1:     // play
        // (UCHAR)Sce_flg >> 7 is bit 0x80: play backwards
        if (Joint_move(G.Player.pRoom_kan_t_ptr, G.Player.pRoom_seq_t_ptr, (UCHAR)G.Player.Sce_flg >> 7, 0x200))
        {
            G.Player.Routine_2 = 2;
            if (G.Player.Sce_flg & PLC_END_LOOP)
            {
                G.Player.Routine_2 = 1;
            }
        }
        else if (G.Player.Sce_flg & PLC_TWICE)
        {
            if (G.Player.Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.Player.pRoom_kan_t_ptr, G.Player.pRoom_seq_t_ptr, rev, 0x200))
            {
                G.Player.Routine_2 = 2;
                if (G.Player.Sce_flg & PLC_END_LOOP)
                {
                    G.Player.Routine_2 = 1;
                }
            }
        }
        break;
    case 2:     // finished: nothing more is played
        break;
    }
}

VOID Pl_sce01(VOID)
{
    INT rev;                        // the advance direction, 1 when Sce_flg bit 0x80 is set

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        if (G.Player.Sce_flg & 0x40)
        {
            G.Player.Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, (UCHAR)G.Player.Sce_flg >> 7, 0x200))
        {
            G.Player.Routine_2 = 2;
            if (G.Player.Sce_flg & PLC_END_LOOP)
            {
                G.Player.Routine_2 = 1;
            }
        }
        else if (G.Player.Sce_flg & PLC_TWICE)
        {
            if (G.Player.Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, rev, 0x200))
            {
                G.Player.Routine_2 = 2;
                if (G.Player.Sce_flg & PLC_END_LOOP)
                {
                    G.Player.Routine_2 = 1;
                }
            }
        }
        break;
    case 2:
        break;
    }
}

VOID Pl_sce02(VOID)
{
    INT rev;                        // the advance direction, 1 when Sce_flg bit 0x80 is set

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        if (G.Player.Sce_flg & 0x40)
        {
            G.Player.Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, (UCHAR)G.Player.Sce_flg >> 7, 0x200))
        {
            G.Player.Routine_2 = 2;
            if (G.Player.Sce_flg & PLC_END_LOOP)
            {
                G.Player.Routine_2 = 1;
            }
        }
        else if (G.Player.Sce_flg & PLC_TWICE)
        {
            if (G.Player.Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, rev, 0x200))
            {
                G.Player.Routine_2 = 2;
                if (G.Player.Sce_flg & PLC_END_LOOP)
                {
                    G.Player.Routine_2 = 1;
                }
            }
        }
        break;
    case 2:
        break;
    }
}

VOID Pl_sce03(VOID)
{
    INT rev;                        // the advance direction, 1 when Sce_flg bit 0x80 is set

    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Hokan_flg = 7;
        G.Player.Move_cnt = 0;
        if (G.Player.Sce_flg & 0x40)
        {
            G.Player.Hokan_flg = 0;
        }
        // fall through
    case 1:
        if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, (UCHAR)G.Player.Sce_flg >> 7, 0x200))
        {
            G.Player.Routine_2 = 2;
            if (G.Player.Sce_flg & PLC_END_LOOP)
            {
                G.Player.Routine_2 = 1;
            }
        }
        else if (G.Player.Sce_flg & PLC_TWICE)
        {
            if (G.Player.Sce_flg & 0x80)
            {
                rev = 1;
            }
            else
            {
                rev = 0;
            }
            if (Joint_move(G.Player.pSub1_kan_t_ptr, G.Player.pSub1_seq_t_ptr, rev, 0x200))
            {
                G.Player.Routine_2 = 2;
                if (G.Player.Sce_flg & PLC_END_LOOP)
                {
                    G.Player.Routine_2 = 1;
                }
            }
        }
        break;
    case 2:
        break;
    }
}

VOID Pl_sce04(VOID)
{
    LONG dx;                        // x distance to the destination
    LONG dz;                        // z distance to the destination

    switch (G.Player.Routine_2)
    {
    case 0:     // start
        G.Player.Spd_x = 0x4B;
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 5;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        // fall through
    case 1:     // turn on the spot, up to 0x60 a frame, until within 0x15E of the heading
        if (Goto00_xz_ck(G.Player.Dest_x, G.Player.Dest_z, 0x15E) == 0)
        {
            G.Player.Routine_2 = 2;
        }
        Goto00_xz(G.Player.Dest_x, G.Player.Dest_z, 0x60);
        // frame word bit 14: a footstep; bit 12 picks the foot, giving its part number, 4 or 7
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:     // walk there, steering up to 0x30 a frame
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Goto00_xz(G.Player.Dest_x, G.Player.Dest_z, 0x30);
        Add_speedXZ(0);
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        dx = G.Player.Pos_x - G.Player.Dest_x;
        dz = G.Player.Pos_z - G.Player.Dest_z;
        if (SquareRoot0(dx * dx + dz * dz) < 100)
        {
            Flg_on(G.SaveData.Room_flg, G.Player.Set_flg_no);
            G.Player.Routine_1 = 6;
            G.Player.Routine_2 = 0;
            if (G.Player.Sce_flg & PLC_END_LOOP)
            {
                G.Player.Routine_1 = 4;
                G.Player.Routine_2 = 2;
            }
        }
        break;
    }
}

VOID Pl_sce05(VOID)
{
    LONG dx;                        // x distance to the destination
    LONG dz;                        // z distance to the destination

    switch (G.Player.Routine_2)
    {
    case 0:     // start; the speed is not used before step 2
        G.Player.Spd_x = 200;
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 5;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        // fall through
    case 1:     // turn on the spot as Pl_sce04 does, then change to the running motion
        if (Goto00_xz_ck(G.Player.Dest_x, G.Player.Dest_z, 0x15E) == 0)
        {
            G.Player.Routine_2 = 2;
            G.Player.Move_no = 0;
            G.Player.Move_cnt = 0;
            G.Player.Hokan_flg = 7;
        }
        Goto00_xz(G.Player.Dest_x, G.Player.Dest_z, 0x60);
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:     // run there, steering up to 0x48 a frame, with the walking foot step sound
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Goto00_xz(G.Player.Dest_x, G.Player.Dest_z, 0x48);
        Add_speedXZ(0);
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        dx = G.Player.Pos_x - G.Player.Dest_x;
        dz = G.Player.Pos_z - G.Player.Dest_z;
        if (SquareRoot0(dx * dx + dz * dz) < 300)
        {
            Flg_on(G.SaveData.Room_flg, G.Player.Set_flg_no);
            G.Player.Routine_1 = 6;
            G.Player.Routine_2 = 0;
            if (G.Player.Sce_flg & PLC_END_LOOP)
            {
                G.Player.Routine_1 = 5;
                G.Player.Routine_2 = 2;
            }
        }
        break;
    }
}

VOID Pl_sce06(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 1;
        G.Player.Move_cnt = 0;
        G.Player.unk096 = 0;
        G.Player.Hokan_flg = 7;
        // fall through
    case 1:
        G.Player.Routine_2 += Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.Player.Routine_2 = 3;
        G.Player.Move_no = 2;
        G.Player.Hokan_flg = 7;
        // fall through
    case 3:
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}

VOID Pl_sce07(VOID)
{
    LONG dx;                        // x distance to the destination
    LONG dz;                        // z distance to the destination

    if (G.Player.Routine_2 == 0)
    {
        G.Player.Spd_x = 0x46;
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    }
    // a negative turn step turns the player away from the destination; a speed direction of
    // 0x800 (half a turn) then moves backwards, toward it
    Goto00_xz(G.Player.Dest_x, G.Player.Dest_z, -0x30);
    Add_speedXZ(0x800);
    if (*G.Player.pNow_seq & 0x4000)
    {
        Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
    }
    Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
    dx = G.Player.Pos_x - G.Player.Dest_x;
    dz = G.Player.Pos_z - G.Player.Dest_z;
    if (SquareRoot0(dx * dx + dz * dz) < 100)
    {
        G.Player.Routine_1 = 6;
        G.Player.Routine_2 = 0;
        Flg_on(G.SaveData.Room_flg, G.Player.Set_flg_no);
        if (G.Player.Sce_flg & PLC_END_LOOP)
        {
            G.Player.Routine_1 = 7;
            G.Player.Routine_2 = 2;
        }
    }
}

VOID Pl_sce08(VOID)
{
    LONG dx;                        // x distance to the destination
    LONG dz;                        // z distance to the destination

    if (G.Player.Routine_2 == 0)
    {
        G.Player.Spd_x = 0x46;
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 0;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
    }
    Goto00_xz(G.Player.Dest_x, G.Player.Dest_z, -0x30);
    Add_speedXZ(0x800);
    if (*G.Player.pNow_seq & 0x4000)
    {
        Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
    }
    Joint_move(G.Player.pKan_t_ptr, G.Player.pSeq_t_ptr, 0, 0x200);
    dx = G.Player.Pos_x - G.Player.Dest_x;
    dz = G.Player.Pos_z - G.Player.Dest_z;
    if (SquareRoot0(dx * dx + dz * dz) < 100)
    {
        G.Player.Routine_1 = 6;
        G.Player.Routine_2 = 0;
        Flg_on(G.SaveData.Room_flg, G.Player.Set_flg_no);
        if (G.Player.Sce_flg & PLC_END_LOOP)
        {
            G.Player.Routine_1 = 8;
            G.Player.Routine_2 = 2;
        }
    }
}

VOID Pl_sce09(VOID)
{
    switch (G.Player.Routine_2)
    {
    case 0:     // start
        G.Player.Routine_2 = 1;
        G.Player.Move_no = 5;
        G.Player.Move_cnt = 0;
        G.Player.Hokan_flg = 7;
        // fall through
    case 1:     // turn on the spot; step 2, where the looping end stays, has no case
        // once within a step of the heading, the Goto00_xz call below completes the turn
        if (Goto00_xz_ck(G.Player.Dest_x, G.Player.Dest_z, 0x60) == 0)
        {
            G.Player.Routine_1 = 6;
            G.Player.Routine_2 = 0;
            Flg_on(G.SaveData.Room_flg, G.Player.Set_flg_no);
            if (G.Player.Sce_flg & PLC_END_LOOP)
            {
                G.Player.Routine_1 = 9;
                G.Player.Routine_2 = 2;
            }
        }
        Goto00_xz(G.Player.Dest_x, G.Player.Dest_z, 0x60);
        if (*G.Player.pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.Player.pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.Player.pSub0_kan_t_ptr, G.Player.pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}
