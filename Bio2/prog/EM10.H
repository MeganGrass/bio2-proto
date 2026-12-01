/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM10.H
 */

#ifndef EM10_H
#define EM10_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "STAGE.H"

// the zombie's work in ENEMY_WORK.Free
struct tagEM10_FREE_WORK
{
    ULONG Pl_dist;              // distance to the player in x and z
    UCHAR Walk_no;              // motion number of the walk
    UCHAR Bite_timer;           // set to 90 when a bite is broken off; EM10_ROOM_BITE is cleared when it
                                // runs out. While the bit is set, any zombie's bite is short
    UCHAR Rnd_area;             // random area to wander to, used by Root_ck with EM10_FLG_ROUTE
    UCHAR Sca_attr;             // attribute given to Sca_ck_hit: 4 upright, 8 crawling
    USHORT Etc_flg;             // EM10_FLG_* bits
    SHORT Rise_timer;           // frames of Em10_Move left before a zombie with EM10_FLG_LIE dies
    SHORT Dm_cnt;               // standing hit stamina: below 0 knocks the zombie down; 0x80 while knocked down
    UCHAR Turn_no;              // row of Em10_turn_tbl; 2 selects the walk of Em10_mv13 instead
    UCHAR unk0F[0x11];          // unknown
};

// one step of the swaying walk
struct tagEM10_TURN
{
    SHORT Time;                 // frames the step lasts
    SHORT Turn;                 // factor of the turn rate: 1 toward the destination, -1 away from it
};

#define EM10_FREE(p)    ((EM10_FREE_WORK*)(p)->Free)

// ENEMY_WORK.Type of a zombie: the move type is bits 0-3 (Em10_move_tbl). Em10_Init chooses the start
// from bits 0-4. While bit 5 is set only the shadow is placed. Bit 7 is EM10_SC_DOWN
#define EM10_SC_DOWN        0x80        // Type: the zombie is down, lying or crawling

// EM10_FREE_WORK.Etc_flg bits
// set by the grabs of Em10_mv03 and Em10_mv01_type01; cleared when a standing bite is broken off.
// While it is set, another zombie pushed off the player cannot knock this one back
#define EM10_FLG_GRAB        (1 << 0)
#define EM10_FLG_HEAD_CUT    (1 << 1)    // the head is to come off (Em10_Kubigoro)
#define EM10_FLG_HEAD_FLY    (1 << 2)    // the head is flying
#define EM10_FLG_ROUTE       (1 << 3)    // the next route search goes to area Rnd_area, not to the player
#define EM10_FLG_SIGHT       (1 << 4)    // the player is seen: set from Sight_ck_pl; the neck follows him
#define EM10_FLG_HAND0_FREE  (1 << 5)    // the crawl does not hold hand 0 in place; nothing sets it
#define EM10_FLG_HAND1_FREE  (1 << 6)    // the crawl does not hold hand 1 in place; nothing sets it
#define EM10_FLG_NO_MV06     (1 << 7)    // cannot get up: Em10_mv00_br_type01 does not go to Routine_1 6
// set by the set-up while STAT_EM10_LIE_BLOOD is set: the zombie starts with effect 8 on eight parts
// and dies when Rise_timer runs out
#define EM10_FLG_LIE         (1 << 8)
#define EM10_FLG_BLOOD_SET   (1 << 9)    // the row of Em10_blood_parts_tbl chosen at the start

// the row of Em10_blood_parts_tbl: EM10_FLG_BLOOD_SET as 0 or 1
#define EM10_BLOOD_SET_NO(p)    ((EM10_FREE(p)->Etc_flg >> 9) & 1)

// darkens body part no of G.pEm: mixes two colours of 0 into it
#define EM10_PARTS_CLEAR_COLOR(no)               \
    {                                            \
        PARTS_W* sin = G.pEm->pSin_parts_ptr;    \
        sin[no].Free.Color.Color1 = 0;           \
        sin[no].Free.Color.Color2 = 0;           \
        sin[no].Be_flg |= 0x80;                  \
    }

#ifdef _EM10_S0_C_      // EM10_S0.C by itself; inside EM10.C these are already defined

