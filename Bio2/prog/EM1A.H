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

// the layout of ENEMY_WORK.Free used by the character with id 0x1A
struct tagEM1A_FREE_WORK
{
    USHORT Mv02_cnt;            // further rounds of Em1a_mv02 after the current one, before Routine_1 3
    SCHAR Down_life;            // counted down by the damage subroutines; negative: knocked down
    UCHAR unk03[0x1D];          // unknown
};

#define EM1A_FREE(p)    ((EM1A_FREE_WORK*)(p)->Free)

#ifdef _EM1A_C_

extern VECTOR Em10_dm_blood_ofs;    // blood offset of the zombie's damage routines (EM10.C)

// prototypes

/*
    per-frame routine of the character with id 0x1A: applies falling, runs the
    Routine_0 routine and does the collision work. It also sets the body-yaw
    lock and the frozen pitch in Neck_flg, but neither turns the neck nor draws
    the shadow. While STOP_ENEMY_MOVE or Type bit 5 is set, nothing is done
 */
static VOID Em1a(VOID);

/*
    sets up the character in Routine_0 1: the first hit size, Neck_no 1, neck
    turn limits (in part 9, not in the part Neck_no names), the counts of
    EM1A_FREE and the shadow work. Life is not set
 */
static VOID Em1a_Init(VOID);

/*
    lets only weapons aimed level hit the character (Be_flg bit 30) and runs
    the move type given by bits 0-3 of Type; the table has types 0-2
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
    standing: with 1 in the low five bits of Type goes to Routine_1 1, with 2 to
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
    moves backward and then forward, both for the same random time of 2-5
    frames, again and again. A round that ends with Mv02_cnt 0 goes to
    Routine_1 3 and draws a new count
 */
static VOID Em1a_mv02(VOID);

/*
    empty
 */
static VOID Em1a_mv03_br(VOID);

/*
    stretches parts 2 and 3 in y for a random time while the character shakes
    up and down, then shrinks them at twice the rate for about half that time,
    restores their unscaled drawing and goes to Routine_1 2. The last shake
    offset stays in Pos_y
 */
static VOID Em1a_mv03(VOID);

/*
    empty
 */
static VOID Em1a_mv04_br(VOID);

/*
    falls down or gets up: plays motion 3, forward in Routine_1 4 (falling) and
    otherwise (Routine_1 6, getting up) reversed, and sets DAMAGE_FLG_BUSY so
    that hits do no new damage. After falling goes to Routine_1 5, still busy;
    after getting up goes to Routine_1 2 with a new Down_life and clears the
    flag
 */
static VOID Em1a_mv04(VOID);

/*
    empty
 */
static VOID Em1a_mv05_br(VOID);

/*
    lies still for a random time of about 30-285 frames (no motion is played),
    then goes to Routine_1 6 to get up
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
    Routine_2, without testing for a 0 entry. Then, with Down_life negative, it
    falls down (Routine_0 1, Routine_1 4)
 */
static VOID Em1a_Damage(VOID);

/*
    flinch: spawns blood, runs the damage subroutine of Routine_1 and slides
    backward, slowing down. After the motion it moves forward for 5 frames,
    each by a quarter of the distance slid, then goes to Routine_0 1,
    Routine_1 2. Its step is in Routine_3
 */
static VOID Em1a_dm00(VOID);

/*
    death routine (Routine_0 3): runs the Em1a_die_tbl routine of Routine_1 and
    Routine_2, without testing for a 0 entry
 */
static VOID Em1a_Die(VOID);

/*
    dies falling: spawns blood, plays motion 3, then goes to Routine_0 7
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
    the player's Routine_1. The table has no entries, and no stage registers
    this routine
 */
static VOID Pldamege_Em1a(VOID);

/*
    player death routine of the character: runs the Pldie_Em1a_tbl routine of the
    player's Routine_1. The table has no entries, and no stage registers this
    routine
 */
static VOID Pldie_Em1a(VOID);

#endif      // _EM1A_C_

#endif      // EM1A_H
