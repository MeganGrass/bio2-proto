/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE3.H
 */

#ifndef STAGE3_H
#define STAGE3_H

#include "DEF\TYPES.H"

// prototypes

/*
    entry function of the stage 3 overlay, run as a task from Ld_task_tbl:
    stores the routines of the stage's characters in Em_move_tbl, G.pPldamage_Em
    and G.pPldie_Em, points pBs_size and G.pBs_check_sum at the stage's
    background tables and ends the task. Id 0x36 gets the per-frame routine of
    id 0x30
 */
VOID Stage3_task(VOID);

#endif      // STAGE3_H
