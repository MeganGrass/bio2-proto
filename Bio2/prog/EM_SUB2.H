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

/*
    enemy sight check: returns 1 when pPos is more than Hani away from the way
    G.pEm faces, otherwise the result of the level line check from G.pEm to pPos
    on one collision area, number Sight_ck_cnt & 0x1F
 */
INT Sight_ck_dir(INT Hani, VECTOR* pPos);

/*
    runs the line check from G.pEm to pPos on the collision area of pPos
 */
UCHAR Line_ck_pos_area(VECTOR* pPos);

/*
    clears pSca_hit_data, runs the line check from G.pEm to pPos on the four
    collision areas and ORs the results
 */
INT Line_ck_pos(VECTOR* pPos);

/*
    runs the line check from G.pEm along the vector pTo - pFrom on the four
    collision areas and ORs the results. The check gets the low 16 bits of the
    address pFrom as its Type mask and Mode as the value a masked Type must
    equal
 */
UCHAR Line_ck_from_to(VECTOR* pTo, VECTOR* pFrom, UCHAR Mode);

/*
    runs the line check from G.pEm to the point 5000 from pPos, in the direction
    G.pEm faces, on the four collision areas. Clears pSca_hit_data first
 */
INT Line_ck_ahead(VECTOR* pPos);

/*
    runs the player sight check on four of every 16 calls, one collision area on
    each, and, when the fourth finds the player seen, stores his position in
    Dest_x/Dest_z. Sight_ck_cnt holds the call counter (bits 0-4) and in bit 5
    is set when one of those checks did not see him
    returns 1 or 0 on the fourth call (seen or not), otherwise 2

    declared as an INT function outside EM_SUB2.C: a character routine stores
    the result without a byte mask
 */
#ifdef EM_SUB2_C
UCHAR Sight_ck_pl(VOID);
#else
INT Sight_ck_pl(VOID);
#endif

/*
    when G.pEm stands at its floor's height, not on an object, over a drop,
    starts a fall and moves Ground and nFloor down by the drop. A falling work
    moves down each frame by Speed + Accel * time until it reaches Ground.
    Down_cnt bit 15 = falling, bits 13-14 floors dropped less one, bits 0-12
    time
 */
VOID Fall_move(SHORT Speed, SHORT Accel);

/*
    returns the side of a collision entry the position (pPos plus pOfs) lies on:
    0 or 0x800 below or above its x range, else 0xC00 or 0x400 below or above
    its z range, else 0xF00
 */
INT Sca_get_side_dir(VECTOR* pPos, SVECTOR* pOfs, SCA_DATA* pSca);

/*
    returns nonzero when pPos is within Len in x and z of pOfs taken through
    pMat
 */
INT L_box_ckXZM(MATRIX* pMat, VECTOR* pOfs, SHORT Len, VECTOR* pPos);

/*
    adds Step to the radii pAt_size->W and ->D of G.pEm. With Step positive
    as a signed value they are then limited to at most Size0 and Size1, with
    Step negative to at least them; the targets do not choose the direction.
    Returns 1, changing nothing, when both already equal their targets,
    otherwise 0
    declared without a parameter list outside EM_SUB2.C: a character routine
    passes a negative Step unconverted
 */
#ifdef EM_SUB2_C
INT At_size_move(USHORT Size0, USHORT Size1, USHORT Step);
#else
INT At_size_move();
#endif

/*
    moves G.pEm Speed forward and up by Up + Accel * Timer0. Returns that rise
    once the work is below Ground (and puts it there), otherwise returns 0 and
    counts Timer0 up
 */
INT Jump_move(SHORT Speed, SHORT Up, INT Accel, INT Ground);

/*
    searches the floors from that of pPos downward. Stops at the first with a
    collision entry at pPos whose Type is not 0, or, where Sca_get_floor_type
    gives 0 at pPos, with any entry anywhere on that floor. Returns its height,
    changed by the entry's step flags: bit 0, one floor higher; else bit 1,
    lower by 1 plus bits 2-3 floors; else bits 9-10, floor 7. *pFlg is set to 1
    when the bit 0 case or the bits 9-10 case applies, else 0. Returns 0 when no
    floor is found
    declared without a parameter list outside EM_SUB2.C: PLAYER passes its
    halfword R unconverted
 */
#ifdef EM_SUB2_C
SHORT Floor_high_ck(VECTOR* pPos, SHORT R, UCHAR* pFlg);
#else
SHORT Floor_high_ck();
#endif

/*
    does what Floor_high_ck does, but step flag bit 0 and bits 9-10 only set *pFlg
 */
SHORT Floor_high_ck2(VECTOR* pPos, SHORT R, UCHAR* pFlg);

/*
    searches the floors from that of pPos downward for one whose step flags at
    pPos have bit 0 or bits 9-10 and not bit 1. Returns the height one floor
    above it and sets *pFlg to 1; returns 0 with *pFlg 0 when there is none
 */
SHORT Step_high_ck(VECTOR* pPos, SHORT R, UCHAR* pFlg);

/*
    returns the height of floor Floor at pPos, or of a lower floor when the step
    flags say there is a drop
 */
SHORT Floor_drop_high(VECTOR* pPos, SHORT R, UCHAR Floor);

/*
    searches the floors from Floor - 1 down for something under pPos. On each,
    an object model (tested with R / 2; not the one whose position is pPos)
    gives the height of its top. A collision entry with Type bit 1 clear, whose
    Shape and Attr halfword shares a bit with Flags and which holds pPos with R
    off each side, gives the height one floor above its own. Returns 0 when
    there is neither. Flags bit 16 skips the object models
    declared as an INT function without a parameter list outside EM_SUB2.C
 */
#ifdef EM_SUB2_C
SHORT Sca_get_ground(VECTOR* pPos, SHORT R, INT Floor, INT Flags);
#else
INT Sca_get_ground();
#endif

#endif      // EM_SUB2_H
