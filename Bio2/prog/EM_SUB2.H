/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM_SUB2.H
 */

#ifndef EM_SUB2_H
#define EM_SUB2_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "EM_SUB.H"
#include "SCA.H"

// The "line check" below is Sca_ck_line (SCA.H): it returns 1 when the straight line in x/z
// from G.pEm to a point crosses a diagonal of a collision entry on G.pEm's floor, in one of the
// room's collision areas, whose Type passes a mask test, and it stores the entry in
// pSca_hit_data. The sight tests here take entries with kind 3 (Type bits 8-11) to block
// sight; Line_ck_ahead and Line_ck_from_to use other mask tests

/*
    sight test of G.pEm toward pPos, one collision area at a time: returns 1
    when pPos is more than Hani to either side of the heading, otherwise the
    line check for sight blocking entries on area Sight_ck_cnt & 0x1F. 0 means
    nothing in that area blocks the view
 */
INT Sight_ck_dir(INT Hani, VECTOR* pPos);

/*
    returns 1 when a sight blocking entry of the collision area that holds pPos
    lies between G.pEm and pPos. Not called
 */
UCHAR Line_ck_pos_area(VECTOR* pPos);

/*
    returns 1 when a sight blocking entry of any of the four collision areas lies
    between G.pEm and pPos. Clears pSca_hit_data first
 */
INT Line_ck_pos(VECTOR* pPos);

/*
    runs the line check from G.pEm along the vector pTo - pFrom on the four
    collision areas and ORs the results. The check gets the low 16 bits of the
    address pFrom as its Type mask and Mode as the value a masked Type must
    equal. Not called
 */
UCHAR Line_ck_from_to(VECTOR* pTo, VECTOR* pFrom, UCHAR Mode);

/*
    returns 1 when an entry with Type bit 10 (one of the step flag bits) of any
    of the four collision areas is crossed by the line from G.pEm to the point
    5000 beyond pPos, counted in the direction G.pEm faces. Clears
    pSca_hit_data first, so that it holds the entry found, or 0
 */
INT Line_ck_ahead(VECTOR* pPos);

/*
    an enemy's check for seeing the player, spread over several calls: of every
    16 calls, the first four each test one collision area (Sight_ck_dir, within
    0x5E8 of the heading). On the fourth, the player counts as seen when none of
    the four found him out of view or blocked, and his position is then stored
    in Dest_x / Dest_z. Sight_ck_cnt holds the call counter in bits 0-4; bit 5
    collects the failed tests
    returns 1 or 0 on the fourth call (seen or not), otherwise 2

    declared as an INT function outside EM_SUB2.C: an enemy routine stores
    the result without a byte mask
 */
#ifdef EM_SUB2_C
UCHAR Sight_ck_pl(VOID);
#else
INT Sight_ck_pl(VOID);
#endif

/*
    walking off a ledge. Starts a fall of G.pEm when it is exactly at its
    floor's height and wholly over a collision entry (one at least twice the
    work's radius in width and depth) with the drop step flag (Type bit 1):
    Ground and nFloor move down by 1 plus Type bits 2-3 floors.
    No fall starts while STAT_ON_OBJ (the player on an object) is set. While
    falling, each call adds Speed + Accel * time to Pos_y (down is +), until it
    passes Ground, where the work lands. Down_cnt: bit 15 falling, bits 13-14
    floors dropped less one, bits 0-12 time in calls
 */
VOID Fall_move(SHORT Speed, SHORT Accel);

/*
    for a position (pPos plus pOfs) and a collision entry, returns the heading
    (as Direction_ck) from the position straight toward the entry: 0 when it is
    below the entry's x range and 0x800 when above it; within that range, 0xC00
    when below the z range and 0x400 when above it; 0xF00 when inside both
 */
INT Sca_get_side_dir(VECTOR* pPos, SVECTOR* pOfs, SCA_DATA* pSca);

/*
    hit test against a point carried by a matrix, such as a body part's world
    matrix: returns 1 when pPos is inside the x/z square of half width Len
    (edges along the world axes) around the point pOfs taken through pMat, else
    0. Heights are not compared
 */
