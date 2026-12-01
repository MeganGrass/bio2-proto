/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SPL_AUTO.H
 */

#ifndef SPL_AUTO_H
#define SPL_AUTO_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"

// the follower's layout of ENEMY_WORK.Free. The followers are the characters with ids 0x40
// and up, which live in enemy slots and run these routines (EM4x sources)
struct tagSPL_FREE_WORK
{
    ULONG Dist;             // x/z distance stored by the character's routine: to the point Goal_x,
                            // Goal_z as Spl_soba_pos_set returned it; some characters store the
                            // distance to the player
    UCHAR unk04[8];         // unknown
    SHORT Goal_x;           // route goal x, a point near the player
    SHORT Goal_z;           // route goal z
};

#define SPL_FREE(p)     ((SPL_FREE_WORK*)(p)->Free)

// the distance in SPL_FREE(p)->Dist
#define SPL_DIST(p)     (SPL_FREE(p)->Dist)

// globals
// movement tables of the followers. Speed is the distance moved per frame; the turn rate is the
// angle turned per frame, 4096 = one turn
extern UCHAR Subpl_walk2[16][2];            // per character id - 0x40, walking: {speed, turn rate}
extern UCHAR Subpl_back2[16][2];            // walking backward: {speed, turn rate}
extern UCHAR Subpl_dir2[16][2];             // turning: {speed, turn rate}
extern UCHAR Subpl_ato2[16][2];             // stepping backward: {speed, turn rate}
extern UCHAR Subpl_run2[16][2];             // running: {speed, turn rate}

// prototypes

// The followers' own behaviour. A state is a value of Routine_1; Routine_2 is the step inside
// it. In its move routine (Routine_0 1) a character calls the state's branch function (_br),
// which may choose another state, and then the move function of the state it is then in. The
// tables in the EM4x sources hold, by state (some have only the first three):
//   0  wait                                   Spl_auto_mv00
//   1  walk to the route destination          Spl_auto_mv01
//   2  turn toward the player                 Spl_auto_mv02
//   3  walk to the destination at half speed  Spl_auto_mv03
//   4  turn the player's way, or to him       Spl_auto_mv04 or Spl_auto_mv04_1
//   5  run to the route destination           Spl_auto_mv05
//   6  entered on the player's fire or        Spl_auto_mv06
//      Damage_flg
//   7  back away from the player              Spl_auto_mv07
// A branch that enters a state at step 1 skips its set-up step, so the motion already playing
// goes on. Root_ck sets the destination, Dest_x / Dest_z, on the way through the room's areas
// to the goal (in some characters, to the player)

/*
    branches from waiting, a later test replacing an earlier one: state 1 when
    SPL_DIST is above 1500; 2 when the player is more than 0x4B0 off the
    heading; 6 for id 0x4B while the player is firing, and for any id while
    G.Player.Damage_flg is not 0
 */
VOID Spl_auto_mv00_br(VOID);

/*
    chooses state 1 when SPL_DIST is above 200, 2 when the player is more than
    0x4B0 off the heading, and 6 for id 0x4B while the player is firing
 */
VOID Spl_auto_mv00_br_1(VOID);

/*
    chooses state 1 when SPL_DIST is above 200. Not called
 */
VOID Spl_auto_mv00_br_2(VOID);

/*
    waits, playing motion 2 of the first sub motion data
 */
VOID Spl_auto_mv00(VOID);

/*
    chooses state 3, step 1, when SPL_DIST is below 500 or the point Goal_x /
    Goal_z is more than 0x400 off the heading; 5 when SPL_DIST is above 3000; 6
    for id 0x4B while the player is firing, and for any id while
    G.Player.Damage_flg is not 0
 */
VOID Spl_auto_mv01_br(VOID);

/*
    walks toward the destination Dest_x / Dest_z with motion 5
 */
VOID Spl_auto_mv01(VOID);

/*
    chooses state 0 once the player is within 0x40 of the heading; 1, step 1,
    when SPL_DIST is above 2000; 6 for id 0x4B while the player is firing, and
    for any id while G.Player.Damage_flg is not 0
 */
VOID Spl_auto_mv02_br(VOID);

/*
    turns toward the player, with motion 5
 */
VOID Spl_auto_mv02(VOID);

