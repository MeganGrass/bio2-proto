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
// the swing about Z and N_rot_z as the swing about X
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
    SHORT G;                // added to V0_y by Parts_bomb
    USHORT Cnt0;            // blast frame, advanced by Bomb_Parts_SortGT4
    SHORT unk0A;            // unknown
};

// PARTS_W.Free of a part with height offsets (Be_flg 0x10)
struct tagPARTS_RYU_FREE_WORK
{
    SHORT Gt3_y;            // height added to the first vertex of each triangle
    SHORT Gt4_y;            // height added to the fourth vertex of each quadrangle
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
    SHORT Spd_x;            // speed of a falling part; set-up and key frames also store a part
    SHORT Spd_y;            // position here (the first part's is the start of the next easing)
    SHORT Spd_z;            // z of the same
    SHORT unk3E;            // unknown
    MATRIX Workm;           // world matrix
    SVECTOR Cdir;           // rotation
    ULONG Poly_rgb;         // colour of the part's packets, read by the drawing functions as a CVECTOR
    MATRIX* pSuper;         // parent matrix
    UCHAR unk70[4];         // unknown
    UCHAR Parts_no;         // part number; also indexes the KO link entries (SABUN)
    SCHAR Timer1;           // signed step added to Spd_y each frame while falling
    SCHAR unk76;            // signed step Parts_down adds to unk82 while unk82 is not 0
    UCHAR unk77;            // unknown
    SVECTOR Key_rot;        // rotation read from the motion data; SABUN keeps the weight of its
                            // second frame in Key_rot.pad (0x1000 = all)
    USHORT unk80;           // cleared by Sa_dat_set, no other use found
    SHORT unk82;            // z rotation applied to the world matrix of a falling part
    USHORT* pSa_dat;        // the part's entry of the vertex difference file, 0 = none
    SHORT Scale_x;          // x scale used with Be_flg 0x400, 0x800 and 0x2000
    SHORT Scale_y;          // y scale
    SHORT Scale_z;          // z scale
    UCHAR unk8E[2];         // unknown
    // parent part; the first part holds the owning work, a part beyond the skeleton's count 0
    PARTS_W* pOya;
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

// skeleton and motion data header
struct tagKAN_HEAD
{
    USHORT Link_ofs;        // bits 2-15: offset of the child (KO link) table
    USHORT Data_ofs;        // offset of the frame records
    USHORT Parts_num;       // number of parts
    USHORT Frame_size;      // size of a frame record in bytes
};

// globals
extern LONG Joint_data_unk;     // unused

// prototypes

/*
    gives pEm its part work at Work_top, one part for every two TMD objects,
    and returns the address after it. pEm->Parts_num gets the number of parts.
 */
ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG Work_top);

/*
    sets up the parts of a work from its model and skeleton data: default
    values, the packets, the position and the links to the parent parts. A part
    beyond the skeleton's part count gets the unit matrix as parent. Returns the
    end of the packet buffer
 */
ULONG* PartsWork_link(ENEMY_WORK* pEm, ULONG* pPacket);

/*
    builds the matrix of G.pEm in G.pEm->M (scaled by Size when pEm has Be_flg
    0x800) and sets the lights, then draws the parts of pEm when the position of G.pEm is inside the region of the cut
    being drawn, and only transforms them otherwise
 */
VOID Joint_trans2(ENEMY_WORK* pEm);

/*
    transforms, lights and draws one part

    Be_flg
    0x1     draw the part; 0x8, 0x10 and 0x80 act only with it
    0x8     draw it blown apart, then step it
    0x10    draw it with the height offsets, then step it
    0x20    falling
    0x40    keep the world matrix (not computed from the parent)
    0x80    mix two colours into the packets (neither 8 nor 0x10 set)
    0x200   the rotation matrix is not rebuilt from the motion
    0x400   scale the screen matrix by the part's scale
    0x800   scale the position by the scale of pOya
    0x1000  light the part from its own position
    0x2000  scale the part along the world axes
 */
