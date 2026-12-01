/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM_SUB.H
 */

#ifndef EM_SUB_H
#define EM_SUB_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "JOINT.H"
#include "OBA.H"

// floor shadow work: the Kage member of the player and enemy works
struct tagKAGE_WORK
{
    // unknown, no read found. The player's routines store 0 in it. Some enemy routines (em10,
    // em20, em25, em2B) store a value such as 1140 while changing floor or surface, and 0 later
    USHORT unk00;
    UCHAR unk02[2];             // unknown
    // unk04 and unk06: unknown, MulKage does not read them. em25, em27, em29 and em2B store a
    // size in unk04 and that size + 100 in unk06 before placing the shadow (em25 and em2B can
    // store 0 in both)
    SHORT unk04;                // see above
    SHORT unk06;                // see above
    SHORT Off_x;                // offset of the shadow from the work, x
    SHORT Off_z;                // offset of the shadow from the work, z
    SHORT Half_x;               // half size, x
    SHORT Half_z;               // half size, z
    POLY_FT4 Prim[2];           // the quad, per display buffer
};

/*
    player and enemy work. The player (G.Player, PLAYER.H) has only the members
    up to Free[1]; PLAYER_WORK has its own members in those eight bytes. G.pEm
    points at the current one. Routine_0 to Routine_3 are often written as one
    word or halfword
 */
