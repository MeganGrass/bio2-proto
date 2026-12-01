/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\JOINT.H
 */

#ifndef JOINT_H
#define JOINT_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include "MD_SUB.H"

// PARTS_W.Free of a part with Be_flg 0x80
struct tagPARTS_COLOR_CH_FREE_WORK
{
    ULONG Color1;           // first Model_color_plus colour
    ULONG Color2;           // second colour
};

// PARTS_W.Free of a neck part and of a hair part. Kami_rot05 uses N_rot_y as
// the speed of the swing about Z and N_rot_z as the speed of the swing about X
struct tagPARTS_NECK_FREE_WORK
{
    SHORT N_rot_y;          // turn added about Y
    SHORT N_rot_z;          // turn added about Z
    SHORT Add_dir_y;        // turn per call about Y
    SHORT Add_dir_z;        // turn per call about Z
    SHORT L_rot_y;          // largest turn about Y
    SHORT L_rot_z;          // largest turn about Z
};

// PARTS_W.Free of a blown apart part (Be_flg 8)
struct tagPARTS_BOMB_FREE_WORK
{
    SHORT unk00;            // unknown
    SHORT V0_y;             // speed along y, added to the part's world y by Parts_bomb
    SHORT unk04;            // unknown
    SHORT G;                // added to V0_y by Parts_bomb (gravity; y points down)
    USHORT Cnt0;            // blast frame, advanced by Bomb_Parts_SortGT4
    SHORT unk0A;            // unknown
};

// PARTS_W.Free of a part with height offsets (Be_flg 0x10)
struct tagPARTS_RYU_FREE_WORK
{
    SHORT Gt3_y;            // world y added to the first vertex of each triangle (down is +)
    SHORT Gt4_y;            // world y added to the fourth vertex of each quadrangle
    SCHAR Gt3_gy;           // added to Gt3_y by Ryu_Parts_SortGT3
    SCHAR Gt4_gy;           // added to Gt4_y by Ryu_Parts_SortGT4
    USHORT R_timer;         // countdown of Parts_ryu; it keeps counting after it passes 0
    UCHAR Down_flg;         // nonzero: the part starts to fall when R_timer runs out
    UCHAR unk09[3];         // unknown
};

// one body part (ENEMY_WORK.pSin_parts_ptr[])
struct tagPARTS_W
{
    ULONG Be_flg;           // part flags, listed at ko_joint_trans2
    MD_WORK Model;          // primitive lists
    MATRIX M;               // local matrix; M.t is the position relative to the parent
    // Spd_x to Spd_z: the speed of a falling part. PartsWork_link also stores the part's
    // position in them, and in the first part J_seq keeps the position it applied, from which
    // easing and in-between frames blend
    SHORT Spd_x;            // x
    SHORT Spd_y;            // y
    SHORT Spd_z;            // z
    SHORT unk3E;            // unknown
    MATRIX Workm;           // world matrix
    SVECTOR Cdir;           // current angles, from which the motion code builds M (4096 = one turn)
    ULONG Poly_rgb;         // colour of the part's packets, read by the drawing functions as a CVECTOR
    MATRIX* pSuper;         // parent matrix
    UCHAR unk70[4];         // unknown
    UCHAR Parts_no;         // part number; also indexes the skeleton's child table (SABUN)
    // Timer1, unk76 and unk82 are described as Parts_down uses them. Enemy routines that move
    // or scale a part themselves also use these and Spd_x as their own counters and steps
    SCHAR Timer1;           // gravity: added to Spd_y by Parts_down each frame of a fall
    SCHAR unk76;            // signed step Parts_down adds to unk82 while unk82 is not 0
    UCHAR unk77;            // unknown
    SVECTOR Key_rot;        // angles of the last key frame; SABUN keeps the weight of its
                            // second frame in Key_rot.pad (0x1000 = all)
    USHORT unk80;           // cleared by Sa_dat_set, no other use found
    SHORT unk82;            // while not 0, Parts_down turns the world matrix about z by this angle
    USHORT* pSa_dat_head;   // the part's entry of the morph data (Sa_dat_set), 0 = none
    // the scale used by the part's own Be_flg 0x400 and 0x2000; a child with Be_flg 0x800
    // scales its position by it
    SHORT Size_x;           // x scale, 4096 = 1.0
    SHORT Size_y;           // y scale
    SHORT Size_z;           // z scale
    UCHAR unk8E[2];         // unknown
    PARTS_W* pOya_parts;    // parent part (first part: the owning work; past the skeleton's count: 0)
    union
    {
        PARTS_COLOR_CH_FREE_WORK Color;     // colour change
        PARTS_NECK_FREE_WORK Neck;          // neck and hair parts
        PARTS_BOMB_FREE_WORK Bomb;          // blown apart part
        PARTS_RYU_FREE_WORK Ryu;            // part with height offsets
    } Free;                 // work of the routine that drives the part
    UCHAR unkA0[0x0C];      // unknown
};

