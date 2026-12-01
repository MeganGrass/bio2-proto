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

// collision entry: a shape inside a rectangle in x/z, on one floor
struct tagSCA_DATA
{
    USHORT W;       // width, along x
    USHORT D;       // depth, along z
    SHORT X;        // low x
    SHORT Z;        // low z
    // 1 box, 2 diamond, 3 circle, 4-7 slanted walls a, b, c, d, 8 and 9 rounded box along x and z
    UCHAR Shape;    // index into Sca_shape_rtn_tbl
    // Sca_ck_hit and Sca_ck_hit_om act on an entry that shares a bit with their Attr argument.
    // The calls pass 1 for the player, 2 for room objects, 4 for enemies, and 8 for a crawling
    // zombie or an em2B on the ceiling. Sca_get_ground tests it too (its Flags, bits 8-15)
    UCHAR Attr;    // which collision passes it stops; also written by Sca_id_set
    // bits 12-15: floor (read signed). Bits 8-11: kind, tested by the line checks; bits 9-10 also
    // act as step flags. Sca_type_set writes this high byte. In the low byte bits 0-3 are step
    // flags (bit 0: climb up, bit 1: drop, bits 2-3: floors dropped less one), Sca_ck_hit also
    // uses bits 0-1 and bit 7, and Sca_ck_type compares the whole byte with its Id
    USHORT Type;    // floor, kind and flags
};

// collision header; the entries follow it. The room is split at (Cx, Cz) into four quadrants,
// numbered as Sca_get_area returns them, and each has its own run of entries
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
extern VECTOR Sca_ck_vec;                 // position copied by Sca_ck_hit, read by Sca_get_type
extern UCHAR Sca_unk_f[4];                // unknown; no code names it

// prototypes

/*
    empty; not called
 */
VOID Sca_nop0(VOID);

/*
    empty; not called
 */
VOID Sca_nop1(VOID);

/*
    prepares the collision data of the room just loaded: turns the area words of
    its header from entry counts into pointers, and fills the shape handler
    table (entry 0 is not filled)
 */
VOID Sca_init(VOID);

/*
    returns -1 when the position is inside the entry's rectangle grown by R,
    edges included, else the entry's shape. Not called
 */
INT Sca_get_id(SVECTOR* pPos, SCA_DATA* pSca, USHORT R);

/*
    returns Type with its low byte cleared, as a signed halfword, when Sca_ck_vec
    is inside the entry grown by R, else -1. pPos is not used. Not called
 */
INT Sca_get_type(SVECTOR* pPos, SCA_DATA* pSca, USHORT R);

/*
    returns the quadrant of pPos + pOfs relative to (Cx, Cz) in x/z: bit 0 set
    for x below Cx, bit 1 for z below Cz
 */
ULONG Sca_get_area(VECTOR* pPos, SVECTOR* pOfs, LONG Cx, LONG Cz);

/*
    the room collision of G.pEm, for the point pPos plus its turned hit offset:
    tests the entries of its floor in the quadrant of that point. For each entry
    that Attr selects and whose rectangle, grown by the radius, holds the point,
    calls the shape handler, which may push G.pEm's own position, and stores the
    entry in pSca_hit_data and its direction in Sca_info. The radius is R, or,
    when the work's radii W and D differ, one blended from them. An entry Attr
    does not select only sets Be_flg 0x20, when it has Type bit 7 and holds the
    point. Clears Be_flg 0x30 first; when Be_flg bit 3 is set it does nothing
    more. Otherwise it also clears pSca_hit_data and Sca_info bits 0-3.
    Returns 1, with Be_flg 0x10 set, when a handler was called, whether or not
    it moved the work

    declared as an INT function outside SCA.C: an enemy routine stores the
    result without a byte mask
 */
#ifdef SCA_C
UCHAR Sca_ck_hit(VECTOR* pPos, USHORT R, UCHAR Attr);
#else
INT Sca_ck_hit(VECTOR* pPos, USHORT R, UCHAR Attr);
#endif

/*
    the room collision of a room object, over the entries of its floor in the
    quadrant of its position plus its hit offset: each one that Attr selects
    and whose rectangle, grown by the object's half size, holds that point is
    applied as a box (Sca_hit_box_om), whatever its Shape. Returns 1 when there
    was one. Objects with OM_NO_HIT_TEST are not tested
 */
INT Sca_ck_hit_om(OBJ_MODEL_WORK* pOm, UCHAR Attr);

