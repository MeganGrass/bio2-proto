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
    entry function of the stage 1 overlay, run as a task from Ld_task_tbl
 */
VOID Stage1_task(VOID);

/*
    stand in for Stage1_task in the placeholder program of the stage 1 overlay; does nothing
 */
VOID Stage1_task_stub(VOID);

#endif      // STAGE1_H
