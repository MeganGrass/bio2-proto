/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE2.H
 */

#ifndef STAGE2_H
#define STAGE2_H

#include "DEF\TYPES.H"

// prototypes

/*
    entry function of the stage 2 overlay, run as a task from Ld_task_tbl:
    stores the routines of the stage's characters in Em_move_tbl, G.pPldamage_Em
    and G.pPldie_Em, points pBs_size and G.pBs_check_sum at the stage's
    background tables and ends the task. Ids 0x10 and 0x11 get the player
    routines of id 0x13
 */
VOID Stage2_task(VOID);

#endif      // STAGE2_H