// data of EM10.C that EM10_S0.C reads
extern AT_SIZE* Em10_at_size;                // the hit size given to pAt_size
extern UCHAR Em10_blood_parts_tbl[2][8];     // parts that carry effect 8, by EM10_FLG_BLOOD_SET
extern VECTOR Em10_zero_ofs;                 // zero offset given to Esp_call
extern UCHAR Em10_walk_tbl[8];               // walk motion numbers

#endif      // _EM10_S0_C_

#ifdef _EM10_C_

// prototypes

/*
    per-frame routine of the zombie: measures the distance to the player, counts
    Bite_timer down, applies falling, searches the route (Root_ck sets Dest_x /
    Dest_z, toward the player or, with EM10_FLG_ROUTE, area Rnd_area), runs the
    Routine_0 routine, then the neck, flying head, collision, sound and floor
    work, and places the shadow. The neck follows the player only while he is
    seen. While STOP_ENEMY_MOVE or Type bit 5 is set, only the shadow is placed
 */
static VOID Em10(VOID);

/*
    sets up the zombie: life (from Em_life_tbl), hit stamina, walk motion, neck,
    shadow and first motion. One time in 4 it thins one or two parts
    (Em10_init_tbl). With STAT_EM10_LIE_BLOOD it gets EM10_FLG_LIE and effect 8
    on eight parts.

    bits 0-4 of Type choose a special start. Only with EM10_SC_DOWN set:
    1 and 3 lie, to crawl (1) or only to grab (3) when the player comes;
    4, 7 and 9 start in one lying pose, 5, 8 and 10 in another; 4 and 5 get up
    when the player is within 4000, 7 and 8 have no routine that gets them up,
    and 9 and 10 get up at once. With or without it: 6 starts in Routine_1 0xC
    (by the dead player), step 2, 0xD walking after the player and 0xE in
    Routine_1 0x12 (Em10_mv12), all three then clearing Type; 0xB starts
    in a pose from motion 3 of the first sub motion data, and its move type runs
    Em10_mv0f. With none of these, a zombie without EM10_SC_DOWN starts in
    motion 0 of the main motion data, and one with it in a pose from motion 0 of
    the first sub motion data
 */
static VOID Em10_Init(VOID);

/*
    makes part 2 thinner (in x and z) and tints it toward red
 */
static VOID Em10_Init_type00(VOID);

/*
    makes part 12 thinner (in x and z) and tints it toward red
 */
static VOID Em10_Init_type01(VOID);

/*
    makes parts 8 and 9 thinner (in x and z) and tints them toward red
 */
static VOID Em10_Init_type02(VOID);

/*
    makes part 5 thinner (in x and z) and tints it toward red
 */
static VOID Em10_Init_type03(VOID);

/*
    makes parts 4 and 5 thinner (in x and z) and tints them toward red
 */
static VOID Em10_Init_type04(VOID);

/*
    Routine_0 1. With EM10_FLG_LIE set and Be_flg bit 12 (held in a grab) clear,
    counts Rise_timer down, calling Esp_ctrl on its eight effects at 300. When it
    reaches 0 the zombie dies: Routine_0 3, Routine_1 0x15 (Em10_die06, or
    Em10_die_down for a down zombie), and returns. Otherwise checks the sight of
    the player, sets which weapon aims can hit it (Be_flg bits 29-31) and runs
    the move type of the work's Type. The row of Em10_blood_parts_tbl used with
    Esp_ctrl is never set
 */
static VOID Em10_Move(VOID);

/*
    move type 0: runs the branch and move routines of Routine_1
 */
static VOID Em10_Move_type00(VOID);

/*
    move type 1: runs the second set of branch and move routines of Routine_1
 */
static VOID Em10_Move_type01(VOID);

/*
    move type 2: runs its own branch routines with the move routines of type 0
 */
static VOID Em10_Move_type02(VOID);

/*
    move type 3: runs its own branch routines with the move routines of type 1
 */
static VOID Em10_Move_type03(VOID);

