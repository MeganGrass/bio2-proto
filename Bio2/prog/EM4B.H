/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM4B.H
 */

#ifndef EM4B_H
#define EM4B_H

#include "DEF\TYPES.H"

#ifdef _EM4B_C_

// prototypes

/*
    per-frame routine of the character with id 0x4B: searches the route to
    Goal_x / Goal_z (SPL_FREE), applies falling, runs the Routine_0 routine,
    then the collision, neck, sound and shadow work, and clears Sce_free0. While
    STOP_ENEMY_MOVE or Type bit 5 is set, only the shadow is drawn and
    Sce_free0 cleared
 */
static VOID Em4b(VOID);

/*
    sets up the character: Life -1, hit size, shadow, neck (it looks at the
    player) and the first frame of motion 2. With Type bit 6 set it starts in
    Routine_0 4, Routine_1 6
 */
static VOID Em4b_Init(VOID);

/*
    picks the point near the player to head for, then runs the move type. Looks
    with Spl_near_em_ck for an enemy within 15000 and takes the two points 1400
    (700 with no enemy) from the player at plus and minus an angle from the
    player's heading: the angle from that enemy to the player, or 1300 (4096 =
    one turn) with none. Stores the one nearer to the character in Goal_x /
    Goal_z (SPL_FREE) and its distance in SPL_DIST, and sets the whole of Type
    to 1 when an enemy is found, else to 0. When the player has pushed it
    (AT_HIT_FLG_PL) and his Spd_x is above 100, starts damage routine 4
    (Spl_dm04, which slides it away from him); else runs the move type of the
    work's Type
 */
static VOID Em4b_Move(VOID);

/*
    move type 0: runs the branch and move routines of Routine_1
 */
static VOID Em4b_Move_type00(VOID);

/*
    move type 1, run while an enemy is found: runs the second set of branch and
    move routines of Routine_1
 */
static VOID Em4b_Move_type01(VOID);

/*
    damage routine: runs the damage routine of Routine_1
 */
static VOID Em4b_Damage(VOID);

/*
    death routine: runs the scripted routine of Routine_2
 */
static VOID Em4b_Die(VOID);

/*
    runs the scripted routine of Routine_1, then holds foot 0 (Sce_flg bit 0) and
    foot 1 (bit 1) in place. Not called: Routine_0 4 runs Spl_Scenario
 */
static VOID Em4b_Scenario(VOID);

#endif      // _EM4B_C_

#endif      // EM4B_H
