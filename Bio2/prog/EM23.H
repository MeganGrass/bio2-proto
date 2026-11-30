/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM23.H
 */

#ifndef EM23_H
#define EM23_H

#include "DEF\TYPES.H"
#include "STAGE.H"

// the layout of ENEMY_WORK.Free for the character with id 0x23
struct tagEM23_FREE_WORK
{
    USHORT Sight_flg;       // EM23_SIGHT_* bits
    USHORT Oba_hit;         // result of the hit test against the player
    USHORT Pl_dist;         // XZ distance to the player
    USHORT Sca_hit;         // result of Sca_ck_hit
    SHORT Sight;            // result of Sight_ck_pl; the attacks keep their hit test result here
    SHORT Turn;             // result of the last Goto00_ck toward the player
    SHORT Atck_wait;        // frames before the next attack
    USHORT Stuck_cnt;       // frames in a row with Sca_hit not 0
    UCHAR Water;            // EM23_WATER_*
    UCHAR Rise_wait;        // frames before the character comes up again
    UCHAR Threat_wait;      // frames before the next threat motion
    UCHAR Turn_wait;        // frames before the next turn
};

#define EM23_FREE(p)    ((EM23_FREE_WORK*)(p)->Free)

// EM23_FREE_WORK.Sight_flg bits
#define EM23_SIGHT_SEE_PL   (1 << 0)    // the last full sight check saw the player

// EM23_FREE_WORK.Water
#define EM23_WATER_LAND     0           // walking on a floor
#define EM23_WATER_SWIM     1           // swimming at height -1200
#define EM23_WATER_UNDER    2           // after a dive, below the swimming height

#ifdef _EM23_C_

// prototypes

/*
    per-frame routine of the character with id 0x23: prints Routine_0 to
    Routine_3, then runs the Routine_0 routine and the collision work, and draws
    the shadow. While STOP_ENEMY_MOVE or Sc_id bit 5 is set, only the shadow is
    drawn
 */
static VOID Em23(VOID);

/*
    sets up the character at the swimming height -1200 in Routine_1 6, takes
    Life from Em_life_tbl and scales the positions of 22 parts by 5 / 2. With
    Sc_id bit 0 set it starts on its floor in Routine_1 0
 */
static VOID Em23_Init(VOID);

/*
    checks the sight of the player and the distance to him, runs the branch and
    move routines of Routine_1 and counts the wait timers down and Stuck_cnt up
 */
static VOID Em23_Move(VOID);

/*
    on land, while G.Player.Damage_flg is 0: walks when the player is within
    4000, else threatens when he is seen within 5000
 */
static VOID Em23_stay_br(VOID);

/*
    plays motion 0, forward and backward in turns, with a random wait after each
 */
static VOID Em23_stay(VOID);

/*
    empty branch routine of the threat
 */
static VOID Em23_threat_br(VOID);

/*
    plays motion 7 once, then walks and blocks the next threat for 120 frames
 */
static VOID Em23_threat(VOID);

/*
    climbs down into the water at a wall it faces; else threatens when
    G.Player.Damage_flg is set, the player is seen within 5000 and Threat_wait
    is 0; else, while the flag is 0 and Atck_wait is 0, jumps to bite a player
    ahead within 6000
 */
static VOID Em23_walk_br(VOID);

/*
    walks toward the player with motion 2, or motion 1 when Routine_3 is set
 */
static VOID Em23_walk(VOID);

/*
    empty branch routine of the jumping bite
 */
static VOID Em23_jump_bite_br(VOID);

/*
    turns toward the player and jumps. On the frames of Em23_bite_frame a player
    within 800 of the point 700 along x of part 15 is hit: he goes to damage or
    death routine and loses no Life. Then swims or walks again
 */
static VOID Em23_jump_bite(VOID);

/*
    while swimming at the surface: jumps to bite a player ahead within 6000
    while G.Player.Damage_flg and Atck_wait are 0, waits in the water (one time
    in four) when he is seen beyond 5000, dives when he is within 3000 and not
    seen, or climbs onto land at a wall it faces. In every water state, when none of these applies and the player is
    more than 1000 off the heading, turns half a circle: with the attack when
    Atck_wait is 0, else without it when Turn_wait is 0. When no turn starts, a
    seen player within 3000 clears Rise_wait
 */
static VOID Em23_swim_br(VOID);

/*
    swims toward the player with motion 4, or motion 3 when Routine_3 is set;
    after a dive, rises back to the swimming height once Rise_wait runs out
 */
static VOID Em23_swim(VOID);

/*
    empty branch routine of the dive
 */
static VOID Em23_dive_br(VOID);

/*
    plays motion 5 and sinks to the floor, then swims under water for at least
    100 frames
 */
static VOID Em23_dive(VOID);

/*
    waiting in the water, while G.Player.Damage_flg is 0: swims again unless the
    player is seen at 4000 to 6000, else threatens when Threat_wait is 0. When
    neither applies, dives while the player is in his weapon routine
 */
