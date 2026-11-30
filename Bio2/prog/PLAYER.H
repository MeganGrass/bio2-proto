/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PLAYER.H
 */

#ifndef PLAYER_H
#define PLAYER_H

#include "DEF\TYPES.H"
#include "JOINT.H"
#include "EM_SUB.H"

// the player's work, G.Player. it has the layout of the start of ENEMY_WORK, up to Free[1]
// (PLAYER_WORK has its own members in those eight bytes), and functions shared with the enemies
// take it cast to ENEMY_WORK*
struct tagPLAYER_WORK
{
    ULONG Be_flg;               // bit 0: slot in use
    UCHAR Routine_0;            // index into Pl_routine_0
    UCHAR Routine_1;            // pad and move routine (Pl_mv_pad, Pl_mv) or damage routine (Pl_dm)
    UCHAR Routine_2;            // step of the routine
    UCHAR Routine_3;            // step inside Routine_2
    UCHAR Id;                   // player id (Pld_no, Subpl tables)
    UCHAR Sc_id;                // the weapon routines use it as the weapon number (pl_mv05_w_tbl, Plw_no)
    UCHAR At_obj_no;            // object model touched; also cleared with At_sce_no as one halfword
    UCHAR At_sce_no;            // AOT the work was found in
    UCHAR Work_no;              // work number; script member 7 is the word that starts here
    UCHAR At_em_no;             // not accessed by name
    USHORT At_em_flg;           // not accessed by name
    ULONG* pTmd;                // model data
    ULONG* pPacket;             // model packets
    ULONG* pTmd2;               // second part of the model data
    ULONG* pPacket2;            // packets of the second part
    SHORT M[3][3];              // rotation; with Pos_x..z this is a MATRIX (a pSuper parent)
    SHORT unk032;               // unknown
    LONG Pos_x;                 // position x
    LONG Pos_y;                 // position y
    LONG Pos_z;                 // position z
    SHORT Old_x;                // position of the last frame, x
    SHORT Old_y;                // position of the last frame, y
    SHORT Old_z;                // position of the last frame, z
    UCHAR unk046[2];            // unknown
    MATRIX Workm;               // world matrix
    SHORT Cdir_x;               // rotation about x
    SHORT Cdir_y;               // heading; also read unsigned
    SHORT Cdir_z;               // rotation about z
    UCHAR unk06E[2];            // unknown
    ULONG Poly_rgb;             // model packet colour
    MATRIX* pSuper;             // parent matrix
    AT_SIZE* pAt_size;          // hit size (OBA.H)
    AT_POS* pAt_pos;            // turned hit offset (OBA.H)
    UCHAR Tpage;                // texture page of the model
    UCHAR Clut;                 // CLUT number of the model
    UCHAR nFloor;               // floor number
    UCHAR Parts_num;            // number of body parts
    KAN_HEAD* pKan_t_ptr;       // motion data of the player file
    SHORT Water;                // water surface height under the player, 0 = none; cleared after
                                // the player's routine; read by the foot step sound and by the
                                // landing of pl_mv09
    UCHAR unk08A[2];            // unknown
    SHORT Spd_x;                // movement speed along the heading
    UCHAR unk08E;               // cleared by Sce_em_set
    UCHAR Hokan_flg;            // frames of motion easing ("hokan") left; Joint_move counts it down
    UCHAR Sca_info;             // from the last entry Sca_ck_hit or Sca_ck_type matched: bits 4-7
                                // the direction toward it (Sca_get_side_dir >> 4), bit 3 set, bits
                                // 0-1 its Type bits 0-1; Sca_ck_hit first clears bits 0-3
    UCHAR Root_ck_cnt;          // count and flag of the route search
    UCHAR unk092;               // cleared when the player is set up
    // flags. DAMAGE_FLG_BUSY (EM_SUB.H) is set while the player is hit, held or dying, and in
    // climbs, drops, stairs and steps; while it is set a hit gives no new damage or reaction
    UCHAR Damage_flg;
    UCHAR Move_no;              // motion number
    UCHAR Move_cnt;             // motion frame counter
    UCHAR unk096;               // cleared by Pl_sce06; no read found
    UCHAR Model_type;           // second key of Emd_load
    USHORT Status_flg;          // PL_STAT_* bits; bits 0-2: periodic damage (script member 0x11)
    SHORT Life;                 // health
    SHORT Timer0;               // timer of the running routine
    UCHAR unk09E;               // routine's counter, flag or saved result; Plc_neck's yaw step
    UCHAR unk09F;               // routine's counter, flag or saved result; Plc_neck's pitch step
    SHORT Base_pos_x;           // base position x of the null point motion (Set_base_pos)
    SHORT Base_pos_z;           // base position z of the null point motion
    UCHAR unk0A4[0x0C];         // unknown
    KAGE_WORK Kage;             // floor shadow (EM_SUB.H)
    UCHAR unk110[0x50];         // unknown
    SHORT Neck_point_x;         // neck target x (Rot_neck); the count of the turn-away modes
    SHORT Neck_point_y;         // target y; the fixed yaw; the turn-away modes' wanted angle
    SHORT Neck_point_z;         // target z; the fixed pitch; 1 once a turn-away mode started
    SHORT Size;                 // model scale, used when Be_flg bit 11 is set
    ULONG* pNow_seq;            // sequence word of the current motion frame
    ULONG* pSeq_t_ptr;          // sequence data of the player file
    KAN_HEAD* pSub0_kan_t_ptr;  // motion data of the weapon file
    ULONG* pSub0_seq_t_ptr;     // its sequence data
    KAN_HEAD* pSub1_kan_t_ptr;  // second sub motion data
    ULONG* pSub1_seq_t_ptr;     // its sequence data
    KAN_HEAD* pRoom_kan_t_ptr;  // room motion data
    ULONG* pRoom_seq_t_ptr;     // its sequence data
    PARTS_W* pSin_parts_ptr;    // the body parts; 11 is the weapon hand
    ULONG unk18C[7];            // unknown; Sce_em_wait_set copies the seven words
    ENEMY_WORK* pEnemy_ptr;     // linked work: target, look-at of the neck or holder of the player
    ENEMY_WORK* pAt_hit_em;     // enemy that last pushed this work (AT_HIT_FLG_EM)
    ULONG* pSa_dat;             // morph data
    SCA_DATA* pSca_hit_data;    // collision entry hit, 0 = none
    UCHAR Neck_flg;             // neck turn flags (Rot_neck)
    UCHAR Neck_no;              // body part that is the neck
    SHORT Ground;               // floor height under the player
    SHORT Dest_x;               // destination of the script walk, x
    SHORT Dest_z;               // destination of the script walk, z
    // fall state: bit 15 falling, bits 13-14 floors dropped less one, bits 0-12 time
    USHORT Down_cnt;
    UCHAR At_hit_flg;           // AT_HIT_FLG_* bits (EM_SUB.H): who has pushed the player
    UCHAR Set_flg_no;           // room flag set when a script walk or turn arrives
    USHORT Sce_flg;             // script flags (script member 0x10)
    UCHAR Em_set_flg;           // number from the placement record, index into G.SaveData.Shitai
    UCHAR unk1C7;               // unknown
    SHORT Sce_free0;            // free word of the script routines
    SHORT Sce_free1;            // free word of the script routines
    UCHAR unk1CC[4];            // unknown
    UCHAR unk1D0;               // set to 0x5A by the fire steps; no read found
    UCHAR unk1D1;               // cleared by Pl_init; no read found
    UCHAR unk1D2;               // unknown
    UCHAR Poison_down;          // frames until the next periodic damage (Status_flg bits 0-2)
    UCHAR unk1D4[4];            // unknown
};