/*
    move type 4: runs the branch and move routines of Em10_br_tbl04 and
    Em10_mv_tbl04, one entry each
 */
static VOID Em10_Move_type04(VOID);

/*
    move types 5 and 6: runs the routines of Em10_br_tbl05 and Em10_mv_tbl05
 */
static VOID Em10_Move_type05(VOID);

/*
    move types 7 and 8: runs the routines of Em10_br_tbl07 and Em10_mv_tbl05
 */
static VOID Em10_Move_type07(VOID);

/*
    move types 9 and 10: runs the routines of Em10_br_tbl09 and Em10_mv_tbl05
 */
static VOID Em10_Move_type09(VOID);

/*
    move type 11: runs the routines of Em10_br_tbl0b and Em10_mv_tbl0b
 */
static VOID Em10_Move_type0b(VOID);

/*
    move type 12: runs the routines of Em10_br_tbl0c and Em10_mv_tbl0c
 */
static VOID Em10_Move_type0c(VOID);

/*
    Routine_1 0, standing: goes to Routine_1 1 (wander) when Timer0 runs out, 7
    (turn) when the player is within 2000 and more than 0x2C8 off the heading
    (4096 = one turn), and 2 (walk after him) when he is within 0x5F4 of the
    heading and seen; beyond 10000, one chance in 8 picks 8 (fast walk) instead
    of 2. A later test replaces an earlier choice
 */
static VOID Em10_mv00_br(VOID);

/*
    standing, move type 2: goes to Routine_1 2, or one time in 8 to 8, only when
    the player is within 0x5F4 of the heading, seen and within 4000
 */
static VOID Em10_mv00_br_type02(VOID);

/*
    standing: plays the first motion and starts Timer0 at 300 to 363 frames.
    Em10_mv00_br counts it down; Em10_mv00_br_type02 does not
 */
static VOID Em10_mv00(VOID);

/*
    Routine_1 1, wandering: goes to Routine_1 7, 2 or 8 as Em10_mv00_br does
    (with one chance in 4 for 8); with Sce_flg bit 12 goes to 0x10 (lie down)
 */
static VOID Em10_mv01_br(VOID);

/*
    wanders: walks toward Dest_x / Dest_z while the route search heads for a
    random area, and goes to Routine_1 0 when Timer0 (600 to 855 frames) runs
    out
 */
static VOID Em10_mv01(VOID);

/*
    Routine_1 2, walking after the player. When a step up or a drop touched by
    the collision is ahead, goes to Routine_1 10 (climb) or 9 (drop) and returns.
    Else goes to 7 (turn) when the player is within 2000 and more than 0x2C8 off
    the heading, to 3 or 4 (grab from the front or from behind) when he is in
    reach, to 0xC when he is dead and within 1500, and to 0x10 (lie down) with
    Sce_flg bit 12
 */
static VOID Em10_mv02_br(VOID);

/*
    walks toward Dest_x / Dest_z with the walk motion, swaying by the steps of a
    random row of Em10_turn_tbl; the pick may switch to Routine_1 0x13 instead.
    Clears EM10_SC_DOWN
 */
static VOID Em10_mv02(VOID);

/*
    empty
 */
static VOID Em10_mv03_br(VOID);

/*
    Routine_1 3 and 4, the standing grab from the front and from behind: takes
    hold of the player and bites him, taking his life. Every frame the bite time
    drops by 1, or by 6 when a direction or face button has just been pressed;
    when it runs out the zombie is pushed off, and may knock back another enemy
    it runs into, then walks again. When the player dies, or after 101 frames of
    biting, goes to Routine_1 5 or 6 (the killing bite). While EM10_ROOM_BITE is
    set the bite time starts at 5 frames
 */
static VOID Em10_mv03(VOID);

/*
    empty
 */
static VOID Em10_mv05_br(VOID);

/*
    Routine_1 5 and 6, the killing bite: plays it together with the player's
    death routine (Routine_0 6) and holds its last frame
 */
static VOID Em10_mv05(VOID);

/*
    turning (Routine_1 7): goes to Routine_1 3 or 4 when the player is in reach
 */
static VOID Em10_mv07_br(VOID);

