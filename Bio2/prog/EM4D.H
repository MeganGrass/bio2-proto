/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM4D.H
 */

#ifndef EM4D_H
#define EM4D_H

#include "DEF\TYPES.H"

#ifdef _EM4D_C_

// prototypes

/*
    per-frame routine of the character with id 0x4D: stores the distance to the
    player in SPL_DIST, applies falling, searches the route to the player, runs
    the Routine_0 routine, then the collision, neck, sound and shadow work. While
    STOP_ENEMY_MOVE or Type bit 5 is set, only the shadow is drawn
 */
static VOID Em4d(VOID);

/*
    sets up the character: Life -1, hit size, shadow, neck (it looks at the
    player) and the first frame of motion 2. With Type bit 6 set it starts in
    Routine_0 4, Routine_1 6
 */
static VOID Em4d_Init(VOID);

/*
    picks a point near the player, then runs the move type. Looks with
    Spl_near_em_ck for an enemy within 15000 and sets the whole of Type to 1
    when one is found, else to 0. Calls Spl_soba_pos_set with the distance 1500
    (1000 with no enemy) and an angle from the player's heading (the angle from
    that enemy to the player, or 1300 with none), without its second angle: that
    stores the nearer of its two points in Goal_x / Goal_z (SPL_FREE). Stores
    the returned distance in SPL_DIST and runs the move type of the work's Type
    (for Type 1 see Em4d_move_tbl)
 */
static VOID Em4d_Move(VOID);

/*
    move type 0: runs the branch and move routines of Routine_1
 */
static VOID Em4d_Move_type00(VOID);

/*
    move type 1: runs the second set of branch and move routines of Routine_1.
    Not called: Em4d_move_tbl holds only move type 0
 */
static VOID Em4d_Move_type01(VOID);

/*
    damage routine: runs the scripted routine of Routine_2
 */
static VOID Em4d_Damage(VOID);

/*
    death routine: runs the scripted routine of Routine_2
 */
static VOID Em4d_Die(VOID);

/*
    runs the scripted routine of Routine_1, then holds foot 0 (Sce_flg bit 0) and
    foot 1 (bit 1) in place. Not called: Routine_0 4 runs Spl_Scenario
 */
static VOID Em4d_Scenario(VOID);

#endif      // _EM4D_C_

#endif      // EM4D_H
