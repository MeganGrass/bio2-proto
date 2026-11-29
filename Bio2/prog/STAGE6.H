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
    entry function of the stage 6 overlay, run as a task from Ld_task_tbl
 */
VOID Stage6_task(VOID);

/*
    stand in for Stage6_task in the placeholder program of the stage 6 overlay; does nothing
 */
VOID Stage6_task_stub(VOID);

#endif      // STAGE6_H
