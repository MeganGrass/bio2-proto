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
    UCHAR Bite_timer;           // frames until EM10_ROOM_BITE, set after a bite, is cleared;
                                // while the bit is set, a new bite is short
    UCHAR Dest_area;            // destination area given to Root_ck
    UCHAR Sca_attr;             // attribute given to Sca_ck_hit
    USHORT Flg;                 // EM10_FLG_* bits
    SHORT Rise_timer;           // frames until a zombie with EM10_FLG_LIE gets up
    SHORT Down_life;            // counted down by the Em10_dm_sub routines; negative: knocked down
    UCHAR Turn_no;              // row of Em10_turn_tbl
    UCHAR unk0F[0x11];          // unknown
};

// one step of the swaying walk
struct tagEM10_TURN
{
    SHORT Time;                 // frames the step lasts
    SHORT Turn;                 // factor of the turn rate, 1 or -1
};

#define EM10_FREE(p)    ((EM10_FREE_WORK*)(p)->Free)

#define EM10_ROOM_BITE      (1 << 0)    // G.Room_enemy_flg: set after a bite
#define EM10_SC_DOWN        0x80        // Sc_id: the zombie is down, lying or crawling

// EM10_FREE_WORK.Flg bits
#define EM10_FLG_GRAB        (1 << 0)    // set while the zombie takes hold of the player
#define EM10_FLG_HEAD_CUT    (1 << 1)    // the head is to come off
#define EM10_FLG_HEAD_FLY    (1 << 2)    // the head is flying
#define EM10_FLG_ROUTE       (1 << 3)    // Root_ck is given Dest_area
#define EM10_FLG_SIGHT       (1 << 4)    // the last sight check saw the player
#define EM10_FLG_HAND0_FREE  (1 << 5)    // Em10_mv00_type01 does not hold hand 0
#define EM10_FLG_HAND1_FREE  (1 << 6)    // Em10_mv00_type01 does not hold hand 1
#define EM10_FLG_NO_MV06     (1 << 7)    // Em10_mv00_br_type01 does not go to Routine_1 6
#define EM10_FLG_LIE         (1 << 8)    // lies in blood until Rise_timer runs out
#define EM10_FLG_BLOOD_SET   (1 << 9)    // the set of Em10_blood_parts_tbl chosen at the start

// the row of Em10_blood_parts_tbl: EM10_FLG_BLOOD_SET as 0 or 1
#define EM10_BLOOD_SET_NO(p)    ((EM10_FREE(p)->Flg >> 9) & 1)

// mixes two colours of 0 into body part no of G.pEm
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
extern UCHAR Em10_blood_parts_tbl[2][8];     // parts that bleed, by EM10_FLG_BLOOD_SET
extern VECTOR Em10_zero_ofs;                 // zero offset given to Esp_call
extern UCHAR Em10_walk_tbl[8];               // walk motion numbers

#endif      // _EM10_S0_C_

#ifdef _EM10_C_

// prototypes

/*
    per-frame routine of the zombie: measures the distance to the player, applies
    falling, searches the route to him, runs the Routine_0 routine, then the
    neck, head, collision, sound and floor work, and places the shadow. While
    STOP_ENEMY_MOVE or Sc_id bit 5 is set, only the shadow is placed
 */
static VOID Em10(VOID);

/*
    sets up the zombie: life, neck, shadow and first motion; may run one of the
    Em10_init_tbl routines; with bit 0 of G.Status_flg it starts lying in blood.
    The low five bits of Sc_id select the starting motion and routine: 1, 3-5
    and 7-10 only with EM10_SC_DOWN set; 6, 0xB, 0xD and 0xE with or without it
 */
static VOID Em10_Init(VOID);

/*
    narrows part 2 in x and z and mixes two colours into it
 */
static VOID Em10_Init_type00(VOID);

/*
    narrows part 12 in x and z and mixes two colours into it
 */