/*
    turns toward the player with the walk motion, 0x80 a frame, and goes to
    Routine_1 2 once he is within 0x80 of the heading
 */
static VOID Em10_mv07(VOID);

/*
    walking fast (Routine_1 8): as Em10_mv02_br, goes to Routine_1 10 or 9 for a
    step up or a drop ahead, and to 3 or 4 when the player is in reach
 */
static VOID Em10_mv08_br(VOID);

/*
    walks fast toward Dest_x / Dest_z, playing the walk motion at double speed,
    and goes to Routine_1 2 when Timer0 runs out. Routine_2 stays 1 then, so
    Em10_mv02 skips its set-up
 */
static VOID Em10_mv08(VOID);

/*
    goes to the landing step once the zombie is not falling
 */
static VOID Em10_mv09_br(VOID);

/*
    Routine_1 9, the drop off a ledge: plays the motions of the fall and of the
    landing, then stands up and walks after the player. No hit counts as new
    until the landing
 */
static VOID Em10_mv09(VOID);

/*
    empty
 */
static VOID Em10_mv0a_br(VOID);

/*
    Routine_1 10, the climb: turns toward the step (Sca_info), plays the climbing
    motion, and at its end moves the work one floor up and 1140 forward
 */
static VOID Em10_mv0a(VOID);

/*
    crawling (Routine_1 0 of the crawling zombie): goes to Routine_1 1 or 2
    (grab from the front or from behind) when the player is in reach, and to 6
    (get up) with Sce_flg bit 13 unless EM10_FLG_NO_MV06 is set
 */
static VOID Em10_mv00_br_type01(VOID);

/*
    crawls toward Dest_x / Dest_z: once the motion has eased in, each frame the
    body is moved so that the hand chosen by the motion stays in place
 */
static VOID Em10_mv00_type01(VOID);

/*
    empty
 */
static VOID Em10_mv0b_br(VOID);

/*
    Routine_1 11: knocked back by a zombie pushed off the player (Em10_mv03):
    slides backwards, slowing down, then goes to Routine_1 2. Also clears the
    player's DAMAGE_FLG_BUSY
 */
static VOID Em10_mv0b(VOID);

/*
    lying, move types 4 to 6 (and move type 11 of Em13): starts the wait before
    getting up, 0 to 15 frames, when the player is within 4000
 */
static VOID Em10_mv00_br_type04(VOID);

/*
    empty
 */
static VOID Em10_mv00_br_type07(VOID);

/*
    lying, move types 9 and 10: sends the move routine straight to step 2, getting
    up
 */
static VOID Em10_mv00_br_type09(VOID);

/*
    lies, with the neck disabled and no hit counting as new, until a branch
    routine moves it on from step 0; then gets up and goes to Routine_1 2 of move
    type 0
 */
static VOID Em10_mv00_type04(VOID);

/*
    empty
 */
static VOID Em10_mv01_br_type01(VOID);

/*
    Routine_1 1 and 2 of the crawling zombie, the grab from the floor from the
    front and from behind: bites the player until the bite time runs out (the
    buttons shorten it as in Em10_mv03), or goes to Routine_1 3 or 4 (the killing
    bite) when he dies or after 91 frames of biting. When the time runs out, on
    frame 25 of the next motion the zombie's head is blown apart or, when bit 2
    of the player's Id is set, marked to come off; at the end of the motion the
    zombie is dead
 */
static VOID Em10_mv01_type01(VOID);

/*
    moves the cut off head: starts it flying backwards from the zombie, then
    lets it spin and fall. It bounces back where the floor check sets its step
    flag, bounces on the floor, and stops at its seventh floor contact
 */
static VOID Em10_Kubigoro(VOID);

/*
    empty
 */
static VOID Em10_mv03_br_type01(VOID);

/*
    Routine_1 3 and 4 of the crawling zombie, the killing bite from the floor:
    plays it together with the player's death routine (Routine_0 6) and holds its
    last frame
 */
static VOID Em10_mv03_type01(VOID);

