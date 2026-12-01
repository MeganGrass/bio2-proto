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
    USHORT Oba_hit;         // result of the hit test against the player; not read
    USHORT Pl_dist;         // XZ distance to the player
    USHORT Sca_hit;         // result of Sca_ck_hit
    SHORT Sight;            // result of Sight_ck_pl; the attacks keep their hit test result here
    SHORT Turn;             // result of the last Goto00_ck toward the player: picks the turn motion
    SHORT Atck_wait;        // frames before the next attack
    USHORT Stuck_cnt;       // frames in a row with Sca_hit not 0; not read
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
    Routine_3 as one word of debug text, then runs the Routine_0 routine and the
    collision work, and draws the shadow. While STOP_ENEMY_MOVE or Type bit 5
    is set, it only prints and draws the shadow
 */
static VOID Em23(VOID);

/*
    sets up the character in the water at the swimming height -1200, in the wait
    there (Routine_1 6), takes Life from Em_life_tbl and scales the positions of
    22 parts by 5 / 2. With Type bit 0 set it starts on land, on its floor, in
    Routine_1 0
 */
static VOID Em23_Init(VOID);

/*
    checks the sight of the player and the distance to him and runs the branch
    and move routines of Routine_1. Then lets weapons aimed level hit it, and
    also weapons aimed down while the player is within 2500, counts the wait
    timers down and counts Stuck_cnt
 */
static VOID Em23_Move(VOID);

/*
    branch routine of the wait on land, while G.Player.Damage_flg is 0: walks
    when the player is within 4000, else threatens when he is seen within 5000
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
    branch routine of the walk: climbs down into the water at a floor step it
    faces; else threatens when G.Player.Damage_flg is set, the player is seen
    within 5000 and Threat_wait is 0; else, while the flag is 0 and Atck_wait
    is 0, jumps to bite a player ahead within 6000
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
    jumping bite: plays the motion for the side the player is on and jumps along
    its heading, which it does not turn. In the air, on the motion frames of
    Em23_bite_frame, a player within 800 in x and z of the point 700 along x
    of part 15 is hit: he goes to his damage routine, or to his death routine
    when his Life is already negative, and loses no Life. While
    G.Player.Damage_flg is set in the air it spawns blood at part 15 every
    frame. After landing it swims or walks again
 */
static VOID Em23_jump_bite(VOID);

/*
    branch routine of the swim. While swimming at the surface it makes the first
    of these that applies: jumps to bite a player ahead within 6000 while
    G.Player.Damage_flg and Atck_wait are 0; waits in the water, with one chance
    in four a frame, when he is seen beyond 5000; dives when he is within 3000
    and not seen; climbs onto land at a floor step it faces. In every water
    state, when none of these applies and the player is more than 1000 off the
    heading, it turns half a circle: with the attack when Atck_wait is 0, else
    without it when Turn_wait is 0. When no turn starts, a seen player within
    3000 clears Rise_wait
 */
static VOID Em23_swim_br(VOID);

/*
    swims toward the player with motion 4, or motion 3 when Routine_3 is set.
    After a dive it rises back to the swimming height once Rise_wait runs out,
    and there Damage_flg is cleared
 */
static VOID Em23_swim(VOID);

/*
    empty branch routine of the dive
 */
static VOID Em23_dive_br(VOID);

/*
    dive: plays motion 5 and, from motion frame 4, sinks until it reaches the
    floor or the motion ends, then swims under water. It starts to rise after
    100 frames, sooner when Em23_swim_br clears Rise_wait. Weapons pass over it
    from the start of the dive until it is back at the surface
 */
static VOID Em23_dive(VOID);

/*
    branch routine of the wait in the water. While G.Player.Damage_flg is 0 it
    swims again unless the player is seen at 4000 to 6000, and for a player
    who is seen there it threatens when Threat_wait is 0. When neither applies,
    whatever the flag, it dives while the player is in his weapon routine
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
    plays a turn motion, then turns the heading by half a circle and swims.
    Timer0 holds the turn toward the player that picks the motion. When the
    character's own Damage_flg is set (it was hit) and it is not under water,
    it dives instead
 */
static VOID Em23_turn(VOID);

/*
    empty branch routine of the turning attack
 */
static VOID Em23_turn_attack_br(VOID);

/*
    turns half a circle with its own turn motion; on motion frames 7 to 15 a
    player within 800 in x and z of part 9 is hit and loses no Life. While
    G.Player.Damage_flg is set it spawns blood at part 9 every frame; when the
    flag was already set before the hit test, which it then skips, the offset
    passed is not initialised
 */
static VOID Em23_turn_attack(VOID);

/*
    empty branch routine of the climb
 */
static VOID Em23_climb_br(VOID);

/*
    climb between land and water: turns to face the floor step found. With
    Routine_3 set it climbs from the water onto land: it rises toward the height
    one floor up while it shrinks the hit radii to 800 and 400, and ends when
    the radii get there. Else it goes from the land down to height -1200 and
    sets the radii back to 2200 and 800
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
    reaction in the water: spawns blood and starts the turn (move 8), its motion
    picked by the side the player is on. Damage_flg stays set, so the turn ends
    in a dive unless the character is already under water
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
    dead body: sets Be_flg bits 1 and 6, which take it out of the collisions
    between works and with room objects, then turns its shadow into a pool of
    blood whose half sizes grow by 8 a frame for 91 frames
 */
static VOID Em23_Dead(VOID);

/*
    player damage routine of the character, entered in G.pPldamage_Em: runs the
    routine of G.Player.Routine_1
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
    player death routine of the character, entered in G.pPldie_Em: runs the
    routine of G.Player.Routine_1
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