static VOID Em10_Init_type01(VOID);

/*
    narrows parts 8 and 9 in x and z and mixes two colours into them
 */
static VOID Em10_Init_type02(VOID);

/*
    narrows part 5 in x and z and mixes two colours into it
 */
static VOID Em10_Init_type03(VOID);

/*
    narrows parts 4 and 5 in x and z and mixes two colours into them
 */
static VOID Em10_Init_type04(VOID);

/*
    while the zombie lies in blood (EM10_FLG_LIE) and Be_flg bit 12 is clear,
    counts Rise_timer down, calling Esp_ctrl on the blood effects at 300. On the
    frame it reaches 0, goes to Routine_0 3, Routine_1 0x15 and returns. Every
    other frame, those of the countdown included, checks the sight of the player,
    sets the attack flags and runs the move type of Sc_id. The number of the
    blood set used with Esp_ctrl is never set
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
    standing: goes to Routine_1 1 when Timer0 runs out, 7 when the player is
    near and not ahead, and 2 or 8 when he is ahead and was seen
 */
static VOID Em10_mv00_br(VOID);

/*
    standing, move type 2: goes to Routine_1 2 or 8 when the player is ahead,
    seen and within 4000
 */
static VOID Em10_mv00_br_type02(VOID);

/*
    standing: plays the first motion for a random time
 */
static VOID Em10_mv00(VOID);

/*
    walking to Dest_x / Dest_z: goes to Routine_1 7, 2 or 8 as Em10_mv00_br does;
    with Sce_flg 0x1000 goes to 0x10
 */
static VOID Em10_mv01_br(VOID);

/*
    walks toward Dest_x / Dest_z, with a random destination area for the route,
    and goes to Routine_1 0 when Timer0 runs out
 */
static VOID Em10_mv01(VOID);

/*
    walking after the player: Sca_info goes to Routine_1 9 or 10. Also goes to 7
    when he is near and not ahead, to 3 or 4 when he is in reach, to 0xC when he
    is dead and near, and to 0x10 with Sce_flg 0x1000
 */
static VOID Em10_mv02_br(VOID);

/*
    walks toward Dest_x / Dest_z, swaying by the steps of Em10_turn_tbl; the row,
    picked at random, may switch to Routine_1 0x13. Clears EM10_SC_DOWN
 */
static VOID Em10_mv02(VOID);

/*
    empty
 */
static VOID Em10_mv03_br(VOID);

/*
    grabs and bites the player, taking his life. When the time runs out, which
    his keys shorten, lets go and is pushed back, and may knock back another
    zombie it runs into. When he dies or unk09E counts down to 0, goes to
    Routine_1 5 or 6
 */
static VOID Em10_mv03(VOID);

/*
    empty
 */
static VOID Em10_mv05_br(VOID);

/*
    the killing bite: plays it together with the player's death routine
    (Routine_0 6)
 */
static VOID Em10_mv05(VOID);

/*
    turning: goes to Routine_1 3 or 4 when the player is in reach
 */
static VOID Em10_mv07_br(VOID);

/*
    turns toward the player while walking, and goes to Routine_1 2 once he is
    ahead
 */
static VOID Em10_mv07(VOID);

/*
    walking fast: Sca_info goes to Routine_1 9 or 10; the player in reach to 3
    or 4
 */
static VOID Em10_mv08_br(VOID);

/*
    walks fast toward Dest_x / Dest_z and goes to Routine_1 2 when Timer0 runs
    out
 */
static VOID Em10_mv08(VOID);

/*
    goes to the landing step once the fall is over
 */
static VOID Em10_mv09_br(VOID);

/*
    plays the motions of a fall and its landing, then goes to Routine_1 2
 */
static VOID Em10_mv09(VOID);

/*
    empty
 */
static VOID Em10_mv0a_br(VOID);

/*
    turns to the side Sca_info gives, plays the climbing motion and moves up one
    floor
 */
