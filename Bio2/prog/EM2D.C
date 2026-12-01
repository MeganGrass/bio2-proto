/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM2D.C
 */

#define _EM2D_C_
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "SUB.H"
#include "EM2D.H"
#include "DEF\FLAG.H"

// routines by Routine_0
static CODE_PTR Em2d_routine_0[2] = { &Em2d_Init, &Em2d_Move };

static VOID Em2d(VOID)
{
    ENEMY_WORK* pEm = G.pEm;    // the character's work

    if (!(G.Stop_flg & STOP_ENEMY_MOVE))
    {
        Em2d_routine_0[pEm->Routine_0](pEm);
    }
}

static VOID Em2d_Init(ENEMY_WORK* pEm)
{
    UINT i;    // work word counter

    G.Player.Neck_flg = NECK_FLG_DISABLE;
    pEm->Damage_flg = DAMAGE_FLG_BUSY | DAMAGE_FLG_REHIT;
    pEm->Neck_flg = 0;
    pEm->Neck_no = 0;
    pEm->Life = 100;
    for (i = 0; i < 8; i++)
    {
        pEm->Free[i] = 0;
    }
    pEm->Be_flg &= 0x1FFFFFFF;    // bits 29-31: the weapon aims that can hit it
    *(ULONG*)&pEm->Routine_0 = 1;    // Routine_0 1, with Routine_1 to Routine_3 cleared
    pEm->Move_no = 0;
    pEm->Move_cnt = 0;
    pEm->Hokan_flg = 0;
    Joint_move(pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0, 0x200);
}

static VOID Em2d_Move(ENEMY_WORK* pEm)
{
    PARTS_W* parts;    // the body parts

    // step 0 waits for the event, 1 restarts the motion, 2 plays it; at 3 nothing runs, which
    // leaves the last pose
    switch (pEm->Routine_1)
    {
    case 0:
        if (Flg_ck(G.SaveData.Room_flg, ROOM_EVENT_31))
        {
            pEm->Routine_1++;
            Flg_off(G.SaveData.Room_flg, ROOM_EVENT_31);
        }
        break;
    case 1:
        pEm->Move_no = 0;
        pEm->Move_cnt = 0;
        pEm->Hokan_flg = 0;
        pEm->Routine_1++;
        // fall through
    case 2:
        // M.t is a part's position relative to its parent. The motion code moves only the first
        // part, so these steps add up. Over a motion of 60 frames or more, y changes by +343 for
        // part 1 in motion frames 0-29, by -103 for part 2 in frames 40-47, and by +150 for parts
        // 4, 6, 8 and 10 in frames 47-59
        parts = pEm->pSin_parts_ptr;
        if (pEm->Move_cnt < 10)
        {
            parts[1].M.t[1] += 11;
        }
        if (pEm->Move_cnt >= 10 && pEm->Move_cnt < 23)
        {
            parts[1].M.t[1] += 12;
        }
        if (pEm->Move_cnt >= 23 && pEm->Move_cnt < 30)
        {
            parts[1].M.t[1] += 11;
        }
        if (pEm->Move_cnt == 40)
        {
            parts[2].M.t[1] -= 12;
        }
        if (pEm->Move_cnt >= 41 && pEm->Move_cnt < 48)
        {
            parts[2].M.t[1] -= 13;
        }
        if (pEm->Move_cnt >= 47 && pEm->Move_cnt < 54)
        {
            parts[4].M.t[1] += 12;
            parts[6].M.t[1] += 12;
            parts[8].M.t[1] += 12;
            parts[10].M.t[1] += 12;
        }
        if (pEm->Move_cnt >= 54 && pEm->Move_cnt < 60)
        {
            parts[4].M.t[1] += 11;
            parts[6].M.t[1] += 11;
            parts[8].M.t[1] += 11;
            parts[10].M.t[1] += 11;
        }
        if (Joint_move(pEm->pKan_t_ptr, pEm->pSeq_t_ptr, 0, 0x200))
        {
            pEm->Routine_1++;
        }
        break;
    }
}
