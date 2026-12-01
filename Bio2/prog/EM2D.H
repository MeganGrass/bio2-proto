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
    per-frame routine of the character with id 0x2D: unless STOP_ENEMY_MOVE is
    set, runs the Routine_0 routine, passing it G.pEm. It does no collision work
    and draws no shadow
 */
static VOID Em2d(VOID);

/*
    sets up the work and poses the first frame of motion 0. Sets Life to 100 and
    clears the work words. Weapons and blasts pass it by: Damage_flg gets BUSY
    and REHIT, and Be_flg bits 29-31 are cleared. Also stops the turning of the
    player's neck: his Neck_flg becomes NECK_FLG_DISABLE alone
 */
static VOID Em2d_Init(ENEMY_WORK* pEm);

/*
    a one-time performance, stepped by Routine_1: waits for ROOM_EVENT_31 and
    clears it, then plays motion 0 once from the start. Meanwhile it slides parts
    1, 2, 4, 6, 8 and 10 along y relative to their parents, in steps timed by the
    motion frame; they stay where they end up. Afterwards it does nothing
 */
static VOID Em2d_Move(ENEMY_WORK* pEm);

#endif      // _EM2D_C_

#endif      // EM2D_H
