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
    UCHAR Etc_flg;          // EM30_FLG_* bits
    UCHAR Dm_wait;          // frames left before DAMAGE_FLG_BUSY is cleared
    UCHAR At_timer;         // frames left before Em30_mv01_br may pick Routine_1 3 or 7
};

#define EM30_FREE(p)        ((EM30_FREE_WORK*)(p)->Free)
#define EM30_SCNT(p)        (*(SCHAR*)&(p)->unk09E)    // unk09E, which em30 uses as a signed counter or step

#define EM30_FLG_GOAL       (1 << 0)    // Etc_flg: the route goes to Goal_x / Goal_z instead of the player
#define EM30_FLG_PHASE      (1 << 2)    // Etc_flg: flips each frame while Life is below 200 and the change has not come
#define EM30_FLG_CHANGING   (1 << 3)    // Etc_flg: Em30_mv06 is running

#define EM30_SC_CHANGED     (1 << 4)    // Type: the change of Em30_mv06 has started

// morphs part No of G.pEm between the two shapes of its morph data (Sa_parts_mod: its vertices and
// the positions of its child parts). Rate is the weight of the second shape, 4096 = all of it.
// Except with start type 4, Em30_Init puts parts 7 to 14 at 0xFFF before the change, at 0 after it
#define EM30_PARTS_BLEND(No, Rate) \
    { \
        PARTS_W* part = G.pEm->pSin_parts_ptr; \
        part[No].Key_rot.pad = (Rate); \
        Sa_parts_mod(&part[No], 1); \
    }

// as EM30_PARTS_BLEND, then stores Rest as the part's weight: the shape shows Rate, while the weight
// kept for later is Rest
#define EM30_PARTS_THROB(No, Rate, Rest) \
    { \
        PARTS_W* part = G.pEm->pSin_parts_ptr; \
        part[No].Key_rot.pad = (Rate); \
        Sa_parts_mod(&part[No], 1); \
        part[No].Key_rot.pad = (Rest); \
    }

// takes Step off the weight of part No of G.pEm, down to 0, and morphs the part to it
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

// scales a part along the world axes (part flag 0x2000), 4096 = 1.0: Width in x and z, and 3000
// (about 0.73) in y, so that with a Width above 4096 it gets wider and flatter
#define EM30_PARTS_SWELL(Part, Width) \
    { \
        (Part)->Be_flg |= 0x2000; \
        (Part)->Size_x = (Width); \
        (Part)->Size_y = 3000; \
        (Part)->Size_z = (Width); \
    }

#ifdef _EM30_C_

// prototypes

/*
    per-frame routine of em30: measures the distance to the player (to the goal
    with EM30_FLG_GOAL), applies falling, sets Dest_x and Dest_z by the route
    search toward the same target, counts Dm_wait (at its end DAMAGE_FLG_BUSY
    is cleared) and At_timer down, runs the Routine_0 routine, then the neck,
    collision and sound work. Until the change has started, parts 7, 8 and 10 to
    12 throb while Life is below 200, and below 100 the change is started
    (Routine_0 1, Routine_1 6) at the end of every frame. That replaces a death
    routine too, so a hit that takes Life below 0 before the change also leads to
    the change. While STOP_ENEMY_MOVE or Type bit 5 is set, only the shadow is
    placed
 */
static VOID Em30(VOID);

/*
    sets up em30 with 300 life (Em_life_tbl is not used), the neck part 9, the
    shadow, and a pose of motion 0. The low four bits of the work's Type are the
    start type: 3 poses frame 16 and starts its entrance (Routine_1 9); 1 starts
    its entrance (Routine_1 10) with Be_flg bit 3 set, which switches off the
    room collision. Sets the shape weights of the changing parts: for start type
    4, parts 8, 9 and 13 to 15 get 0xFFF. Otherwise part 16 is hidden, part 15
    gets 0xFFF, parts 7 to 14 get 0 with EM30_SC_CHANGED and 0xFFF without it,
    and part 15 takes part 16's model with EM30_SC_CHANGED or with start type 0
 */
