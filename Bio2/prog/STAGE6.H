/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE6.H
 */

#ifndef STAGE6_H
#define STAGE6_H

#include "DEF\TYPES.H"

// prototypes

/*
    entry function of the stage 6 overlay, run as a task from Ld_task_tbl:
    stores the routines of the stage's characters in Em_move_tbl, points pBs_size
    and G.pBs_check_sum at the stage's background tables and ends the task
 */
VOID Stage6_task(VOID);

#endif      // STAGE6_H
