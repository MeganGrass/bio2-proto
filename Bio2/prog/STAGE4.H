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
    entry function of the stage 4 overlay, run as a task from Ld_task_tbl
 */
VOID Stage4_task(VOID);

/*
    stand in for Stage4_task in the placeholder program of the stage 4 overlay; does nothing
 */
VOID Stage4_task_stub(VOID);

#endif      // STAGE4_H