// Routine_0 (low byte) and Routine_1 read as one halfword
#define PL_STATE_RUN        0x0201      // Pl_move, running (pl_mv02)
#define PL_STATE_WEAPON     0x0701      // Pl_move, in the weapon routine (pl_mv05)

// G.Player.Status_flg bits. Weapon_at_ck ORs the whole halfword into bits 16-31 of the player's
// Be_flg, which puts the aim bits at Be_flg bits 29-31
#define PL_STAT_POISON      (1 << 1)    // poisoned: periodic damage; some healing items clear it
#define PL_STAT_AIM_DOWN    (1 << 13)   // aiming down
#define PL_STAT_AIM_LEVEL   (1 << 14)   // aiming level
#define PL_STAT_AIM_UP      (1 << 15)   // aiming up

// one DR_MOVE of the eight VRAM copies into the player's texture page, with its picture number
// (G.SaveData.Pl_move_prim[]; PL_WEP)
struct tagPL_MOVE_PRIM
{
    UCHAR No;                   // picture 0-2; Pl_move_vram_redraw skips 0
    UCHAR Cnt;                  // for Pl_move_vram_add: at 120 or more, cleared; No rises to 2
    UCHAR unk02[2];             // unknown
    ULONG Tag;                  // DR_MOVE starts here
    ULONG Code[2];              // GPU command words
    USHORT Src_x;               // source position in VRAM, x
    USHORT Src_y;               // source position, y
    USHORT Dst_x;               // destination position, x
    USHORT Dst_y;               // destination position, y
    USHORT W;                   // width
    USHORT H;                   // height
};

