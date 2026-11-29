/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\TITLE.H
 */

#ifndef TITLE_H
#define TITLE_H

#include "DEF\TYPES.H"

// prototypes

/*
    entry function of the title overlay, run as a task from Ld_task_tbl
 */
VOID Title_task(VOID);

/*
    stand in for Title_task in the placeholder program of the title overlay; does nothing
 */
VOID Title_task_stub(VOID);

#endif      // TITLE_H