VOID ko_joint_trans2(PARTS_W* pParts);

/*
    builds the matrix of G.pEm as Joint_trans2 does, then resets the flags and
    colour of every part of pEm and computes its world matrix; nothing is drawn
 */
VOID Joint_pos_trans(ENEMY_WORK* pEm);

/*
    for a work outside the region of the cut: computes a part's world matrix and
    does its falling, colour and per-frame steps without drawing it. The
    position scale of flag 0x800 is not applied
 */
VOID ko_joint_trans3(PARTS_W* pParts);

/*
    moves a falling part: adds the speeds to the position in wm and bounces it
    on G.pEm->Ground. A part with flag 0x10 is flattened when it reaches the
    ground. Once Spd_y and the y position are both 0, it stores 1 in the low
    half of Workm.t[0] and clears flag 1. While unk82 is not 0 it also turns
    wm about z.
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
    height offsets changing) and, if Down_flg is not 0, makes the part fall.
 */
VOID Parts_ryu(PARTS_W* pParts);

/*
    computes a part's world matrix from its parent matrix unless flag 0x40 is
    set
 */
VOID ko_joint_pos(PARTS_W* pParts);

/*
    sets the local position of each part from the table of the skeleton data
 */
VOID Parts_pos_set(ENEMY_WORK* pEm);

/*
    takes the sequence entry of G.pEm's motion and frame Move_cnt (counted from
    the end when rev is not 0), stores its address in pNow_seq and applies it,
    as a key frame (J_seq) or, when bit 15 is set, as a frame between keys
    (J_seq_hokan). Returns the result of that call.
 */
ULONG Joint_move(KAN_HEAD* pKan, ULONG* pSeq, ULONG rev, SHORT rate);

/*
    applies a key frame to the parts of G.pEm: moves the first part and sets
    the rotation of every part. While G.pEm->Hokan_flg counts down, position
    and rotation ease from the old pose, with rate times Hokan_flg as the old
    pose's weight. Advances Move_cnt; returns 1 when it reaches Num and starts
    again at 0, otherwise 0.
 */
ULONG J_seq(KAN_HEAD* pKan, ULONG* pSeq, ULONG* pFrame, ULONG Num, SHORT rate);

/*
    unpacks Num rotations (three 12-bit angles each, two rotations in 9 bytes)
    into Key_rot of the parts
 */
VOID J_rot_get(LONG Num, PARTS_W* pParts, ULONG* pData);

/*
    applies a frame between keys: finds the next key frame in playing order,
    puts the first part between the position in its Spd_x to Spd_z and that
    key's, and blends every rotation toward the key. Only the rotations ease
    while G.pEm->Hokan_flg counts down. Returns 1 when the motion starts again,
    otherwise 0.
 */
ULONG J_seq_hokan(KAN_HEAD* pKan, ULONG* pSeq, ULONG rev, SHORT rate);

/*
    reads the rotations of the next key frame, sets each part's Cdir to the
    blend of Key_rot toward them by late and rebuilds its matrix unless Be_flg
    0x200 is set
 */
VOID J_rot_hokan(LONG Num, PARTS_W* pParts, ULONG* pData, LONG late);

/*
    makes J_rot_hokan's blend of Key_rot toward the next key frame, eases each
    part's Cdir toward it while G.pEm->Hokan_flg counts down and rebuilds its
    matrix unless Be_flg 0x200 is set
 */
VOID J_rot_hokan2(LONG Num, PARTS_W* pParts, ULONG* pData, LONG late, SHORT rate);

/*
    interpolates from sv0 to sv1 by late / 4096 into sv2, turning the short way
    round. The angles of sv0 are reduced to 0-0xFFF and those of sv1 moved by a
    full turn where needed, both in place.
 */
VOID hokan_svec(SVECTOR* sv0, SVECTOR* sv1, SVECTOR* sv2, LONG late);

#endif      // JOINT_H
