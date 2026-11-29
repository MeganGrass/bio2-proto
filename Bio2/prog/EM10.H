/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM10.H
 */

#ifndef EM10_H
#define EM10_H

#include "DEF\TYPES.H"

extern VOID (*Em10_die_tbl[][8])(VOID);    // zombie routines by Routine_1 and Routine_2,
                                           // in the stage overlay's data

/*
    zombie routine stepped by Routine_2: disables the neck turning and waits in
    step 1. Once Routine_2 is set to 2, plays motion 0x2A of the first sub
    motion data; then sets Routine_0 = 1, Routine_1 = 0xD, Routine_2 and 3 = 0,
    clears Neck_flg and DAMAGE_FLG_BUSY
 */
VOID Em10_mv12(VOID);

/*
    calls Em10_die_alt when bit 7 of Sc_id is set, else the zombie routine
    selected by Routine_1 and Routine_2
 */
VOID Em10_Die(VOID);

/*
    stage overlay routine that Em10_Die calls when bit 7 of Sc_id is set
 */
VOID Em10_die_alt(VOID);

#endif      // EM10_H
