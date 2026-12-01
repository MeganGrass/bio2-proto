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

// The player's work, G.Player. It has the layout of the start of ENEMY_WORK, up to Free[1]
// (PLAYER_WORK has its own members in those eight bytes), and functions shared with the enemies
// take it cast to ENEMY_WORK*. Routine_0 to Routine_3 form the player's state machine and are
// often written as one word or halfword
struct tagPLAYER_WORK
{
    // bit 0: slot in use. 0x400: Player_move places no shadow. 0x4000: pl_mv05_w0 has put the
    // weapon into the hand. Bits 29-31: the aim, for Weapon_at_ck (PL_STAT_AIM_*). For other
    // bits that shared routines and enemies use, see ENEMY_WORK.Be_flg (EM_SUB.H)
    ULONG Be_flg;
    UCHAR Routine_0;            // index into Pl_routine_0
    // by Routine_0: the pad and move routine (Pl_mv_pad, Pl_mv), the damage routine (Pl_dm), the
    // script routine (Plc_rtn_tbl), the routine of the enemy's code or the state of Pl_dead
    UCHAR Routine_1;
    UCHAR Routine_2;            // step of the routine
    UCHAR Routine_3;            // step inside Routine_2
    // player id (Pld_no, Subpl tables). The title screen gives 0 for Leon and 4 for Elza. Most
    // code that tells the two apart tests bit 2; Status_init tests Id < 4, and the memory card
    // screen tests bit 0 or bits 0-1 of the saved copy (SAVE_DATA.Pl_id), clear for both
    UCHAR Id;
    UCHAR Type;                 // weapon number (pl_mv05_w_tbl, Plw_no); with 0 the keys cannot aim
    // Ob_model[] number of the room object touched (Oma_ck_oba), 0xFF none; Sce_work_clr_at sets
    // it and At_sce_no to 0xFF as one halfword
    UCHAR At_obj_no;            // room object touched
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
    UCHAR unk096;               // only ever cleared (Pl_sce06 and some enemy routines)
    UCHAR Model_type;           // an enemy's selects how Emd_load places its data; not for the player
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
    // the body parts: 4 and 7 the feet, 8 the neck, 11 the weapon hand, 17-20 the hair chain
    // that Player_move swings when Id bit 2 is set
    PARTS_W* pSin_parts_ptr;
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

// G.Player.Status_flg bits. Weapon_at_ck clears bits 29-31 of the player's Be_flg and ORs the
// whole halfword into bits 16-31, which puts the aim bits at Be_flg bits 29-31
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
extern AT_SIZE* Pl_at_size;             // pointer to it, given to the player's work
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
extern VOID (*pl_mv05_w_tbl[])(VOID);   // weapon routines, by Type
extern ULONG Pl_unused_data1[];         // unused
extern UCHAR Pl_weapon_data[][5];       // by Type - 1: turn rate raising, turn rate holding,
                                        // frame after which firing can be left, and the foot held
                                        // still with player Id bit 2 clear and set
extern VOID (*pl_mv05_w1_tbl[])(VOID);  // weapon steps 0-2, by Routine_2; 3-5 are Pl_fire_rtn[0] to [2]
extern VOID (*Pl_fire_rtn[])(VOID);     // fire routines by Type; [0] to [2] are weapon steps 3 to 5
extern VOID (*pl_mv05_w2_tbl[])(VOID);  // weapon steps of pl_mv05_w2, by Routine_2
extern VOID (*pl_mv05_w0_tbl[])(VOID);  // weapon steps of pl_mv05_w0, by Routine_2
extern ULONG Pl_unused_data2[];         // unused
extern VOID (*Pl_dm[])(VOID);           // damage routines, by G.Player.Routine_1
extern AT_POS Pl_atari_ofs_adj;         // the player's turned hit offset

// prototypes

/*
    brings the player into the game: reads the player file of G.Player.Id, sets
    up its textures, model and parts, keeps part 11's model from that file in
    the gpPl_*_ptr pointers, gives the starting weapon, loads the core and
    weapon sound banks and sets the start values (Life 100, no status bits,
    Routine_0 0 so that Pl_init runs next). Also seeds G.Random with 0x1C3
 */
VOID Player_set(VOID);

/*
    sets the player's textures, model and parts again from the file already in
    memory; clears Routine_0 to Routine_3 and sets the model colour, the
    gpPl_*_ptr pointers and the VRAM copies again. Nothing calls it. The first
    setting up puts the part work over the file's TIM data, which this reads
    again
 */
VOID Pl_model_reset(VOID);

/*
    player routine 0: goes on to normal control, resets routine values, sets the
    neck's turn limits, the shadow and the extra body parts of the player Id,
    poses the model and sets a first target
 */
VOID Pl_init(VOID);

/*
    per-frame move of the player, with G.pEm set to the player's work: keeps the
    health in the save data. Unless STOP_PLAYER_MOVE is set, clears
    ROOM_PF_FIRE, runs the Routine_0 routine, pushes the player out of the
    enemies, looks for an object under the player, does the object step check
    (Oma_pl_step_ck, which can set Routine_1), when not on an object turns the
    hit offset and collides with the room, turns the neck, swings the hair parts
    when Id bit 2 is set and clears Water. Stopped or not, places the shadow
    unless Be_flg 0x400 is set
 */
VOID Player_move(VOID);

/*
    player routine 1 (normal control): keeps the neck straight, except that
    outside the weapon routine (Routine_1 7) it looks at the target when
    Em_ck(4000) finds one. While any of Status_flg bits 0-2 is set, takes 2 Life
    periodically, more often with bit 2; without bit 2, when that leaves Life
    below 0, sets it to 1. Then runs the pad and then the move routine of
    Routine_1
 */
VOID Pl_move(VOID);

/*
    pad routine 0 (standing): picks the next Routine_1 from the keys. With no
    direction key held, the inspect key first tries a climb or drop
    (Oma_pl_updown_ck), then the manual AOTs; the aim key readies a weapon
 */
VOID pl_mv00_pad(VOID);

/*
    move routine 0 (standing): plays a cycle of idle motions, two of which go on
    for a random time. With Life below 50, step 4 goes on to repeat motion 0x16,
    or 0x17 below 30, instead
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
    weapon in the player's Type
 */
VOID pl_mv05(VOID);

/*
    weapon routine of the weapons fired one shot at a time: runs the Routine_2
    step of pl_mv05_w1_tbl (0 raise, 1 aim, 2 fire, 3 lower, 4 reload, 5 next
    target), then holds the foot that Pl_weapon_data names still. Steps 3-5 run
    past that table into Pl_fire_rtn[0] to [2]
 */
VOID pl_mv05_w1(VOID);

/*
    weapon step 0: picks a target with Em_ck, raises the weapon and turns to the
    target when it is a living enemy within 30000. Before the raising motion
    ends, KEY_AIM_DOWN (from motion frame 7) or KEY_AIM_UP (from frame 8) goes
    on early to aiming down or up
 */
VOID pl_mv05_w1_t0(VOID);

/*
    weapon step 1: holds the weapon level, up or down and turns. A change of aim
    only restarts the step, and letting go of the aim key goes to step 3.
    Otherwise a new press of L1 on pad 1 goes to step 5. The fire key goes to
    step 2 while the equipped item has a count left (Equip_item_ck); without
    one, a new press goes to step 4 to reload (weapon numbers below 9, when
    Tama_reload_ck finds the ammunition) or else only makes a sound
 */
VOID pl_mv05_w1_t1(VOID);

/*
    weapon step 2: fires, running the weapon's fire routine on the first frame
    and setting ROOM_PF_FIRE. Weapon 8 attacks again on frames 3, 5 and 7, and
    weapon 9 has an effect on a later frame that depends on the aim. Goes to
    step 1 at the end of the motion, or to step 3 when the aim key is let go
    after the weapon's frame in Pl_weapon_data
 */
VOID pl_mv05_w1_t2(VOID);

/*
    fire routine of weapons 3 and 4: three effects at the weapon-hand part, the
    attack, and one use of the equipped item
 */
VOID pl_w03_t2_fire(VOID);

/*
    fire routine of weapons 5 and 6: does what pl_w03_t2_fire does, with other
    effect types and three uses of the equipped item
 */
VOID pl_w05_t2_fire(VOID);

/*
    fire routine of weapon 7: two effects, the attack and one use of the
    equipped item
 */
VOID pl_w07_t2_fire(VOID);

/*
    fire routine of weapon 8: three effects, the attack and one use of the
    equipped item
 */
VOID pl_w08_t2_fire(VOID);

/*
    fire routine of weapon 9: only uses the equipped item once, with no attack
 */
VOID pl_w09_t2_fire(VOID);

/*
    fire routine of weapon 10: does what pl_w09_t2_fire does
 */
VOID pl_w0a_t2_fire(VOID);

/*
    fire routine of weapon 11: does what pl_w09_t2_fire does
 */
VOID pl_w0b_t2_fire(VOID);

/*
    fire routine of weapon 13: three effects, the attack and one use of the
    equipped item
 */
VOID pl_w0d_t2_fire(VOID);

/*
    weapon step 3: clears the aim bits and lowers the weapon, with motion 6
    backwards; leaves the weapon routine at its end
 */
VOID pl_mv05_w1_t3(VOID);

/*
    weapon step 4: reloads with motion 13, taking the aim to level; at its end
    moves the ammunition (Tama_reload), makes a sound and goes back to step 1.
    Weapon 7 has an effect on frame 10
 */
VOID pl_mv05_w1_t4(VOID);

/*
    weapon step 5: moves the target to the next enemy and turns to it. Goes to
    step 3 when the aim key is let go, or to step 1 once it faces the target.
    With no enemy, goes at once to step 1 past that step's set-up
 */
VOID pl_mv05_w1_t5(VOID);

/*
    weapon routine of the weapons that fire while the key is held: runs the
    Routine_2 step of pl_mv05_w2_tbl, then holds foot 1 still
 */
VOID pl_mv05_w2(VOID);

/*
    step 0 of pl_mv05_w2_tbl: raises the weapon, as pl_mv05_w1_t0 does but with
    fixed turn rates (0xC0 a frame to the target, 0x18 with the keys), and
    leaving early for the other aims one frame later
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
    step 2 of pl_mv05_w2_tbl: while the fire key is held, calls the fire routine
    every frame and sets ROOM_PF_FIRE, starting the firing motion again when the
    aim changes. When the key is let go or the fire routine ends the firing,
    plays the ending motion and goes to step 1. Letting go of the aim key while
    firing goes to step 1 at once
 */
VOID pl_mv05_w2_t2(VOID);

/*
    fire routine of weapon 12, called every frame: spawns effects on frame
    counts, and while Move_cnt bit 2 is clear uses the equipped item and
    attacks. With nothing left, ends the firing with a sound
 */
VOID pl_w0c_t2_fire(VOID);

/*
    fire routine of weapon 19: does what pl_w0c_t2_fire does, with other effect
    positions
 */
VOID pl_w13_t2_fire(VOID);

/*
    step 3 of pl_mv05_w2_tbl: lowers the weapon, with motion 6 backwards, and
    leaves the weapon routine at its end. Unlike pl_mv05_w1_t3, leaves the aim
    bits set
 */
VOID pl_mv05_w2_t3(VOID);

/*
    step 4 of pl_mv05_w2_tbl: reloads with motion 15, taking the aim to level;
    at its end calls Tama_reload, makes a sound and goes back to step 1
 */
VOID pl_mv05_w2_t4(VOID);

/*
    weapon routine of weapons 1 and 2, which attack from the weapon hand: runs
    the Routine_2 step of pl_mv05_w0_tbl. At the start, with Be_flg 0x4000
    clear, begins with step 4, which puts the weapon into the hand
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
    position of the weapon-hand part; goes to step 1 at the end of the motion
 */
VOID pl_mv05_w0_t2(VOID);

/*
    empty; nothing refers to it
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
    pad routine 8 (pushing): in step 5, when up (Key bit 0x10) is let go or
    STAT_PUSH_OBJ is clear, goes to step 6, which ends the push motion
 */
VOID pl_mv0a_pad(VOID);

/*
    move routine 8 (pushing): turns until the heading is less than 0x20 above a
    multiple of 0x400 (a quarter turn), plays the start, push and end motions,
    then returns to standing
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
    first step it first sets the ground height from the floor number and clears
    Kage.unk00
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
    damage routine: knocks the player back with motion 8, slowing from a speed
    of 200 by 50 a frame
 */
VOID pl_dm01(VOID);

/*
    damage routine: knocks the player forward with motion 9, slowing as
    pl_dm01 does
 */
VOID pl_dm01_1(VOID);

/*
    damage routine: throws the player back with motion 13. When Floor_high_ck
    sets its flag on the way, goes on with motions 15, 16 and 11 (backwards),
    clears Damage_flg, STAT_BG_HOLD and STAT_PL_BUSY and returns to normal
    control. Otherwise plays motion 14 while the speed falls toward 0, then
    clears Damage_flg and returns to normal control without clearing
    STAT_PL_BUSY
 */
VOID pl_dm02(VOID);

/*
    damage routine: with motion 12, pushes the player forward while Move_cnt is
    below 15, zeroing the speed on each of those frames on which Floor_high_ck
    sets its flag; then plays motion 16 and motion 11 backwards and returns to
    normal control
 */
VOID pl_dm03(VOID);

/*
    player routine 3: on the first step sets the ground height and clears
    Kage.unk00; runs pl_die00
 */
VOID Pl_die(VOID);

/*
    plays the death: motion 7 with a sound, holding foot 1 still, then a
    footstep sound and player routine 7
 */
VOID pl_die00(VOID);

/*
    player routine 5, a hit or hold that the enemy's code animates: calls the
    player-damage routine of the enemy at pEnemy_ptr. On the first step also
    does what Pl_damage does then
 */
VOID Pl_Em_damage(VOID);

/*
    player routine 6, a death that the enemy's code animates: calls the
    player-death routine of the enemy at pEnemy_ptr, with the same first step
    as Pl_Em_damage
 */
VOID Pl_Em_die(VOID);

/*
    player routine 7, dead: turns the floor shadow into a spreading pool of
    blood. In Routine_1 state 0, sets the shadow's colour and unk09E to 120,
    enlarges the shadow and counts unk09E down; state 1 does the last two, and
    goes to state 2 when the count was 0. Nothing here moves the state from 0 to
    1, so state 0 repeats, and the pool keeps growing, unless Routine_1 is
    changed elsewhere. A call that starts in state 1 writes through an unset
    shadow pointer
 */
VOID Pl_dead(VOID);

/*
    plants or measures foot Foot_no (0 or 1) of G.pEm after a motion step:
    composes the foot's matrix for the new pose and compares it with the foot's
    present world matrix, from before this step. Mode 0 shifts the work in x and
    z so that the foot stays in place; otherwise Spd_x gets the horizontal
    distance the foot moved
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
