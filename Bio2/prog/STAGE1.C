/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE1.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CD.H"
#include "EM_SET.H"
#include "MONITOR.H"
#include "STAGE1.H"

#include "DEF\STG1_BS.H"   // position of this include fixes the data order within the object

#include "DEF\EM_LIFE.H"   // position of this include fixes the data order within the object

// XA segment table of the stage, which Xa_play reads when its mode is 0 (the form of Xa_sector00, CD.C). Two
// segments are set: segment 0, filter channel 0, from 0 to 0x21, and segment 1, channel 1, from 0 to 0x35, in units
// of 16 sectors. A segment whose start has bit 15 set is followed by its own end, and the segments after it use the
// next channel; any other segment ends where the next one starts
static USHORT Xa_sector01[34] =
{
    0x8000,     // 0 //
    0x0021,     // 1 //
    0x8000,     // 2 //
    0x0035      // 3 //
};

// the stage's characters build as one single object with this file
#include "EM10.C"
#include "EM1A.C"
#include "EM20.C"
#include "EM21.C"
#include "EM26.C"
#include "EM27.C"
#include "EM40.C"
#include "EM42.C"
#include "EM45.C"
#include "EM47.C"
#include "EM49.C"
#include "EM4B.C"

VOID Stage1_task(VOID)
{
    // the per-frame routine of each enemy and character id in this stage, by Id - 0x10
    Em_move_tbl[0x10 - 0x10] = Em10;
    Em_move_tbl[0x11 - 0x10] = Em10;
    Em_move_tbl[0x12 - 0x10] = Em10;
    Em_move_tbl[0x13 - 0x10] = Em13;
    Em_move_tbl[0x16 - 0x10] = Em10;
    Em_move_tbl[0x18 - 0x10] = Em10;
    Em_move_tbl[0x1A - 0x10] = Em1a;
    Em_move_tbl[0x1C - 0x10] = Em10;
    Em_move_tbl[0x1D - 0x10] = Em10;
    Em_move_tbl[0x1E - 0x10] = Em10;
    Em_move_tbl[0x1F - 0x10] = Em10;
    Em_move_tbl[0x20 - 0x10] = Em20;
    Em_move_tbl[0x21 - 0x10] = Em21;
    Em_move_tbl[0x26 - 0x10] = Em26;
    Em_move_tbl[0x27 - 0x10] = Em27;
    Em_move_tbl[0x40 - 0x10] = Em40;
    Em_move_tbl[0x42 - 0x10] = Em42;
    Em_move_tbl[0x45 - 0x10] = Em45;
    Em_move_tbl[0x47 - 0x10] = Em47;
    Em_move_tbl[0x49 - 0x10] = Em49;
    Em_move_tbl[0x4B - 0x10] = Em4b;
    // the stage's background and XA tables
    pBs_size = Bs_size1;
    G.pBs_check_sum = Bs_check_sum1;
    G.pXa_sector = Xa_sector01;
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
    G.pPldamage_Em[0x20 - 0x10] = Pldamege_Em20;
    G.pPldamage_Em[0x21 - 0x10] = Pldamege_Em21;
    G.pPldamage_Em[0x27 - 0x10] = Pldamege_Em27;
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
    G.pPldie_Em[0x20 - 0x10] = Pldie_Em20;
    G.pPldie_Em[0x21 - 0x10] = Pldie_Em21;
    G.pPldie_Em[0x27 - 0x10] = Pldie_Em27;
    Task_exit();
}