// G.Player.Routine_0..3 as an array
#define PL_ROUTINE(n)       (((UCHAR*)&G.Player.Routine_0)[n])

// G.Player.Move_cnt, in the same form
#define PL_CNT              (((UCHAR*)&G.Player.Move_cnt)[0])

// entry n of the offset table of the player file read at pPld; the file's first word is the
// table's offset (top)
#define PLD_OFS(n)          (*(INT*)(pPld + top + 4 * (n)))

// globals
extern AT_SIZE Pl_at_size_data;         // the player's hit size record
extern AT_SIZE* Pl_at_size;             // the player's hit size
extern UCHAR Subpl_walk[][2];           // per player Id, walking: {speed, turn rate}
extern UCHAR Subpl_back[][2];           // walking backward: {speed, turn rate}
extern UCHAR Subpl_dir[][2];            // turning: {speed, turn rate}
extern UCHAR Subpl_ato[][2];            // stepping backward: {speed, turn rate}
extern UCHAR Subpl_run[][2];            // running: {speed, turn rate}
extern UCHAR Pl_unused_data0[];         // unused
extern CHAR Pld_name[];                 // player model path, unused
extern USHORT Pld_no[];                 // player file number by Id
extern VOID (*Pl_routine_0[])(VOID);    // player routines, by Routine_0
extern VOID (*Pl_mv_pad[])(VOID);       // pad routines, by Routine_1
extern VOID (*Pl_mv[])(VOID);           // move routines, by Routine_1
extern VOID (*pl_mv05_w_tbl[])(VOID);   // weapon routines, by Sc_id
extern ULONG Pl_unused_data1[];         // unused
extern UCHAR Pl_weapon_data[][5];       // by Sc_id - 1: turn rate raising, turn rate holding,
                                        // frame after which firing can be left, and the foot held
                                        // still with player Id bit 2 clear and set
extern VOID (*pl_mv05_w1_tbl[])(VOID);  // weapon steps 0-2, by Routine_2; 3-5 are Pl_fire_rtn[0] to [2]
extern VOID (*Pl_fire_rtn[])(VOID);     // fire routines by Sc_id; [0] to [2] are weapon steps 3 to 5
extern VOID (*pl_mv05_w2_tbl[])(VOID);  // weapon steps of pl_mv05_w2, by Routine_2
extern VOID (*pl_mv05_w0_tbl[])(VOID);  // weapon steps of pl_mv05_w0, by Routine_2
extern ULONG Pl_unused_data2[];         // unused
extern VOID (*Pl_dm[])(VOID);           // damage routines, by G.Player.Routine_1
extern AT_POS Pl_atari_ofs_adj;         // the player's turned hit offset

// prototypes

/*
    reads the player's file, sets up its textures, model and parts and the
    weapon hand, loads the sounds and gives the player work its start values.
    Also seeds G.Random with 0x1C3
 */
VOID Player_set(VOID);

/*
    sets the player's textures, model and parts again from the file already in
    memory; clears Routine_0 to Routine_3 and sets the model colour, the
    gpPl_*_ptr pointers and the VRAM copies again
 */
VOID Pl_model_reset(VOID);

/*
    player routine 0: initialises the routine state, the neck part, the shadow
    and the extra body parts of the player Id, and starts a motion
 */
VOID Pl_init(VOID);

/*
    per-frame move of the player, with G.pEm set to the player's work: keeps the
    health in the save data. Unless STOP_PLAYER_MOVE is set, clears
    ROOM_PF_FIRE, runs the Routine_0 routine, pushes the player apart
    from the enemies, finds the object under the player, does the object step
    check, collides with the room when not on an object, turns the neck, moves
    the hair parts when Id bit 2 is set and clears Water. Places the shadow
    unless Be_flg 0x400 is set
 */
