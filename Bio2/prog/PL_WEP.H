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
extern UCHAR Pl_move_phase;             // picture that Pl_move_vram_cycle gives all copies next, 1 or 2
extern VECTOR Pl_esp_ofs;               // zero offset of pl_mv09's water effects
// part 11 (the weapon hand) as the player's own model set it up, saved by Player_set and
// Pl_model_reset; Pl_weapon_ch gives these back to the part when Type is 1
extern POLY_GT3* gpPl_pac_ptr;          // triangle packets
extern TMD_HEAD* gpPl_tmd_ptr;          // triangle model
extern POLY_GT4* gpPl_pac2_ptr;         // quadrangle packets
extern TMD_HEAD* gpPl_tmd2_ptr;         // quadrangle model
// the hand of the weapon file, set aside by Pl_weapon_ch when Type is 1; pl_mv05_w0_t4 puts it
// in part 11
extern POLY_GT3* pPl_wp_pac_bak;        // pPacket
extern TMD_HEAD* pPl_wp_tmd_bak;        // pTmd
extern POLY_GT4* pPl_wp_pac2_bak;       // pPacket2
extern TMD_HEAD* pPl_wp_tmd2_bak;       // pTmd2

extern UCHAR Pl_wp_unk_an[8];           // unknown; no code names it
extern UCHAR Pl_wp_unk_ar[0xA0];        // unknown; no code names it

// prototypes

/*
    loads the player's weapon, chosen by the player's Id and Type (the weapon
    number): reads the weapon file, waiting without letting the task sleep, and
    takes the first sub motion data from it. When Type is not 0, also loads the
    file's picture and CLUT, puts its model in the player's part 11 (the weapon
    hand) and builds the packets. With Type 1, that model is then set aside in
    pPl_wp_*_bak and the part gets the player's own model back (gpPl_*_ptr),
    until pl_mv05_w0_t4 swaps the weapon in
 */
VOID Pl_weapon_ch(VOID);

/*
    does what Pl_weapon_ch does, for use on the scratchpad stack: the file is
    read on the main RAM stack. Not called
 */
VOID Pl_weapon_ch_spad(VOID);

/*
    returns 1 when a direction or face button of pad 1 has just been pressed.
    Enemy routines count their timers down faster with it, so that button
    mashing shortens a hold on the player or, in EM30, the time he lies on the
    ground
 */
INT Gacha_ch(VOID);

/*
    picks the player's target (pEnemy_ptr): the enemy nearest to the player in
    x and z, closer than range. Living enemies with Type bit 7 clear are taken
    first, then those with it set (both return 1), then enemies with negative
    Life (returns 2). Enemies with Type bit 0x20 or 0x40 are left out. With
    none, the target is the first enemy slot and 0 is returned
 */
INT Em_ck(ULONG range);

/*
    moves the player's target to the next living enemy with Type bits 0x20 and
    0x40 clear, searching from the slot after the target and wrapping round, so
    it can find the target again. Returns its slot + 1, or 0, leaving the
    target, when there is none

    declared without a parameter list: one caller passes a range that the
    definition does not take
 */
UCHAR Em_ck_next();

/*
    turns the neck (head) of G.pEm: toward the neck part of its target
    (pEnemy_ptr), or toward a point, to an angle, or shaking or nodding, as
    Neck_flg selects. Each call turns by at most the neck part's step (Add_dir_y
    and z; unk09E and unk09F with NECK_FLG_SCE_SPEED), toward a wanted angle
    held within the part's limits (L_rot_y either side of the way the body
    faces, L_rot_z either side of level). The turn is kept in N_rot_y (yaw) and
    N_rot_z (pitch) and goes into the part's matrix only; its Cdir is left as it
    was. Shaking (NECK_FLG_YAW_TURN_AWAY) and nodding
    (NECK_FLG_PITCH_TURN_AWAY) use Neck_point_x as the number of swings still to
    make, y as the wanted angle and z (0 at the start) as the started mark; when
    the count runs out, Neck_flg becomes the body-yaw lock and the frozen pitch.
    Does nothing when NECK_FLG_DISABLE is set
 */
VOID Rot_neck(VOID);

/*
    stores the yaw (pRot->vy) and the pitch (pRot->vz) that point from pSv0
    toward pSv1, 4096 = one turn: yaw 0 is +x and 0x400 is -z; pitch 0 is level
    and small positive values are downward. With the target straight above or
    below, the yaw is not stored, and the pitch comes out as 0x1400 above and
    0xC00 below, the opposite sense and not reduced to 0-0xFFF. When the points
    coincide, neither is stored. Front_dir_y is not used
 */