/*
    lying (Routine_1 5): goes to Routine_1 0 (crawl) when the player is within
    3000 and within 0x200 of the heading. It first asks for the grab, Routine_1
    1 or 2, when he is in reach, but whenever that test passes the crawl test
    passes too and replaces the grab
 */
static VOID Em10_mv05_br_type01(VOID);

/*
    lying, move type 3 (Routine_1 5): goes to Routine_1 1 or 2 (grab) when the
    player is in reach
 */
static VOID Em10_mv05_br_type03(VOID);

/*
    lies: plays motion 0xC of the first sub motion data and forgets that the
    player was seen
 */
static VOID Em10_mv05_type01(VOID);

/*
    goes to Routine_1 0xD when the living player is within 3000
 */
static VOID Em10_mv0c_br(VOID);

/*
    Routine_1 0xC, by the dead player: plays motion 0x29 backward while turning
    toward Dest_x / Dest_z, then keeps playing motion 0x27 or 0x28, picked anew
    at random each time one ends, forgetting that the player was seen
 */
static VOID Em10_mv0c(VOID);

/*
    empty
 */
static VOID Em10_mv0d_br(VOID);

/*
    Routine_1 0xD: plays motion 0x29 forward, then goes to Routine_1 2
 */
static VOID Em10_mv0d(VOID);

/*
    empty
 */
static VOID Em10_mv00_br_type0c(VOID);

/*
    move type 12: falls from where it was placed, gaining speed. Near the floor
    it either lands and goes to Routine_1 2 of move type 0, or, half the time,
    its legs are blown off and it crawls on as a down zombie of move type 1
 */
static VOID Em10_mv00_type0c(VOID);

/*
    empty
 */
static VOID Em10_mv10_br(VOID);

/*
    lies down (Routine_1 0x10 of move type 0) or gets up (Routine_1 6 of move
    type 1) with motion 0x12: a standing zombie plays it backward and ends
    crawling, as a down zombie in Routine_1 0 of move type 1; a down zombie plays
    it forward and ends walking after the player
 */
static VOID Em10_mv10(VOID);

/*
    empty
 */
static VOID Em10_mv11_br(VOID);

/*
    Routine_1 0x11, knocked down: falls, lies for a time picked from
    Em10_wait_tbl (when a new hit counts again), gets up and walks after the
    player with new hit stamina. Dm_cnt is 0x80 from the fall until then
 */
static VOID Em10_mv11(VOID);

/*
    sends Em10_mv12 from its waiting step on when the player is within 3000 and
    alive, or when bits 0-4 of Type are 0xF
 */
static VOID Em10_mv12_br(VOID);

/*
    Routine_1 0x12: with the neck disabled, holds its pose until Em10_mv12_br
    moves it on; then plays motion 0x2A of the first sub motion data and goes to
    Routine_1 0xD
 */
static VOID Em10_mv12(VOID);

/*
    does what Em10_mv02_br does
 */
static VOID Em10_mv13_br(VOID);

/*
    Routine_1 0x13: walks toward Dest_x / Dest_z with motion 1, swaying by the
    steps of Em10_mv13_turn_tbl
 */
static VOID Em10_mv13(VOID);

/*
    leaves Dm_cnt as it is, for the hits whose entry of Em10_dm_sub_tbl is this
    one
 */
static VOID Em10_dm_sub00(VOID);

/*
    counts Dm_cnt down by 1
 */
static VOID Em10_dm_sub01(VOID);

/*
    counts Dm_cnt down by 2
 */
static VOID Em10_dm_sub02(VOID);

/*
    counts Dm_cnt down by 3
 */
static VOID Em10_dm_sub03(VOID);

/*
    damage routine of the zombie (Routine_0 2). Routine_1 is the weapon of the
    hit (Blast_ck stores a Blast_rtn value, a damage area's Sce_Damage a byte of
    its data), Routine_2 the height it struck at (Weapon_at_ck: 0 low, from an
    aim down; 1 level; 2 up; Blast_ck stores 1, Sce_Damage 0). Runs the
    Em10_dm_tbl routine of the two, then knocks the zombie down (Routine_1 0x11)
    once Dm_cnt is negative. A down zombie runs Em10_dm_down00, or
    Em10_dm_down01 for Routine_1 18 and 19. The table entry is not checked for 0
 */