static VOID Em30_Init(VOID);

/*
    marks the weapon aims that can hit em30, in Be_flg bits 29-31: level aim
    always, aim up while the player is within 2000 and aim down while he is
    within 4000. Then runs the move type of the start type
 */
static VOID Em30_Move(VOID);

/*
    move type of start types 0 to 3: runs the branch and move routines of
    Routine_1
 */
static VOID Em30_Move_type00(VOID);

/*
    move type of start type 4: runs the branch and move routines of Routine_1
    from its own tables, which have routines for Routine_1 0 only
 */
static VOID Em30_Move_type04(VOID);

/*
    standing, branch: starts walking (Routine_1 1)
 */
static VOID Em30_mv00_br(VOID);

/*
    standing: plays motion 0. Not reached through Em30_Move_type00, as
    Em30_mv00_br changes Routine_1 first
 */
static VOID Em30_mv00(VOID);

/*
    walking, branch: a later test overrides an earlier one. Unless the player's
    Routine_0 is 5 (an enemy's damage routine has him), picks an attack:
    - arm swing (Routine_1 3): At_timer is 0, he is within 3200 and 0x338 off
      the heading at most
    - second arm swing (4): he is within 2500 and 0x1F4
    - double swing (7): At_timer is 0, he is within 3800, more than 0x10 and
      at most 0x464 off the heading, and his Spd_x is above 100
    While Be_flg bit 5 is set (set by the room collision for an entry with Type
    bit 7) only the second arm swing is picked. While his Routine_0 is 5:
    - the killing blow (5): he is within 3000 and ahead
    - backing off (8): he is within 2000
    - the change (6): it has not come and EM30_FLG_PHASE is set
 */
static VOID Em30_mv01_br(VOID);

/*
    walking: walks toward Dest_x, Dest_z with motion 1, at the speed its foot
    moves plus 20 (30 once changed). When the player is more than 0x400 off the
    heading and the motion easing is over, it walks at a fixed speed of 20 (30)
    for 91 frames (step 2) before it goes on
 */
static VOID Em30_mv01(VOID);

/*
    running, branch: empty
 */
static VOID Em30_mv02_br(VOID);

/*
    running: turns toward Dest_x, Dest_z with motion 0xE, at half the speed its
    foot moves plus 160. No routine of em30 starts this move
 */
static VOID Em30_mv02(VOID);

/*
    arm swing, branch: empty
 */
static VOID Em30_mv03_br(VOID);

/*
    arm swing with motion 3, from frame 20 once changed. Before frame 30 it gives
    up (step 2) when the player is more than 0x400 off the heading or beyond
    4000. On motion frames 36 to 43 the arm (part 15) is tested against him: a
    hit takes 10 of his life (one that goes below 0 is set to 1) and knocks him
    off to one side with em30's player damage routine 0 or 1. When Floor_high_ck
    flags a step at the point tested, the arm sticks (steps 3 and 4; step 4 is
    cut short at motion frame 30 once changed). Then walks, with At_timer 30, or
    60 after the arm stuck
 */
static VOID Em30_mv03(VOID);

/*
    second arm swing, branch: empty
 */
static VOID Em30_mv04_br(VOID);

/*
    second arm swing with motion 4, from frame 20 once changed. Before frame 15,
    so only before the change, it gives up when the player is more than 0x320 off
    the heading or beyond 3500. A hit on motion frames 35 to 42 takes 10 of his
    life, as in Em30_mv03, and starts em30's player damage routine 2 up to frame
    37, later his own damage routine 2 (knocked back). Then walks
 */
static VOID Em30_mv04(VOID);

/*
    killing blow, branch: empty
 */
static VOID Em30_mv05_br(VOID);

