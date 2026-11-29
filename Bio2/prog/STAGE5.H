/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE5.H
 */

#ifndef STAGE5_H
#define STAGE5_H

#include "DEF\TYPES.H"

// prototypes

/*
    entry function of the stage 5 overlay, run as a task from Ld_task_tbl
 */
VOID Stage5_task(VOID);

/*
    stand in for Stage5_task in the placeholder program of the stage 5 overlay; does nothing
 */
VOID Stage5_task_stub(VOID);

#endif      // STAGE5_H
