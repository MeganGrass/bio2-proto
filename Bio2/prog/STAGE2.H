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
    entry function of the stage 2 overlay, run as a task from Ld_task_tbl
 */
VOID Stage2_task(VOID);

/*
    stand in for Stage2_task in the placeholder program of the stage 2 overlay; does nothing
 */
VOID Stage2_task_stub(VOID);

#endif      // STAGE2_H
