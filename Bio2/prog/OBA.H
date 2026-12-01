/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\OBA.H
 */

#ifndef OBA_H
#define OBA_H

#include "DEF\TYPES.H"

// hit size of a work (pAt_size). For the player and the enemies the Oba_* routines take it as an
// upright cylinder whose two radii may differ; the room object routines (OMA.C) take an object's as a
// box with half sizes W and D along x and z, which is not turned
struct tagAT_SIZE
{
    SHORT Ofs_x;            // offset of the centre from the work's position, x
    SHORT Ofs_y;            // offset of the centre, y
    SHORT Ofs_z;            // offset of the centre, z
    USHORT W;               // radius along x: for a turned cylinder, the way the work faces
    USHORT At_h;            // half height
    USHORT D;               // radius along z: for a turned cylinder, to the sides
};

// turned hit offset of a work (pAt_pos)
struct tagAT_POS
{
    SHORT Atw_x;            // AT_SIZE.Ofs_x and Ofs_z turned by the work's facing, x
    SHORT y;                // AT_SIZE.Ofs_y
    SHORT Atw_z;            // the turned offset, z
    SHORT unk06[3];         // not read; cleared along with an enemy's offset
};

// globals
extern AT_SIZE Oba_unused_at_size;  // unused

// prototypes

/*
    collision of two works: tests their hit cylinders against each other and
    pushes pEm2 out of pEm1 in x and z; returns 1 when they overlapped. When
    the two radii of a work differ, the radius used depends on the direction to
    the other work: W at the work's facing, going to D at a quarter turn from it
    by the sine or cosine. The direction is worked out with the wrong sign for
    the heading, so this holds only for a work that faces along x or z

    when the two would not have overlapped in y with pEm2 at its height of the
    last frame, an axis on which pEm2 has crossed pEm1's position since that
    frame is pushed back the way pEm2 came. An overlap with the player as pEm1
    sets AT_HIT_FLG_PL in pEm2's At_hit_flg; any other overlap stores pEm1 in
    pEm2's pAt_hit_em and sets AT_HIT_FLG_EM

    nothing is tested when either has Be_flg bit 1, both have bit 12, or pEm2
    has bit 2

    declared as an INT function outside OBA.C: those callers use the result
    without a byte mask
 */
#ifdef OBA_C
UCHAR Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);
#else
INT Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2);
#endif

/*
    turns the work's hit offset by its facing and clears its At_hit_flg
 */
VOID Oba_set_ofs(ENEMY_WORK* pEm);

/*
    pushes G.pEm out of every other active enemy; returns the OR of the hit
    results
 */
UCHAR Oba_ck_em(VOID);

/*
    returns 1 when the point pV, with radius R, reaches into the work's hit
    cylinder: its horizontal distance from the axis is below the work's radius
    plus R, and its height from the centre below the half height plus R. The
    radius toward the point is found as in Oba_ck_hit. Be_flg is not tested
 */
ULONG Oba_ck_at(ENEMY_WORK* pEm, VECTOR* pV, USHORT R);

/*
    tests the point pV against every active enemy and the player; returns the
    OR of the results
    declared without a parameter list, returning INT, for ESP_R.C: its calls
    take an int result and pass their arguments unconverted
 */
#ifdef ESP_R_C
INT Oba_ck_em_at();
#else
UCHAR Oba_ck_em_at(VECTOR* pV, USHORT R);
#endif

#endif      // OBA_H
