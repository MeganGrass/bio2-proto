/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM20.H
 */

#ifndef EM20_H
#define EM20_H

#include "DEF\TYPES.H"
#include "STAGE.H"

#ifdef _EM20_C_

// the layout of ENEMY_WORK.Free used by the dog
struct tagEM20_FREE_WORK
{
    SHORT Sight_flg;        // EM20_SIGHT_SEE_PL
    SHORT Oba_hit;          // return value of Oba_ck_hit against the player, not read
    SHORT Pl_dist;          // distance to the player in x and z
    SHORT Atck_wait;        // frames before running may turn into another leap
    SHORT unk08;            // cleared by Em20_Init
    SHORT Sca_hit;          // return value of Sca_ck_hit
    SHORT Stuck_cnt;        // frames in a row with Sca_hit set
    SHORT unk0E;            // cleared by Em20_Init
    USHORT Sight;           // return value of Sight_ck_pl
    SHORT Turn;             // random turn step toward the player
    SHORT Grab_flg;         // non-zero: the next leap that reaches the player takes hold of him
    SHORT Howl_wait;        // frames before the dog may howl again, counted down while walking
    USHORT Step_up;         // bit 0 of Sca_info at the step: 1 climb it, 0 jump down
    USHORT Step_type;       // Type of the collision entry of the step
};

#define EM20_FREE(p)        ((EM20_FREE_WORK*)(p)->Free)

#define EM20_SIGHT_SEE_PL   (1 << 0)    // Sight_flg: the last finished sight check saw the player

// prototypes

/*
    per-frame routine of the dog: runs the Routine_0 routine, then the collision
    work, sets the neck flags for the routine, turns the neck and draws the
    shadow. While STOP_ENEMY_MOVE or Type bit 5 is set, only the shadow is
    drawn
 */
static VOID Em20(VOID);

/*
    sets up the dog: starts motion 1 in Routine_0 1, takes its life from
    Em_life_tbl and clears Room_enemy_flg. With Type 0x40 it starts instead in
    scripted routine 0 (Routine_0 4), with Type 0x41 in scripted routine 1
 */
static VOID Em20_Init(VOID);

/*
    checks for sight of the player and measures the distance, then runs the
    branch and move routines of Routine_1. Sets which weapon aims can hit the
    dog: level (Be_flg bit 30) except in motions 1 and 0x13, and down while the
    player is within 4000. Counts Atck_wait down and keeps Stuck_cnt
 */
static VOID Em20_Move(VOID);

/*
    waiting, branch: gets up (Routine_1 1) when the player is seen within 4000,
    is in his weapon routine within 5000 or runs within 6000, or while
    EM20_ROOM_ALERT is set
 */
static VOID Em20_mv00_br(VOID);

/*
    waiting: plays motion 1 and gets up by itself after 300 to 555 frames
 */
static VOID Em20_mv00(VOID);

/*
    getting up, branch: empty
 */
static VOID Em20_mv01_br(VOID);

/*
    getting up: plays motion 2, then walks. With Routine_3 not 0 it plays the
    motion backwards and returns to waiting; no routine of the dog sets
    Routine_3 for that
 */
static VOID Em20_mv01(VOID);

/*
    walking, branch. The first of these that applies: runs when the player's
    Damage_flg is 0 and he is within 2500 ahead; when, with Stuck_cnt 0, he is
    in his weapon routine within 5000 or runs within 6000; howls, with one chance
    in four a frame, when Howl_wait is 0 and a player with more than 80 life is
    seen beyond 7000; runs while EM20_ROOM_ALERT is set; climbs or jumps down a
    floor step it touches and faces
 */
static VOID Em20_mv02_br(VOID);

/*
    walking: turns toward the player, or, while it has been stuck for more than
    30 frames, toward the byte kept in unk09F, and moves with its feet. The
    byte holds only the low 8 bits of a heading a quarter turn to either side,
    so that direction is always within 128 (about 11 degrees) of heading 0
 */
static VOID Em20_mv02(VOID);

