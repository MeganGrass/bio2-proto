/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM30.H
 */

#ifndef EM30_H
#define EM30_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"

// em30's layout of ENEMY_WORK.Free
struct tagEM30_FREE_WORK
{
    ULONG Pl_dist;          // distance in x and z to the player, or with EM30_FLG_GOAL to the goal
    SHORT Goal_x;           // goal of the route search with EM30_FLG_GOAL, x
    SHORT Goal_z;           // goal, z
    ULONG Routine_old;      // Routine_0 to Routine_3 at the end of the frame before
    UCHAR Flinch_cnt;       // hits left that do not stop the running routine
    UCHAR Flg;              // EM30_FLG_* bits
    UCHAR Dm_wait;          // frames left before DAMAGE_FLG_BUSY is cleared
    UCHAR Atck_wait;        // frames left before Em30_mv01_br may pick Routine_1 3 or 7
};

#define EM30_FREE(p)        ((EM30_FREE_WORK*)(p)->Free)
#define EM30_SCNT(p)        (*(SCHAR*)&(p)->unk09E)    // unk09E, which em30 uses as a signed counter or step

#define EM30_FLG_GOAL       (1 << 0)    // Flg: the route goes to Goal_x / Goal_z instead of the player
#define EM30_FLG_PHASE      (1 << 2)    // Flg: flips each frame while Life is below 200 and the change has not come
#define EM30_FLG_CHANGING   (1 << 3)    // Flg: Em30_mv06 is running

#define EM30_SC_CHANGED     (1 << 4)    // Sc_id: the change of Em30_mv06 has started

// gives part No of G.pEm the weight Rate of its second vertex frame and blends its vertices
#define EM30_PARTS_BLEND(No, Rate) \
    { \
        PARTS_W* part = G.pEm->pSin_parts_ptr; \
        part[No].Key_rot.pad = (Rate); \
        Sa_parts_mod(&part[No], 1); \
    }

// as EM30_PARTS_BLEND, then leaves Rest as the part's weight
#define EM30_PARTS_THROB(No, Rate, Rest) \
    { \
        PARTS_W* part = G.pEm->pSin_parts_ptr; \
        part[No].Key_rot.pad = (Rate); \
        Sa_parts_mod(&part[No], 1); \
        part[No].Key_rot.pad = (Rest); \
    }

// takes Step off the weight of part No of G.pEm, down to 0, and blends its vertices
#define EM30_PARTS_SHRINK(No, Step) \
    { \
        PARTS_W* part = &G.pEm->pSin_parts_ptr[No]; \
        part->Key_rot.pad -= (Step); \
        if (part->Key_rot.pad < 0) \
        { \
            part->Key_rot.pad = 0; \
        } \
        Sa_parts_mod(part, 1); \
    }

// colours a part as bloody: mixes two colours into its packets (part flag 0x80, JOINT.H)
#define EM30_PARTS_REDDEN(Part) \
    { \
        (Part)->Free.Color.Color1 = 0x70; \
        (Part)->Be_flg |= 0x80; \
        (Part)->Free.Color.Color2 = 0x20; \
    }

// swells a part to Width in x and z by scaling it along the world axes (part flag 0x2000)
#define EM30_PARTS_SWELL(Part, Width) \
    { \
        (Part)->Be_flg |= 0x2000; \
        (Part)->Scale_x = (Width); \
        (Part)->Scale_y = 3000; \
        (Part)->Scale_z = (Width); \
    }

#ifdef _EM30_C_

// prototypes

/*
    per-frame routine of em30: measures the distance to the player, or to the
    goal, applies falling and the route search, counts Dm_wait and Atck_wait
    down, runs the Routine_0 routine, then the neck, collision and sound work.
    Below 200 life, until the change has started, parts 7, 8 and 10 to 12 throb;
    below 100 the change starts (Routine_1 6). While STOP_ENEMY_MOVE or Sc_id
    bit 5 is set, only the shadow is placed
 */
static VOID Em30(VOID);

/*
    sets up em30 with 300 life. The low four bits of Sc_id are the start type: 3
    starts in Routine_1 9 at motion frame 16, 1 in Routine_1 10 with Be_flg bit
    3. Sets the weights of the changing parts: for start type 4, parts 8, 9 and
    13 to 15 get 0xFFF. Otherwise part 16 is hidden, parts 7 to 14 get 0 with
    EM30_SC_CHANGED and 0xFFF without it, and part 15 takes part 16's model with
    EM30_SC_CHANGED or with start type 0
 */