static VOID Em10_Damage(VOID);

/*
    flinches: swings part 7 about its z axis and back over six frames while
    walking on at speed 20, with blood at the head (Routine_2 1) or at part 2
    (Routine_2 0), then walks after the player. On its first frame, when the
    swing is still 0, it is the part that bleeds that gets it, and has its
    matrix rebuilt, in place of part 7
 */
static VOID Em10_dm00(VOID);

/*
    reels backwards in a motion picked from Em10_dm_motion_tbl, with blood at
    part 7 (Routine_2 1) or part 2 (Routine_2 0), then walks on
 */
static VOID Em10_dm01(VOID);

/*
    staggers through motions 6, 7 and 8, bleeding at the start of each from the
    head (Routine_2 1) or part 2 (Routine_2 0), then walks on
 */
static VOID Em10_dm02(VOID);

/*
    is knocked back, or forward when hit from behind, with blood at part 0 and the
    head, then walks on
 */
static VOID Em10_dm03(VOID);

/*
    hit while down: jerks, with blood at part 7, then crawls again (Routine_1 0,
    or 5 when bits 0-4 of Type are 3). A zombie that was lying knocked down
    (Dm_cnt 0x80) instead goes straight on to get up. Em10_Damage calls it for
    every Routine_1 but 18 and 19, Em13_Damage for every Routine_1 but 2
 */
static VOID Em10_dm_down00(VOID);

/*
    hit while down: plays motion 0x25 or 0x26, picked at random, with blood at
    part 0. Em10_Damage calls it for Routine_1 18 and 19, Em13_Damage for
    Routine_1 2
 */
static VOID Em10_dm_down01(VOID);

/*
    death routine of the zombie (Routine_0 3): runs Em10_die_down for a down
    zombie, else the Em10_die_tbl routine of Routine_1 and Routine_2, which are
    as in Em10_Damage. The table entry is not checked for 0
 */
static VOID Em10_Die(VOID);

/*
    falls dead (motion 0xB when hit from behind, else 0xD), bleeding from the
    head and where it was hit, and sets the enemy's defeated flag. One time in 8
    it goes on to Em10_die03 (Routine_2 4) instead of staying dead
 */
static VOID Em10_die00(VOID);

/*
    half the time goes to Em10_die02 (Routine_2 5); else falls with the head
    blown apart, sets the defeated flag and ends as Em10_die00 does
 */
static VOID Em10_die01(VOID);

/*
    the head blown apart, the zombie still walks toward the player for 61 to 124
    frames, or until the fifth further hit; then it falls, going on in step 1 of
    the Em10_die_tbl routine of Routine_2 1
 */
static VOID Em10_die02(VOID);

/*
    plays dead, with the defeated flag set, then gets up and walks toward the
    player. In reach it takes hold of him once more, lets go and falls; it also
    falls after the fifth further hit or 2 to 9 rounds of the walk motion
 */
static VOID Em10_die03(VOID);

/*
    a down zombie dies, bleeding from part 0 and later from the head
 */
static VOID Em10_die_down(VOID);

/*
    hit heavily (DAMAGE_FLG_HEAVY; else it goes to Em10_die00, Routine_2 6):
    half the time the head and the arms are blown apart and the zombie dies.
    Otherwise the body is cut in two: the upper body (part 7 and what hangs from
    it) flies off away from the player, and the zombie crawls on from where it
    comes to rest, the legs left behind, with a life of 30
 */
static VOID Em10_die04(VOID);

/*
    the legs are blown apart and the zombie falls; it then crawls on, with a life
    of 30
 */
static VOID Em10_die05(VOID);

/*
    blows a body part apart: starts effect 0x2000 on it, gives it the flags of
    a blown apart part (0x4A: it keeps its world matrix and bursts) and a red
    colour, and clears the work of the blast, so that the burst does not move as
    a whole
 */
static VOID Em10_Bomb_parts(PARTS_W* pParts);

