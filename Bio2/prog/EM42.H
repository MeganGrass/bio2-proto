/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM42.H
 */

#ifndef EM42_H
#define EM42_H

#include "DEF\TYPES.H"

#ifdef _EM42_C_

// prototypes

/*
    per-frame routine of the character with id 0x42: applies falling, searches
    the route to Goal_x / Goal_z (SPL_FREE), runs the Routine_0 routine, then
    the collision, neck, sound and shadow work. While STOP_ENEMY_MOVE or Type
    bit 5 is set, only the shadow is drawn
 */
static VOID Em42(VOID);

/*
    sets up the character: Life -1, hit size, shadow, neck (it looks at the
    player) and the first frame of motion 2. With Type bit 6 set it starts in
    Routine_0 4, Routine_1 6
 */
static VOID Em42_Init(VOID);

/*
    picks the point near the player to head for, then runs the move type. Looks
    with Spl_near_em_ck for an enemy within 15000 and sets the whole of Type to
    1 when one is found, else to 0. Takes the two points 1500 from the player at
    plus and minus an angle from the player's heading: the angle from that enemy
    to the player, or, with none, half a turn (straight behind him). Stores the
    one nearer to the character in Goal_x / Goal_z (SPL_FREE) and its distance
    in SPL_DIST, and runs the move type of the work's Type (for Type 1 see
    Em42_move_tbl)
 */
static VOID Em42_Move(VOID);

/*
    move type 0: runs the branch and move routines of Routine_1
 */
static VOID Em42_Move_type00(VOID);

/*
    move type 1: runs the second set of branch and move routines of Routine_1.
    Not called: Em42_move_tbl holds only move type 0
 */
static VOID Em42_Move_type01(VOID);

/*
    damage routine: runs the scripted routine of Routine_2
 */
static VOID Em42_Damage(VOID);

/*
    death routine: runs the scripted routine of Routine_2
 */
static VOID Em42_Die(VOID);

/*
    runs the scripted routine of Routine_1, then holds foot 0 (Sce_flg bit 0) and
    foot 1 (bit 1) in place. Not called: Routine_0 4 runs Spl_Scenario
 */
static VOID Em42_Scenario(VOID);

#endif      // _EM42_C_

#endif      // EM42_H
