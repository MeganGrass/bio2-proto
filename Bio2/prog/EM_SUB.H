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
    // unknown. The player's routines store 0 in it; during climbs em10 stores 1140 and em20 0xC1C,
    // and both store 0 afterwards
    USHORT unk00;
    UCHAR unk02[2];             // unknown
    SHORT unk04;                // unknown; em27 stores a half size here that MulKage does not read
    SHORT unk06;                // unknown; em27 stores unk04 + 100 here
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
    ULONG Be_flg;               // bit 0: slot in use
    UCHAR Routine_0;            // routine number, top level
    UCHAR Routine_1;            // routine number, second level
    UCHAR Routine_2;            // routine number, third level
    UCHAR Routine_3;            // routine number, fourth level
    UCHAR Id;                   // enemy or character type id
    UCHAR Sc_id;                // sub type and flags of the type's routines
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
    KAN_HEAD* pKan_t_ptr;       // motion data
    SHORT Water;                // water surface height under the work, 0 = none; cleared after the
                                // work's routine
    UCHAR unk08A[2];            // unknown
    SHORT Spd_x;                // movement speed along the heading
    UCHAR unk08E;               // cleared by Sce_em_set
    UCHAR Hokan_flg;            // frames of motion easing ("hokan") left; Joint_move counts it down
    UCHAR Sca_info;             // from the last entry Sca_ck_hit or Sca_ck_type matched: bits 4-7
                                // the direction toward it (Sca_get_side_dir >> 4), bit 3 set, bits
                                // 0-1 its Type bits 0-1; Sca_ck_hit first clears bits 0-3
    UCHAR Root_ck_cnt;          // count and flag of the route search
    UCHAR unk092;               // cleared when the work is set up
    // flags. DAMAGE_FLG_BUSY is set while the work reacts to a hit and during climbs and drops;
    // while it is set a hit gives no new damage or reaction. For enemies, Weapon_at_ck and Blast_ck
    // set DAMAGE_FLG_REHIT on a hit while busy, skip one with BUSY and REHIT both set and set
    // DAMAGE_FLG_BEHIND. Weapon_at_ck also sets DAMAGE_FLG_HEAVY for weapon 7, and for weapon 8
    // within 3000; when such a hit damages an Id below 0x20, it sets Life to -1
    UCHAR Damage_flg;
    UCHAR Move_no;              // motion number
    UCHAR Move_cnt;             // motion frame counter
    UCHAR unk096;               // unknown
    UCHAR Model_type;           // second key of Emd_load
    USHORT Status_flg;          // status flags (script member 0x11)
    SHORT Life;                 // health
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
    SHORT Dest_x;               // destination of the script walk, x
    SHORT Dest_z;               // destination of the script walk, z
    // fall state: bit 15 falling, bits 13-14 floors dropped less one, bits 0-12 time
    USHORT Down_cnt;
    UCHAR At_hit_flg;           // AT_HIT_FLG_* bits: who has pushed the work
    UCHAR Set_flg_no;           // room flag set when a script walk or turn arrives
    USHORT Sce_flg;             // script flags (script member 0x10)
    UCHAR Em_set_flg;           // number from the placement record, index into G.SaveData.Shitai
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

// the colour and code word of a shadow quad, and the colour a shadow turns into as a pool of blood
#define KAGE_RGB(prim)      (*(ULONG*)&(prim).r0)
#define KAGE_BLOOD_RGB      0x00FFFF38

// nonzero when lo <= v <= hi
#define IN_RANGE(v, lo, hi)    ((UINT)((v) - (lo)) <= (hi) - (lo))

// Neck_flg bits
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

// Sce_flg bits of the scripted routines
#define SCE_FLG_HOLD_STEP   (1UL << 2)  // at the end of the routine start its looping form
#define SCE_FLG_DUAL_MOVE   (1UL << 3)  // the motion routines advance the motion a second time

/*
    returns the direction from the first x/z point to the second, 0-0xFFF
    declared without a parameter list outside EM_SUB.C: those callers pass their
    arguments unconverted
 */
#ifdef EM_SUB_C
INT Direction_ck(SHORT Hontai_x, SHORT Hontai_z, SHORT Target_x, SHORT Target_z);
#else
INT Direction_ck();
#endif

/*
    returns nonzero when pT faces within a quarter turn of the way G.pEm faces
 */
INT Cdir_ck(ENEMY_WORK* pT);

/*
    returns nonzero when pEm's heading is within a quarter turn of the direction
    from x/z to pEm
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifndef EM_SUB_C
INT Cdir_ck2();
#else
INT Cdir_ck2(ENEMY_WORK* pEm, SHORT x, SHORT z);
#endif

/*
    returns the distance from G.pEm to pPos. When it is within Len and the
    target direction is within Add_dir of the heading, bit 31 is set in the
    result
 */
LONG Goto00_len_ck(SHORT Len, INT Add_dir, VECTOR* pPos);

/*
    turns G.pEm toward pPos by at most Add_dir; a negative Add_dir turns away
    from it
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifdef EM_SUB_C
VOID Goto00(VECTOR* pPos, SHORT Add_dir);
#else
VOID Goto00();
#endif

/*
    returns the turn needed to face pPos: 0 when it is within Turn of the
    heading, else Turn or -Turn
 */
INT Goto00_ck(VECTOR* pPos, INT Turn);

/*
    does what Goto00_ck does, toward a given direction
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
    sets the base position of G.pEm from its position and the current frame's
    null point, and copies it to pEm
 */
VOID Set_base_pos(ENEMY_WORK* pEm);

/*
    sets x and z of pEm to its base position plus the null point turned by its
    heading; the null point is read from Kan and Seq at the motion and frame of
    G.pEm
 */
VOID Null_pos_set(ENEMY_WORK* pEm, UCHAR* Kan, ULONG* Seq);

/*
    reads x and z of the null point of the current frame of G.pEm (the pEm
    argument is not used); for a frame between keys, that of the next key frame
 */
VOID get_null_pos(ENEMY_WORK* pEm, UCHAR* Kan, ULONG* Seq, SVECTOR* pSv);

/*
    advances G.Random and returns a random byte
 */
INT Rnd(VOID);

/*
    sets up a shadow work: both primitives, offset and half size
    declared without a parameter list outside EM_SUB.C, as Direction_ck
 */
#ifdef EM_SUB_C
VOID Kage_work_set(SHORT Off_x, SHORT Off_z, SHORT Half_x, SHORT Half_z, KAGE_WORK* pK, ULONG Color);
#else
VOID Kage_work_set();
#endif

/*
    places the shadow quad under G.pEm at height Ground and, when G.pEm is in
    the region of G.Cccut, links it into the ordering table
 */
VOID MulKage(KAGE_WORK* pK, INT Ground);

/*
    plays the enemy sounds flagged in bits 22-31 of the current sequence word
 */
VOID Em_seq_sound(VOID);

/*
    binds the room's motion data to the player (mask bit 0) and to enemy slots
    (the higher bits of each record's mask). The slot counter runs on from one
    record to the next
 */
VOID Rbj_set(VOID);

/*
    turns the neck part of G.pEm toward the player's neck part, or, when
    NECK_FLG_LOCK_BODY_YAW is set, back to the part's own angle, and builds the
    part's matrix. Does nothing when NECK_FLG_DISABLE is set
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
    no slot is in use
 */
UCHAR Em_first_no(VOID);

#endif      // EM_SUB_H
