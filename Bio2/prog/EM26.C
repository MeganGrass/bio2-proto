/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM26.C
 */

#define _EM26_C_
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "OBA.H"
#include "ESP.H"
#include "SUB.H"
#include "EM26.H"
#include "DEF\FLAG.H"

static VECTOR Em26_esp_ofs = { 0, 0, 0, 0 };              // offset given to Esp_call
static AT_SIZE Em26_at = { 0, 0, 0, 600, 720, 600 };      // hit size: radius 600, half height 720
static AT_SIZE* Em26_at_size = &Em26_at;                  // the hit size given to pAt_size

// routines by Routine_0
static CODE_PTR Em26_routine_0[5] =
{
    &Em26_Init,      // 0 //
    &Em26_Move,      // 1 //
    &Em26_Damage,    // 2 //
    &Em26_Damage,    // 3 //
    &Em26_Damage     // 4 //
};

// Em26_Move: move routines by Routine_1
static CODE_PTR Em26_mv_tbl[5] =
{
    &Em26_mv00,    // 0 //
    &Em26_mv00,    // 1 //
    &Em26_mv00,    // 2 //
    &Em26_mv03,    // 3 //
    &Em26_mv03     // 4 //
};

// Em26_Damage: damage routines by Routine_1 (the weapon of the hit; Blast_ck stores Blast_rtn)
static CODE_PTR Em26_dm_tbl[42] =
{
    &Em26_dm01,    // 0 //
    &Em26_dm01,    // 1 //
    &Em26_dm01,    // 2 //
    &Em26_dm01,    // 3 //
    &Em26_dm01,    // 4 //
    &Em26_dm01,    // 5 //
    &Em26_dm01,    // 6 //
    &Em26_dm01,    // 7 //
    &Em26_dm01,    // 8 //
    &Em26_dm01,    // 9 //
    &Em26_dm01,    // 10 //
    &Em26_dm01,    // 11 //
    &Em26_dm01,    // 12 //
    &Em26_dm01,    // 13 //
    &Em26_dm01,    // 14 //
    &Em26_dm01,    // 15 //
    &Em26_dm01,    // 16 //
    &Em26_dm01,    // 17 //
    &Em26_dm01,    // 18 //
    &Em26_dm01,    // 19 //
    &Em26_dm01,    // 20 //
    &Em26_dm00,    // 21 //
    &Em26_dm00,    // 22 //
    &Em26_dm00,    // 23 //
    &Em26_dm00,    // 24 //
    &Em26_dm00,    // 25 //
    &Em26_dm00,    // 26 //
    &Em26_dm00,    // 27 //
    &Em26_dm00,    // 28 //
    &Em26_dm00,    // 29 //
    &Em26_dm00,    // 30 //
    &Em26_dm00,    // 31 //
    &Em26_dm00,    // 32 //
    &Em26_dm00,    // 33 //
    &Em26_dm00,    // 34 //
    &Em26_dm00,    // 35 //
    &Em26_dm00,    // 36 //
    &Em26_dm00,    // 37 //
    &Em26_dm00,    // 38 //
    &Em26_dm00,    // 39 //
    &Em26_dm00,    // 40 //
    &Em26_dm01     // 41 //
};

static VOID Em26(VOID)
{
    if (!(G.Stop_flg & STOP_ENEMY_MOVE) || (G.pEm->Type & 0x20))
    {
        Em26_routine_0[G.pEm->Routine_0]();
        Oba_set_ofs(G.pEm);
        if (EM26_FREE(G.pEm)->Level >= 13)
        {
            G.pEm->Be_flg &= ~2;
            G.pEm->Be_flg &= ~0x40;
            // the test pushes the character, not the player, out of an overlap; x and z are restored below
            if (Oba_ck_hit((ENEMY_WORK*)&G.Player, G.pEm))
            {
                if (!G.Player.Damage_flg)
                {
                    // damage routine 2 or 3: knocked back, or forward when he faces the way the character does
                    G.Player.Routine_0 = 2;
                    G.Player.Routine_1 = Cdir_ck((ENEMY_WORK*)&G.Player) + 2;
                    *(USHORT*)&G.Player.Routine_2 = 0;
                }
                if (G.Player.Life >= 4)
                {
                    G.Player.Life -= 2;
                }
            }
        }
        else
        {
            G.pEm->Be_flg |= 2;
            G.pEm->Be_flg |= 0x40;
        }
        G.pEm->Pos_x = EM26_FREE(G.pEm)->Base_x;
        G.pEm->Pos_z = EM26_FREE(G.pEm)->Base_z;
        if (G.pEm->Type & 0x80)
        {
            G.pEm->Pos_y = EM26_FREE(G.pEm)->Base_y - (EM26_FREE(G.pEm)->Level - 1) * 40;
        }
        else
        {
            G.pEm->Pos_y = EM26_FREE(G.pEm)->Base_y - (EM26_FREE(G.pEm)->Level - 1) * 20;
        }
    }
}