VOID Player_move(VOID);

/*
    player routine 1 (normal control): locks the neck's body yaw and freezes its
    pitch; outside Routine_1 7, picks a target with Em_ck(4000) and releases
    both when there is one. Status_flg bits 0-2 take 2 Life periodically, faster
    with bit 2; only without bit 2 is Life kept from going below 0 (set to 1).
    Then runs the pad and move routines of Routine_1
 */
VOID Pl_move(VOID);

/*
    pad routine 0 (standing): picks the next Routine_1 from the keys. With no
    direction key held, the inspect key first tries a climb or drop
    (Oma_pl_updown_ck), then the manual AOTs
 */
VOID pl_mv00_pad(VOID);

/*
    move routine 0 (standing): plays the idle motions, with a random wait before
    some of them. With Life below 50, step 4 goes on to repeat motion 0x16, or
    0x17 below 30, instead
 */
VOID pl_mv00(VOID);

/*
    pad routine 1 (walking): turns, handles the inspect key as pl_mv00_pad does,
    and picks the next Routine_1 (8 while STAT_PUSH_OBJ is set, before the
    inspect key is looked at)
 */
VOID pl_mv01_pad(VOID);

/*
    move routine 1 (walking): plays the motion with footsteps and moves forward,
    at a speed taken from the feet except for player Id 0xF
 */
VOID pl_mv01(VOID);

/*
    pad routine 2 (running): turns and handles the inspect key. Starts the stop
    when the run keys are let go, or when the aim key is held with a weapon;
    picks the next Routine_1 while stopping
 */
VOID pl_mv02_pad(VOID);

/*
    move routine 2 (running), with the slowing stop
 */
VOID pl_mv02(VOID);

/*
    pad routine 3 (turning on the spot): turns, handles the inspect key as
    pl_mv00_pad does, and picks the next Routine_1
 */
VOID pl_mv04_pad(VOID);

/*
    move routine 3 (turning on the spot): plays the motion with footsteps
 */
VOID pl_mv04(VOID);

/*
    pad routine 4 (walking backward): turns, tries the manual AOTs on the
    inspect key (no climb or drop test), and picks the next Routine_1
 */
VOID pl_mv03_pad(VOID);

/*
    move routine 4 (walking backward): plays the motion with footsteps and moves
    backward
 */
VOID pl_mv03(VOID);

/*
    empty pad routine 5
 */
VOID pl_mv_nop05_pad(VOID);

/*
    empty move routine 5
 */
VOID pl_mv_nop05(VOID);

/*
    empty pad routine 6
 */
VOID pl_mv_nop06_pad(VOID);

/*
    empty move routine 6
 */
VOID pl_mv_nop06(VOID);

/*
    empty pad routine 7
 */
VOID pl_mv05_pad(VOID);

/*
    move routine 7 (weapon): sets Be_flg bit 30 and runs the routine of the
    weapon Sc_id
 */
VOID pl_mv05(VOID);

/*
    weapon routine: runs the Routine_2 step of pl_mv05_w1_tbl, then holds one
    foot still. Steps 3-5 run past that table into Pl_fire_rtn[0] to [2]
 */
VOID pl_mv05_w1(VOID);

/*
    weapon step 0: picks a target with Em_ck, raises the weapon and turns to the
    target when it is a living enemy within 30000. KEY_AIM_DOWN or KEY_AIM_UP
    goes on early to aiming down or up
 */
VOID pl_mv05_w1_t0(VOID);

/*
    weapon step 1: holds the weapon level, up or down and turns. Goes to step 3
    when the aim key is let go, 5 on a press of pad 1 button 0x0004, 2 to fire
    while Equip_item_ck allows it, or else on a new press to 4 to reload (weapon
    numbers below 9, when Tama_reload_ck allows it); otherwise that press only
    makes a sound
 */
VOID pl_mv05_w1_t1(VOID);

/*
    weapon step 2: fires with the fire routine of the weapon. Weapon 8 attacks
    again on frames 3, 5 and 7, and weapon 9 has an effect on a later frame that
    depends on the aim. Goes to step 1 at the end of the motion, or to step 3
    when the aim key is let go after the weapon's frame in Pl_weapon_data. The
    shot also sets ROOM_PF_FIRE
 */
VOID pl_mv05_w1_t2(VOID);

/*
    fire routine: three effects at the weapon-hand part, the attack, and one use
    of the equipped item
 */
