/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM25.H
 */

#ifndef EM25_H
#define EM25_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "STAGE.H"

// the layout of ENEMY_WORK.Free used by the character with id 0x25
struct tagEM25_FREE_WORK
{
    USHORT Sight_flg;   // EM25_SIGHT_SEE_PL
    SHORT Oba_hit;      // result of the hit test against the player
    SHORT Pl_dist;      // x/z distance to the player
    SHORT Atck_wait;    // frames before the next attack
    SHORT Die_flg;      // set by the death routines
    SHORT Sca_hit;      // result of Sca_ck_hit
    SHORT Stuck_cnt;    // frames Sca_hit has been set in a row
    SHORT Bomb_cnt;     // times Em25_dm00 has blown parts off
    SHORT Work0;        // work: sight result, turn, blown off entry, part loop counter
    SHORT Work1;        // work of the routines
    SHORT Work2;        // work of the routines
    SHORT Turn;         // turn step of the turning moves; the direction of the hop of Em25_mv0a
    SHORT Sca_min;      // low edge of the box to climb; not read
    SHORT Sca_max;      // high edge of that box; not read
    SHORT Step_up;      // Em25_mv09 goes up a floor instead of down one
    SHORT Sca_x_side;   // 1 when the two edges are x values, 0 for z; not read
};

#define EM25_FREE(p)    ((EM25_FREE_WORK*)(p)->Free)

#define EM25_SIGHT_SEE_PL   (1 << 0)    // Sight_flg: the last finished sight check saw the player

// Sc_id: where the character is. Em25_Init turns 3-0x1F into EM25_SC_CEILING
#define EM25_SC_FLOOR       0       // on the floor
#define EM25_SC_FLOOR2      1       // on the floor, with other decision and wait routines
#define EM25_SC_CEILING     2       // upside down on the ceiling
#define EM25_SC_WALL_UP     3       // on a wall, going up
#define EM25_SC_WALL_DOWN   4       // on a wall, going down
#define EM25_SC_WALL_FOOT   5       // on the floor again after going down a wall
#define EM25_SC_APPEAR0     0x40    // placed in scripted routine 0, which waits while Sc_id is this
#define EM25_SC_APPEAR1     0x41    // placed in scripted routine 1, which waits while Sc_id is this

// part i of the pair of parts (1 or 2) that the loop of a death routine is at
#define EM25_LOOP_PART(parts, i)    (parts)[EM25_FREE(G.pEm)->Work0 * 2 + (i)]

// Poly_rgb of a blown off part
#define EM25_BOMB_RGB       0x00207F60

// the colour of the shadow Em25_Dead gives the dead body
#define EM25_KAGE_RGB       0x00DF809F

#ifdef _EM25_C_

// prototypes

/*
    per-frame routine of the character with id 0x25. Unless STOP_ENEMY_MOVE or
    Sc_id bit 5 is set, runs the Routine_0 routine and the collision work.
    While Be_flg bit 1 is clear it stores the hit size and that plus 100 in
    unk04 and unk06 of the shadow work; both are 0 more than 3000 above the
    ground. Then draws the shadow
 */
static VOID Em25(VOID);

/*
    sets up the character in Routine_0 1: motion 16, hit size 0, life from
    Em_life_tbl, model scale 0xCCC and the shadow. With Sc_id below
    EM25_SC_CEILING it stands on its floor; with 2-0x1F it hangs upside down at
    y -10800 as EM25_SC_CEILING. With EM25_SC_APPEAR0 or EM25_SC_APPEAR1 it
    starts in scripted routine 0 or 1
 */
static VOID Em25_Init(VOID);

/*
    updates the sight flag and the distance to the player. While Routine_1 is 0
    it runs the decision routine of Sc_id, then the move routine of Routine_2.
    Clears bits 29-31 of Be_flg, calls Em_atk_flg_set(4000) on the floor, and
    counts the timers
 */
static VOID Em25_Move(VOID);

/*
    decision routine of EM25_SC_FLOOR; a later test overrides an earlier one.
    Turns to a player within 6000 who is not seen (move 3). When no attack wait
    runs, may start the rush (move 6) or the spit (move 7). Hops aside (move 10)
    for a random half of the frames of step 2 of the player's weapon routine, and
    when stuck for over 30 frames. Creeps (move 11) while the player is hit
 */
static VOID Em25_Move_type00(VOID);

