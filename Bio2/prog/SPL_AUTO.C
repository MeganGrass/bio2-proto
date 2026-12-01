/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SPL_AUTO.C
 */

#define SPL_AUTO_C      // selects Spl_soba_pos_set with its parameters
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "SPL_AUTO.H"
#include "MD_SUB.H"
#include "SND.H"
#include "MOJIDISP.H"
#include "JOINT.H"
#include "DEF\FLAG.H"

// walking, per character id - 0x40: {speed, turn rate}
UCHAR Subpl_walk2[16][2] =
{
    { 0x4B, 0x30 }, // 0 //
    { 0x4B, 0x30 }, // 1 //
    { 0x4B, 0x30 }, // 2 //
    { 0x4B, 0x30 }, // 3 //
    { 0x46, 0x30 }, // 4 //
    { 0x46, 0x30 }, // 5 //
    { 0x46, 0x30 }, // 6 //
    { 0x46, 0x30 }, // 7 //
    { 0x4B, 0x30 }, // 8 //
    { 0x4B, 0x30 }, // 9 //
    { 0x4B, 0x30 }, // 10 //
    { 0x32, 0x30 }, // 11 //
    { 0x32, 0x30 }, // 12 //
    { 0x46, 0x30 }, // 13 //
    { 0x46, 0x30 }, // 14 //
    { 0x32, 0x30 } // 15 //
};

// walking backward, per character id - 0x40: {speed, turn rate}
UCHAR Subpl_back2[16][2] =
{
    { 0x46, 0x30 }, // 0 //
    { 0x46, 0x30 }, // 1 //
    { 0x46, 0x30 }, // 2 //
    { 0x46, 0x30 }, // 3 //
    { 0x41, 0x30 }, // 4 //
    { 0x41, 0x30 }, // 5 //
    { 0x41, 0x30 }, // 6 //
    { 0x41, 0x30 }, // 7 //
    { 0x46, 0x30 }, // 8 //
    { 0x46, 0x30 }, // 9 //
    { 0x46, 0x30 }, // 10 //
    { 0x23, 0x30 }, // 11 //
    { 0x23, 0x30 }, // 12 //
    { 0x41, 0x30 }, // 13 //
    { 0x41, 0x30 }, // 14 //
    { 0x23, 0x30 } // 15 //
};

// turning, per character id - 0x40: {speed, turn rate}
UCHAR Subpl_dir2[16][2] =
{
    { 0x00, 0x60 }, // 0 //
    { 0x00, 0x60 }, // 1 //
    { 0x00, 0x60 }, // 2 //
    { 0x00, 0x60 }, // 3 //
    { 0x00, 0x60 }, // 4 //
    { 0x00, 0x60 }, // 5 //
    { 0x00, 0x60 }, // 6 //
    { 0x00, 0x60 }, // 7 //
    { 0x00, 0x60 }, // 8 //
    { 0x00, 0x60 }, // 9 //
    { 0x00, 0x60 }, // 10 //
    { 0x00, 0x50 }, // 11 //
    { 0x00, 0x50 }, // 12 //
    { 0x00, 0x60 }, // 13 //
    { 0x00, 0x60 }, // 14 //
    { 0x00, 0x50 } // 15 //
};

// stepping backward, per character id - 0x40: {speed, turn rate}
UCHAR Subpl_ato2[16][2] =
{
    { 0x3C, 0x30 }, // 0 //
    { 0x3C, 0x30 }, // 1 //
    { 0x3C, 0x30 }, // 2 //
    { 0x3C, 0x30 }, // 3 //
    { 0x37, 0x30 }, // 4 //
    { 0x37, 0x30 }, // 5 //
    { 0x37, 0x30 }, // 6 //
    { 0x37, 0x30 }, // 7 //
    { 0x3C, 0x30 }, // 8 //
    { 0x3C, 0x30 }, // 9 //
    { 0x3C, 0x30 }, // 10 //
    { 0x1E, 0x28 }, // 11 //
    { 0x1E, 0x28 }, // 12 //
    { 0x37, 0x30 }, // 13 //
    { 0x37, 0x30 }, // 14 //
    { 0x1E, 0x28 } // 15 //
};