/*
    Routine_1 0x15, the death when Rise_timer runs out: plays the motion that
    Em10_Move chose from its start and dies, setting the defeated flag and
    calling Esp_ctrl on the effects of the parts in the row of
    Em10_blood_parts_tbl
 */
static VOID Em10_die06(VOID);

/*
    scripted routine of the zombie (Routine_0 4): runs the routine of Routine_1
 */
static VOID Em10_Scenario(VOID);

/*
    scripted walk toward Dest_x / Dest_z (entries 4 and 5 of Em10_sce_tbl)
 */
static VOID Em10_sce00(VOID);

/*
    scripted stand: plays the first motion and, once it has eased in, holds foot
    1 in place
 */
static VOID Em10_sce01(VOID);

/*
    keeps a foot planted: moves the work in x and z so that the foot (0: parts
    1-3, 1: parts 4-6) of the new pose stays where its world matrix, not yet
    updated for this pose, has it. This is what makes the walk move the zombie.
    Mode is not used
 */
static VOID Em10_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    does what Em10_Foot_set does for a hand (0: parts 8-10, 1: parts 11-13, both
    on part 7). Mode is not used
 */
static VOID Em10_Hand_set(ULONG Mode, ULONG Hand_no);

/*
    routine of the dead zombie (Routine_0 7). Its first step records the body
    with Shitai_save_set, which frees the work's slot (Be_flg 0), and turns the
    shadow into a pool of blood. The later steps grow the pool and twitch the
    body now and then; Enemy_move runs them only while Be_flg bit 0 is set. In
    them a zombie with EM10_FLG_LIE slowly shrinks, its effects get Esp_ctrl
    routine 0x14 and some of its parts are darkened
 */
static VOID Em10_Dead(VOID);

/*
    empty
 */
static VOID Em10_mv0e_br(VOID);

/*
    plays room motion 0 or 1, picked at random, and starts again at its end
 */
static VOID Em10_mv0e(VOID);

/*
    empty
 */
static VOID Em10_mv0f_br(VOID);

/*
    Routine_1 0xF: plays room motion 3 or 4, picked at random (a down zombie
    starts at frame 70). On frame 75 the zombie loses its legs; after the motion
    and a wait of 3 to 34 frames it crawls on as a down zombie, or, one time in
    4, lies waiting to grab (Type 3)
 */
static VOID Em10_mv0f(VOID);

/*
    adds to the damage patches on the player's texture (Pl_move_vram_add) for the
    standing bite from the front: copies 0, 5 and 7
 */
static VOID Em10_pldm00_00(VOID);

/*
    as Em10_pldm00_00, for the standing bite from behind: copies 0, 4 and 7
 */
static VOID Em10_pldm00_01(VOID);

/*
    as Em10_pldm00_00, for the bite from the floor from the front: copy 1
 */
static VOID Em10_pldm00_02(VOID);

/*
    as Em10_pldm00_00, for the bite from the floor from behind: copy 2
 */
static VOID Em10_pldm00_03(VOID);

/*
    player damage routine of the zombie: runs the Pldamage_Em10_tbl routine of the
    player's Routine_1
 */
static VOID Pldamege_Em10(VOID);

/*
    the player bitten. His Routine_1 says how he was grabbed: 0 and 1 by a
    standing zombie from the front and from behind, 2 and 3 from the floor.
    Plays the matching motions, with a sound at the start; the zombie sets
    Routine_2 4 when the bite is broken off, which starts the last one, with
    blood and the Em10_pldm00_tbl routine. Then returns him to normal control
 */
static VOID Em10_pldm00(VOID);

/*
    player death routine of the zombie: runs the Pldie_Em10_tbl routine of the
    player's Routine_1
 */
static VOID Pldie_Em10(VOID);

/*
    the player killed by the zombie: plays his death with blood and sound; on
    frame 35 his life ends
 */
static VOID Em10_pldie00(VOID);

/*
    per-frame routine of the zombie with id 0x13: Em10 with its own Routine_0
    table
 */
static VOID Em13(VOID);