struct tagENEMY_WORK
{
    // bits of an enemy (the player also uses bits 10 and 14 for its own purposes, PLAYER.H):
    //   0x1         slot in use
    //   0x2         Oba_ck_hit does not test it against another work
    //   0x4         Oba_ck_hit does not test it as the work to be pushed
    //   0x8         Sca_ck_hit does no room collision for it
    //   0x10        the last Sca_ck_hit called a collision shape handler
    //   0x20        the last Sca_ck_hit found, at its point, an entry with Type bit 7 that its
    //               Attr did not select
    //   0x40        Oma_ck_oba and Oma_pull (room objects) skip it
    //   0x800       the model is drawn scaled by Size
    //   0x1000      Oba_ck_hit leaves a pair alone when both works have it
    //   0x2000      uses the second set of enemy sounds (Snd_se_enem)
    //   0x8000      waiting: placed at the enemy limit, not yet in use (Sce_em_wait_set)
    //   0x20000000, 0x40000000, 0x80000000: a weapon aimed down, level or up can hit it. In the
    //               player's work Weapon_at_ck puts the player's aim there (PL_STAT_AIM_*)
    ULONG Be_flg;               // the bits above
    // routine numbers, each level selecting within the one above. In the enemy and character
    // routines Routine_0 is usually 0 set-up, 1 normal, 2 damage, 3 death, 4 scripted
    UCHAR Routine_0;            // routine number, top level
    UCHAR Routine_1;            // routine number, second level
    UCHAR Routine_2;            // routine number, third level
    UCHAR Routine_3;            // routine number, fourth level
    UCHAR Id;                   // enemy or character type id
    UCHAR Type;                 // sub type and flags of the type's routines
    // Ob_model[] number of the room object whose hit area it overlapped (Oma_ck_oba), 0xFF none.
    // Sce_work_clr_at sets it and At_sce_no to 0xFF as one halfword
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
    SHORT Cdir_y;               // heading, 0x1000 = one turn (Direction_ck); also read unsigned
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
    KAN_HEAD* pKan_t_ptr;       // main motion data
    SHORT Water;                // water surface height under the work, 0 = none; cleared after the
                                // work's routine
    UCHAR unk08A[2];            // unknown
    SHORT Spd_x;                // movement speed along the heading
    UCHAR unk08E;               // cleared by Sce_em_set
    UCHAR Hokan_flg;            // frames of motion easing ("hokan") left; Joint_move counts it down
    UCHAR Sca_info;             // from the last entry Sca_ck_hit or Sca_ck_type matched: bits 4-7
                                // the direction toward it (Sca_get_side_dir >> 4), bit 3 set, bits
                                // 0-1 its Type bits 0-1; Sca_ck_hit first clears bits 0-3
    // route search (Root_ck): bits 0-6 count down to the next search, bit 7 turns searching off
    UCHAR Root_ck_cnt;          // route search countdown and switch
    UCHAR unk092;               // cleared when the work is set up
    // flags. DAMAGE_FLG_BUSY is set while the work reacts to a hit and during climbs and drops;
    // while it is set a hit gives no new damage or reaction. For enemies, Weapon_at_ck and Blast_ck
    // set DAMAGE_FLG_REHIT on a hit while busy, skip one with BUSY and REHIT both set and set
    // DAMAGE_FLG_BEHIND. Weapon_at_ck also sets DAMAGE_FLG_HEAVY for weapon 7, and for weapon 8
    // within 3000; when such a hit damages an Id below 0x20, it sets Life to -1
    UCHAR Damage_flg;
    UCHAR Move_no;              // motion number
    UCHAR Move_cnt;             // motion frame counter
    UCHAR unk096;               // only ever cleared (some enemy routines and Pl_sce06)
    // how Emd_load lays out the model data (from the placement record; Sce_em_set can clear it):
    // 1 puts the model over the file's sub motion data, 2 takes the player's main motion data
    UCHAR Model_type;           // model data layout
    USHORT Status_flg;          // status flags (script member 0x11)
    SHORT Life;                 // health; an enemy below 0 counts as dead
    SHORT Timer0;               // timer of the running routine
    UCHAR unk09E;               // routine's counter, flag or saved result; Plc_neck's yaw step
    UCHAR unk09F;               // routine's counter, flag or saved result; Plc_neck's pitch step
    SHORT Base_pos_x;           // base position x of the null point motion (Set_base_pos)
    SHORT Base_pos_z;           // base position z of the null point motion
    UCHAR unk0A4[0x0C];         // unknown
    KAGE_WORK Kage;             // floor shadow
    UCHAR unk110[0x50];         // unknown
    SHORT Neck_point_x;         // neck target x; the count of the turn-away modes
    SHORT Neck_point_y;         // target y; the fixed yaw; the turn-away modes' wanted angle
    SHORT Neck_point_z;         // target z; the fixed pitch; 1 once a turn-away mode started
    SHORT Size;                 // model scale, used when Be_flg bit 11 is set
    ULONG* pNow_seq;            // sequence word of the current motion frame
    ULONG* pSeq_t_ptr;          // sequence data
    KAN_HEAD* pSub0_kan_t_ptr;  // first sub motion data
    ULONG* pSub0_seq_t_ptr;     // its sequence data
    KAN_HEAD* pSub1_kan_t_ptr;  // second sub motion data
    ULONG* pSub1_seq_t_ptr;     // its sequence data
    KAN_HEAD* pRoom_kan_t_ptr;  // room motion data
    ULONG* pRoom_seq_t_ptr;     // its sequence data
    PARTS_W* pSin_parts_ptr;    // the body parts
    ULONG unk18C[7];            // unknown; Sce_em_wait_set copies the seven words
    ENEMY_WORK* pEnemy_ptr;     // linked work: target, look-at of the neck or holder of the player
    ENEMY_WORK* pAt_hit_em;     // enemy that last pushed this work (AT_HIT_FLG_EM)
    ULONG* pSa_dat;             // morph data
    SCA_DATA* pSca_hit_data;    // collision entry hit, 0 = none
    UCHAR Neck_flg;             // neck turn flags
    UCHAR Neck_no;              // body part that is the neck
    SHORT Ground;               // floor height under the work
    SHORT Dest_x;               // point to walk to, x (scripts, Root_ck, Sight_ck_pl)
    SHORT Dest_z;               // point to walk to, z
    // fall state: bit 15 falling, bits 13-14 floors dropped less one, bits 0-12 time
    USHORT Down_cnt;
    UCHAR At_hit_flg;           // AT_HIT_FLG_* bits: who has pushed the work
    UCHAR Set_flg_no;           // room flag set when a script walk or turn arrives
    USHORT Sce_flg;             // script flags (script member 0x10)
    // flag number from the placement record (0xFF none): the enemy's bit in Enemy_flg or
    // Enemy_flg2, set by enemy death routines, and its index into G.SaveData.Shitai
    UCHAR Em_set_flg;           // flag number
    UCHAR unk1C7;               // unknown
    SHORT Sce_free0;            // free word of the script routines
    SHORT Sce_free1;            // free word of the script routines
    UCHAR unk1CC[4];            // unknown
    // work of the routines of the work's type, laid out by each type (SPL_FREE in SPL_AUTO.H).
    // the player's work ends after Free[1]
    ULONG Free[8];
    // Sight_ck_pl: call counter in bits 0-4, which is also the area Sight_ck_dir checks; bit 5 is
    // set when one of the checks of the cycle did not see the player
    UCHAR Sight_ck_cnt;
    UCHAR unk1F1[3];            // unknown
};

// the colour and code word of a shadow quad (red in the low byte, then green, blue and the GPU
// code), and the colour a shadow turns into as a pool of blood. The quad is subtracted from the
// picture behind it, so this colour, which takes little red away, leaves a red stain
#define KAGE_RGB(prim)      (*(ULONG*)&(prim).r0)
#define KAGE_BLOOD_RGB      0x00FFFF38