INT L_box_ckXZM(MATRIX* pMat, VECTOR* pOfs, SHORT Len, VECTOR* pPos);

/*
    grows or shrinks the hit cylinder of G.pEm toward the radii Size0 (W) and
    Size1 (D): adds Step to both. With Step positive as a signed value they are
    then limited to at most the targets, with Step negative to at least them;
    the targets do not choose the direction. Returns 1, changing nothing, when
    both already equal their targets, otherwise 0. It changes the record that
    pAt_size points at
    declared without a parameter list outside EM_SUB2.C: an enemy routine
    passes a negative Step unconverted
 */
#ifdef EM_SUB2_C
INT At_size_move(USHORT Size0, USHORT Size1, USHORT Step);
#else
INT At_size_move();
#endif

/*
    one call of a jump: moves G.pEm Speed forward and up by Up + Accel * Timer0.
    A negative Accel is gravity, giving a parabola; the caller clears Timer0 at
    the start. When the work gets below the height Ground it is put on it and
    the last rise (negative while falling) is returned; otherwise returns 0 and
    counts Timer0 up
 */
INT Jump_move(SHORT Speed, SHORT Up, INT Accel, INT Ground);

/*
    returns the height (y; floors are 1800 apart, up is negative) that the
    ground at pPos leads to. Searches the floors from that of pPos downward and
    stops at the first with a collision entry at pPos (grown by R) whose Type
    is not 0, or, where Sca_get_floor_type gives 0 at pPos, with any entry
    anywhere on that floor. Returns that floor's height, changed by the entry's
    step flags: bit 0, one floor higher; else bit 1, lower by 1 plus bits 2-3
    floors; else bits 9-10, floor 7. *pFlg is set to 1 when the bit 0 case or
    the bits 9-10 case applies, else 0. Returns 0 when no floor is found
    declared without a parameter list outside EM_SUB2.C: PLAYER passes its
    halfword R unconverted
 */
#ifdef EM_SUB2_C
SHORT Floor_high_ck(VECTOR* pPos, SHORT R, UCHAR* pFlg);
#else
SHORT Floor_high_ck();
#endif

/*
    does what Floor_high_ck does, but step flag bit 0 and bits 9-10 only set
    *pFlg and leave the height alone, and the bit 1 drop applies even when bit 0
    is set; it clears *pFlg. Not called
 */
SHORT Floor_high_ck2(VECTOR* pPos, SHORT R, UCHAR* pFlg);

/*
    searches the floors from that of pPos downward for one whose step flags at
    pPos have bit 0 or bits 9-10 and not bit 1. Returns the height one floor
    above it and sets *pFlg to 1; returns 0 with *pFlg 0 when there is none. Not
    called
 */
SHORT Step_high_ck(VECTOR* pPos, SHORT R, UCHAR* pFlg);

/*
    returns the height of floor Floor, or, when the entry at pPos on that floor
    has the drop step flag (bit 1), of the floor 1 plus bits 2-3 lower. Not
    called
 */
SHORT Floor_drop_high(VECTOR* pPos, SHORT R, UCHAR Floor);

/*
    returns the height of the surface below pPos that something dropping from
    floor Floor (at least 1) would land on. Searches the floors from Floor - 1
    down. On each, first a room object (tested with R / 2; not the one whose
    position is pPos) gives the height of its top. Then a collision entry of
    the area of pPos, with Type bit 1 clear, whose Shape and Attr halfword (Attr
    in the high byte) shares a bit with Flags and which holds pPos with R taken
    off each side, gives the height one floor above its own. Returns 0, the
    height of floor 0, when there is neither. Flags bit 16 skips the room
    objects
    declared as an INT function without a parameter list outside EM_SUB2.C
 */
#ifdef EM_SUB2_C
SHORT Sca_get_ground(VECTOR* pPos, SHORT R, INT Floor, INT Flags);
#else
INT Sca_get_ground();
#endif

#endif      // EM_SUB2_H