VOID pl_w03_t2_fire(VOID);

/*
    fire routine: does what pl_w03_t2_fire does, with other effects and three
    uses of the equipped item
 */
VOID pl_w05_t2_fire(VOID);

/*
    fire routine: two effects, the attack and one use of the equipped item
 */
VOID pl_w07_t2_fire(VOID);

/*
    fire routine: three effects, the attack and one use of the equipped item
 */
VOID pl_w08_t2_fire(VOID);

/*
    fire routine: only uses the equipped item once
 */
VOID pl_w09_t2_fire(VOID);

/*
    fire routine: only uses the equipped item once, as pl_w09_t2_fire
 */
VOID pl_w0a_t2_fire(VOID);

/*
    fire routine: only uses the equipped item once, as pl_w09_t2_fire
 */
VOID pl_w0b_t2_fire(VOID);

/*
    fire routine: three effects, the attack and one use of the equipped item
 */
VOID pl_w0d_t2_fire(VOID);

/*
    weapon step 3: lowers the weapon, with motion 6 backwards, and leaves the
    weapon routine at its end
 */
VOID pl_mv05_w1_t3(VOID);

/*
    weapon step 4: reloads with motion 13, then goes back to step 1. Weapon 7 has
    an effect on frame 10
 */
VOID pl_mv05_w1_t4(VOID);

/*
    weapon step 5: moves the target to the next enemy and turns to it. Goes to
    step 3 when the aim key is let go, or to step 1 once it faces the target.
    With no enemy, goes at once to step 1 past that step's set-up
 */
VOID pl_mv05_w1_t5(VOID);

/*
    weapon routine: runs the Routine_2 step of pl_mv05_w2_tbl, then holds foot 1
    still
 */
VOID pl_mv05_w2(VOID);

/*
    step 0 of pl_mv05_w2_tbl: raises the weapon, as pl_mv05_w1_t0 does
 */
VOID pl_mv05_w2_t0(VOID);

/*
    step 1 of pl_mv05_w2_tbl: holds the weapon level, up or down and turns.
    Goes to step 3 when the aim key is let go, or 2 to fire while Equip_item_ck
    allows it. Otherwise a new fire press with weapon number 18 goes to step 4
    to reload when Tama_reload_ck allows it, else makes a sound; pl_mv05_w_tbl
    does not send weapon 18 to pl_mv05_w2
 */
VOID pl_mv05_w2_t1(VOID);

/*
    step 2 of pl_mv05_w2_tbl: until the fire key is let go, calls the fire
    routine every frame and sets ROOM_PF_FIRE; then plays the ending motion and
    goes to step 1. Letting go of the aim key goes to step 1 at once
 */
VOID pl_mv05_w2_t2(VOID);

/*
    fire routine called every frame: spawns effects on frame counts, and while
    Move_cnt bit 2 is clear uses the equipped item and attacks. With nothing left,
    ends the firing with a sound
 */
VOID pl_w0c_t2_fire(VOID);

/*
    fire routine: does what pl_w0c_t2_fire does, with other effect positions
 */
VOID pl_w13_t2_fire(VOID);

/*
    step 3 of pl_mv05_w2_tbl: lowers the weapon, with motion 6 backwards, and
    leaves the weapon routine at its end
 */
VOID pl_mv05_w2_t3(VOID);

/*
    step 4 of pl_mv05_w2_tbl: reloads with motion 15, then goes back to step 1
 */
VOID pl_mv05_w2_t4(VOID);

/*
    weapon routine: runs the Routine_2 step of pl_mv05_w0_tbl. At the start, with
    Be_flg 0x4000 clear, begins with step 4
 */
VOID pl_mv05_w0(VOID);

/*
    step 0 of pl_mv05_w0_tbl: raises the weapon, turning to the target when
    Em_ck finds a living one within 5000
 */
VOID pl_mv05_w0_t0(VOID);

/*
    step 1 of pl_mv05_w0_tbl: holds the weapon level, up or down and turns.
    Goes to step 3 when the aim key is let go, or 2 to attack
 */
VOID pl_mv05_w0_t1(VOID);

/*
    step 2 of pl_mv05_w0_tbl: the attack. On frames 6-11 it attacks from the
    position of the weapon-hand part
 */
VOID pl_mv05_w0_t2(VOID);

/*
    empty
 */
VOID pl_mv05_w0_nop(VOID);

