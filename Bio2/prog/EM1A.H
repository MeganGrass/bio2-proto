/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM1A.H
 */

#ifndef EM1A_H
#define EM1A_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>

// the character's work in ENEMY_WORK.Free
struct tagEM1A_FREE_WORK
{
    USHORT Mv02_cnt;            // rounds of Em1a_mv02 left until Routine_1 3
    SCHAR Down_life;            // counted down by the damage subroutines; negative: knocked down
    UCHAR unk03[0x1D];          // unknown
};

#define EM1A_FREE(p)    ((EM1A_FREE_WORK*)(p)->Free)

#ifdef _EM1A_C_

extern VECTOR Em10_dm_blood_ofs;    // blood offset of the zombie's damage routines (EM10.C)

// prototypes

/*
    per-frame routine of the character with id 0x1A: applies falling, runs the
    Routine_0 routine and does the collision work. While STOP_ENEMY_MOVE or Sc_id
    bit 5 is set, nothing is done
 */
static VOID Em1a(VOID);

/*
    sets up the character: hit size, Neck_no 1, neck turn limits in part 9, the
    counts of EM1A_FREE and the shadow
 */
static VOID Em1a_Init(VOID);

/*
    runs the move type of Sc_id
 */
static VOID Em1a_Move(VOID);

/*
    move type 0: runs the branch and move routines of Routine_1
 */
static VOID Em1a_Move_type00(VOID);

/*
    move types 1 and 2: does what move type 0 does, with the same tables
 */
static VOID Em1a_Move_type01(VOID);

/*
    standing: Sc_id 1 in its low five bits goes to Routine_1 1, and 2 to
    Routine_1 2
 */
static VOID Em1a_mv00_br(VOID);

/*
    standing: plays motion 0
 */
static VOID Em1a_mv00(VOID);

/*
    empty
 */
static VOID Em1a_mv01_br(VOID);

/*
    moves in three timed steps, forward, backward (motion 2) and forward again,
    then goes to Routine_1 2 or 3, picked at random
 */
static VOID Em1a_mv01(VOID);

/*
    empty
 */
static VOID Em1a_mv02_br(VOID);

/*
    moves backward and then forward, each for a random time, again and again;
    when Mv02_cnt rounds are done goes to Routine_1 3
 */
static VOID Em1a_mv02(VOID);

/*
    empty
 */
static VOID Em1a_mv03_br(VOID);

/*
    stretches parts 2 and 3 in y for a random time while shaking up and down, then
    shrinks them at twice the rate for half that time, and goes to Routine_1 2
 */
static VOID Em1a_mv03(VOID);

/*
    empty
 */
static VOID Em1a_mv04_br(VOID);

/*
    plays motion 3, forward in Routine_1 4 (falling down) and else reversed,
    taking no new damage. After falling goes to Routine_1 5; after the reversed
    motion goes to Routine_1 2 with a new Down_life
 */
static VOID Em1a_mv04(VOID);

/*
    empty
 */
static VOID Em1a_mv05_br(VOID);

/*
    waits a random time, then goes to Routine_1 6
 */
static VOID Em1a_mv05(VOID);

/*
    damage subroutine: does nothing
 */
static VOID Em1a_dm_sub00(VOID);

/*
    counts Down_life down by 1
 */
static VOID Em1a_dm_sub01(VOID);

/*
    counts Down_life down by 2
 */
static VOID Em1a_dm_sub02(VOID);

/*
    damage routine (Routine_0 2): runs the Em1a_dm_tbl routine of Routine_1 and
    Routine_2; with Down_life negative goes to Routine_0 1, Routine_1 4
 */
static VOID Em1a_Damage(VOID);

/*
    hit: spawns blood, runs the damage subroutine of Routine_1, is pushed back,
    comes forward again over a quarter of that distance each frame, then goes to
    Routine_0 1, Routine_1 2
 */
static VOID Em1a_dm00(VOID);

/*
    death routine (Routine_0 3): runs the Em1a_die_tbl routine of Routine_1 and
    Routine_2
 */
static VOID Em1a_Die(VOID);

/*
    spawns blood, plays motion 3, then goes to Routine_0 7
 */
static VOID Em1a_die00(VOID);

/*
    does what Em1a_die00 does, with part 1 blown apart while the body slides back
 */
static VOID Em1a_die01(VOID);

/*
    empty
 */
static VOID Em1a_Scenario(VOID);

/*
    routine of the dead character (Routine_0 7): empty
 */
static VOID Em1a_Dead(VOID);

/*
    player damage routine of the character: runs the Pldamage_Em1a_tbl routine of
    the player's Routine_1. The table has no entries
 */
static VOID Pldamege_Em1a(VOID);

/*
    player death routine of the character: runs the Pldie_Em1a_tbl routine of the
    player's Routine_1. The table has no entries
 */
static VOID Pldie_Em1a(VOID);

#endif      // _EM1A_C_

#endif      // EM1A_H
