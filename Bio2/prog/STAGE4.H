/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE4.H
 */

#ifndef STAGE4_H
#define STAGE4_H

#include "DEF\TYPES.H"

// prototypes

/*
    entry function of the stage 4 overlay, run as a task from Ld_task_tbl:
    stores the routines of the stage's characters in Em_move_tbl, G.pPldamage_Em
    and G.pPldie_Em, points pBs_size and G.pBs_check_sum at the stage's
    background tables and ends the task
 */
VOID Stage4_task(VOID);

#endif      // STAGE4_H