static VOID Em26_Init(VOID)
{
    PARTS_W* parts;    // the character's body parts
    UCHAR i;           // word of ENEMY_WORK.Free

    G.Player.Neck_flg = NECK_FLG_DISABLE;
    G.pEm->Neck_flg = 0;
    G.pEm->Neck_no = 0;
    G.pEm->Damage_flg = 0;
    G.pEm->Life = 100;
    G.pEm->pAt_size = Em26_at_size;
    G.pEm->Move_no = 0;
    G.pEm->Move_cnt = 0;
    G.pEm->Hokan_flg = 0;
    Joint_move(G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, 0, 0x200);
    // shadow of half size 600 in x and z, grey 0xA0
    Kage_work_set(0, 0, 600, 600, &G.pEm->Kage, 0xA0A0A0);
    for (i = 0; i < 8; i++)
    {
        G.pEm->Free[i] = 0;
    }
    parts = G.pEm->pSin_parts_ptr;
    parts->Be_flg &= ~1;
    EM26_FREE(G.pEm)->Base_x = G.pEm->Pos_x;
    EM26_FREE(G.pEm)->Base_z = G.pEm->Pos_z;
    EM26_FREE(G.pEm)->Base_y = G.pEm->Pos_y;
    // Be_flg bits 29-31 are the weapon aims (down, level, up) that can hit the work: only level here.
    // With bit 3 set Sca_ck_hit would not collide it with the room
    G.pEm->Be_flg &= 0x1FFFFFFF;
    G.pEm->Be_flg |= 0x40000000;
    G.pEm->Be_flg |= 8;
    *(ULONG*)&G.pEm->Routine_0 = 1;     // Routine_0 1, Routine_1 to Routine_3 0
    G.pEm->Routine_1 = G.pEm->Type & 0x7F;
    if (!(G.pEm->Type & 0x80))
    {
        // effect 9, type 3, magnification 0x1800 (Esp_call packs them as id, type, magnification)
        Esp_call(0x9031800, G.pEm->Cdir_y, &G.pEm->pSin_parts_ptr->Workm, &Em26_esp_ofs);
    }
}

static VOID Em26_Move(VOID)
{
    Em26_mv_tbl[G.pEm->Routine_1]();
    MulKage(&G.pEm->Kage, -1800);
}

static VOID Em26_mv00(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        EM26_FREE(G.pEm)->Level = 40;
        Em26_esp_set();
        G.pEm->Routine_2++;
        break;
    case 1:
        if (EM26_FREE(G.pEm)->Timer-- == 0)
        {
            if (EM26_FREE(G.pEm)->Level < 48)
            {
                if (EM26_FREE(G.pEm)->Level >= 8)
                {
                    Em26_esp_grow();
                    EM26_FREE(G.pEm)->Level++;
                    G.pEm->Routine_2++;
                }
                else
                {
                    G.pEm->Routine_2 = 3;   // no case: idle
                }
            }
        }
        break;
    case 2:
        // a frame after the grow step, end it: the effect goes to routine 0x12
        Em26_esp_resume();
        G.pEm->Routine_2 = 1;
        break;
    }
}

static VOID Em26_mv03(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        EM26_FREE(G.pEm)->Level = 44;
        Em26_esp_set();
        G.pEm->Routine_2++;
        break;
    case 1:
        if (EM26_FREE(G.pEm)->Timer-- == 0)
        {
            if (EM26_FREE(G.pEm)->Level < 48)
            {
                if (EM26_FREE(G.pEm)->Level >= 8)
                {
                    Em26_esp_grow();
                }
                EM26_FREE(G.pEm)->Level++;
                G.pEm->Routine_2++;
            }
        }
        break;
    case 2:
        Em26_esp_resume();
        G.pEm->Routine_2 = 1;
        break;
    }
}

