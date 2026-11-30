/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCA.H
 */

#ifndef SCA_H
#define SCA_H

#include "DEF\TYPES.H"
#include "OM.H"

// the current work's turned hit offset
#define EM_OFS          (G.pEm->pAt_pos)

// collision entry
struct tagSCA_DATA
{
    USHORT W;       // width, along x
    USHORT D;       // depth, along z
    SHORT X;        // low x
    SHORT Z;        // low z
    UCHAR Shape;    // index into Sca_shape_rtn_tbl
    UCHAR Attr;     // set by Sca_id_set; bits tested against a collision pass's Attr
    // bits 12-15: floor (read signed); bits 8-11: kind, tested by the line checks, with bits 9-10
    // also step flags; Sca_type_set writes the high byte. low byte: bits 0-3 are step flags
    // (EM_SUB2, OM), bit 7 and bits 0-1 are used by Sca_ck_hit, and Sca_ck_type compares the whole
    // byte with its Id
    USHORT Type;
};

// collision header; the entries follow it
struct tagSCA_HEAD
{
    SHORT Cx;               // area split, x
    SHORT Cz;               // area split, z
    SCA_DATA* pArea[5];     // area n is pArea[n] up to pArea[n + 1]
};

// collision shape handler: pushes the position out of the entry
typedef ULONG (*SCA_RTN_FN)(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

// globals
extern SCA_RTN_FN Sca_shape_rtn_tbl[10];  // by SCA_DATA.Shape; Sca_init fills 1-9
extern OBJ_MODEL_WORK* ScaOm_ptr;         // room object being pushed out of a box entry
extern VECTOR Sca_ck_vec;                 // position copied by Sca_ck_hit

// prototypes

/*
    empty
 */
VOID Sca_nop0(VOID);

/*
    empty
 */
VOID Sca_nop1(VOID);

/*
    turns the area words of the room's collision header from entry counts into
    pointers, and fills the shape handler table
 */
VOID Sca_init(VOID);

/*
    returns -1 when the position is inside the entry grown by R, else the entry's
    shape
 */
INT Sca_get_id(SVECTOR* pPos, SCA_DATA* pSca, USHORT R);

/*
    returns Type with its low byte cleared, as a signed halfword, when Sca_ck_vec
    is inside the entry grown by R, else -1. pPos is not used
 */
INT Sca_get_type(SVECTOR* pPos, SCA_DATA* pSca, USHORT R);

/*
    returns the quadrant of pPos + pOfs relative to (Cx, Cz): bit 0 set for x below
    Cx, bit 1 for z below Cz
 */
ULONG Sca_get_area(VECTOR* pPos, SVECTOR* pOfs, LONG Cx, LONG Cz);

/*
    collides G.pEm with the entries of its floor in the quadrant of pPos. For
    each entry that Attr selects and whose rectangle, grown by the work's
    radius, holds the point, calls the shape handler, which may push G.pEm, and
    stores the entry and its direction in G.pEm. The others only set Be_flg 0x20
    when they have Type bit 7 and hold the point. Clears Be_flg 0x30 first and
    then does nothing when Be_flg bit 3 is set. Returns 1, with Be_flg 0x10 set,
    when a handler was called, whether or not it moved the work

    declared as an INT function outside SCA.C: a character routine stores the
    result without a byte mask
 */
#ifdef SCA_C
UCHAR Sca_ck_hit(VECTOR* pPos, USHORT R, UCHAR Attr);
#else
INT Sca_ck_hit(VECTOR* pPos, USHORT R, UCHAR Attr);
#endif

/*
    does the collision pass for a room object over the entries of its floor in
    its quadrant: each one that Attr selects and that holds it is applied as a
    box (Sca_hit_box_om), whatever its Shape. Returns 1 when there was one.
    Objects with OM_NO_HIT_TEST are not tested
 */
INT Sca_ck_hit_om(OBJ_MODEL_WORK* pOm, UCHAR Attr);

/*
    returns Type of the first entry on the floor that holds the position grown by
    R, else 0

    declared without a parameter list for EM_SUB2, which passes its arguments
    unconverted
 */
#ifdef EM_SUB2_C
INT Sca_get_floor_type();
#else
INT Sca_get_floor_type(VECTOR* pPos, SHORT R, UCHAR Floor);
#endif

/*
    returns 1 when an entry on the floor with the low Type byte Id holds the
    position grown by R, and stores the entry and its direction in G.pEm

    declared without a parameter list outside SCA.C: a character routine passes
    its radius unconverted
 */
#ifdef SCA_C
INT Sca_ck_type(VECTOR* pPos, SHORT R, UCHAR Floor, USHORT Id);
#else
INT Sca_ck_type();
#endif

/*
    does what Sca_get_floor_type does, but returns the Shape and Attr bytes of
    the entry as one halfword
 */
INT Sca_get_floor_shape(VECTOR* pPos, SHORT R, UCHAR Floor);

/*
    returns 1 when any entry of any area is on the given floor
 */
INT Sca_ck_floor(UCHAR Floor);

/*
    pushes the position, offset by G.pEm's hit offset, out of a box entry and
    returns 1. When neither push is opposite in sign to the movement from pOld
    and the position has moved, puts it back at pOld in x and z and returns 0
 */
ULONG Sca_hit_box(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a slanted wall from (X, Z + D) to (X + W, Z) that
    is solid on its +Z side; returns 1 when it pushed. When the old position was
    already on the solid side and the position is inside the entry's rectangle
    widened by R on the solid sides, the box edges on those sides push it
    instead, or it is put back at pOld and 0 returned; outside that rectangle
    nothing changes and 0 is returned
 */
ULONG Sca_hit_naname_a(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    does what Sca_hit_naname_a does, for a wall from (X, Z + D) to (X + W, Z) that
    is solid on its -Z side
 */
ULONG Sca_hit_naname_d(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    does what Sca_hit_naname_a does, for a wall from (X, Z) to (X + W, Z + D) that
    is solid on its +Z side
 */
ULONG Sca_hit_naname_b(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    does what Sca_hit_naname_a does, for a wall from (X, Z) to (X + W, Z + D) that
    is solid on its -Z side
 */
ULONG Sca_hit_naname_c(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a diamond entry, with one slanted edge in each
    quadrant about its centre
 */
ULONG Sca_hit_hishi(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a circular entry of diameter W
 */
ULONG Sca_hit_circle(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a rounded box that lies along x: a box in the
    middle and a circle at each end; no return value is set
 */
ULONG Sca_hit_koban_x(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a rounded box that lies along z: a box in the
    middle and a circle at each end; no return value is set
 */
ULONG Sca_hit_koban_z(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    does what Sca_hit_box does, for a room object, offsetting its position by
    its AT_SIZE's Ofs_x and Ofs_z, which are not turned by its facing
 */
ULONG Sca_hit_box_om(SCA_DATA* pSca, OBJ_MODEL_WORK* pOm, USHORT R);

/*
    returns 1 when the movement pVec from G.pEm crosses a diagonal of an entry of
    the area that is on the work's floor and has (Type & Mask) equal to Id, and
    stores the entry in the work

    declared without a parameter list for EM_SUB2, which passes its arguments
    unconverted
 */
#ifdef EM_SUB2_C
INT Sca_ck_line();
#else
INT Sca_ck_line(VECTOR* pVec, UCHAR Area, USHORT Mask, USHORT Id);
#endif

/*
    does what Sca_ck_line does, for a movement from pPos on floor Floor
    over the entries whose Type bits 8-11 are 3; the entry is not stored
 */
INT Sca_ck_line_pos(VECTOR* pVec, UCHAR Area, VECTOR* pPos, UCHAR Floor);

#endif      // SCA_H