static VOID Em10_mv0a(VOID);

/*
    crawling, move type 1: goes to Routine_1 1 or 2 when the player is in reach,
    and to 6 with Sce_flg 0x2000
 */
static VOID Em10_mv00_br_type01(VOID);

/*
    crawls toward Dest_x / Dest_z, holding one hand in place
 */
static VOID Em10_mv00_type01(VOID);

/*
    empty
 */
static VOID Em10_mv0b_br(VOID);

/*
    is knocked back, slowing down, then goes to Routine_1 2
 */
static VOID Em10_mv0b(VOID);

/*
    standing, move types 4 to 6: starts a random wait when the player is within
    4000
 */
static VOID Em10_mv00_br_type04(VOID);

/*
    empty
 */
static VOID Em10_mv00_br_type07(VOID);

/*
    standing, move types 9 and 10: sends the move routine straight to step 2
 */
static VOID Em10_mv00_br_type09(VOID);

/*
    waits, disabling the neck, then gets up and goes to Routine_1 2 of move
    type 0
 */
static VOID Em10_mv00_type04(VOID);

/*
    empty
 */
static VOID Em10_mv01_br_type01(VOID);

/*
    the grab from the floor: bites the player until the time runs out, or goes
    to Routine_1 3 or 4 when he dies or unk09E counts down to 0. When the time
    runs out, on frame 25 of the next motion the zombie's head is blown apart,
    or, when bit 2 of the player's Id is set, marked to come off; at the end of
    the motion the zombie is dead
 */
static VOID Em10_mv01_type01(VOID);

/*
    moves the cut off head: starts it flying away from the zombie, then lets it
    fall, bounce and come to rest
 */
static VOID Em10_Kubigoro(VOID);

/*
    empty
 */
static VOID Em10_mv03_br_type01(VOID);

/*
    the killing bite from the floor: plays it together with the player's death
    routine (Routine_0 6)
 */
static VOID Em10_mv03_type01(VOID);

/*
    crawling: goes to Routine_1 1 or 2 when the player is in reach, and to 0
    when he is within 3000 and ahead
 */
static VOID Em10_mv05_br_type01(VOID);

/*
    move type 3: goes to Routine_1 1 or 2 when the player is in reach
 */
static VOID Em10_mv05_br_type03(VOID);

/*
    plays motion 12 of the first sub motion data and forgets that the player was
    seen
 */
static VOID Em10_mv05_type01(VOID);

/*
    goes to Routine_1 0xD while the living player is within 3000
 */
static VOID Em10_mv0c_br(VOID);

/*
    by the dead player: plays motion 0x29 backward while turning toward Dest_x /
    Dest_z, then motions 0x27 and 0x28, picked at random, forgetting that the
    player was seen
 */
static VOID Em10_mv0c(VOID);

/*
    empty
 */
static VOID Em10_mv0d_br(VOID);

/*
    plays motion 0x29 forward, then goes to Routine_1 2
 */
static VOID Em10_mv0d(VOID);

/*
    empty
 */
static VOID Em10_mv00_br_type0c(VOID);

/*
    move type 12: falls to the floor, gaining speed. Then either lands and goes to
    Routine_1 2 of move type 0, or its legs are blown off and it crawls on as a
    down zombie of move type 1
 */
static VOID Em10_mv00_type0c(VOID);

/*
    empty
 */
static VOID Em10_mv10_br(VOID);

/*
    lies down or gets up: a standing zombie plays motion 0x12 backward and ends
    down, in Routine_1 0 of move type 1; a down zombie plays it forward and ends
    walking
 */
static VOID Em10_mv10(VOID);

/*
    empty
 */
static VOID Em10_mv11_br(VOID);

/*
    knocked down: falls, lies for a time picked from Em10_wait_tbl, gets up and
    walks again with a new Down_life. While it lies, Down_life is 0x80
 */