/*
    decision routine of EM25_SC_FLOOR2 and EM25_SC_WALL_FOOT; a later test
    overrides an earlier one. Starts move 3 while a turn of 0x80 is needed and
    the player is within 8000 or in step 2 of his weapon routine. When no attack
    wait runs, may start move 6 or 7 for a seen player within 7500, or 7 for
    one ahead within 6000. Hops aside (move 10) now and then while he is in
    that step, and when stuck for over 30 frames. Work2 is stored and not read
 */
static VOID Em25_Move_type01(VOID);

/*
    decision routine of EM25_SC_CEILING: drops on the player (move 8) when he is
    within 3000 and no attack wait runs, or is in step 2 of his weapon routine.
    Else, when he is farther than 5000, starts move 2, or move 11 when he is
    ahead
 */
static VOID Em25_Move_type02(VOID);

/*
    decision routine of EM25_SC_WALL_UP: empty
 */
static VOID Em25_Move_type03(VOID);

/*
    decision routine of EM25_SC_WALL_DOWN: empty
 */
static VOID Em25_Move_type04(VOID);

/*
    empty; not called, as entry 5 of Em25_move_tbl is Em25_Move_type01
 */
static VOID Em25_Move_type05(VOID);

/*
    decision routine of Sc_id 6: empty
 */
static VOID Em25_Move_type06(VOID);

/*
    decision routine of Sc_id 7: empty
 */
static VOID Em25_Move_type07(VOID);

/*
    move 0: runs the wait routine of Sc_id
 */
static VOID Em25_mv00(VOID);

/*
    waits with motion 0 for 0-63 frames, 80 more while the player is not seen,
    then starts the move that Em25_mv00_next_tbl gives
 */
static VOID Em25_mv00_00(VOID);

/*
    waits with motion 0
 */
static VOID Em25_mv00_01(VOID);

/*
    move 1: walks with motion 3, turning toward a seen player, and adds 60 to
    the speed of the step; on the ceiling it moves the other way along the
    heading
 */
static VOID Em25_mv01(VOID);

/*
    common part of the walking moves. On the floor or ceiling it first tests the
    collision data: a floor step ahead (on the floor only) starts move 9, and an
    entry ahead with Type bit 2 or 3 starts move 12 to climb it. Otherwise plays
    the motion for a random time, with Spd_x set from the movement of a foot and
    cut to its low byte, then starts move 0, or move 13 on a wall
 */
static VOID Em25_walk(VOID);

/*
    move 2: turns on the spot by 0x18 a frame to a random side for 0-63 frames,
    then starts move 0, or 4 for a seen player; starts move 4 as soon as the
    seen player is ahead
 */
static VOID Em25_mv02(VOID);

/*
    move 3: turns toward the player by 0x80 a frame with motion 2
 */
static VOID Em25_mv03(VOID);

/*
    turns toward the player by Turn a frame for 80-111 frames, or until he is
    ahead. Then starts move 0, or 11 for a seen player, and stores his position
    as the destination
 */
static VOID Em25_turn_pl(VOID);

/*
    move 4: walks toward the player with motion 2, adding 100 to the speed of the
    step
 */
static VOID Em25_mv04(VOID);

/*
    move 5: turns toward the player by 0x20 a frame with motion 3
 */
static VOID Em25_mv05(VOID);

/*
    move 6: rush attack. On the floor it climbs what is ahead, as Em25_walk.
    Else it plays motion 8, turns toward the player with motion 11, then runs at
    him. Touching a player who is not being hit while running starts his damage
    routine, raises a negative life to 1 and copies one of two blood pictures.
    Ends in move 0 on EM25_SC_FLOOR with an attack wait of 15
 */
static VOID Em25_mv06(VOID);

/*
    move 7: spawns effect 0x0D002000 at part 0 with motion 12 and sound 4, then
    starts move 11 with an attack wait of 15
 */
static VOID Em25_mv07(VOID);

/*
    move 8: drops from the ceiling, rolling upright, onto the floor under it.
    Touching a player who is not being hit on the way starts his damage routine
    as Em25_mv06 does. Then plays motion 7 and starts move 0 on a random one of
    the two floor values of Sc_id
 */
static VOID Em25_mv08(VOID);

/*
    move 9: turns to the side stored in unk09F and goes down one floor with
    motion 15, or up one with motion 14 when Step_up is set
 */
static VOID Em25_mv09(VOID);

/*
    move 10: hops to one side with motion 6, the angle drawn at random and up to
    255 more while the player is not seen, then starts move 0, or 4 for a seen
    player
 */
