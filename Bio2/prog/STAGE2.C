/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE2.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CD.H"
#include "EM_SET.H"
#include "MONITOR.H"
#include "STAGE2.H"

#include "DEF\STG2_BS.H"   // position of this include fixes the data order within the object

#include "DEF\EM_LIFE.H"   // position of this include fixes the data order within the object

// the stage's characters build as one single object with this file
#include "EM10.C"
#include "EM22.C"
#include "EM23.C"
#include "EM24.C"
#include "EM25.C"
#include "EM40.C"
#include "EM42.C"
#include "EM49.C"
#include "EM4B.C"

VOID Stage2_task(VOID)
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
    Em_move_tbl[0x22 - 0x10] = Em22;
    Em_move_tbl[0x23 - 0x10] = Em23;
    Em_move_tbl[0x24 - 0x10] = Em24;
    Em_move_tbl[0x25 - 0x10] = Em25;
    Em_move_tbl[0x40 - 0x10] = Em40;
    Em_move_tbl[0x42 - 0x10] = Em42;
    Em_move_tbl[0x49 - 0x10] = Em49;
    Em_move_tbl[0x4B - 0x10] = Em4b;
    // the stage's background tables
    pBs_size = Bs_size2;
    G.pBs_check_sum = Bs_check_sum2;
    // the routines Pl_Em_damage and Pl_Em_die run on the player, by the Id - 0x10 of his pEnemy_ptr. In this stage
    // ids 0x10 and 0x11 get those of id 0x13
    G.pPldamage_Em[0x10 - 0x10] = Pldamege_Em13;
    G.pPldamage_Em[0x11 - 0x10] = Pldamege_Em13;
    G.pPldamage_Em[0x12 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x13 - 0x10] = Pldamege_Em13;
    G.pPldamage_Em[0x16 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x18 - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1C - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1D - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1E - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x1F - 0x10] = Pldamege_Em10;
    G.pPldamage_Em[0x22 - 0x10] = Pldamege_Em22;
    G.pPldamage_Em[0x23 - 0x10] = Pldamege_Em23;
    G.pPldamage_Em[0x25 - 0x10] = Pldamege_Em25;
    G.pPldie_Em[0x10 - 0x10] = Pldie_Em13;
    G.pPldie_Em[0x11 - 0x10] = Pldie_Em13;
    G.pPldie_Em[0x12 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x13 - 0x10] = Pldie_Em13;
    G.pPldie_Em[0x16 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x18 - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1C - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1D - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1E - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x1F - 0x10] = Pldie_Em10;
    G.pPldie_Em[0x22 - 0x10] = Pldie_Em22;
    G.pPldie_Em[0x23 - 0x10] = Pldie_Em23;
    G.pPldie_Em[0x24 - 0x10] = Pldie_Em24;
    G.pPldie_Em[0x25 - 0x10] = Pldie_Em25;
    Task_exit();
}