static VOID Em30_Init(VOID);

/*
    clears Be_flg bits 29-31, sets bit 30, sets bits 31 and 29 when the player is
    within 2000 and 4000, and runs the move type of the start type
 */
static VOID Em30_Move(VOID);

/*
    move type of start types 0 to 3: runs the branch and move routines of
    Routine_1
 */
static VOID Em30_Move_type00(VOID);

/*
    move type of start type 4: runs the branch and move routines of Routine_1
    from its own tables
 */
static VOID Em30_Move_type04(VOID);

/*
    standing, branch: starts walking (Routine_1 1)
 */
static VOID Em30_mv00_br(VOID);

/*
    standing: plays motion 0
 */
static VOID Em30_mv00(VOID);

/*
    walking, branch: picks an attack (Routine_1 3, 4 or 7) from the distance and
    the player's direction; with Be_flg bit 5 set only 4. When the player's
    Routine_0 is 5 it picks Routine_1 5 or 8, or, in the phase of
    EM30_FLG_PHASE, starts the change (6)
 */
static VOID Em30_mv01_br(VOID);

/*
    walking: walks toward the destination with motion 1. When the player is more
    than 0x400 off its heading, it walks slowly for 91 frames (step 2) before it
    goes on
 */
static VOID Em30_mv01(VOID);

/*
    running, branch: empty
 */
static VOID Em30_mv02_br(VOID);

/*
    running: turns toward the destination with motion 0xE and runs with its feet
 */
static VOID Em30_mv02(VOID);

/*
    arm swing, branch: empty
 */
static VOID Em30_mv03_br(VOID);

/*
    swings the arm with motion 3, giving up early (step 2) when the player gets
    out of reach. A hit takes 10 of the player's life (a life that goes below 0
    is set to 1) and starts em30's player damage routine, 0 or 1 by his facing.
    When the point checked is at a step, the arm sticks (steps 3 and 4)
 */
static VOID Em30_mv03(VOID);

/*
    second arm swing, branch: empty
 */
static VOID Em30_mv04_br(VOID);

/*
    swings the arm with motion 4, giving up early when the player gets out of
    reach. A hit takes 10 of the player's life, as in Em30_mv03, and starts
    em30's player damage routine 2 up to motion frame 37, later his own damage
    routine
 */
static VOID Em30_mv04(VOID);

/*
    killing blow, branch: empty
 */
static VOID Em30_mv05_br(VOID);

/*
    strikes with motion 0xB. When the arm reaches the player at frame 44, starts
    the player's death routine and gives him the hit point in Sce_free0 and
    Sce_free1
 */
static VOID Em30_mv05(VOID);

/*
    change, branch: empty
 */
static VOID Em30_mv06_br(VOID);

/*
    the change: sets EM30_SC_CHANGED, room flag 29 and 150 life, and plays motion
    0x14 while parts 7 to 14 swell and throb, then walks. No hit stops it
 */
static VOID Em30_mv06(VOID);

/*
    double swing, branch: empty
 */
static VOID Em30_mv07_br(VOID);

/*
    swings the arm twice with motion 5. A hit takes 5 of the player's life (a
    life that goes below 0 is set to 1)
 */
static VOID Em30_mv07(VOID);

/*
    backing off, branch: empty
 */
static VOID Em30_mv08_br(VOID);

/*
    walks backwards with motion 1 for up to 120 frames, turning toward the
    player. Strikes (Routine_1 5) when the player is ahead and farther than 2500
    after the first 20 frames, and when the time is up
 */
static VOID Em30_mv08(VOID);

/*
    start type 4, standing, branch: empty
 */
static VOID Em30_mv00_br_type04(VOID);

/*
    start type 4: the staged entrance, stepped on by the motions' ends. It takes
    the weights of parts 8, 9 and 13 to 15 down to 0 and sets room flags 29 to
    31. Nothing here leaves step 14
 */
static VOID Em30_mv00_type04(VOID);

/*
    start type 3's entrance, branch: empty
 */
static VOID Em30_mv09_br(VOID);

