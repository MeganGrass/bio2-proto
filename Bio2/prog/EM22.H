/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM22.H
 */

#ifndef EM22_H
#define EM22_H

#include "DEF\TYPES.H"

#ifdef _EM22_C_

// prototypes

/*
    per-frame routine of the character with id 0x22: runs the Routine_0 routine
    unless STOP_ENEMY_MOVE or Type bit 5 is set
 */
static VOID Em22(VOID);

/*
    empty set-up routine: Routine_0 stays as it is
 */
static VOID Em22_Init(VOID);

/*
    runs the branch and move routines of Routine_1
 */
static VOID Em22_Move(VOID);

/*
    empty branch routine of move 0
 */
static VOID Em22_mv00_br(VOID);

/*
    empty move routine 0
 */
static VOID Em22_mv00(VOID);

/*
    empty branch routine of move 1
 */
static VOID Em22_mv01_br(VOID);

/*
    empty move routine 1
 */
static VOID Em22_mv01(VOID);

/*
    empty branch routine of move 2
 */
static VOID Em22_mv02_br(VOID);

/*
    empty move routine 2
 */
static VOID Em22_mv02(VOID);

/*
    empty branch routine of move 3
 */
static VOID Em22_mv03_br(VOID);

/*
    empty move routine 3
 */
static VOID Em22_mv03(VOID);

/*
    empty branch routine of move 4
 */
static VOID Em22_mv04_br(VOID);

/*
    empty move routine 4
 */
static VOID Em22_mv04(VOID);

/*
    empty branch routine of move 5
 */
static VOID Em22_mv05_br(VOID);

/*
    empty move routine 5
 */
static VOID Em22_mv05(VOID);

/*
    empty branch routine of move 6
 */
static VOID Em22_mv06_br(VOID);

/*
    empty move routine 6
 */
static VOID Em22_mv06(VOID);

/*
    empty branch routine of move 7
 */
static VOID Em22_mv07_br(VOID);

/*
    empty move routine 7
 */
static VOID Em22_mv07(VOID);

/*
    empty branch routine of move 8
 */
static VOID Em22_mv08_br(VOID);

/*
    empty move routine 8
 */
static VOID Em22_mv08(VOID);

/*
    empty branch routine of move 9
 */
static VOID Em22_mv09_br(VOID);

/*
    empty move routine 9
 */
static VOID Em22_mv09(VOID);

/*
    empty branch routine of move 10
 */
static VOID Em22_mv0a_br(VOID);

/*
    empty move routine 10
 */
static VOID Em22_mv0a(VOID);

/*
    empty branch routine of move 11
 */
static VOID Em22_mv0b_br(VOID);

/*
    empty move routine 11
 */
static VOID Em22_mv0b(VOID);

/*
    empty branch routine of move 12
 */
static VOID Em22_mv0c_br(VOID);

/*
    empty move routine 12
 */
static VOID Em22_mv0c(VOID);

/*
    empty branch routine of move 13
 */
static VOID Em22_mv0d_br(VOID);

/*
    empty move routine 13
 */
static VOID Em22_mv0d(VOID);

/*
    empty branch routine of move 14
 */
static VOID Em22_mv0e_br(VOID);

/*
    empty move routine 14
 */
static VOID Em22_mv0e(VOID);

/*
    empty branch routine of move 15
 */
static VOID Em22_mv0f_br(VOID);

/*
    empty move routine 15
 */
static VOID Em22_mv0f(VOID);

/*
    damage routine: runs the damage routine of Routine_1
 */
static VOID Em22_Damage(VOID);

/*
    empty damage routine 0
 */
static VOID Em22_dm00(VOID);

/*
    empty damage routine 1
 */
static VOID Em22_dm01(VOID);

/*
    empty damage routine 2
 */
static VOID Em22_dm02(VOID);

/*
    death routine: runs the death routine of Routine_1
 */
static VOID Em22_Die(VOID);

/*
    empty death routine 0
 */
static VOID Em22_die00(VOID);

/*
    empty death routine 1
 */
static VOID Em22_die01(VOID);

/*
    empty death routine 2
 */
static VOID Em22_die02(VOID);

/*
    runs the scripted routine of Routine_1
 */
static VOID Em22_Scenario(VOID);

/*
    empty scripted routine 0
 */
static VOID Em22_sce00(VOID);

/*
    empty scripted routine 1
 */
static VOID Em22_sce01(VOID);

/*
    empty scripted routine 2
 */
static VOID Em22_sce02(VOID);

/*
    empty scripted routine 3
 */
static VOID Em22_sce03(VOID);

/*
    empty routine of Routine_0 7
 */
static VOID Em22_Dead(VOID);

/*
    player damage routine of the character, entered in G.pPldamage_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldamege_Em22(VOID);

/*
    empty player damage routine
 */
static VOID Em22_pldm00(VOID);

/*
    empty player damage routine
 */
static VOID Em22_pldm01(VOID);

/*
    player death routine of the character, entered in G.pPldie_Em: runs the
    routine of G.Player.Routine_1
 */
static VOID Pldie_Em22(VOID);

/*
    empty player death routine
 */
static VOID Em22_pldie00(VOID);

/*
    empty routine of Routine_0 6
 */
static VOID Em22_routine6(VOID);

#endif      // _EM22_C_

#endif      // EM22_H
