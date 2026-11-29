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
    entry function of the stage 3 overlay, run as a task from Ld_task_tbl
 */
VOID Stage3_task(VOID);

/*
    stand in for Stage3_task in the placeholder program of the stage 3 overlay; does nothing
 */
VOID Stage3_task_stub(VOID);

#endif      // STAGE3_H
