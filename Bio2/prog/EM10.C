/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM10.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "EM10.H"

VOID Em10_mv12(VOID)
{
    switch (G.pEm->Routine_2)
    {
    case 0:
        G.pEm->Neck_flg = NECK_FLG_DISABLE;
        G.pEm->Routine_2 = 1;
        break;
    case 1:
        break;
    case 2:
        G.pEm->Move_no = 0x2A;
        G.pEm->Move_cnt = 0;
        G.pEm->Routine_2 = 3;
        G.pEm->Hokan_flg = 0;
    case 3:
        G.pEm->Routine_2 += Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
        break;
    case 4:
        *(ULONG*)&G.pEm->Routine_0 = 0xD01;
        G.pEm->Neck_flg = 0;
        G.pEm->Damage_flg &= ~DAMAGE_FLG_BUSY;
        break;
    }
}

VOID Em10_Die(VOID)
{
    if (G.pEm->Sc_id & 0x80)
    {
        Em10_die_alt();
    }
    else
    {
        Em10_die_tbl[G.pEm->Routine_1][G.pEm->Routine_2]();
    }
}
