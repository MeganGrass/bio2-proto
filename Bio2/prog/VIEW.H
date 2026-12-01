/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\VIEW.H
 */

#ifndef VIEW_H
#define VIEW_H

#include "DEF\TYPES.H"
#include "ROOM.H"

// globals
extern MATRIX Shitai_light_mat;     // light direction matrix of the lit models, a light per row
extern MATRIX Shitai_color_mat;     // light colour matrix, a light per column
extern MATRIX GsWSMATRIX;           // world-to-screen matrix, set by Set_view

// prototypes

/*
    builds in GsWSMATRIX the world-to-screen matrix of a camera at pCut->View_p
    looking toward pCut->View_r (y down, without roll). The two points must
    differ. The projection distance (ViewR) is not set here
 */
VOID Set_view(RCUT* pCut);

/*
    sets up the three lights of the current cut for an object at pV, in the two
    light matrices, and loads the cut's ambient colour as the GTE's back colour.
    The caller loads the matrices
 */
VOID Set_light(VECTOR* pV);

/*
    stores light No: pLig, the way the light travels (any length), goes into row
    No of the light matrix, normalised, reversed and scaled by the cut's Mag;
    pRgb goes into column No of the colour matrix, times 16
 */
VOID Set_Light_data(ULONG No, VECTOR* pLig, UCHAR* pRgb);

#endif      // VIEW_H