/*
    step 3 of pl_mv05_w0_tbl: lowers the weapon, with motion 6 backwards, and
    leaves the weapon routine at its end
 */
VOID pl_mv05_w0_t3(VOID);

/*
    step 4 of pl_mv05_w0_tbl: plays motion 13, turning to the target when Em_ck
    finds a living one within 2000. On the flagged frame it gives part 11 the
    pPl_wp_*_bak model, sets Be_flg 0x4000 (pl_mv05_w0 then no longer starts
    here) and clears the Be_flg of part 15. Goes to step 1 at the end
 */
VOID pl_mv05_w0_t4(VOID);

/*
    pad routine 8 (pushing): in step 5, when Key bit 0x10 is not held or
    STAT_PUSH_OBJ is clear, goes to step 6, which ends the push motion
 */
VOID pl_mv0a_pad(VOID);

/*
    move routine 8 (pushing): turns until the heading is less than 0x20 above a
    multiple of 0x400, plays the start, push and end motions, then returns to
    normal control
 */
VOID pl_mv0a(VOID);

/*
    empty pad routine 14
 */
VOID pl_mv_nop0e_pad(VOID);

/*
    empty move routine 14
 */
VOID pl_mv_nop0e(VOID);

/*
    empty pad routine 15
 */
VOID pl_mv_nop0f_pad(VOID);

/*
    empty move routine 15
 */
VOID pl_mv_nop0f(VOID);

/*
    player routine 2: runs the damage routine of Routine_1 (Pl_dm); on the
    first step it also sets the ground height
 */
VOID Pl_damage(VOID);

/*
    damage routine: plays motion 10 with a sound, then returns to normal control
 */
VOID pl_dm00(VOID);

/*
    damage routine: does what pl_dm00 does
 */
VOID pl_dm00_1(VOID);

/*
    damage routine: knocks the player back with motion 8, slowing down
 */
VOID pl_dm01(VOID);

/*
    damage routine: knocks the player forward with motion 9, slowing down
 */
VOID pl_dm01_1(VOID);

/*
    damage routine: throws the player back with motion 13. When the floor check
    sets its flag, goes on with motions 15, 16 and 11 (backwards), clears
    Damage_flg, STAT_BG_HOLD and STAT_PL_BUSY and returns to normal control.
    Otherwise plays motion 14 while the speed falls toward 0 and returns to
    normal control without clearing STAT_PL_BUSY
 */
VOID pl_dm02(VOID);

/*
    damage routine: pushes the player forward for the first frames, with no speed
    once the floor check sets its flag, then plays the getting-up motions and
    returns to normal control
 */
VOID pl_dm03(VOID);

/*
    player routine 3: on the first step sets the ground height, then runs
    pl_die00
 */
VOID Pl_die(VOID);

/*
    plays motion 7 with a sound, holding foot 1 still, then goes to player
    routine 7
 */
VOID pl_die00(VOID);

/*
    player routine 5: calls the player-damage routine of the enemy at pEnemy_ptr
 */
VOID Pl_Em_damage(VOID);

/*
    player routine 6: calls the player-death routine of the enemy at pEnemy_ptr
 */
VOID Pl_Em_die(VOID);

/*
    player routine 7: in Routine_1 state 0, sets the shadow's colour and unk09E
    to 120, enlarges the shadow and counts unk09E down; state 1 does the last
    two, and goes to state 2 when the count was 0. Nothing here moves the state
    from 0 to 1, so state 0 repeats unless Routine_1 is changed elsewhere. A
    call that starts in state 1 writes through an unset shadow pointer
 */
VOID Pl_dead(VOID);

/*
    composes foot Foot_no (0 or 1) of G.pEm for its new pose and compares it
    with where the foot was drawn. Mode 0 moves the work back so that the foot
    stays in place; otherwise Spd_x gets the horizontal distance the foot moved
 */
VOID Foot_set_pl(ULONG Mode, ULONG Foot_no);

#ifdef _PLAYER_C_

/*
    sets the player's motion and sequence data, model, texture page and CLUT
    from the file at pPld, whose offset table is at offset top; also leaves
    Tpage and Clut in G.Ctpage and G.Cclut
 */
static inline VOID Pl_model_load(UCHAR* pPld, INT top, UCHAR Tpage, UCHAR Clut);

#endif      // _PLAYER_C_

#endif      // PLAYER_H