// nonzero when lo <= v <= hi (lo <= hi)
#define IN_RANGE(v, lo, hi)    ((UINT)((v) - (lo)) <= (hi) - (lo))

// Neck_flg bits. Rot_neck (PL_WEP) acts on all of them, Rot_neck_em only on NECK_FLG_DISABLE
// and NECK_FLG_LOCK_BODY_YAW
#define NECK_FLG_DISABLE         (1UL << 0)  // the neck is not turned
#define NECK_FLG_LOCK_BODY_YAW   (1UL << 1)  // the yaw follows the body, not the target
#define NECK_FLG_CUSTOM_TARGET   (1UL << 2)  // look at the point Neck_point_x, y, z
#define NECK_FLG_FIXED_ANGLE     (1UL << 3)  // take the angles from Neck_point_y and z
#define NECK_FLG_FREEZE_PITCH    (1UL << 4)  // the wanted rotation about Z is 0
#define NECK_FLG_PITCH_TURN_AWAY (1UL << 5)  // swings about Z, counted in Neck_point_x
#define NECK_FLG_YAW_TURN_AWAY   (1UL << 6)  // swings about Y, counted in Neck_point_x
#define NECK_FLG_SCE_SPEED       (1UL << 7)  // turn steps from unk09E and unk09F

// At_hit_flg bits
#define AT_HIT_FLG_PL   (1UL << 0)  // pushed by the player
#define AT_HIT_FLG_EM   (1UL << 1)  // pushed by an enemy (pAt_hit_em)

// Damage_flg bits
#define DAMAGE_FLG_BUSY     (1UL << 0)  // a further hit gives no new damage or reaction
#define DAMAGE_FLG_REHIT    (1UL << 1)  // hit again while busy
#define DAMAGE_FLG_HEAVY    (1UL << 6)  // hit by weapon 7, or by weapon 8 within 3000
#define DAMAGE_FLG_BEHIND   (1UL << 7)  // hit from behind

// Sce_flg bits of the scripted routines. PL_SCE.H names the two named here PLC_END_LOOP and
// PLC_TWICE for the player. Besides them:
//   0x1, 0x2    hold foot 0, foot 1 in place (Foot_set_pl)
//   0x10        run the scripted routine on every other call (Spl_Scenario, Pl_Scenario)
//   0x20        toggled by every such call; with 0x10, the routine runs while it is clear
//   0x40        a motion playing routine (Spl_sce00 to 03) starts without easing
//   0x80        a motion playing routine plays the motion backwards
#define SCE_FLG_HOLD_STEP   (1UL << 2)  // at the end of the routine start its looping form
#define SCE_FLG_DUAL_MOVE   (1UL << 3)  // the motion routines advance the motion a second time

/*
    returns the heading from the first x/z point to the second, 0-0xFFF
    (0x1000 = one turn). 0 points along +x, 0x400 along -z, 0x800 along -x and
    0xC00 along +z, as Cdir_y does. Two equal points give 0x400
    declared without a parameter list outside EM_SUB.C: those callers pass their
    arguments unconverted
 */
#ifdef EM_SUB_C
INT Direction_ck(SHORT Hontai_x, SHORT Hontai_z, SHORT Target_x, SHORT Target_z);
#else
INT Direction_ck();
#endif

/*
    returns 1 when pT faces within a quarter turn of the way G.pEm faces, else
    0. When G.pEm faces pT, 1 means that pT has its back to G.pEm
 */
INT Cdir_ck(ENEMY_WORK* pT);

/*
    returns 1 when pEm's heading is within a quarter turn of the direction from
    x/z to pEm, else 0. 1 means the point x/z is behind pEm
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifndef EM_SUB_C
INT Cdir_ck2();
#else
INT Cdir_ck2(ENEMY_WORK* pEm, SHORT x, SHORT z);
#endif

/*
    reach test: returns the x/z distance from G.pEm to pPos. Bit 31 is also set
    (the result is then negative) when the distance is at most Len and pPos lies
    within Add_dir of the heading (from -Add_dir up to, not including, Add_dir)
 */
LONG Goto00_len_ck(SHORT Len, INT Add_dir, VECTOR* pPos);

/*
    turns G.pEm toward pPos by Add_dir, ending exactly on its direction when
    that is within Add_dir. A negative Add_dir turns by -Add_dir toward the
    opposite direction, so that G.pEm ends up facing away from pPos
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifdef EM_SUB_C
VOID Goto00(VECTOR* pPos, SHORT Add_dir);
#else
VOID Goto00();
#endif

/*
    returns the step to add to G.pEm's heading to turn toward pPos, without
    turning it: 0 when pPos is within Turn of the heading (from -Turn up to, not
    including, Turn), else Turn or -Turn, whichever is the shorter way. With a
    negative Turn it never returns 0, and when pPos is more than -Turn off both
    the heading and its opposite, the step turns away from pPos
 */