/*
    killing blow with motion 0xB. When the arm reaches the player on motion frame
    44, whatever his Damage_flg, starts the player death routine and stores the
    x and z of the point tested in his Sce_free0 and Sce_free1. His Life is not
    changed. Then walks
 */
static VOID Em30_mv05(VOID);

/*
    change, branch: empty
 */
static VOID Em30_mv06_br(VOID);

/*
    the change: sets EM30_SC_CHANGED, ROOM_EVENT_29 and 150 life, and plays motion
    0x14 while parts 7 to 14 morph, throbbing, from weight 0xFFF to the changed
    shape at weight 0. Then walks. No hit interrupts it (Flinch_cnt is kept up,
    and Em30_Die undoes a death)
 */
static VOID Em30_mv06(VOID);

/*
    double swing, branch: empty
 */
static VOID Em30_mv07_br(VOID);

/*
    double swing with motion 5. A hit on motion frames 4 to 13 or 18 to 27 takes
    5 of the player's life (one that goes below 0 is set to 1) and starts his own
    damage routine 2 (knocked back). Then walks, with At_timer 10
 */
static VOID Em30_mv07(VOID);

/*
    backing off, branch: empty
 */
static VOID Em30_mv08_br(VOID);

/*
    backing off: walks backward with motion 1, turning toward the player. Starts
    the killing blow (Routine_1 5) from its 22nd frame on when he is ahead and
    beyond 2500, and at the latest on its 121st frame
 */
static VOID Em30_mv08(VOID);

/*
    start type 4, standing, branch: empty
 */
static VOID Em30_mv00_br_type04(VOID);

/*
    start type 4: a staged entrance in 15 steps, most ended by the end of a
    motion. In steps 3 and 5 the shape weights of parts 8, 9 and 13 to 15 fall to
    0, faster each frame; part 15 reaching 0 leads to step 6. Sets
    ROOM_EVENT_29, then 31, then 30, and finally moves backward with motion 0
    played in reverse. Nothing here leaves step 14
 */
static VOID Em30_mv00_type04(VOID);

/*
    start type 3's entrance, branch: empty
 */
static VOID Em30_mv09_br(VOID);

/*
    the entrance of start type 3: plays motions 0x10 and 0xD, then starts the arm
    swing (Routine_1 3) and clears the two low bits of Type, making it start
    type 0
 */
static VOID Em30_mv09(VOID);

/*
    start type 1's entrance, branch: empty
 */
static VOID Em30_mv0a_br(VOID);

/*
    the entrance of start type 1: walks, then stands while the walking motion
    goes on, setting ROOM_EVENT_31. In motion 0xF part 15 takes the other arm's
    model, that of part 16, and ROOM_EVENT_30 is set. Walks, plays motions 0xD
    and 0x13, walks again, then starts the arm swing (Routine_1 3), clearing
    Type bit 0 and Be_flg bit 3, so that the room collision works again
 */
static VOID Em30_mv0a(VOID);

/*
    running to the goal, branch: empty
 */
static VOID Em30_mv0b_br(VOID);

/*
    sets a fixed goal point and EM30_FLG_GOAL, which nothing clears, and runs
    there with motion 0xE until within 500 of it, which takes it to the empty
    step 2
 */
static VOID Em30_mv0b(VOID);

/*
    charge, branch: starts the double swing (Routine_1 7) when the player is
    within 2000 and 0x2C8 of the heading
 */
static VOID Em30_mv0c_br(VOID);

/*
    charges at the player with motion 0xE, moving as Em30_mv02. On the 21st frame
    that finds Be_flg bit 4 set (the room collision acted on it), not
    necessarily in a row, it starts the double swing (Routine_1 7). No routine of
    em30 starts this move
 */
static VOID Em30_mv0c(VOID);

/*
    turn, branch: empty
 */
static VOID Em30_mv0d_br(VOID);