static VOID Em23_water_stay_br(VOID);

/*
    plays motion 6, forward and backward in turns, with a random wait after each
 */
static VOID Em23_water_stay(VOID);

/*
    empty branch routine of the threat in the water
 */
static VOID Em23_water_threat_br(VOID);

/*
    plays motion 20 once, then waits in the water and blocks the next threat for
    120 frames
 */
static VOID Em23_water_threat(VOID);

/*
    empty branch routine of the turn
 */
static VOID Em23_turn_br(VOID);

/*
    plays a turn motion, then turns the heading by half a circle and swims; it
    dives instead when Damage_flg is set and the character is not under water
 */
static VOID Em23_turn(VOID);

/*
    empty branch routine of the turning attack
 */
static VOID Em23_turn_attack_br(VOID);

/*
    turns half a circle with its own turn motion; on motion frames 7 to 15 a
    player within 800 of part 9 is hit and loses no Life. While
    G.Player.Damage_flg is set it spawns blood at part 9; when the flag was
    already set on entry, the offset passed is not initialised
 */
static VOID Em23_turn_attack(VOID);

/*
    empty branch routine of the climb
 */
static VOID Em23_climb_br(VOID);

/*
    turns to face the wall found. With Routine_3 set it narrows the hit size
    and climbs from the water one floor up onto land, else it goes from the land
    one floor down into the water and restores the hit size
 */
static VOID Em23_climb(VOID);

/*
    empty branch routine of move 11
 */
static VOID Em23_mv0b_br(VOID);

/*
    empty move routine 11
 */
static VOID Em23_mv0b(VOID);

/*
    empty branch routine of move 12
 */
static VOID Em23_mv0c_br(VOID);

/*
    empty move routine 12
 */
static VOID Em23_mv0c(VOID);

/*
    empty branch routine of move 13
 */
static VOID Em23_mv0d_br(VOID);

/*
    empty move routine 13
 */
static VOID Em23_mv0d(VOID);

/*
    empty branch routine of move 14
 */
static VOID Em23_mv0e_br(VOID);

/*
    empty move routine 14
 */
static VOID Em23_mv0e(VOID);

/*
    empty branch routine of move 15
 */
static VOID Em23_mv0f_br(VOID);

/*
    empty move routine 15
 */
static VOID Em23_mv0f(VOID);

/*
    damage routine: Em23_dm_water when the character is not on land, else the
    reaction of Routine_1
 */
static VOID Em23_Damage(VOID);

/*
    reaction with motion 10 and blood, then walks or swims again
 */
static VOID Em23_dm_flinch(VOID);

/*
    reaction with motion 11, or 12 when hit from behind, sliding along the
    player's heading for 18 frames, then walks
 */
static VOID Em23_dm_blow(VOID);

/*
    reaction in the water: spawns blood and starts a turn toward the player
 */
static VOID Em23_dm_water(VOID);

/*
    death routine: runs the death routine of Routine_1
 */
static VOID Em23_Die(VOID);

/*
    plays motion 13 with blood and sets the enemy's flag in
    G.SaveData.Enemy_flg2. On land it ends at frame 20; in the water it falls
    toward the floor from frame 21 and ends with the motion. Ends in
    Routine_0 7
 */
static VOID Em23_die00(VOID);

/*
    empty, not called: no table holds it
 */
static VOID Em23_die01(VOID);

/*
    empty, not called: no table holds it
 */
static VOID Em23_die02(VOID);

/*
    runs the scripted routine of Routine_1
 */
static VOID Em23_Scenario(VOID);

/*
    empty scripted routine 0
 */
static VOID Em23_sce00(VOID);

/*
    empty scripted routine 1
 */
static VOID Em23_sce01(VOID);

/*
    empty scripted routine 2
 */
static VOID Em23_sce02(VOID);

/*
    empty scripted routine 3
 */
static VOID Em23_sce03(VOID);

/*
    after the death: sets Be_flg bits 1 and 6, then colours the shadow and
    widens it by 8 a frame for 91 frames
 */
static VOID Em23_Dead(VOID);

/*
    player damage routine: runs the routine of G.Player.Routine_1
 */
static VOID Pldamege_Em23(VOID);

/*
    empty player damage routine
 */
static VOID Em23_pldm00(VOID);

/*
    empty player damage routine
 */
static VOID Em23_pldm01(VOID);

/*
    player death routine: runs the routine of G.Player.Routine_1
 */
static VOID Pldie_Em23(VOID);

/*
    empty player death routine
 */
static VOID Em23_pldie00(VOID);

/*
    empty routine of Routine_0 6
 */
static VOID Em23_routine6(VOID);

/*
    sets Move_no to the motion of Em23_turn_motion[kind] for a zero, positive or
    negative turn; kind 0 is the jumping bite, 1 the turn, 2 the turning attack
 */
static VOID Em23_turn_motion_set(SHORT turn, UCHAR kind);

#endif      // _EM23_C_

#endif      // EM23_H
