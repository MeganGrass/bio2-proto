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

// the dog's layout of ENEMY_WORK.Free
struct tagEM20_FREE_WORK
{
    SHORT Sight_flg;        // EM20_SIGHT_SEE_PL
    SHORT Oba_hit;          // return value of Oba_ck_hit against the player, not read
    SHORT Pl_dist;          // distance to the player in x and z
    SHORT Atck_wait;        // frames left before the dog may leap again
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

#define EM20_ROOM_ALERT     (1 << 0)    // G.Room_enemy_flg: set by a howling dog, the others give chase

// prototypes

/*
    per-frame routine of the dog: runs the Routine_0 routine, then the collision
    work, sets the neck flags for the routine, turns the neck and places the
    shadow. While STOP_ENEMY_MOVE or Sc_id bit 5 is set, only the shadow is
    placed
 */
static VOID Em20(VOID);

/*
    sets up the dog, takes its life from Em_life_tbl and starts motion 1. With
    Sc_id 0x40 it starts in Routine_0 4 with Routine_1 0, with Sc_id 0x41 with
    Routine_1 1
 */
static VOID Em20_Init(VOID);

/*
    checks for sight of the player and measures the distance, runs the branch
    and move routines of Routine_1, clears Be_flg bits 29-31 and sets bit 30
    again except in motions 1 and 0x13, calls Em_atk_flg_set29(4000), counts
    Atck_wait down and keeps Stuck_cnt
 */
static VOID Em20_Move(VOID);

/*
    waiting, branch: gets up (Routine_1 1) when the player is seen within 4000,
    is in his weapon routine within 5000 or runs within 6000, or when a dog has
    howled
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
    getting up: plays motion 2, then walks. With Routine_3 set it plays the
    motion backwards and returns to waiting
 */
static VOID Em20_mv01(VOID);

/*
    walking, branch: starts running when the player is within 2500 ahead and not
    being hurt, when he is in his weapon routine or runs nearby while the dog is
    not stuck, or when a dog has howled. May howl when a player with more than
    80 life is seen beyond 7000. Otherwise takes a step it is touching and faces
 */
static VOID Em20_mv02_br(VOID);

/*
    walking: turns toward the player, or, after being stuck for more than 30
    frames, toward the direction taken from unk09F, and moves with its feet
 */
static VOID Em20_mv02(VOID);

/*
    running, branch: leaps when the player is within 3000 ahead and Atck_wait is
    0; while the player is being hurt it takes Routine_1 6, or 5 or 7 when his
    life is below 50. Otherwise takes a step it is touching and faces
 */
static VOID Em20_mv03_br(VOID);

/*
    running: speeds up, turns toward the player and picks the motion for the
    turn. While the player is not seen it takes speed off once, on the sixth
    frame, and walks once it has been stuck for more than 30 frames
 */
static VOID Em20_mv03(VOID);

/*
    howling, branch: empty
 */
static VOID Em20_mv04_br(VOID);

/*
    howling: plays motions 0xB to 0xD, sets EM20_ROOM_ALERT during the howl and
    then runs. A dog whose life has run out dies after the howl
 */
static VOID Em20_mv04(VOID);

/*
    threatening, branch: empty
 */
static VOID Em20_mv05_br(VOID);

/*
    threatening: plays motions 0xF to 0x11, then runs. Sets Grab_flg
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
    leap at the player. On reaching him it takes 10 of his life. When Grab_flg
    is set or his life is gone, the dog takes hold of him (Routine_1 9 or 10 by
    their facing). Otherwise the dog bounces off and he starts a damage routine;
    only a hit in the air also adds blood to him
 */
static VOID Em20_mv08(VOID);

/*
    holding the player from one side, branch: empty
 */
static VOID Em20_mv09_br(VOID);

/*
    holds the player (his Routine_0 5, Routine_1 0). Each frame takes 1 off a
    Timer0 of 100, and a new pad press (Gacha_ch) 100 more, which lets him go at
    once. Kills him (Routine_1 0xB) when 50 frames pass first or his life is gone
 */
static VOID Em20_mv09(VOID);

/*
    holding the player from the other side, branch: empty
 */
static VOID Em20_mv0a_br(VOID);

/*
    does what Em20_mv09 does, with motion 0x1A and the player's Routine_1 1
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
    damage routine: a dog hit in the air switches to damage routine 7 and falls
    to the ground; runs the damage routine of Routine_1
 */
static VOID Em20_Damage(VOID);

/*
    flinches with motion 6, then backs off (Routine_1 7), or dies when its life
    has run out
 */
static VOID Em20_dm00(VOID);

/*
    is knocked over with motion 7, lies for a random time, then recovers
    (Routine_1 0xC)
 */
static VOID Em20_dm01(VOID);

/*
    death routine: as Em20_Damage, with the death routines
 */
static VOID Em20_Die(VOID);

/*
    knocked over dead: sets the enemy's saved flag, slides with motion 7 and
    goes to Em20_Dead. Steps 3 and 4 spread the blood; nothing sets step 3
 */
static VOID Em20_die00(VOID);

/*
    sets the enemy's saved flag and runs the damage routine of Routine_1 0 first,
    whose end comes back to step 1: falls with motion 0xE and goes to
    Em20_Dead. Steps 4 and 5 spread the blood; nothing sets step 4
 */
static VOID Em20_die01(VOID);

/*
    scripted routines: runs the one of Routine_1
 */
static VOID Em20_Scenario(VOID);

/*
    waits until Sc_id is 0x43, then leaps to height 0 and starts walking
 */
static VOID Em20_sce00(VOID);

/*
    lies still with a larger shadow until Sc_id is 0x42, then gets up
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
    dead dog: turns the shadow into a pool of blood that grows for 91 frames
 */
static VOID Em20_Dead(VOID);

/*
    moves the dog so that foot Foot_no stays where it was in the new pose.
    Mode is not used
 */
static VOID Em20_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    player damage routine of the dog: runs the routine of the player's Routine_1.
    The stage registers it
 */
static VOID Pldamege_Em20(VOID);

/*
    the player held by a dog: motions of the hold, the push off when the dog's
    routine sets step 4, then control returns to him
 */
static VOID Em20_pldm00(VOID);

/*
    player death routine of the dog: runs the routine of the player's Routine_1.
    The stage registers it
 */
static VOID Pldie_Em20(VOID);

/*
    the player's death by a dog: plays sub motion 4 with its sounds and effects,
    then sets his Routine_0 to 7. Steps 3 and 4 spread the shadow; nothing here
    sets step 3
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
    sets the running motion from the sign of the turn
 */
static VOID Em20_run_motion_set(SHORT Turn);

#endif      // _EM20_C_

#endif      // EM20_H