// running, per character id - 0x40: {speed, turn rate}
UCHAR Subpl_run2[16][2] =
{
    { 0xC8, 0x48 }, // 0 //
    { 0xC8, 0x48 }, // 1 //
    { 0xC8, 0x48 }, // 2 //
    { 0xC8, 0x48 }, // 3 //
    { 0xD2, 0x48 }, // 4 //
    { 0xD2, 0x48 }, // 5 //
    { 0xD2, 0x48 }, // 6 //
    { 0xD2, 0x48 }, // 7 //
    { 0xC8, 0x48 }, // 8 //
    { 0xC8, 0x48 }, // 9 //
    { 0xC8, 0x48 }, // 10 //
    { 0x78, 0x40 }, // 11 //
    { 0x78, 0x40 }, // 12 //
    { 0xD2, 0x48 }, // 13 //
    { 0xD2, 0x48 }, // 14 //
    { 0x78, 0x40 } // 15 //
};

VOID Spl_auto_mv00_br(VOID)
{
    if (SPL_DIST(G.pEm) > 1500)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    // Goto00_xz_ck returns 0 only when the point is within the angle given
    if (Goto00_xz_ck(G.Player.Pos_x, G.Player.Pos_z, 0x4B0))
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
    if (G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv00_br_1(VOID)
{
    if (SPL_DIST(G.pEm) > 200)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
    if (Goto00_xz_ck(G.Player.Pos_x, G.Player.Pos_z, 0x4B0))
    {
        G.pEm->Routine_1 = 2;
        G.pEm->Routine_2 = 0;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv00_br_2(VOID)
{
    if (SPL_DIST(G.pEm) > 200)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv00(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 2;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}

VOID Spl_auto_mv01_br(VOID)
{
    if (SPL_DIST(G.pEm) < 500)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 1;
    }
    if (Goto00_xz_ck(SPL_FREE(G.pEm)->Goal_x, SPL_FREE(G.pEm)->Goal_z, 0x400))
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 1;
    }
    if (SPL_DIST(G.pEm) > 3000)
    {
        G.pEm->Routine_1 = 5;
        G.pEm->Routine_2 = 0;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
    if (G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv01(VOID)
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
        G.pEm->Spd_x = Subpl_walk2[G.pEm->Id - 0x40][0];
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_walk2[G.pEm->Id - 0x40][1]);
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        break;
    }
}

VOID Spl_auto_mv02_br(VOID)
{
    if (Goto00_xz_ck(G.Player.Pos_x, G.Player.Pos_z, 0x40) == 0)
    {
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = 0;
    }
    if (SPL_DIST(G.pEm) > 2000)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 1;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
    if (G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv02(VOID)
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
        G.pEm->Cdir_y += Goto00_xz_ck(G.Player.Pos_x, G.Player.Pos_z, Subpl_dir2[G.pEm->Id - 0x40][1]);
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}

VOID Spl_auto_mv03_br(VOID)
{
    if (Goto00_xz_ck(SPL_FREE(G.pEm)->Goal_x, SPL_FREE(G.pEm)->Goal_z, 0x200) == 0
        && SPL_DIST(G.pEm) > 1000)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 1;
    }
    if (SPL_DIST(G.pEm) < 100 && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 1;
    }
    if (SPL_DIST(G.pEm) < 300 && G.pEm->Id != 0x4B)
    {
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 1;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
    if (G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv03_br_1(VOID)
{
    if (Goto00_xz_ck(SPL_FREE(G.pEm)->Goal_x, SPL_FREE(G.pEm)->Goal_z, 0x200) == 0
        && SPL_DIST(G.pEm) > 1000)
    {
        G.pEm->Routine_1 = 1;
        G.pEm->Routine_2 = 1;
    }
    if (SPL_DIST(G.pEm) < 500)
    {
        G.pEm->Routine_1 = 4;
        G.pEm->Routine_2 = 1;
    }
}

VOID Spl_auto_mv03(VOID)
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
        G.pEm->Spd_x = Subpl_walk2[G.pEm->Id - 0x40][0] >> 1;
        // in these routines bit 14 of the motion's frame word marks a footstep, and bit 12
        // picks the foot: part 4 when set, else part 7
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_walk2[G.pEm->Id - 0x40][1]);
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        break;
    }
}

VOID Spl_auto_mv04_br(VOID)
{
    if (Goto01_ck(G.Player.Cdir_y, Subpl_dir2[G.pEm->Id - 0x40][1]) == 0)
    {
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = 0;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
    if (G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv04(VOID)
{
    INT d;                          // turn step towards the player's direction
    SHORT* pDir;                    // the player's direction

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 5;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        // fall through
    case 1:
        pDir = &G.Player.Cdir_y;
        d = Goto01_ck(*pDir, Subpl_dir2[G.pEm->Id - 0x40][1] << 1);
        G.pEm->Cdir_y = d + G.pEm->Cdir_y;
        if ((SHORT)d == 0)
        {
            G.pEm->Cdir_y = *pDir;
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}

VOID Spl_auto_mv05_br(VOID)
{
    if (SPL_DIST(G.pEm) < 1000)
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
    }
    if (Goto00_xz_ck(SPL_FREE(G.pEm)->Goal_x, SPL_FREE(G.pEm)->Goal_z, 0x400))
    {
        G.pEm->Routine_1 = 3;
        G.pEm->Routine_2 = 0;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
    if (G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv05(VOID)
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
        G.pEm->Spd_x = Subpl_run2[G.pEm->Id - 0x40][0];
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(1, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Goto00_xz(G.pEm->Dest_x, G.pEm->Dest_z, Subpl_run2[G.pEm->Id - 0x40][1]);
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        Add_speedXZ(0);
        break;
    }
}

VOID Spl_auto_mv06_br(VOID)
{
    if (G.Room_player_flg & ROOM_PF_FIRE)
    {
        G.pEm->unk09E = 0x78;
    }
}

VOID Spl_auto_mv06(VOID)
{
    INT c;                          // unk09E before it is counted down

    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 6;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->unk09E = 0x78;
        // fall through
    case 1:
        // Joint_move returns 1 at the end of the motion, which goes to the next step
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 2:
        G.pEm->Routine_2 = 3;
        G.pEm->Move_no = 7;
        // fall through
    case 3:    // hold: loop motion 7 until unk09E runs out
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        c = G.pEm->unk09E;
        G.pEm->unk09E = c - 1;
        if (c == 0)
        {
            G.pEm->Routine_2 = 4;
        }
        break;
    case 4:
        G.pEm->Routine_2 = 5;
        G.pEm->Move_no = 6;
        G.pEm->Move_cnt = 0;
        // fall through
    case 5:    // motion 6 backwards, unless the player fires again
        if ((G.Room_player_flg & ROOM_PF_FIRE) == 0)
        {
            if (Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 1, 0x200))
            {
                G.pEm->Routine_1 = 0;
                G.pEm->Routine_2 = 0;
            }
        }
        else
        {
            G.pEm->Routine_2 = 0;
        }
        break;
    }
}

VOID Spl_auto_mv04_br_1(VOID)
{
    if (Goto00_xz_ck(G.Player.Pos_x, G.Player.Pos_z, Subpl_dir2[G.pEm->Id - 0x40][1]) == 0)
    {
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = 0;
    }
    if ((G.Room_player_flg & ROOM_PF_FIRE) && G.pEm->Id == 0x4B)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
    if (G.Player.Damage_flg)
    {
        G.pEm->Routine_1 = 6;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv04_1(VOID)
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
        Goto00_xz(G.Player.Pos_x, G.Player.Pos_z, Subpl_dir2[G.pEm->Id - 0x40][1] << 1);
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    }
}

VOID Spl_auto_mv07_br(VOID)
{
    if (G.Player.Damage_flg == 0)
    {
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = 0;
    }
}

VOID Spl_auto_mv07(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = Subpl_ato2[G.pEm->Id - 0x40][0];
        // fall through
    case 1:
        G.pEm->Cdir_y += Goto00_xz_ck(G.Player.Pos_x, G.Player.Pos_z, Subpl_ato2[G.pEm->Id - 0x40][1]);
        if (*G.pEm->pNow_seq & 0x4000)
        {
            Snd_se_walk(0, 7 - ((*G.pEm->pNow_seq & 0x1000) >> 12) * 3);
        }
        Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // half a turn from the heading: backwards
        Add_speedXZ(0x800);
        break;
    }
}

VOID Spl_dm04(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Routine_2 = 1;
        G.pEm->Move_no = 0;
        G.pEm->Move_cnt = 0;
        G.pEm->Hokan_flg = 7;
        G.pEm->Spd_x = 300;
        // Timer0 keeps the direction of the slide: away from the player
        G.pEm->Timer0 = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, G.Player.Pos_x, G.Player.Pos_z);
        G.pEm->Timer0 -= 0x800;
        // fall through
    case 1:
        G.pEm->Spd_x -= 30;
        if (G.pEm->Spd_x < 0)
        {
            G.pEm->Spd_x = 0;
        }
        G.pEm->Routine_2 += Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
        // Add_speedXZ takes the angle relative to the heading
        Add_speedXZ((SHORT)(G.pEm->Timer0 - G.pEm->Cdir_y));
        break;
    case 2:
        G.pEm->Routine_0 = 1;
        G.pEm->Routine_1 = 0;
        G.pEm->Routine_2 = 0;
        break;
    }
}

ULONG Spl_soba_pos_set(SHORT ll, SHORT dir, SHORT dir2)
{
    MATRIX Tm;                      // rotation to the offset's direction
    SVECTOR Tsv0;                   // rotation angles
    SVECTOR Tsv1;                   // offset ll along x
    SVECTOR Tsv2;                   // first offset, rotated
    SVECTOR Tsv3;                   // second offset, rotated
    ULONG L_max;                    // distance to the nearer point
    ULONG Tmp;                      // distance to the second point
    SHORT dx;                       // x from a point to the character
    SHORT dz;                       // z from a point to the character
    SHORT* pCdir;                   // the player's direction

    // each point is the player's position plus (ll, 0, 0) turned about y to the player's
    // heading plus dir or dir2
    pCdir = &G.Player.Cdir_y;
    Tsv0.vy = *pCdir + dir;
    Tsv0.vx = Tsv0.vz = 0;
    RotMatrix(&Tsv0, &Tm);
    Tsv1.vx = ll;
    Tsv1.vy = Tsv1.vz = 0;
    ApplyMatrixSV(&Tm, &Tsv1, &Tsv2);
    dx = G.pEm->Pos_x - (G.Player.Pos_x + Tsv2.vx);
    dz = G.pEm->Pos_z - (G.Player.Pos_z + Tsv2.vz);
    L_max = SquareRoot0(dx * dx + dz * dz);
    Tsv0.vy = *pCdir + dir2;
    RotMatrix(&Tsv0, &Tm);
    ApplyMatrixSV(&Tm, &Tsv1, &Tsv3);
    dx = G.pEm->Pos_x - (G.Player.Pos_x + Tsv3.vx);
    dz = G.pEm->Pos_z - (G.Player.Pos_z + Tsv3.vz);
    Tmp = SquareRoot0(dx * dx + dz * dz);
    SPL_FREE(G.pEm)->Goal_x = G.Player.Pos_x + Tsv2.vx;
    SPL_FREE(G.pEm)->Goal_z = G.Player.Pos_z + Tsv2.vz;
    if (Tmp < L_max)
    {
        L_max = Tmp;
        SPL_FREE(G.pEm)->Goal_x = G.Player.Pos_x + Tsv3.vx;
        SPL_FREE(G.pEm)->Goal_z = G.Player.Pos_z + Tsv3.vz;
    }
    return L_max;
}

VOID Spl_rno_disp(VOID)
{
    Print8(0xD0000C, 0, " %2d ", G.pEm->Routine_0);
    Print8(0xD0002C, 0, " %2d ", G.pEm->Routine_1);
    Print8(0xD0004C, 0, " %2d ", G.pEm->Routine_2);
    Print8(0xD0006C, 0, " %2d ", G.pEm->Routine_3);
    Print8(0xD0008C, 0, " t%2x ", G.pEm->Type);
}

UCHAR Spl_near_em_ck(ULONG range, SHORT* pDir, SHORT dir, UCHAR mode)
{
    UCHAR found;                    // slot of the nearest enemy + 1, 0 = none
    UCHAR n;                        // active enemies left to check
    INT i;                          // slot number
    LONG x;                         // x from the character to the enemy
    LONG z;                         // z from the character to the enemy
    ULONG Dist;                     // distance to the enemy
    ULONG min;                      // smallest distance so far
    ENEMY_WORK* pWork;              // enemy work

    found = 0;
    i = 0;
    min = range;
    *pDir = dir;
    n = G.Enemy_num;
    pWork = G.Enemy;
    // with one work in use, there is nothing to look for beside G.pEm. n counts the works
    // in use that are left; free slots are skipped without counting
    if (n != 1)
    {
        while (n != 0)
        {
            if (!(pWork->Be_flg & 1))
            {
                i++;
                pWork++;
                continue;
            }
            if (pWork->Id < 0x40)
            {
                x = pWork->Pos_x - G.pEm->Pos_x;
                z = pWork->Pos_z - G.pEm->Pos_z;
                Dist = SquareRoot0(x * x + z * z);
                if (pWork->Life >= 0 && Dist < min)
                {
                    min = Dist;
                    found = i + 1;
                }
            }
            i++;
            pWork++;
            n--;
        }
        if (found != 0)
        {
            goto hit;
        }
    }
    return 0;
hit:
    pWork = &G.Enemy[found - 1];
    if (mode == 0)
    {
        *pDir = Direction_ck(pWork->Pos_x, pWork->Pos_z, G.Player.Pos_x,
                             G.Player.Pos_z);
        *pDir -= G.Player.Cdir_y;
        G.pEm->pEnemy_ptr = (ENEMY_WORK*)&G.Player;
    }
    else
    {
        *pDir = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, pWork->Pos_x, pWork->Pos_z);
        G.pEm->pEnemy_ptr = pWork;
    }
    return 1;
}