/*
    chooses state 1, step 1, when the point Goal_x / Goal_z is within 0x200 of
    the heading and SPL_DIST is above 1000; 4, step 1, when SPL_DIST is below
    100 (id 0x4B) or 300 (other ids); 6 for id 0x4B while the player is firing,
    and for any id while G.Player.Damage_flg is not 0
 */
VOID Spl_auto_mv03_br(VOID);

/*
    chooses state 1, step 1, when the point Goal_x / Goal_z is within 0x200 of
    the heading and SPL_DIST is above 1000, and 4, step 1, when SPL_DIST is
    below 500. Not called
 */
VOID Spl_auto_mv03_br_1(VOID);

/*
    walks toward the destination Dest_x / Dest_z at half the walking speed, with
    motion 5 and footsteps
 */
VOID Spl_auto_mv03(VOID);

/*
    chooses state 0 once the player's heading is within the turn rate of its
    own; 6 for id 0x4B while the player is firing, and for any id while
    G.Player.Damage_flg is not 0
 */
VOID Spl_auto_mv04_br(VOID);

/*
    turns at twice the turn rate until it faces the way the player faces, with
    motion 5
 */
VOID Spl_auto_mv04(VOID);

/*
    chooses state 3 when SPL_DIST is below 1000 or the point Goal_x / Goal_z is
    more than 0x400 off the heading; 6 for id 0x4B while the player is firing,
    and for any id while G.Player.Damage_flg is not 0
 */
VOID Spl_auto_mv05_br(VOID);

/*
    runs toward the destination Dest_x / Dest_z with motion 0 and footsteps
 */
VOID Spl_auto_mv05(VOID);

/*
    while the player is firing, restarts the hold of state 6 by setting unk09E
    to 0x78 frames. Never changes the state
 */
VOID Spl_auto_mv06_br(VOID);

/*
    plays motion 6 of the first sub motion data, then its motion 7 while unk09E
    counts down from 0x78 to 0, then motion 6 backwards and returns to state 0.
    Starts over when the player is firing during the last part
 */
VOID Spl_auto_mv06(VOID);

/*
    chooses state 0 once the player is within the turn rate of the heading; 6
    for id 0x4B while the player is firing, and for any id while
    G.Player.Damage_flg is not 0
 */
VOID Spl_auto_mv04_br_1(VOID);

/*
    turns toward the player at twice the turn rate, with motion 5 and footsteps
 */
VOID Spl_auto_mv04_1(VOID);

/*
    chooses state 0 once G.Player.Damage_flg is 0
 */
VOID Spl_auto_mv07_br(VOID);

/*
    walks backward while turning toward the player, at the speed and turn rate
    of Subpl_ato2, with motion 0 and footsteps
 */
VOID Spl_auto_mv07(VOID);

/*
    damage routine (used by id 0x4B when the player runs into it): slides
    directly away from where the player stood at the start, 270 in the first
    frame and 30 less in each next, with motion 0; at the end of the motion
    goes back to Routine_0 1, state 0
 */
VOID Spl_dm04(VOID);

/*
    picks the follower's goal near the player: takes the two points ll away from
    the player at the angles dir and dir2 from the player's heading, stores the
    one nearer to G.pEm in Goal_x / Goal_z of SPL_FREE(G.pEm) and returns its
    x/z distance from G.pEm
    declared without a parameter list outside SPL_AUTO.C: its callers, the
    characters' overlay sources, pass their arguments unconverted, and one
    passes no dir2
 */
#ifdef SPL_AUTO_C
ULONG Spl_soba_pos_set(SHORT ll, SHORT dir, SHORT dir2);
#else
ULONG Spl_soba_pos_set();
#endif

/*
    debug display: prints the routine numbers and Type of G.pEm. Not called
 */
VOID Spl_rno_disp(VOID);

/*
    looks for the nearest living enemy with an id below 0x40 closer than range to
    G.pEm. When one is found, returns 1 and stores in pDir and pEnemy_ptr
        mode 0      the direction from the enemy to the player, relative to the
                    player's heading; the player
        otherwise   the direction from G.pEm to the enemy; the enemy
    returns 0, with pDir set to dir, when there is none, or without a search when
    G.Enemy_num is 1. With mode 0, a goal taken at the angle pDir (see
    Spl_soba_pos_set) is on the side of the player away from the enemy
 */
UCHAR Spl_near_em_ck(ULONG range, SHORT* pDir, SHORT dir, UCHAR mode);

#endif      // SPL_AUTO_H
