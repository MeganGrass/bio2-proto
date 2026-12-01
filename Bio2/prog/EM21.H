/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM21.H
 */

#ifndef EM21_H
#define EM21_H

#include "DEF\TYPES.H"

// the layout of ENEMY_WORK.Free used by the crow
struct tagEM21_FREE_WORK
{
    UCHAR Oba_hit;              // result of Oba_ck_hit with the player
    UCHAR Sca_hit;              // result of Sca_ck_hit
    UCHAR Sight_flg;            // EM21_SIGHT_SEE_PL, only on a frame whose finished check saw him
    UCHAR Mot_end;              // set when a perched pause or motion, or a flight motion, ends
    UCHAR Rnd;                  // a random byte, drawn every frame
    UCHAR Cnt;                  // frame counter of the running routine
    UCHAR Atk_cnt;              // counted by the grab moves, 4 with him too far below; 3 or more: no attack
    UCHAR Cnt2;                 // turn side of Em21_near_turn; effects left in Em21_mv_crash
    UCHAR Sig_sent;             // set when this crow raised a grab, release or player death signal
    UCHAR unk09;                // unknown
    UCHAR unk0A;                // set at take-off, cleared at touchdown; not read
    UCHAR Atk_flg;              // this crow may attack
    USHORT Pl_dist;             // x/z distance to the player
    USHORT Turn;                // turn per frame
    UCHAR unk10[4];             // unknown
    SHORT Spd_y;                // speed along y (down is positive)
    SHORT Acc_y;                // added to Spd_x (not Spd_y) by Em21_mv_crash and Em21_sce_crash
    SHORT Fall_acc;             // added to Spd_y while falling dead
    SHORT Base_y;               // y at set-up, taken as the starting floor's height
    SHORT Pl_dy;                // player's y minus the crow's: positive with the crow above him
};

#define EM21_FREE(p)        ((EM21_FREE_WORK*)(p)->Free)

#define EM21_SIGHT_SEE_PL   0x01        // Sight_flg: a sight check finished this frame and saw the player

#ifdef _EM21_C_

// prototypes

/*
    per-frame routine of the crow: draws EM21_FREE's random byte. With
    ROOM_EVENT_31 set, a crow in Routine_0 4 with Type bit 6 starts dying and
    clears the flag; with ROOM_EVENT_29 set, a held player is moved on to the
    release. Unless STOP_ENEMY_MOVE is set (Type bit 5 overrides it) sets floor
    and ground height, runs the Routine_0 routine and does the collision work.
    Then draws the shadow
 */
static VOID Em21(VOID);

/*
    routine 0: sets up the crow in Routine_0 1, sets the player's whole
    Neck_flg to NECK_FLG_DISABLE, overwrites Room_enemy_flg with 16 times the
    number of crows Em_id_count finds at this point, clears ENEMY_WORK.Free and
    raises the crow by 400. With Type bit 4 clear the crow may attack; with Type
    bit 6 set it starts in Routine_0 4
 */
static VOID Em21_Init(VOID);

/*
    routine 1: checks the sight, takes the distance and height to the player,
    reacts to the other crows' signals and runs the branch and move routines of
    Routine_1. Then sets the weapon aim that can hit the crow: up when it is
    more than 4000 above the player, down when less than 800 above him (or
    below), both only within 6000, and level between. Calls Em21_kage_set, and
    takes over Atk_flg after EM21_SIG_NEW_ATK
 */
static VOID Em21_Move(VOID);

/*
    branch routine of the perched moves 0-3: when Mot_end is set, turns a little
    and picks one of the four at random. Takes off while the crow is less than
    5400 above the player and he is within 5000 (10000 with Type bit 7), or
    fires (ROOM_PF_FIRE). While EM21_SIG_FEED is set it starts one of moves 1-3
    anew every frame, which also overrides a take-off
 */
static VOID Em21_mv_wait_br(VOID);

/*
    perched pause of a random 0-59 frames, then sets Mot_end
 */
static VOID Em21_mv_wait(VOID);

/*
    perched move: plays motion 1
 */
static VOID Em21_mv_idle01(VOID);

/*
    perched move: plays motion 2
 */
static VOID Em21_mv_idle02(VOID);

/*
    perched move: plays motion 0, with sound 6 at its end
 */
static VOID Em21_mv_caw(VOID);

/*
    empty branch routine
 */
static VOID Em21_mv_none_br(VOID);

/*
    take-off: rises while flapping, then goes to the climb
 */
static VOID Em21_mv_take_off(VOID);

/*
    ends the climb 3600 above Base_y
 */
static VOID Em21_mv_up_br(VOID);

/*
    climb
 */
static VOID Em21_mv_up(VOID);