/*
    running, branch: leaps when the player is within 3000 ahead and Atck_wait is
    0. When his Damage_flg is set then, it barks (Routine_1 6) instead, or,
    with his life below 50, threatens or backs off (Routine_1 5 or 7) at random.
    Otherwise it climbs or jumps down a floor step it touches and faces
 */
static VOID Em20_mv03_br(VOID);

/*
    running: speeds up, turns toward the player and picks the motion for the
    turn. While Sight_flg is 0 it takes speed off on the sixth such frame (and
    every 256 frames after that, as the count is a byte), and walks once it has
    been stuck for more than 30 frames. While the player is seen the speed is
    240 and Dest_x/Dest_z follow him
 */
static VOID Em20_mv03(VOID);

/*
    howling, branch: empty
 */
static VOID Em20_mv04_br(VOID);

/*
    howling: plays motions 0xB to 0xD, with EM20_ROOM_ALERT set during motion
    0xC, then runs. A dog whose life has run out dies after motion 0xC; that
    path does not set the enemy's flag in Enemy_flg
 */
static VOID Em20_mv04(VOID);

/*
    threatening, branch: empty
 */
static VOID Em20_mv05_br(VOID);

/*
    threatening: plays motions 0xF to 0x11, then runs. Sets Grab_flg, so the
    next leap that reaches the player takes hold of him
 */
static VOID Em20_mv05(VOID);

/*
    barking, branch: empty
 */
static VOID Em20_mv06_br(VOID);

/*
    barking: plays motion 0x12, then runs
 */
static VOID Em20_mv06(VOID);

/*
    backing off, branch: empty
 */
static VOID Em20_mv07_br(VOID);

/*
    backing off: moves backwards while turning toward the player, then runs
 */
static VOID Em20_mv07(VOID);

/*
    leap, branch: empty
 */
static VOID Em20_mv08_br(VOID);

/*
    leap at the player, tested while his Damage_flg is 0, in the rising part and
    on the first frames of the descent. Reaching him takes 10 of his life. When
    Grab_flg is set or his life is gone, the dog takes hold of him: Routine_1 10
    when they head the same way (within a quarter turn), so the dog comes from
    behind, else 9. Otherwise the dog bounces off, he starts a damage routine, and
    a hit in the rising part also adds to the damage patches on his texture
    (Pl_move_vram_add). A missed leap lands and runs again
 */
static VOID Em20_mv08(VOID);

/*
    holding the player from the front, branch: empty
 */
static VOID Em20_mv09_br(VOID);

/*
    holds the player (his Routine_0 5, Routine_1 0). Each frame takes 1 off a
    Timer0 of 100, and a new pad press (Gacha_ch) 100 more, which lets him go at
    once. Kills him (Routine_1 0xB) when 50 frames pass without one or his life
    is gone. After letting go it waits 0-63 frames, then recovers (Routine_1
    0xC)
 */
static VOID Em20_mv09(VOID);

/*
    holding the player from behind, branch: empty
 */
static VOID Em20_mv0a_br(VOID);

/*
    does what Em20_mv09 does, with motion 0x1A to take hold and the player's
    Routine_1 1
 */
static VOID Em20_mv0a(VOID);

/*
    killing the player, branch: empty
 */
static VOID Em20_mv0b_br(VOID);

/*
    plays motion 0x1B and starts the player's death routine (his Routine_0 6)
 */
static VOID Em20_mv0b(VOID);

/*
    recovering, branch: empty
 */
static VOID Em20_mv0c_br(VOID);

/*
    plays motion 8, then walks
 */
static VOID Em20_mv0c(VOID);

/*
    climbing a step, branch: empty
 */
static VOID Em20_mv0d_br(VOID);

/*
    turns to face the step, climbs one floor with motion 9, then walks
 */
static VOID Em20_mv0d(VOID);

/*
    jumping down a step, branch: empty
 */
static VOID Em20_mv0e_br(VOID);

/*
    turns to face the step, jumps down with motion 0xA the number of floors
    given by bits 2-3 of Step_type plus one, then walks
 */