static VOID Em10_mv11(VOID);

/*
    sends Em10_mv12 on to its step 2 when the low bits of Sc_id are 0xF, or when
    the living player is within 3000
 */
static VOID Em10_mv12_br(VOID);

/*
    disables the neck turning and waits in step 1. Once Routine_2 is set to 2,
    plays motion 0x2A of the first sub motion data, then goes to Routine_1 0xD
 */
static VOID Em10_mv12(VOID);

/*
    does what Em10_mv02_br does
 */
static VOID Em10_mv13_br(VOID);

/*
    walks toward Dest_x / Dest_z with motion 1, swaying by the steps of
    Em10_mv13_turn_tbl
 */
static VOID Em10_mv13(VOID);

/*
    hit by the weapons whose entry of Em10_dm_sub_tbl is this one: Down_life
    stays
 */
static VOID Em10_dm_sub00(VOID);

/*
    counts Down_life down by 1
 */
static VOID Em10_dm_sub01(VOID);

/*
    counts Down_life down by 2
 */
static VOID Em10_dm_sub02(VOID);

/*
    counts Down_life down by 3
 */
static VOID Em10_dm_sub03(VOID);

/*
    damage routine of the zombie (Routine_0 2): runs the Em10_dm_tbl routine of
    Routine_1 and Routine_2, and knocks the zombie down (Routine_1 0x11) once
    Down_life is negative. A down zombie runs Em10_dm_down00, or Em10_dm_down01
    for Routine_1 18 and 19
 */
static VOID Em10_Damage(VOID);

/*
    flinches: swings part 7 back and forth, with blood at the head (Routine_2 1)
    or at part 2 (Routine_2 0), then walks on. On its first frame the part that
    bleeds is swung in place of part 7
 */
static VOID Em10_dm00(VOID);

/*
    reels in a motion picked from Em10_dm_motion_tbl, with blood at part 7
    (Routine_2 1) or part 2 (Routine_2 0), then walks on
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
    hit while down: jerks, with blood at part 7. A zombie that was lying knocked
    down goes on to get up. Em10_Damage calls it for every Routine_1 but 18 and
    19, Em13_Damage for every Routine_1 but 2
 */
static VOID Em10_dm_down00(VOID);

/*
    hit while down: plays motion 0x25 or 0x26, picked at random, with blood at
    part 0. Em10_Damage calls it for Routine_1 18 and 19, Em13_Damage for
    Routine_1 2
 */
static VOID Em10_dm_down01(VOID);

/*
    death routine of the zombie (Routine_0 3): runs the Em10_die_tbl routine of
    Routine_1 and Routine_2, or Em10_die_down for a down zombie
 */
static VOID Em10_Die(VOID);

/*
    falls dead, bleeding from the head and where it was hit, and sets the
    enemy's defeated flag. One time in 8 it goes on to Em10_die03 (Routine_2 4)
    instead of staying dead
 */
static VOID Em10_die00(VOID);

/*
    falls dead as Em10_die00 does, with the head blown apart. Half the time it
    goes to Em10_die02 (Routine_2 5) instead
 */
static VOID Em10_die01(VOID);

/*
    the head blown apart, the zombie still walks toward the player for a time,
    which further hits cut short; then it goes on in step 1 of the Em10_die_tbl
    routine of Routine_2 1
 */
static VOID Em10_die02(VOID);

/*
    plays dead, with the defeated flag set, then gets up and walks toward the
    player. In reach it takes hold of him once more; after further hits or some
    steps it falls for good
 */
static VOID Em10_die03(VOID);

/*
    a down zombie dies, bleeding from part 0 and later from the head
 */
static VOID Em10_die_down(VOID);

/*
    hit heavily (DAMAGE_FLG_HEAVY; else it goes to Em10_die00, Routine_2 6):
    half the time the head and the arms are blown apart and the zombie dies.
    Otherwise the body is cut in two: the part from part 7 on flies off, and the
    zombie crawls on from where it comes to rest, with a life of 30
 */
