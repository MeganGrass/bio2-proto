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
    STOP_ENEMY_MOVE or Sc_id bit 5 is set, only the shadow is drawn
 */
static VOID Em4d(VOID);

/*
    sets up the character, with Life -1, and starts its first motion; with Sc_id
    bit 6 set it starts in Routine_0 4, Routine_1 6
 */
static VOID Em4d_Init(VOID);

/*
    looks with Spl_near_em_ck for an enemy within 15000: sets the whole of Sc_id
    to 1 when one is found, else to 0. Calls Spl_soba_pos_set with the distance
    1500 (1000 when no enemy is found) and the angle that gives (1300 when no
    enemy is found), without its second angle, stores the distance it returns in
    SPL_DIST and runs the move type of Sc_id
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
