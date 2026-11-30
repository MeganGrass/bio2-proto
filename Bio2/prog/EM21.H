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

// the crow's use of ENEMY_WORK.Free
struct tagEM21_FREE_WORK
{
    UCHAR Oba_hit;              // result of Oba_ck_hit with the player
    UCHAR Sca_hit;              // result of Sca_ck_hit
    UCHAR Sight_flg;            // EM21_SIGHT_SEE_PL, the bit of Sight_ck_pl that is kept
    UCHAR Mot_end;              // set when the idle or flight motion ends
    UCHAR Rnd;                  // a random byte, drawn every frame
    UCHAR Cnt;                  // frame counter of the running routine
    UCHAR Atk_cnt;              // attacks made since the last touchdown; 3 or more ends attacking
    UCHAR Cnt2;                 // turn side of Em21_near_turn; effects left in Em21_mv_crash
    UCHAR Sig_sent;             // set when this crow raised an EM21_SIG_* bit
    UCHAR unk09;                // unknown
    UCHAR unk0A;                // set at take-off, cleared at touchdown; not read
    UCHAR Atk_flg;              // this crow may start an attack
    USHORT Pl_dist;             // x/z distance to the player
    USHORT Turn;                // turn per frame
    UCHAR unk10[4];             // unknown
    SHORT Spd_y;                // speed along y
    SHORT Acc_y;                // added to Spd_x by Em21_mv_crash and Em21_sce_crash
    SHORT Fall_acc;             // added to Spd_y while falling dead
    SHORT Base_y;               // y position at set-up
    SHORT Pl_dy;                // player's y minus the crow's y
};

#define EM21_FREE(p)        ((EM21_FREE_WORK*)(p)->Free)

#define EM21_SIGHT_SEE_PL   0x01        // Sight_flg: the last sight check saw the player

// bits of G.Room_enemy_flg, shared by the crows; Em21_Init stores the number of crows << 4
#define EM21_SIG_NEW_ATK    0x800       // a crow with Atk_flg died: one without it takes it over
#define EM21_SIG_FEED       0x1000      // after a player death: perched crows change to moves 1-3
#define EM21_SIG_PL_DEAD    0x2000      // the player was killed
#define EM21_SIG_RELEASE    0x4000      // the grab ended
#define EM21_SIG_GRAB       0x8000      // a crow grabbed the player

#ifdef _EM21_C_

// prototypes

/*
    per-frame routine of the crow: draws EM21_FREE's random byte. With Room_flg
    bit 0x1F set, a crow in Routine_0 4 with Sc_id bit 6 starts dying; with bit
    0x1D set, a held player is released. Unless STOP_ENEMY_MOVE is set (Sc_id
    bit 5 overrides it) sets floor and ground height, runs the Routine_0 routine
    and does the collision work. Then places the shadow
 */
static VOID Em21(VOID);

/*
    routine 0: sets up the crow, locks the player's neck, stores the number of
    crows in Room_enemy_flg and clears the work area. Sc_id bit 4 clear lets the
    crow attack; with Sc_id bit 6 set it starts in Routine_0 4
 */
static VOID Em21_Init(VOID);

/*
    routine 1: checks the sight, takes the distance and height to the player,
    reacts to the other crows' signals and runs the branch and move routines of
    Routine_1. Sets one of Be_flg bits 29-31 by the height difference (29 and
    31 only within 6000), sizes the shadow, and takes over Atk_flg after
    EM21_SIG_NEW_ATK
 */
static VOID Em21_Move(VOID);

/*
    branch routine of the perched moves: at the end of a motion turns a little
    and picks one of the four at random. Takes off when the player comes near,
    on ROOM_PF_FIRE, and on EM21_SIG_FEED picks one of moves 1-3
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
    flutters toward the player for a random time, then goes to the flight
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
    flight checks: at the end of a motion keeps flying (15 in 16), hovers, or
    leaves with Em21_land_ck, which also runs after three attacks. A crow with
    Atk_flg that sees the player within 10000 attacks: Sc_id bit 7 picks the
    swoop, otherwise the grab
 */
static VOID Em21_mv_flight_br(VOID);

/*
    flight with one of two motions, turning toward the player; after three
    attacks it turns only on some frames
 */
static VOID Em21_mv_flight(VOID);

/*
    gives up the swoop without Atk_flg, near the player, or when more than 5400
    above him
 */
static VOID Em21_mv_crash_f_br(VOID);

/*
    swoop approach: moves to a height 3600-5400 above Base_y, then flies at the
    player until he is within 9000 and ahead
 */
static VOID Em21_mv_crash_f(VOID);