static VOID Em10_die04(VOID);

/*
    the legs are blown apart; the zombie crawls on, with a life of 30
 */
static VOID Em10_die05(VOID);

/*
    blows a body part apart: starts effect 0x2000 on it, gives it the flags of
    a blown apart part and a new colour, and clears the work of the blast
 */
static VOID Em10_Bomb_parts(PARTS_W* pParts);

/*
    dies without a new motion, calling Esp_ctrl on the blood effects of the set of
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
    scripted stand: plays the first motion, then holds foot 1 in place
 */
static VOID Em10_sce01(VOID);

/*
    moves the zombie so that a foot (0: parts 1-3, 1: parts 4-6) stays where it
    was drawn. Mode is not used
 */
static VOID Em10_Foot_set(ULONG Mode, ULONG Foot_no);

/*
    does what Em10_Foot_set does for a hand (0: parts 8-10, 1: parts 11-13, both
    on part 7). Mode is not used
 */
static VOID Em10_Hand_set(ULONG Mode, ULONG Hand_no);

/*
    routine of the dead zombie (Routine_0 7): records the body, turns the shadow
    into a growing pool of blood and twitches now and then. A zombie that started
    out lying in blood then shrinks, and its blood effects and colour changes are
    ended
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
    plays room motion 3 or 4, picked at random. On frame 75 the zombie loses its
    legs; after a short wait it crawls on as a down zombie
 */
static VOID Em10_mv0f(VOID);

/*
    adds to the player's VRAM copies 0, 5 and 7
 */
static VOID Em10_pldm00_00(VOID);

/*
    adds to the player's VRAM copies 0, 4 and 7
 */
static VOID Em10_pldm00_01(VOID);

/*
    adds to the player's VRAM copy 1
 */
static VOID Em10_pldm00_02(VOID);

/*
    adds to the player's VRAM copy 2
 */
static VOID Em10_pldm00_03(VOID);

/*
    player damage routine of the zombie: runs the Pldamage_Em10_tbl routine of the
    player's Routine_1
 */
static VOID Pldamege_Em10(VOID);

/*
    the player bitten: plays his motions of the side and kind of grab, with
    blood, sound and the Em10_pldm00_tbl routine, then returns him to normal
    control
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
    bit 0 of G.Status_flg it starts lying in blood. With EM10_SC_DOWN set the low
    four bits of Sc_id select the starting motion and routine; Sc_id 6 starts it
    in Routine_1 0xC, Routine_2 2
 */
static VOID Em13_Init(VOID);

/*
    Em10_Move without the Em_atk_flg_set29 call, running Em13_move_tbl. The
    number of the blood set used with Esp_ctrl is never set
 */
static VOID Em13_Move(VOID);

/*
    move type 0: goes to Routine_1 9 on the first frame of a one floor fall
    (Down_cnt), then runs the branch and move routines of Routine_1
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
    turns to the side Sca_info gives, plays the climbing motion and moves up one
    floor, then goes to Routine_1 0
 */
static VOID Em13_mv0a(VOID);

/*
    empty. Not called: Em13_br_tbl01 holds Em10_mv00_br_type01
 */
static VOID Em13_mv00_br_type01(VOID);

/*
    crawls toward Dest_x / Dest_z, holding one hand in place
 */
static VOID Em13_mv00_type01(VOID);

/*
    damage routine (Routine_0 2): a down zombie runs Em10_dm_down00, or
    Em10_dm_down01 for Routine_1 2; else runs the Em13_dm_tbl routine of
    Routine_1 and Routine_2
 */
static VOID Em13_Damage(VOID);

/*
    death routine (Routine_0 3): runs Em10_die_down for a down zombie, else the
    Em13_die_tbl routine of Routine_1 and Routine_2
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