INT Goto00_ck(VECTOR* pPos, INT Turn);

/*
    does what Goto00_ck does, toward the heading Dir
 */
INT Goto01_ck(INT Dir, INT Turn);

/*
    does what Goto00 does, with the target given as x and z
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifndef EM_SUB_C
VOID Goto00_xz();
#else
VOID Goto00_xz(SHORT x, SHORT z, SHORT Add_dir);
#endif

/*
    does what Goto00_ck does, with the target given as x and z
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifndef EM_SUB_C
INT Goto00_xz_ck();
#else
INT Goto00_xz_ck(SHORT x, SHORT z, SHORT Add_dir);
#endif

/*
    prepares a motion that moves a work along the motion's null point (a point
    stored in every frame record, JOINT.H): the base position is where the null
    point's origin has to lie for the current frame's null point, turned by
    G.pEm's heading, to fall on G.pEm. Computes it in x and z from G.pEm and its
    pKan_t_ptr / pSeq_t_ptr, stores it in G.pEm and copies it to pEm, so that two
    works can move from the same base
 */
VOID Set_base_pos(ENEMY_WORK* pEm);

/*
    moves pEm along the null point: sets its x and z to its base position plus
    the null point turned by its heading. The null point is read from Kan and
    Seq at the motion number and frame of G.pEm
 */
VOID Null_pos_set(ENEMY_WORK* pEm, UCHAR* Kan, ULONG* Seq);

/*
    stores x and z of the null point of G.pEm's current motion frame (Move_no,
    Move_cnt) of the skeleton data Kan and sequence data Seq in pSv; vy is not
    set. For a frame between keys, takes the next key frame's. The pEm argument
    is not used
 */
VOID get_null_pos(ENEMY_WORK* pEm, UCHAR* Kan, ULONG* Seq, SVECTOR* pSv);

/*
    advances the random generator, whose state is the low 16 bits of G.Random,
    and returns a random number from 0 to 255
 */
INT Rnd(VOID);

/*
    sets up a shadow work: its offset and half size, and its two primitives, a
    textured quad that is subtracted from the picture behind it, with the colour
    word Color. Where the shadow picture and its CLUT lie in VRAM is computed
    from G.Player.Tpage and Clut, for every work
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifdef EM_SUB_C
VOID Kage_work_set(SHORT Off_x, SHORT Off_z, SHORT Half_x, SHORT Half_z, KAGE_WORK* pK, ULONG Color);
#else
VOID Kage_work_set();
#endif

/*
    draws the shadow pK under G.pEm: a quad flat at height Ground, turned to
    G.pEm's heading. Only when G.pEm's x/z is inside the region of the cut being
    drawn (G.Cccut) is the quad projected and linked into the ordering table
 */
VOID MulKage(KAGE_WORK* pK, INT Ground);

/*
    plays the sounds of G.pEm's current motion frame: for each set bit 22 + n of
    the frame word (pNow_seq), enemy sound n (Snd_se_enem)
 */
VOID Em_seq_sound(VOID);

/*
    hands the room's own motion data out to the player (bit 0 of a record's
    mask) and to enemy slots (the higher bits). The slot counter is not reset
    between records: a record's mask bits continue from the slot where the
    previous record's bits ended. The record count is not checked for 0
 */
VOID Rbj_set(VOID);

/*
    per frame, makes G.pEm look at the player: turns its neck part toward the
    player's neck part by at most the part's turn step per call, within its
    largest turns, and builds the part's matrix. With NECK_FLG_LOCK_BODY_YAW set
    the wanted yaw is the motion's own, so the added yaw returns to 0 (while
    that yaw is within the largest turn), and the pitch (about z) turns level.
    Does nothing when NECK_FLG_DISABLE is set
 */
VOID Rot_neck_em(VOID);

/*
    returns how many of the first G.Enemy_num enemy slots have this Id and a
    Life that is not negative; Be_flg is not tested
    declared as an INT function without a parameter list outside EM_SUB.C: those
    callers use the result unmasked
 */
#ifdef EM_SUB_C
UCHAR Em_id_count(UCHAR Id);
#else
INT Em_id_count();
#endif

/*
    returns the index of the first enemy slot in use. No value is returned when
    no slot is in use. Not called
 */
UCHAR Em_first_no(VOID);

#endif      // EM_SUB_H