static VOID Em25_mv0a(VOID);

/*
    move 11: walks toward the player with motion 3, taking 20 from the speed of
    the step
 */
static VOID Em25_mv0b(VOID);

/*
    move 12: climbs from one surface to the next with hit size 2: turns to face
    it, plays motion 13 for 31 frames, then changes Sc_id: floor to wall up,
    wall up to ceiling, ceiling to wall down, wall down to EM25_SC_WALL_FOOT.
    Ends in move 13 on a wall, else in move 0
 */
static VOID Em25_mv0c(VOID);

/*
    move 13: climbs along a wall with motion 2. Goes on in step 2 of move 12 above
    y -9000 going up, or within 1800 of the ground going down
 */
static VOID Em25_mv0d(VOID);

/*
    move 14: empty
 */
static VOID Em25_mv0e(VOID);

/*
    move 15: empty
 */
static VOID Em25_mv0f(VOID);

/*
    sets Spd_x of G.pEm to the x/z distance between where its joint matrices,
    scaled by Scale when that is not 0, put part 4 + 8 * Foot_no and that part's
    world position of the last frame. Sets 0 when the part before it has Be_flg
    bit 0 clear
 */
static VOID Em25_Foot_spd_set(UCHAR Foot_no, LONG Scale);

/*
    damage routine: on its first call clears unk00 of the shadow work and takes
    the ground from the floor number. Runs the damage routine of Routine_2
 */
static VOID Em25_Damage(VOID);

/*
    damage: flinches with motion 1. With DAMAGE_FLG_HEAVY it picks a random
    entry of Em25_bomb_parts_tbl and, unless Em25_bombed_parts holds it, records
    it and blows off that part and the next one. Then starts move 3 or 4 by Sc_id
    bit 0, or move 10 for a seen player
 */
static VOID Em25_dm00(VOID);

/*
    death routine: on its first call clears unk00 of the shadow work, takes the
    ground from the floor number and sets the enemy flag of Em_set_flg. Runs the
    death routine of Routine_1
 */
static VOID Em25_Die(VOID);

/*
    death in pieces: blows off parts 0 and 19, drops the pairs of parts that are
    still whole, plays motion 1 and goes to Routine_0 7. Step 3, which no step of
    this routine leads to, turns the shadow to blood
 */
static VOID Em25_die00(VOID);

/*
    death in one piece: falls with motion 4, then motion 5, and sets bit 29 of
    Be_flg from frame 14 of motion 4 on. With Die_flg already set it starts at
    motion 5. A hit during either motion goes on to Em25_die00 when it is
    DAMAGE_FLG_HEAVY, else to Routine_0 7 with step 3. Step 5, which no step of
    this routine leads to, turns the shadow to blood
 */
static VOID Em25_die01(VOID);

/*
    scripted routine: runs the scripted routine of Routine_1
 */
static VOID Em25_Scenario(VOID);

/*
    scripted routine 0: once Sc_id is no longer EM25_SC_APPEAR0, starts move 9
    on the floor
 */
static VOID Em25_sce00(VOID);

/*
    scripted routine 1: once Sc_id is no longer EM25_SC_APPEAR1, crawls forward,
    tips over an edge, climbs down a wall to floor 0 and goes on in move 0 as
    EM25_SC_WALL_FOOT
 */
static VOID Em25_sce01(VOID);

/*
    scripted routine 2: empty
 */
static VOID Em25_sce02(VOID);

/*
    scripted routine 3: empty
 */
static VOID Em25_sce03(VOID);

/*
    dead body: for 91 frames recolours the shadow and widens it, then plays sound
    9 and idles. Step 3 does the same for 121 frames while playing motion 5
 */
static VOID Em25_Dead(VOID);

/*
    moves G.pEm in x and z so that part 21 + 3 * Foot_no keeps its world position
    of the last frame. Mode is not used. Not called
 */
static VOID Em25_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the character: runs the player routine of the
    player's Routine_1
 */
static VOID Pldamege_Em25(VOID);

/*
    player damage routine: empty
 */
static VOID Em25_pldm00(VOID);

/*
    player death routine of the character: runs the player routine of the
    player's Routine_1
 */
static VOID Pldie_Em25(VOID);

/*
    player death routine 0: empty
 */
static VOID Em25_pldie00(VOID);

/*
    player death routine 1: empty
 */
static VOID Em25_pldie01(VOID);

#endif      // _EM25_C_

#endif      // EM25_H