static VOID Em26_Damage(VOID)
{
    Em26_dm_tbl[G.pEm->Routine_1]();
}

static VOID Em26_dm00(VOID)
{
    *(ULONG*)&G.pEm->Routine_0 = 0x10001;   // Routine_0 1, Routine_2 1, Routine_1 and Routine_3 0
    G.pEm->Routine_1 = G.pEm->Type & 0x7F;
    G.pEm->Damage_flg = 0;
}

static VOID Em26_dm01(VOID)
{
    switch (G.pEm->Routine_3)
    {
    case 0:
        // with both bits set, Weapon_at_ck and Blast_ck pass over the character
        G.pEm->Damage_flg = DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
        if (EM26_FREE(G.pEm)->Level >= 8)
        {
            Em26_esp_shrink();
        }
        if (EM26_FREE(G.pEm)->Level < 8)
        {
            if ((G.pEm->Type & 0x7F) < 3)
            {
                Flg_on(G.SaveData.Room_flg, (G.pEm->Type & 0x7F) + ROOM_EVENT_29);
            }
        }
        if (EM26_FREE(G.pEm)->Level >= 2)
        {
            EM26_FREE(G.pEm)->Level--;
        }
        G.pEm->Routine_3++;
        break;
    case 1:
        Em26_esp_resume();
        G.pEm->Routine_3++;
        break;
    case 2:
        // back to step 1 of the move routine
        *(ULONG*)&G.pEm->Routine_0 = 0x10001;
        G.pEm->Routine_1 = G.pEm->Type & 0x7F;
        G.pEm->Damage_flg = 0;
        break;
    }
}

static VOID Em26_esp_shrink(VOID)
{
    switch (G.pEm->Type & 0x7F)
    {
    case 0:
    case 3:
        Esp_ctrl(8, 3, 0x23, &G.pEm->pSin_parts_ptr->Workm);
        break;
    case 1:
    case 2:
    case 4:
        Esp_ctrl(0x10, 3, 0x23, &G.pEm->pSin_parts_ptr->Workm);
        break;
    }
}

static VOID Em26_esp_grow(VOID)
{
    switch (G.pEm->Type & 0x7F)
    {
    case 0:
    case 3:
        Esp_ctrl(8, 3, 0x22, &G.pEm->pSin_parts_ptr->Workm);
        break;
    case 1:
    case 2:
    case 4:
        Esp_ctrl(0x10, 3, 0x22, &G.pEm->pSin_parts_ptr->Workm);
        break;
    }
}

static VOID Em26_esp_resume(VOID)
{
    switch (G.pEm->Type & 0x7F)
    {
    case 0:
    case 3:
        Esp_ctrl(8, 3, 0x12, &G.pEm->pSin_parts_ptr->Workm);
        break;
    case 1:
    case 2:
    case 4:
        Esp_ctrl(0x10, 3, 0x12, &G.pEm->pSin_parts_ptr->Workm);
        break;
    }
    EM26_FREE(G.pEm)->Timer = (Rnd() & 0x3F) + 0x10;
}

static VOID Em26_esp_set(VOID)
{
    switch (G.pEm->Type & 0x7F)
    {
    case 0:
    case 3:
        // id in bits 24-31, type 3 in bits 16-23, the level as the high byte of the magnification
        Esp_call((EM26_FREE(G.pEm)->Level << 8) | 0x8030000, G.pEm->Cdir_y,
                 &G.pEm->pSin_parts_ptr->Workm, &Em26_esp_ofs);
        break;
    case 1:
    case 2:
    case 4:
        Esp_call((EM26_FREE(G.pEm)->Level << 8) | 0x10030000, G.pEm->Cdir_y,
                 &G.pEm->pSin_parts_ptr->Workm, &Em26_esp_ofs);
        break;
    }
    EM26_FREE(G.pEm)->Timer = (Rnd() & 0x3F) + 0x10;
}
