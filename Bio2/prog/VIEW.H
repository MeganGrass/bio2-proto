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
extern MATRIX Shitai_light_mat;     // light direction matrix
extern MATRIX Shitai_color_mat;     // light colour matrix
extern MATRIX GsWSMATRIX;           // world-to-screen matrix of the current cut

// prototypes

/*
    builds in GsWSMATRIX the world-to-screen matrix of a view from pCut->View_p
    toward pCut->View_r
 */
VOID Set_view(RCUT* pCut);

/*
    sets the three lights and the ambient colour of the current cut for an object at pV
 */
VOID Set_light(VECTOR* pV);

/*
    stores light No: its direction in the light matrix and its colour in the colour
    matrix
 */
VOID Set_Light_data(ULONG No, VECTOR* pLig, UCHAR* pRgb);

#endif      // VIEW_H