// the members of PARTS_W from Model to pSuper, copied as one block when a part is set up
struct tagPARTS_HEAD
{
    MD_WORK Model;          // PARTS_W.Model
    MATRIX M;               // PARTS_W.M
    SHORT Spd[4];           // PARTS_W.Spd_x to unk3E
    MATRIX Workm;           // PARTS_W.Workm
    SVECTOR Cdir;           // PARTS_W.Cdir
    ULONG Poly_rgb;         // PARTS_W.Poly_rgb
    MATRIX* pSuper;         // PARTS_W.pSuper
};

// a part position in the skeleton data
struct tagSVECTOR3
{
    SHORT x;                // x
    SHORT y;                // y
    SHORT z;                // z
};

// Motion data comes in two blocks.
//
// Skeleton data: this header, then one SVECTOR3 per part, its position relative to its parent.
// At Link_ofs is the child table: one word per part, low half the number of its children, high
// half the offset, from the start of the table, of the list of their part numbers (bytes).
// At Data_ofs are the frame records, Frame_size bytes each: the first part's position (3 SHORTs),
// the null point (3 SHORTs; get_null_pos reads x and z), then one packed rotation per part
// (see J_rot_get).
//
// Sequence data: one word per motion, indexed by Move_no: low half the number of frames, high
// half the byte offset of the motion's frame words from the start of the sequence data.
// A frame word with bit 15 clear is a key frame and bits 0-11 are its frame record number.
// With bit 15 set it lies between keys and bits 0-11 are the weight of the following key
// (4096 = 1.0). Em_seq_sound reads sound flags from bits 22-31. Other routines read single bits:
// bit 14 is a footstep (Snd_se_walk), of the foot at part 4 with bit 12 set and at part 7 with it
// clear, in the player and follower routines; bit 13 picks or enables the foot held in place (the
// player and em10, among others); bit 16 marks frames for a routine's own use (pl_mv05_w0_t4
// puts the weapon in the hand, an em10 routine turns).

// skeleton data header
struct tagKAN_HEAD
{
    USHORT Link_ofs;        // bits 2-15: offset of the child table
    USHORT Data_ofs;        // offset of the frame records
    USHORT Parts_cnt;       // number of parts
    USHORT Frame_size;      // size of a frame record in bytes
};

// globals
extern LONG Joint_data_unk;     // unused

// prototypes

/*
    gives pEm its part work at Work_top, one part for every two TMD objects (a
    part's triangles and its quadrangles), and returns the address after it.
    pEm->Parts_num gets the number of parts
 */
ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG Work_top);

/*
    sets up the parts of a work from its model and skeleton data: default
    values, the packets (built at pPacket), the position and the links to the
    parent parts. The skeleton's child table has an entry only for parts below
    its part count. Any further part of the model gets the unit matrix as parent
    matrix and no parent part. Returns the end of the packet buffer
 */
ULONG* PartsWork_link(ENEMY_WORK* pEm, ULONG* pPacket);

/*
    builds the matrix of G.pEm in G.pEm->M (scaled by Size when pEm has Be_flg
    0x800) and sets the lights for its position, then draws the parts of pEm
    when that position is inside the region of the cut being drawn, and only
    updates them otherwise. Callers pass pEm equal to G.pEm
 */
VOID Joint_trans2(ENEMY_WORK* pEm);

/*
    transforms, lights and draws one part. The part's Be_flg bits select what is
    done (also by ko_joint_trans3, Parts_down and the motion functions):

    0x1     draw the part; 0x8, 0x10 and 0x80 act only with it
    0x2     set along with other bits; no code tests it in a part
    0x8     draw it blown apart, then step it (Parts_bomb)
    0x10    draw it with the height offsets, then step them (Parts_ryu)
    0x20    falling (Parts_down)
    0x40    keep the world matrix (not computed from the parent)
    0x80    mix two colours into the packets (Model_color_plus; neither 0x8 nor
            0x10 set)
    0x200   the motion functions do not rebuild M from the angles
    0x400   scale the screen matrix by the part's scale
    0x800   scale the position (M.t) by the scale of pOya_parts
    0x1000  light the part from its own position
    0x2000  scale the part along the world axes
 */
VOID ko_joint_trans2(PARTS_W* pParts);

/*
    updates a work's matrices without drawing: builds the matrix of G.pEm as
    Joint_trans2 does, then for every part of pEm sets Be_flg to 1 (dropping all
    other flags) and the colour to 0x808080 and computes the world matrix
 */
VOID Joint_pos_trans(ENEMY_WORK* pEm);

/*
    for a work outside the region of the cut: computes a part's world matrix and
    does its falling, colour and per-frame steps without drawing it. The
    position scale of flag 0x800 is not applied. A blown apart part's blast
    frame does not advance here, as only drawing advances it
 */
