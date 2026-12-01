/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE6.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CD.H"
#include "EM_SET.H"
#include "MONITOR.H"
#include "STAGE6.H"

#include "DEF\STG6_BS.H"   // position of this include fixes the data order within the object

#include "DEF\EM_LIFE.H"   // position of this include fixes the data order within the object

// the stage's characters build as one single object with this file
#include "EM40.C"
#include "EM42.C"
#include "EM49.C"
#include "EM4B.C"
#include "EM4D.C"

VOID Stage6_task(VOID)
{
    // the per-frame routine of each character id in this stage, by Id - 0x10
    Em_move_tbl[0x40 - 0x10] = Em40;
    Em_move_tbl[0x42 - 0x10] = Em42;
    Em_move_tbl[0x49 - 0x10] = Em49;
    Em_move_tbl[0x4B - 0x10] = Em4b;
    Em_move_tbl[0x4D - 0x10] = Em4d;
    // the stage's background tables
    pBs_size = Bs_size6;
    G.pBs_check_sum = Bs_check_sum6;
    Task_exit();
}