/*
    the entrance of start type 3: plays motions 0x10 and 0xD, then swings its arm
    (Routine_1 3) and clears the two low bits of Sc_id
 */
static VOID Em30_mv09(VOID);

/*
    start type 1's entrance, branch: empty
 */
static VOID Em30_mv0a_br(VOID);

/*
    the entrance of start type 1: walks, gives part 15 the other arm's model and
    sets room flags 30 and 31 on the way, then swings its arm (Routine_1 3),
    clearing Sc_id bit 0 and Be_flg bit 3
 */
static VOID Em30_mv0a(VOID);

/*
    running to the goal, branch: empty
 */
static VOID Em30_mv0b_br(VOID);

/*
    runs to the fixed goal point (EM30_FLG_GOAL) with motion 0xE until it is
    within 500 of it, which takes it to the empty step 2
 */
static VOID Em30_mv0b(VOID);

/*
    charge, branch: swings both arms (Routine_1 7) when the player is within 2000
    ahead
 */
static VOID Em30_mv0c_br(VOID);

/*
    charges at the player with motion 0xE. After 21 frames with Be_flg bit 4 set,
    it swings both arms (Routine_1 7)
 */
static VOID Em30_mv0c(VOID);

/*
    turn, branch: empty
 */
static VOID Em30_mv0d_br(VOID);

/*
    turns around with motion 0x12 or 0x13, to the side of the player, then goes
    to the slow walk of Em30_mv01 (step 2)
 */
static VOID Em30_mv0d(VOID);

/*
    damage routine: at the start of a hit it turns toward the player and shows
    blood on part 2, 8 or 9 by Routine_2; from beyond 4000 the blood effect is
    another one and em30 gets 5 life back. While Flinch_cnt lasts, the
    interrupted routine goes on; after that it runs the damage routine of
    Routine_1 and Routine_2
 */
static VOID Em30_Damage(VOID);

/*
    flinches with motion 7, sets Flinch_cnt to 3 to 6, then walks
 */
static VOID Em30_dm00(VOID);

/*
    death routine: during the change em30 does not die; it keeps 50 life and the
    interrupted routine goes on. Otherwise runs the death routine of Routine_1
    and Routine_2
 */
static VOID Em30_Die(VOID);

/*
    collapses with motion 9, then (step 2) sets room flag 28 and waits until the
    start type is 2, when it gets up again with motion 0xC and goes to Em30_mv0b
 */
static VOID Em30_die00(VOID);

/*
    scripted routine: empty
 */
static VOID Em30_Scenario(VOID);

/*
    dead routine: empty
 */
static VOID Em30_Dead(VOID);

/*
    player damage routine of em30: runs the routine of the player's Routine_1.
    The stage registers it
 */
static VOID Pldamege_Em30(VOID);

/*
    the player hit by Em30_mv03, damage routine 0: is thrown backward and falls
    with motions 0xD to 0xF, lies until a counter runs out, which new button
    presses shorten, then gets up
 */
static VOID Em30_pldm00(VOID);

/*
    the player hit by Em30_mv03, damage routine 1: moves forward with motion 0xC,
    then lies and gets up as in Em30_pldm00
 */
static VOID Em30_pldm01(VOID);

/*
    the player hit early by Em30_mv04: plays motion 2 of the sub motion data
    twice, then lies and gets up as in Em30_pldm00
 */
static VOID Em30_pldm02(VOID);

/*
    player death routine of em30: runs the routine of the player's Routine_1.
    STAGE3 registers it; STAGE5 registers Pldamege_Em30 as the death routine
    too, so this one is not called there
 */
static VOID Pldie_Em30(VOID);

/*
    the player's death by em30: his parts 0, 1 and 8 that are more than 300 from
    the hit point turn bloody and swell, parts 2 and 5 when part 2 is, each with
    a blood effect; plays the sub motion, then sets his Routine_0 to 7
 */
static VOID Em30_pldie00(VOID);

/*
    rebuilds the matrix of G.pEm from its rotation and finds where foot Foot_no
    (the leg of parts 1-3 or 4-6) is in the new pose. With Mode 0 it moves em30
    so that the foot stays where it was; otherwise it stores the distance the
    foot moved in Spd_x
 */
static VOID Em30_Foot_set(ULONG Mode, ULONG Foot_no);

#endif      // _EM30_C_

#endif      // EM30_H