/*
    sets up the zombie: a random life of 50 to 81, neck on part 8, shadow; with
    STAT_EM10_LIE_BLOOD it gets EM10_FLG_LIE and effect 8 on eight parts, as in
    Em10_Init. It does not set Dm_cnt. With EM10_SC_DOWN set, bits 0-3 of Type
    choose a lying pose as in Em10_Init (1, 3-5 and 7-10). A Type of exactly 6
    asks for Routine_1 0xC, Routine_2 2 and clears Type; the same write leaves
    Routine_0 0, so Em13_Init runs again on the next frame
 */
static VOID Em13_Init(VOID);

/*
    Em10_Move without the Em_atk_flg_set29 call, running Em13_move_tbl. The row
    of Em10_blood_parts_tbl used with Esp_ctrl is never set
 */
static VOID Em13_Move(VOID);

/*
    move type 0: goes to Routine_1 9 on the first frame of a fall (Down_cnt),
    then runs the branch and move routines of Routine_1
 */
static VOID Em13_Move_type00(VOID);

/*
    move type 1: runs the second set of branch and move routines of Routine_1
 */
static VOID Em13_Move_type01(VOID);

/*
    move type 2: runs its own branch routines with the move routines of type 0
 */
static VOID Em13_Move_type02(VOID);

/*
    move type 3: runs its own branch routines with the move routines of type 1
 */
static VOID Em13_Move_type03(VOID);

/*
    move type 4: runs the routines of Em13_br_tbl04 and Em13_mv_tbl04, one entry
    each
 */
static VOID Em13_Move_type04(VOID);

/*
    move types 5 and 6: runs the routines of Em13_br_tbl05 and Em13_mv_tbl05
 */
static VOID Em13_Move_type05(VOID);

/*
    move types 7 and 8: runs the routines of Em13_br_tbl07 and Em13_mv_tbl05
 */
static VOID Em13_Move_type07(VOID);

/*
    move types 9 and 10: runs the routines of Em13_br_tbl09 and Em13_mv_tbl05
 */
static VOID Em13_Move_type09(VOID);

/*
    move type 11: runs the routines of Em13_br_tbl0b and Em13_mv_tbl0b
 */
static VOID Em13_Move_type0b(VOID);

/*
    move type 12: runs the routines of Em13_br_tbl0c and Em13_mv_tbl0c
 */
static VOID Em13_Move_type0c(VOID);

/*
    empty
 */
static VOID Em13_mv0a_br(VOID);

/*
    does what Em10_mv0a does, turning with motion 1 of the main motion data, but
    ends standing (Routine_1 0)
 */
static VOID Em13_mv0a(VOID);

/*
    empty. Not called: Em13_br_tbl01 holds Em10_mv00_br_type01
 */
static VOID Em13_mv00_br_type01(VOID);

/*
    crawls toward Dest_x / Dest_z, holding one hand in place, as Em10_mv00_type01
    does but turning on every frame and without its sounds
 */
static VOID Em13_mv00_type01(VOID);

/*
    damage routine (Routine_0 2): a down zombie runs Em10_dm_down00, or
    Em10_dm_down01 for Routine_1 2; else runs the Em13_dm_tbl routine of
    Routine_1 and Routine_2. The table entry is not checked for 0, and Dm_cnt
    does not knock this zombie down
 */
static VOID Em13_Damage(VOID);

/*
    death routine (Routine_0 3): runs Em10_die_down for a down zombie, else the
    Em13_die_tbl routine of Routine_1 and Routine_2. The table entry is not
    checked for 0
 */
static VOID Em13_Die(VOID);

/*
    does what Em10_Hand_set does for this body (0: parts 9-11, 1: parts 12-14,
    both on part 7). Mode is not used
 */
static VOID Em13_Hand_set(ULONG Mode, ULONG Hand_no);

/*
    player damage routine of the zombie: runs the Pldamage_Em13_tbl routine of the
    player's Routine_1
 */
static VOID Pldamege_Em13(VOID);

/*
    player death routine of the zombie: runs the Pldie_Em13_tbl routine of the
    player's Routine_1
 */
static VOID Pldie_Em13(VOID);

#endif      // _EM10_C_

#endif      // EM10_H