/*
    hovers: turns toward the player and bobs up or down without moving forward,
    for Rnd & 0x32 frames (0, 2, 16, 18, 32, 34, 48 or 50, plus one), then goes
    to the flight
 */
static VOID Em21_mv_hover(VOID);

/*
    goes back to the climb when the floor below is not the starting one
 */
static VOID Em21_mv_landing_br(VOID);

/*
    landing: sinks forward to 750 above the ground, brakes and goes to the
    touchdown
 */
static VOID Em21_mv_landing(VOID);

/*
    goes back to the climb when the floor below is not the starting one
 */
static VOID Em21_mv_touchdown_br(VOID);

/*
    drops to 400 above the ground, then perches and clears the attack count
 */
static VOID Em21_mv_touchdown(VOID);

/*
    flight checks: when the motion ends, keeps flying (15 in 16), else hovers or
    calls Em21_land_ck at random; with Atk_cnt 3 or more it calls Em21_land_ck.
    A crow with Atk_flg and Atk_cnt below 3 attacks when a finished sight check
    sees the player within 10000: with Type bit 7 it swoops, else it grabs
 */
static VOID Em21_mv_flight_br(VOID);

/*
    flight with one of two motions, turning toward the player; with Atk_cnt 3 or
    more it turns only on some frames
 */
static VOID Em21_mv_flight(VOID);

/*
    gives up the swoop without Atk_flg (climbs), within 2500 of the player
    (flees), or when more than 5400 above him (climbs, and starts no attack of
    its own before a touchdown)
 */
static VOID Em21_mv_crash_f_br(VOID);

/*
    swoop approach: moves to a height 3600-5400 above Base_y, then flies at the
    player until he is within 9000 and ahead
 */
static VOID Em21_mv_crash_f(VOID);

/*
    breaks off the swoop on a wall or a blocked line (flees), or when more than
    5400 above the player (climbs, and starts no attack of its own before a
    touchdown)
 */
static VOID Em21_mv_crash_br(VOID);

/*
    swoop: dives at the player, speeding up (slowing again after a hit), and
    pulls out upward. It sets Be_flg bits 1 and 6, which take the crow out of
    the collisions between works and with room objects. They are cleared when
    the swoop runs its full time; a branch routine that breaks it off leaves
    them set. A hit after the first 10 frames takes 4 life, starts the player's
    damage routine (picked by facing), or his death routine when his life is
    gone, adds to the damage patches on his texture (Pl_move_vram_add) and spawns
    effects. Swoops do not count in Atk_cnt
 */
static VOID Em21_mv_crash(VOID);

/*
    branch routine of the grab moves (12, 13, 15 and 16): gives up without
    Atk_flg (flees), or when more than 5400 above the player (climbs, and starts
    no attack of its own before a touchdown)
 */
static VOID Em21_mv_peck_br(VOID);

/*
    flies at the player; on contact takes 8 life, starts the player's grabbed
    routine and goes to Em21_mv_peck. It gives up when Cnt runs out; this move
    does not set Cnt first, so the limit is what an earlier move left
 */
static VOID Em21_mv_peck_f(VOID);

/*
    pecks the grabbed player until Timer0 runs out (from 100, by 1 a frame and
    3 more on a new pad press, Gacha_ch), then releases him, signals the release
    and flees. A player with negative life dies when the peck starts
 */
static VOID Em21_mv_peck(VOID);

/*
    ends the flight away beyond 12000 from the player
 */
static VOID Em21_mv_flee_br(VOID);

/*
    flies away in a turn, then back to the flight
 */
static VOID Em21_mv_flee(VOID);

/*
    joins another crow's grab: flies at the player and pecks on contact
 */
static VOID Em21_mv_join_f(VOID);

/*
    pecking along with a grab: takes 4 life once, then keeps playing the peck
    motion until its branch routine or a signal moves it on
 */
static VOID Em21_mv_join(VOID);

/*
    flies down toward the dead player and, within 1000 of him and lower than 750
    above the ground, goes to the touchdown
 */
static VOID Em21_mv_feed(VOID);

/*
    routine 3: sets the enemy's flag in Enemy_flg and runs the death routine of
    Routine_1, which a hit sets to the weapon number or the blast's Blast_rtn
    entry
 */
static VOID Em21_Die(VOID);

/*
    falls rolling to 400 above the ground, then goes to the dead routine. At the
    start, a crow with Atk_flg raises EM21_SIG_NEW_ATK
 */
static VOID Em21_die_fall(VOID);

/*
    blows the body parts apart and removes them 51 frames later, then goes to
    dead routine 1. Raises EM21_SIG_NEW_ATK as Em21_die_fall does
 */
static VOID Em21_die_bomb(VOID);

/*
    does what Em21_die_fall does, with an effect on the crow at the start
 */
static VOID Em21_die_fall_ef(VOID);

