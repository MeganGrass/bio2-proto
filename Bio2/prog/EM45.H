/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM45.H
 */

#ifndef EM45_H
#define EM45_H

#include "DEF\TYPES.H"

#ifdef _EM45_C_

// prototypes

/*
    per-frame routine of the character with id 0x45: stores the distance to the
    player in SPL_DIST, applies falling, searches the route to the player, runs
    the Routine_0 routine, then the collision, neck, sound and shadow work. While
    STOP_ENEMY_MOVE or Type bit 5 is set, only the shadow is drawn
 */
static VOID Em45(VOID);

/*
    sets up the character: Life -1, hit size, shadow, neck (it looks at the
    player) and the first frame of motion 2. With Type bit 6 set it starts in
    Routine_0 4, Routine_1 6
 */
static VOID Em45_Init(VOID);

/*
    runs the move type of the work's Type, then rewrites Be_flg bits 29-31, the
    bits Weapon_at_ck compares with the player's, with Em_atk_flg_set(3000)
 */
static VOID Em45_Move(VOID);

/*
    move type 0: runs the branch and move routines of Routine_1
 */
static VOID Em45_Move_type00(VOID);

/*
    move type 1: runs the second set of branch and move routines of Routine_1.
    Its two tables have no entries, so a call would run routines of
    Em45_sce_tbl. Not called: Em45_move_tbl holds only move type 0
 */
static VOID Em45_Move_type01(VOID);

/*
    damage routine: runs the scripted routine of Routine_2
 */
static VOID Em45_Damage(VOID);

/*
    death routine: runs the scripted routine of Routine_2
 */
static VOID Em45_Die(VOID);

/*
    runs the scripted routine of Routine_1, then holds foot 0 (Sce_flg bit 0) and
    foot 1 (bit 1) in place. Not called: Routine_0 4 runs Spl_Scenario
 */
static VOID Em45_Scenario(VOID);

#endif      // _EM45_C_

#endif      // EM45_H