/*
    breaks off the swoop on a wall or a blocked line, or when more than 5400
    above the player
 */
static VOID Em21_mv_crash_br(VOID);

/*
    swoop: dives at the player and speeds on. On a hit takes 4 life, starts the
    player's damage routine (side by facing), or the death routine, and splashes
    blood
 */
static VOID Em21_mv_crash(VOID);

/*
    branch routine of the grab moves: gives up without Atk_flg, or when more than
    5400 above the player
 */
static VOID Em21_mv_peck_br(VOID);

/*
    flies at the player; on contact takes 8 life, starts the player's grabbed
    routine and goes to Em21_mv_peck
 */
static VOID Em21_mv_peck_f(VOID);

/*
    pecks the grabbed player until Timer0, which Gacha_ch drains faster, runs
    out, then flees and signals the release. A player with negative life dies
    when the peck starts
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
    one peck of a joining crow: takes 4 life
 */
static VOID Em21_mv_join(VOID);

/*
    flies down to the dead player and lands within 1000
 */
static VOID Em21_mv_feed(VOID);

/*
    routine 3: sets the crow's bit in Enemy_flg and runs the death routine of
    Routine_1
 */
static VOID Em21_Die(VOID);

/*
    falls rolling to 400 above the ground, then goes to the dead routine
 */
static VOID Em21_die_fall(VOID);

/*
    blows the body parts apart and removes them 51 frames later
 */
static VOID Em21_die_bomb(VOID);

/*
    does what Em21_die_fall does, with an effect on the crow at the start
 */
static VOID Em21_die_fall_ef(VOID);

/*
    empty routine of Routine_0 2, 5 and 6
 */
static VOID Em21_Damage(VOID);

/*
    routine 4: sets floor and ground height, takes the distance and height to
    the player and runs the scripted routine of Routine_1; Room_flg bit 0x1D
    forces routine 3
 */
static VOID Em21_Scenario(VOID);

/*
    scripted: climbs while turning toward the player until 2000 below him in y,
    then rushes
 */
static VOID Em21_sce_up(VOID);

/*
    scripted: flies at the player; on contact starts the player's routine of
    Em21_pldm01 and sets Room_flg bit 0x1C
 */
static VOID Em21_sce_rush(VOID);

/*
    scripted: pecks, with the effect at the start and at each end of the motion
 */
static VOID Em21_sce_cling(VOID);

/*
    scripted: turns away climbing, then rushes again
 */
static VOID Em21_sce_circle(VOID);

/*
    scripted entrance: hidden until Room_flg bit 0x1E, then flies in
 */
static VOID Em21_sce_crash(VOID);

/*
    routine 7: runs the dead routine of Routine_1
 */
static VOID Em21_Dead(VOID);

/*
    corpse: recolours the shadow and grows it for 51 frames
 */
static VOID Em21_dead_normal(VOID);

/*
    remains of a blown apart crow: shrinks the shadow to size 1 and blacks it
 */
static VOID Em21_dead_bomb(VOID);

/*
    the player's damage routine for the crow: runs the routine of Routine_1
 */
static VOID Pldamege_Em21(VOID);

/*
    the player held by a crow: plays the sub motions, until Routine_2 is set to
    3, then returns to normal control
 */
static VOID Em21_pldm00(VOID);

/*
    the player in the scripted attack: plays the sub motions with a sound, until
    Routine_2 is set to 3, then goes to Routine_0 4, Routine_1 6
 */
static VOID Em21_pldm01(VOID);

/*
    the player's death routine for the crow: runs the routine of Routine_1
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
    (up) less than 1800 above it, else by bit 7 of Rnd
 */
static SCHAR Em21_updown_dir(VOID);

/*
    within 2000 of the player picks a side and turns that way by 0x50 per frame
 */
static VOID Em21_near_turn(VOID);

/*
    lands when more than 1800 above Base_y over the starting floor, else climbs
    while fewer than three attacks were made
 */
static VOID Em21_land_ck(VOID);

/*
    with the crow 5200 or more above the player only sets Life to -1; otherwise
    sets Life to 0 and sizes and shades the shadow by the height over the ground
 */
static VOID Em21_kage_set(VOID);

/*
    reacts to the signals of Room_enemy_flg. The crow that raised a grab or
    release clears the signals; others join the grab or flee. The crow that
    raised a player death turns it into EM21_SIG_FEED; flying crows other than
    one with Sc_id 0x80 go to feed
 */
static VOID Em21_signal_ck(VOID);

/*
    adds blood to the player's clothes at the height of the crow
 */
static VOID Em21_pl_blood_set(VOID);

#endif      // _EM21_C_

#endif      // EM21_H
