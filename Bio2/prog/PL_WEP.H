/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PL_WEP.H
 */

#ifndef PL_WEP_H
#define PL_WEP_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// this buffer's part of G.Ot2, which the Pl_move_vram copies are added to
#define PL_OT_CUR           ((ULONG*)((UCHAR*)G.Ot2 + G.Cbuf_id * 0x40))

// globals
extern CHAR Plw_name[];                 // weapon model path, unused
// file number of weapon 0, by player Id; the weapon number is added to it
extern USHORT Plw_no[];
extern UCHAR Pl_move_vram_tbl[][8][2];  // by player Id: destination x, y of the eight copies
extern UCHAR Pl_move_phase;             // picture that all eight copies are given next, 1 or 2
extern VECTOR Pl_esp_ofs;               // zero offset given to Esp_call
extern POLY_GT3* gpPl_pac_ptr;          // triangle packets that part 11 is given when Sc_id is 1
extern TMD_HEAD* gpPl_tmd_ptr;          // triangle model that it is given then
extern POLY_GT4* gpPl_pac2_ptr;         // quadrangle packets that it is given then
extern TMD_HEAD* gpPl_tmd2_ptr;         // quadrangle model that it is given then
extern POLY_GT3* pPl_wp_pac_bak;        // pPacket of the loaded weapon hand, kept when replaced
extern TMD_HEAD* pPl_wp_tmd_bak;        // its pTmd
extern POLY_GT4* pPl_wp_pac2_bak;       // its pPacket2
extern TMD_HEAD* pPl_wp_tmd2_bak;       // its pTmd2

// prototypes

/*
    reads the weapon file of the player's Id and Sc_id and sets the first sub
    motion data from it. When Sc_id is not 0, also loads its picture and CLUT,
    puts its model in the player's part 11 and builds the packets. With Sc_id 1,
    the part's new model and packet pointers are then kept in pPl_wp_*_bak and
    replaced by the gpPl_*_ptr pointers
 */
VOID Pl_weapon_ch(VOID);

/*
    does what Pl_weapon_ch does, switching to the main RAM stack for the file
    read; for callers that run on the scratchpad stack
 */
VOID Pl_weapon_ch_spad(VOID);

/*
    returns 1 when a direction or face button of pad 1 has just been pressed
 */
INT Gacha_ch(VOID);

/*
    makes the nearest enemy within range the player's target (pEnemy_ptr). Living
    enemies with Sc_id bit 7 clear are taken first, then those with it set (both
    return 1), then enemies with negative Life (returns 2). Enemies with Sc_id bit
    0x20 or 0x40 are left out. With none, the target is the first enemy slot and 0
    is returned
 */
INT Em_ck(ULONG range);

/*
    moves the player's target to the next living enemy with Sc_id bits 0x20 and
    0x40 clear, searching from the slot after the target and wrapping round, so
    it can find the target again. Returns its slot + 1, or 0, leaving the
    target, when there is none

    declared without a parameter list: one caller passes a range that the
    definition does not take
 */
UCHAR Em_ck_next();

/*
    turns the neck part of G.pEm toward its target's neck part or a given point
    or angle, as Neck_flg selects, within the part's turn limits, and builds the
    part's matrix. The turn-away modes use Neck_point_x, y, z as work and, when
    the count in x runs out, replace Neck_flg with the body-yaw lock and the
    frozen pitch. Does nothing when NECK_FLG_DISABLE is set
 */
VOID Rot_neck(VOID);

/*
    stores the yaw (pRot->vy) and the pitch (pRot->vz) that point from pSv0 toward
    pSv1; Front_dir_y is not used
 */
VOID Neck_Dir_ZY(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y);

/*
    sets pP->Workm as a child of the player's first part, then lights it from
    the position of G.pEm with the Shitai matrices and draws it:
    semi-transparent in mode 0, with the plain drawing functions otherwise
 */
VOID Pl_parts_trans(PARTS_W* pP, INT mode);

/*
    sets up the eight 16x64 VRAM copies into the player's texture page
 */
VOID Pl_move_vram_init(VOID);

/*
    adds the copies whose picture number is not 0 to the ordering table
 */
VOID Pl_move_vram_redraw(VOID);

/*
    gives all eight copies the picture Pl_move_phase, adds them to the ordering
    table and changes Pl_move_phase between 1 and 2
 */
VOID Pl_move_vram_cycle(VOID);

/*
    adds add to the counter of copy no; at 120 or more, clears it, moves the copy
    on to its next picture (at most 2) and adds it to the ordering table
    declared without a parameter list outside PL_WEP.C: EM20 passes a table byte
    unconverted
 */
#ifdef PL_WEP_C
VOID Pl_move_vram_add(SCHAR no, UCHAR add);
#else
VOID Pl_move_vram_add();
#endif

/*
    empty
 */
VOID pl_mv08_pad(VOID);

/*
    player routine, climbing up one floor: plays sub motion 5 (walking) in place
    while Cdir_y turns to a multiple of 0x400, then plays motion 2, which at one
    frame (a later one for player Id 15) moves the player forward and up by
    1800. With Routine_2 bit 1 set, changes to the routine for jumping down once
    turned; with bit 7 set, ends by keeping the player over the object G.pGet_on_om
 */
VOID pl_mv08(VOID);

/*
    empty
 */
VOID pl_mv09_pad(VOID);

/*
    player routine, jumping down: moves off the edge, finds the floor or object
    below, falls with growing speed and plays the landing motion, with effects
    when the landing is below the water surface height Water
 */
VOID pl_mv09(VOID);

/*
    empty
 */
VOID pl_mv_stairs_up_pad(VOID);

/*
    player routine, going up stairs: turns to a multiple of 0x400, then plays
    motion 0x14 as many times as the low 3 bits of unk09E say, going up 1800 (one
    floor) each time. Bit 7 of unk09E selects the way of turning. With Routine_2
    bit 1 set, changes to the routine for going down once turned
 */
VOID pl_mv_stairs_up(VOID);

/*
    empty
 */
VOID pl_mv_stairs_down_pad(VOID);

/*
    player routine, going down stairs: plays motion 0x15, going down 1800 (one
    floor) each time, and plays it again for as long as the count in unk09E,
    stepped down after each time, was not 0
 */
VOID pl_mv_stairs_down(VOID);

/*
    empty
 */
VOID pl_mv_step_pad(VOID);

/*
    player routine: plays motion 0x13, moves forward and, when Routine_2 is not 0,
    places the player on the object G.pGet_on_om
 */
VOID pl_mv_step(VOID);

/*
    composes foot Foot_no (0 or 1) of G.pEm for its new pose and compares it
    with where the foot was drawn. Mode 0 moves the work back in x, y and z so
    that the foot stays in place; otherwise Spd_x gets the horizontal distance
    the foot moved
 */
VOID Foot_set_pl_xyz(ULONG Mode, ULONG Foot_no);

#endif      // PL_WEP_H