/*
    turns toward the player's side: with motion 0x12, adding 8 a frame to the
    heading, when he is within a quarter turn of the heading plus 0x400, else
    with motion 0x13, taking 8 off. At the end turns by 256 more and goes to the
    slow walk of Em30_mv01 (step 2). No routine of em30 starts this move
 */
static VOID Em30_mv0d(VOID);

/*
    damage routine. At the start of a hit it sets Dm_wait to 9, turns up to 0x20
    toward the player and shows blood on part 2, 8 or 9 for a hit height
    (Routine_2) of 0, 1 or 2. With Pl_dist above 4000 the blood effect is another
    one and em30 gets 5 life back. While Flinch_cnt is not used up, the hit only
    counts it down and the interrupted routine goes on; otherwise runs the damage
    routine of Routine_1 and Routine_2 in Em30_dm_tbl
 */
static VOID Em30_Damage(VOID);

/*
    flinches with motion 7, keeping DAMAGE_FLG_BUSY set, and sets Flinch_cnt to
    3 to 6. Then walks
 */
static VOID Em30_dm00(VOID);

/*
    death routine. A lethal hit during the change (EM30_FLG_CHANGING) does not
    kill: it shows blood, gives em30 50 life, clears DAMAGE_FLG_BUSY and lets the
    interrupted routine go on. Otherwise runs the death routine of Routine_1 and
    Routine_2 in Em30_die_tbl
 */
static VOID Em30_Die(VOID);

/*
    collapses with motion 9, then (step 2) sets ROOM_EVENT_28 and waits until the
    start type becomes 2, which no routine of em30 sets. Then it gets up with
    motion 0xC and goes to Routine_0 1 with Em30_mv0b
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
    player damage routine of em30, entered in G.pPldamage_Em: runs the routine
    of G.Player.Routine_1
 */
static VOID Pldamege_Em30(VOID);

/*
    the player hit by Em30_mv03, damage routine 0: is thrown backward with
    motions 0xD and 0xE and gets control back at their end. When the room
    collision acts on him during motion 0xD, or during motion 0xE while still at
    a speed of 300 or more, he hits it with motion 0xF and lies until Timer0 runs
    out: it starts higher with less than 30 life, higher still with less than
    10, and new button presses (Gacha_ch) shorten the wait. He then gets up with
    motion 0x10 and motion 0xB in reverse
 */
static VOID Em30_pldm00(VOID);

/*
    the player hit by Em30_mv03, damage routine 1: slides forward with motion
    0xC, then lies and gets up as after the collision in Em30_pldm00, with a
    shorter wait
 */
static VOID Em30_pldm01(VOID);

/*
    the player hit early by Em30_mv04: plays motion 2 of the sub motion data
    twice, then lies and gets up as after the collision in Em30_pldm00, with its
    own starting wait
 */
static VOID Em30_pldm02(VOID);

/*
    player death routine of em30: runs the routine of G.Player.Routine_1. STAGE3
    enters it in G.pPldie_Em; STAGE5 enters Pldamege_Em30 there instead, so this
    one is not called in stage 5
 */
static VOID Pldie_Em30(VOID);

/*
    the player's death by em30. Each of his parts 0, 1 and 8 whose x/z distance
    from the point stored by Em30_mv05 is above 300 is reddened, widened and
    flattened, with a blood effect; parts 2 and 5 both are when part 2 is that
    far. Plays sub motion 1, then goes to player routine 7
 */
static VOID Em30_pldie00(VOID);

/*
    rebuilds the matrix of G.pEm from its rotation and finds where foot Foot_no
    (0 or 1: the end of the leg of parts 1-3 or 4-6) is in the new pose. With
    Mode 0 it moves em30 in x and z so that the foot stays where its world matrix
    has it from the last frame; otherwise it stores the x/z distance between the
    two places in Spd_x, the step that would keep the foot still
 */
static VOID Em30_Foot_set(ULONG Mode, ULONG Foot_no);

#endif      // _EM30_C_

#endif      // EM30_H