VOID Neck_Dir_ZY(VECTOR* pSv0, VECTOR* pSv1, SVECTOR* pRot, SHORT Front_dir_y);

/*
    draws pP as a child of the player's first part: composes pP->Workm, lights
    it for the position of G.pEm with the Shitai matrices and draws it,
    semi-transparent in mode 0, with the plain drawing functions otherwise. Not
    called
 */
VOID Pl_parts_trans(PARTS_W* pP, INT mode);

/*
    sets up the eight VRAM-to-VRAM copies (16 halfwords by 64 lines each) that
    paste patches into the player's texture page, all with no picture chosen
    and their counters at 0. The player's Id is not checked against the eight
    rows of Pl_move_vram_tbl
 */
VOID Pl_move_vram_init(VOID);

/*
    adds the copies whose picture number is not 0 to the ordering table, which
    pastes their patches again. Not called
 */
VOID Pl_move_vram_redraw(VOID);

/*
    gives all eight copies the picture Pl_move_phase, adds them to the ordering
    table and changes Pl_move_phase between 1 and 2. Not called
 */
VOID Pl_move_vram_cycle(VOID);

/*
    builds up one damage patch on the player's texture (enemies call it as they
    hurt the player): adds add to the counter of copy no (0-7, not checked); at
    120 or more, clears it, moves the copy on to its next picture (1, then 2,
    which stays) and pastes it through the ordering table
    declared without a parameter list outside PL_WEP.C: callers that pass a
    table byte pass it unconverted
 */
#ifdef PL_WEP_C
VOID Pl_move_vram_add(SCHAR no, UCHAR add);
#else
VOID Pl_move_vram_add();
#endif

/*
    empty pad routine 9
 */
VOID pl_mv08_pad(VOID);

/*
    move routine 9, climbing up one floor (1800; up is -y): walks in place (sub
    motion 5) while turning to a multiple of 0x400, then plays motion 2, on one
    frame of which (a later one for player Id 15) the player jumps forward and
    up to the new floor. Routine_2 comes from Oma_pl_updown_ck: with bit 1 set,
    goes to the routine for jumping down once turned; with bit 7 set, ends by
    keeping the player over the object G.pGet_on_om
 */
VOID pl_mv08(VOID);

/*
    empty pad routine 10
 */
VOID pl_mv09_pad(VOID);

/*
    move routine 10, jumping down: after the first part of motion 3, moves the
    player forward off the edge at once, finds the floor or object below, falls
    with growing speed and plays the landing motion (5, or 6 with Routine_2 bit
    3 set), with water effects when the landing is below the water surface
    height Water
 */
VOID pl_mv09(VOID);

/*
    empty pad routine 11
 */
VOID pl_mv_stairs_up_pad(VOID);

/*
    move routine 11, going up stairs. unk09E is the stairs area's number: the
    low 3 bits are the count of floors (a count of 0 wraps to 256) and bit 7 is
    set for stairs that run along z. Walks in place while turning to head along
    the stairs (0 or 0x800 along x, 0x400 or 0xC00 along z; the turn also ends
    on any other multiple of 0x400 that it is less than 0x20 above), then plays
    motion 0x14 once for each floor, going up 1800 each time. With Routine_2 bit
    1 set, goes to the routine for going down once turned
 */
VOID pl_mv_stairs_up(VOID);

/*
    empty pad routine 12
 */
VOID pl_mv_stairs_down_pad(VOID);

/*
    move routine 12, going down stairs: plays motion 0x15 unk09E + 1 times,
    going down 1800 (one floor) each time, and counts unk09E down. It is reached
    from pl_mv_stairs_up, which does the turn and leaves the count of floors less
    one in unk09E
 */
VOID pl_mv_stairs_down(VOID);

/*
    empty pad routine 13
 */
VOID pl_mv_step_pad(VOID);

/*
    move routine 13, the level step between a floor and the top of an object of
    the same height (started by Oma_pl_step_ck): plays the start of motion
    0x13, then moves forward at once and returns to normal control. When
    Routine_2 is not 0 (a step onto an object), also keeps the player over the
    object G.pGet_on_om
 */
VOID pl_mv_step(VOID);

/*
    does what Foot_set_pl does, with height: composes foot Foot_no (0 or 1) of
    G.pEm for its new pose and compares it with where the foot was drawn. Mode 0
    moves the work back in x, y and z so that the foot stays in place; otherwise
    Spd_x gets the horizontal distance the foot moved
 */
VOID Foot_set_pl_xyz(ULONG Mode, ULONG Foot_no);

#endif      // PL_WEP_H
