/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE5.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CD.H"
#include "EM_SET.H"
#include "MONITOR.H"
#include "STAGE5.H"

#include "DEF\STG5_BS.H"   // position of this include fixes the data order within the object

#include "DEF\EM_LIFE.H"   // position of this include fixes the data order within the object

// the stage's characters build as one single object with this file
#include "EM10.C"
#include "EM29.C"
#include "EM2B.C"
#include "EM30.C"
#include "EM40.C"
#include "EM42.C"
#include "EM49.C"
#include "EM4B.C"
#include "EM4D.C"

VOID Stage5_task(VOID)
{
    // the per-frame routine of each enemy and character id in this stage, by Id - 0x10
    Em_move_tbl[0x10 - 0x10] = Em10;
    Em_move_tbl[0x11 - 0x10] = Em10;
    Em_move_tbl[0x12 - 0x10] = Em10;
    Em_move_tbl[0x13 - 0x10] = Em13;
    Em_move_tbl[0x16 - 0x10] = Em10;
    Em_move_tbl[0x18 - 0x10] = Em10;
    Em_move_tbl[0x1C - 0x10] = Em10;
    Em_move_tbl[0x1D - 0x10] = Em10;
    Em_move_tbl[0x1E - 0x10] = Em10;
    Em_move_tbl[0x1F - 0x10] = Em10;
    Em_move_tbl[0x29 - 0x10] = Em29;
    Em_move_tbl[0x2B - 0x10] = Em2b;
    Em_move_tbl[0x30 - 0x10] = Em30;
    Em_move_tbl[0x40 - 0x10] = Em40;
    Em_move_tbl[0x42 - 0x10] = Em42;
    Em_move_tbl[0x49 - 0x10] = Em49;
    Em_move_tbl[0x4B - 0x10] = Em4b;
    Em_move_tbl[0x4D - 0x10] = Em4d;
    // the stage's background tables
    pBs_size = Bs_size5;
    G.pBs_check_sum = Bs_check_sum5;
    // the routines Pl_Em_damage and Pl_Em_die run on the player, by the Id - 0x10 of his pEnemy_ptr
    G.pPldamage_Em[0x10 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x11 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x12 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x13 - 0x10] = Pldamege_Em13;
    G.pPldamage_Em[0x16 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x18 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1C - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1D - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1E - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1F - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x29 - 0x10] = Pldamege_Em29;
    G.pPldamage_Em[0x2B - 0x10] = Pldamege_Em2b;
    G.pPldamage_Em[0x30 - 0x10] = Pldamege_Em30;
    G.pPldie_Em[0x10 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x11 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x12 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x13 - 0x10] = Pldie_Em13;
    G.pPldie_Em[0x16 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x18 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1C - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1D - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1E - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1F - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x29 - 0x10] = Pldie_Em29;
    G.pPldie_Em[0x2B - 0x10] = Pldie_Em2b;
    G.pPldie_Em[0x30 - 0x10] = Pldamege_Em30;    // the player damage routine, in the death table
    Task_exit();
}