/*
    looks for the collision data under a point: returns Type of the first entry,
    among those of the quadrant of pPos, that is on floor Floor and whose
    rectangle, grown by R on each side (shrunk for a negative R), holds pPos;
    else 0

    declared without a parameter list for EM_SUB2, which passes its arguments
    unconverted
 */
#ifdef EM_SUB2_C
INT Sca_get_floor_type();
#else
INT Sca_get_floor_type(VECTOR* pPos, SHORT R, UCHAR Floor);
#endif

/*
    like Sca_get_floor_type, but only takes an entry whose low Type byte is Id:
    returns 1 when there is one, storing it in G.pEm's pSca_hit_data and its
    direction in Sca_info, else 0

    declared without a parameter list outside SCA.C: an enemy routine passes
    its radius unconverted
 */
#ifdef SCA_C
INT Sca_ck_type(VECTOR* pPos, SHORT R, UCHAR Floor, USHORT Id);
#else
INT Sca_ck_type();
#endif

/*
    does what Sca_get_floor_type does, but returns the Shape (low byte) and Attr
    (high byte) of the entry as one halfword. Not called
 */
INT Sca_get_floor_shape(VECTOR* pPos, SHORT R, UCHAR Floor);

/*
    returns 1 when any entry of any area is on the given floor
 */
INT Sca_ck_floor(UCHAR Floor);

// the shape handlers (Sca_hit_*, except Sca_hit_box_om) work on the point pPos plus G.pEm's
// turned hit offset and a shape grown by R, and move pPos in x and z. Sca_ck_hit has tested
// that the grown rectangle holds the point: the box handler and the slanted push of the wall
// handlers do not test it again. pOld is the position of the last frame; the diamond and circle
// handlers do not read it

/*
    box handler: moves the point to 18 beyond an edge of the grown rectangle and
    returns 1, taking the nearer side on each axis. A push opposite in sign to
    the movement from pOld on its axis points back the way the point came (no
    movement counts as positive). When just one of the two does and it is at
    most 400, only that one is made; when one or both do otherwise, the shorter
    push is made. When neither does, the shorter push is made if the position
    has not moved in x or z; else it is put back at pOld in x and z and 0 is
    returned
 */
ULONG Sca_hit_box(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a slanted wall from (X, Z + D) to (X + W, Z) that
    is solid on its +Z side; returns 1 when it pushed. The push is square to the
    wall moved out into the open side, to run from (X - R, Z + D) to
    (X + W, Z - R). When the old position was already on the solid side of the
    wall itself and the point is inside the entry's rectangle widened by R on
    the solid sides, the box edges on those sides push it instead, or it is put
    back at pOld and 0 returned; outside that rectangle nothing changes and 0 is
    returned. Nothing happens either when the point is not past the moved wall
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
    quadrant about its centre. The grown diamond has its tips R beyond the
    middle of each side of the rectangle; the push is square to the edge.
    Returns 1 when it pushed, else 0
 */
ULONG Sca_hit_hishi(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a circular entry of diameter W, centred half of W
    from its low x and low z (D is not used), straight away from the centre.
    Returns 1 when the point was inside the grown circle, else 0
 */
ULONG Sca_hit_circle(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    pushes the position out of a rounded box that lies along x, with round ends
    of diameter D: between the centres of the end circles as a box
    (Sca_hit_box), beyond them as a circle. No return value is set
 */
ULONG Sca_hit_koban_x(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    does what Sca_hit_koban_x does, for a rounded box that lies along z, with
    round ends of diameter W
 */
ULONG Sca_hit_koban_z(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R);

/*
    does what Sca_hit_box does, for a room object: moves its position (M.t),
    with Old_x and Old_z as the old one, and offsets it by its AT_SIZE's Ofs_x
    and Ofs_z, which are not turned by its facing
 */
ULONG Sca_hit_box_om(SCA_DATA* pSca, OBJ_MODEL_WORK* pOm, USHORT R);

/*
    line check: returns 1 when the straight movement pVec in x/z, starting at
    G.pEm's position, crosses a diagonal of an entry of area Area (low 5 bits
    used) that is on the work's floor and has (Type & Mask) equal to Id, and
    stores the first such entry in pSca_hit_data; else 0. A line that goes
    right through a rectangle crosses at least one of its diagonals; Shape and
    Attr are not looked at. Works in units of 18. The corners are held as
    unsigned halfwords while the position is signed, so the test goes wrong for
    entries that reach negative coordinates (of -18 or less)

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
    over the entries whose Type bits 8-11 are 3; the entry is not stored. Not
    called
 */
INT Sca_ck_line_pos(VECTOR* pVec, UCHAR Area, VECTOR* pPos, UCHAR Floor);

#endif      // SCA_H