static VOID Em20_mv0e(VOID);

/*
    Routine_1 15, branch: empty
 */
static VOID Em20_mv0f_br(VOID);

/*
    Routine_1 15: empty
 */
static VOID Em20_mv0f(VOID);

/*
    damage routine (Routine_0 2): runs the damage routine of Routine_1, which a
    hit sets to the weapon number or the blast's Blast_rtn entry. A dog that is
    above the ground when the routine starts (Routine_3 0) gets damage routine
    7, and falls while it runs
 */
static VOID Em20_Damage(VOID);

/*
    flinches with motion 6, then backs off (Routine_1 7), or dies when its life
    has run out
 */
static VOID Em20_dm00(VOID);

/*
    is knocked over with motion 7, slides backward, lies for 0-63 frames, then
    recovers (Routine_1 0xC)
 */
static VOID Em20_dm01(VOID);

/*
    death routine (Routine_0 3): as Em20_Damage, with the death routines
 */
static VOID Em20_Die(VOID);

/*
    knocked over dead: sets the enemy's flag in Enemy_flg, slides with motion 7
    and goes to Em20_Dead. Step 3, which no step of this routine leads to,
    spreads the blood, and step 4 idles
 */
static VOID Em20_die00(VOID);

/*
    sets the enemy's flag in Enemy_flg and first runs damage routine 0
    (Em20_dm00), whose end, with the life gone, comes back to step 1: falls with
    motion 0xE and goes to Em20_Dead. Step 4, which no step of this routine
    leads to, spreads the blood, and step 5 idles
 */
static VOID Em20_die01(VOID);

/*
    scripted routines: runs the one of Routine_1
 */
static VOID Em20_Scenario(VOID);

/*
    waits until Type is 0x43, then leaps to floor 0 (height 0), safe from
    hits on the way, clears Type and starts walking
 */
static VOID Em20_sce00(VOID);

/*
    lies still with a larger shadow until Type is 0x42, then clears Type and
    gets up (Routine_1 0xC)
 */
static VOID Em20_sce01(VOID);

/*
    empty
 */
static VOID Em20_sce02(VOID);

/*
    empty
 */
static VOID Em20_sce03(VOID);

/*
    dead dog (Routine_0 7): sets Be_flg bits 1 and 6, which take it out of the
    collisions between works and with room objects, and turns the shadow into a
    pool of blood whose half sizes grow by 8 a frame for 91 frames
 */
static VOID Em20_Dead(VOID);

/*
    moves G.pEm in x and z so that, in the new pose, foot Foot_no (part
    11 + 3 * Foot_no) keeps the world position it had in the last frame. Mode is
    not used
 */
static VOID Em20_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the dog, which the stage enters in G.pPldamage_Em:
    runs the routine of the player's Routine_1
 */
static VOID Pldamege_Em20(VOID);

/*
    the player held by a dog (both values of his Routine_1; it picks the first
    motion): turns him to face away from the dog and plays the motions of the
    hold until the dog sets step 4. Then he throws the dog off, and control
    returns to him. While this runs G.pEm is the player
 */
static VOID Em20_pldm00(VOID);

/*
    player death routine of the dog, which the stage enters in G.pPldie_Em: runs
    the routine of the player's Routine_1
 */
static VOID Pldie_Em20(VOID);

/*
    the player's death by a dog: plays sub motion 4 with its sounds and effects,
    then sets his Routine_0 to 7. Step 3 widens the shadow and goes on to step
    4, which idles; steps 0-2 do not lead to them
 */
static VOID Em20_pldie00(VOID);

/*
    adds Add to the speed of the dog while it is below Max, up to Max
 */
static VOID Em20_speed_up(SHORT Add, SHORT Max);

/*
    takes Sub from the speed of the dog while it is above Min, down to Min
 */
static VOID Em20_speed_down(SHORT Sub, SHORT Min);

/*
    sets the running motion from the sign of the turn, keeping the motion frame
 */
static VOID Em20_run_motion_set(SHORT Turn);

#endif      // _EM20_C_

#endif      // EM20_H