VOID ko_joint_trans3(PARTS_W* pParts);

/*
    moves a falling part by its speeds, applied directly to the translation of
    its world matrix wm, with gravity Timer1 on Spd_y. Below G.pEm->Ground it is
    put back on it and bounces with 1/8 of the speed; a part with flag 0x10
    is flattened there instead of drawing its height offsets. Once Spd_y and
    the y position are both 0, it stores 1 in the low half of Workm.t[0] and
    clears flag 1 (the part is no longer drawn). While unk82 is not 0 it adds
    unk76 to it and turns wm about z by it. With flag 0x40 these turns add up
    from frame to frame
 */
VOID Parts_down(PARTS_W* pParts, MATRIX* wm);

/*
    per-frame step of a part with flag 8: adds Free.Bomb.G to V0_y and moves
    the part along y by V0_y; clears all its flags once Cnt0 is above 0x1C
 */
VOID Parts_bomb(PARTS_W* pParts);

/*
    per-frame step of a part with flag 0x10: counts Free.Ryu.R_timer down.
    When it was 0 before the step, clears Gt3_gy and Gt4_gy (which stops the
    height offsets changing) and, if Down_flg is not 0, makes the part fall by
    toggling flags 0x1000, 0x40, 0x20 and 0x2
 */
VOID Parts_ryu(PARTS_W* pParts);

/*
    computes a part's world matrix from its parent matrix unless flag 0x40 is
    set
 */
VOID ko_joint_pos(PARTS_W* pParts);

/*
    sets the local position of each part (pEm->Parts_num of them) from the
    position table of the skeleton data
 */
VOID Parts_pos_set(ENEMY_WORK* pEm);

/*
    plays one frame of motion G.pEm->Move_no: takes frame word Move_cnt (counted
    from the end when rev is not 0), stores its address in pNow_seq and applies
    it, as a key frame (J_seq) or, when bit 15 is set, as a frame between keys
    (J_seq_hokan). rate sets how strongly Hokan_flg eases from the old pose (see
    J_seq). Advances Move_cnt and returns 1 when the motion has finished and
    starts again, otherwise 0
 */
ULONG Joint_move(KAN_HEAD* pKan, ULONG* pSeq, ULONG rev, SHORT rate);

/*
    applies the key frame at pFrame to the parts of G.pEm: moves the first part
    and sets the angles of every part. While G.pEm->Hokan_flg counts down,
    position and angles ease from the old pose: each frame moves from the last
    result toward the key with weight (4096 - rate * Hokan_flg) / 4096.
    Advances Move_cnt; returns 1 when it reaches Num and starts again at 0,
    otherwise 0
 */
ULONG J_seq(KAN_HEAD* pKan, ULONG* pSeq, ULONG* pFrame, ULONG Num, SHORT rate);

/*
    unpacks Num rotations (three 12-bit angles each, two rotations in 9 bytes)
    into Key_rot of the parts. Num is at least 1
 */
VOID J_rot_get(LONG Num, PARTS_W* pParts, ULONG* pData);

/*
    applies a frame between keys: finds the next key frame in playing order,
    puts the first part between the position kept in its Spd_x to Spd_z and that
    key's (without changing the kept one), and blends every part from Key_rot
    toward the key's angles. Only the angles ease while G.pEm->Hokan_flg counts
    down. The motion must have a key frame. Advances Move_cnt; returns 1 when
    the motion starts again, otherwise 0
 */
ULONG J_seq_hokan(KAN_HEAD* pKan, ULONG* pSeq, ULONG rev, SHORT rate);

/*
    reads the rotations of the next key frame (packed as J_rot_get reads them),
    sets each part's Cdir to the blend of Key_rot toward them by late / 4096 and
    rebuilds its matrix unless Be_flg 0x200 is set
 */
VOID J_rot_hokan(LONG Num, PARTS_W* pParts, ULONG* pData, LONG late);

/*
    does J_rot_hokan's blend of Key_rot toward the next key frame, but moves
    each part's Cdir only part of the way to that pose, with weight
    (4096 - rate * Hokan_flg) / 4096 (Hokan_flg as already counted down by the
    caller), and rebuilds its matrix unless Be_flg 0x200 is set
 */
VOID J_rot_hokan2(LONG Num, PARTS_W* pParts, ULONG* pData, LONG late, SHORT rate);

/*
    interpolates each angle from sv0 to sv1 by late / 4096 into sv2, turning the
    short way round. For this the angles of sv0 are reduced to 0-0xFFF and
    those of sv1 moved by a full turn where needed, both in place
 */
VOID hokan_svec(SVECTOR* sv0, SVECTOR* sv1, SVECTOR* sv2, LONG late);

#endif      // JOINT_H
