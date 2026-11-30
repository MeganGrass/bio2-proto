/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM2D.H
 */

#ifndef EM2D_H
#define EM2D_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"

#ifdef _EM2D_C_

// prototypes

/*
    per-frame routine of the character with id 0x2D: runs the Routine_0 routine
    with G.pEm, unless STOP_ENEMY_MOVE is set
 */
static VOID Em2d(VOID);

/*
    sets up the work, with Life 100, its work words cleared, Damage_flg 3 and
    bits 29-31 of Be_flg cleared, sets NECK_FLG_DISABLE as the whole of the
    player's Neck_flg and starts motion 0
 */
static VOID Em2d_Init(ENEMY_WORK* pEm);

/*
    by Routine_1: waits for room flag 31 and clears it, then restarts motion 0
    and plays it once, while moving parts 1, 2, 4, 6, 8 and 10 along y by the
    motion frame. Afterwards it does nothing
 */
static VOID Em2d_Move(ENEMY_WORK* pEm);

#endif      // _EM2D_C_

#endif      // EM2D_H