/*
    empty routine of Routine_0 2, 5 and 6. A crow put in Routine_0 2, as by a
    hit that does no damage while its Life is 0, stays there
 */
static VOID Em21_Damage(VOID);

/*
    routine 4: sets floor and ground height, takes the distance and height to
    the player and runs the scripted routine of Routine_1. While ROOM_EVENT_29
    is set, any other scripted routine is replaced by 3 (circling). It does not
    set the aim bits of Be_flg, which Weapon_at_ck tests
 */
static VOID Em21_Scenario(VOID);

/*
    scripted: climbs while turning toward the player until more than 2000 above
    him, then rushes
 */
static VOID Em21_sce_up(VOID);

/*
    scripted: flies at the player; on contact starts the player's routine of
    Em21_pldm01 (unless he is already in a held routine, Routine_0 5), goes to
    Em21_sce_cling and sets ROOM_EVENT_28
 */
static VOID Em21_sce_rush(VOID);

/*
    scripted: pecks, with the effect at the start and at each end of the motion
 */
static VOID Em21_sce_cling(VOID);

/*
    scripted: turns about half a circle climbing, flies on while sinking, then
    rushes again
 */
static VOID Em21_sce_circle(VOID);

/*
    scripted entrance: a downward dive that pulls out upward, passing through
    works, room objects and walls at first. The dive waits for ROOM_EVENT_30
    before it speeds up and turns upward, but the crow already moves every frame
    while it waits, by 100 forward and 193 down
 */
static VOID Em21_sce_crash(VOID);

/*
    routine 7: runs the dead routine of Routine_1
 */
static VOID Em21_Dead(VOID);

/*
    corpse: turns the shadow into a pool of blood whose half sizes grow by 10 a
    frame for 51 frames
 */
static VOID Em21_dead_normal(VOID);

/*
    remains of a blown apart crow: hides the shadow, giving it half sizes of 1
    and colour 0 (it is drawn subtractively)
 */
static VOID Em21_dead_bomb(VOID);

/*
    the player's damage routine for the crow, which the stage enters in
    G.pPldamage_Em: runs the routine of the player's Routine_1
 */
static VOID Pldamege_Em21(VOID);

/*
    the player held by a crow: plays the sub motions until Routine_2 is set to
    3, then plays the release motion and returns to normal control
 */
static VOID Em21_pldm00(VOID);

/*
    the player in the scripted attack: plays the sub motions with a sound at the
    start and at each motion end, until Routine_2 is set to 3, then after the
    last motion goes to his Routine_0 4, Routine_1 6. While this runs G.pEm is
    the player
 */
static VOID Em21_pldm01(VOID);

/*
    the player's death routine for the crow, which the stage enters in
    G.pPldie_Em: runs the routine of the player's Routine_1
 */
static VOID Pldie_Em21(VOID);

/*
    empty player death routine
 */
static VOID Em21_pldie00(VOID);

/*
    sets Routine_1 of G.pEm and clears Routine_2 and Routine_3
 */
static VOID Em21_r1_set(UCHAR r1);

/*
    starts motion no of G.pEm, eased over 7 frames
 */
static VOID Em21_motion_set(UCHAR no);

/*
    returns the direction to move in y: 1 (down) more than 5400 above Base_y, -1
    (up) less than 1800 above it, else -1 or 1 as bit 7 of Rnd is set or clear
 */
static SCHAR Em21_updown_dir(VOID);

/*
    within 2000 of the player picks a side, kept until he is farther, and turns
    that way by 0x50 per frame
 */
static VOID Em21_near_turn(VOID);

/*
    lands (move 7) when more than 1800 above Base_y over the starting floor,
    else climbs when Atk_cnt is below 3, else keeps the current move
 */
static VOID Em21_land_ck(VOID);

/*
    sets Life and the shadow by height. With the crow 5200 or more above the
    player it only sets Life to -1: Em_ck and Em_ck_next then no longer count it
    as a living target. Otherwise it sets Life to 0 and makes the shadow smaller
    and fainter as the crow rises above the ground. At either value a hit that
    does damage makes Life negative and kills the crow
 */
static VOID Em21_kage_set(VOID);

/*
    reacts to the signals of Room_enemy_flg. The crow that raised a grab or
    release clears the signals; for the others, flying ones without Type bit 7
    join a grab, and flying ones flee on a release. The crow that raised a
    player death turns it into EM21_SIG_FEED; flying crows other than one with
    Type 0x80 go to feed
 */
static VOID Em21_signal_ck(VOID);

/*
    adds to the damage patches on the player's texture (Pl_move_vram_add). The
    crow's height above him (Pl_dy below 1500, 3000 or 3600) picks the copies;
    from 3600 up nothing is added
 */
static VOID Em21_pl_blood_set(VOID);

#endif      // _EM21_C_

#endif      // EM21_H
