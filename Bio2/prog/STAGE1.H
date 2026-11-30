/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE1.H
 */

#ifndef STAGE1_H
#define STAGE1_H

#include "DEF\TYPES.H"

// prototypes

/*
    entry function of the stage 1 overlay, run as a task from Ld_task_tbl:
    stores the routines of the stage's characters in Em_move_tbl, G.pPldamage_Em
    and G.pPldie_Em, points pBs_size, G.pBs_check_sum and G.pXa_sector at the
    stage's tables and ends the task
 */
VOID Stage1_task(VOID);

#endif      // STAGE1_H
