/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PSP.H
 */

#ifndef PSP_H
#define PSP_H

#include "DEF\TYPES.H"

// work of one background priority sprite: a piece cut for the camera view and drawn at a fixed
// place in the ordering table of the 3D scene, so that it can cover what lies behind it
struct tagPSP
{
    UCHAR be_flg;   // bit 0: shown
    UCHAR id;       // group number, from 1, compared by Psp_ctr
    SHORT otz;      // ordering table entry in Ot1
};

// globals
extern PSP* pPsp_wk_ary;        // priority sprite work table of the room, in free work
extern TSPRT* pPsp_prim[2];     // primitive tables, one per display buffer

// prototypes

/*
    takes the priority sprite work table and the primitive tables of both display
    buffers from free work
 */
VOID Psp_init0(VOID);

/*
    builds the priority sprite work and primitives of the current cut from its
    sprite table
 */
VOID Psp_set(VOID);

/*
    adds the shown priority sprites of this display buffer to Ot1
 */
VOID Psp_trans(VOID);

/*
    sets be_flg of every priority sprite of group Id to St

    declared without a parameter list for SCE2, which passes its arguments
    unconverted; the INT result is never set
 */
#ifdef SCE2_C
INT Psp_ctr();
#else
INT Psp_ctr(UCHAR Id, UCHAR St);
#endif

#endif      // PSP_H
