/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SABUN.H
 */

#ifndef SABUN_H
#define SABUN_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"

// globals
extern SVECTOR SA_sv0;      // vector of the first frame being blended
extern SVECTOR SA_sv1;      // vector of the second frame being blended
extern SHORT* S_dat0;       // read position or table of the first frame
extern SHORT* S_dat1;       // read position or table of the second frame
extern ULONG* pT_head;      // pTmd of the part
extern SVECTOR* pOrg_sv;    // vertex being written
extern UCHAR* ko_link_ptr;  // start of the skeleton's child table
extern ULONG* link_ptr;     // child table entry of the part: child count (low half), list offset
extern UCHAR* kodata;       // next child part number
extern UCHAR Sa_unk_a9[0x20]; // unknown; no code names it
extern UCHAR Sa_unk_k9[4];    // unknown; no code names it

// prototypes

/*
    sets up shape morphing for pEm: stores the morph data pSa in pEm->pSa_dat
    and gives each body part that has one its entry. The data starts with three
    words: a mask of those parts (bit n = part n), then where the two frames of
    part positions are (see Sa_parts_mod). The entries, two words each, follow
    in part order. With a mask of 0 the parts are left unchanged; otherwise
    every part's entry pointer is set or cleared, and Key_rot.pad (the blend
    weight) and unk80 are cleared
 */
VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa);

/*
    morphs one part between two shapes: sets the vertices of its triangle object
    (Model.pTmd) to a blend of the two frames in its morph data, with weight
    pP_ptr->Key_rot.pad / 4096 on the second, and sets the positions of its
    child parts to the same blend of their two stored positions. The results replace the vertices (in the model data
    itself, so works that share the model see them too) and the positions.
    pP_ptr must be a part of G.pEm that has a morph data entry; its child table
    entry is read without a check

    declared without a parameter list outside SABUN.C: EM30 passes a second
    argument, which is not read
 */
#ifdef SABUN_C
VOID Sa_parts_mod(PARTS_W* pP_ptr);
#else
VOID Sa_parts_mod();
#endif

/*
    blends pHdr[1] short vectors (at least one):
    pDst = (pA * Rate + pB * (0x1000 - Rate)) >> 12. The three pointers are never
    set. Unused
 */
VOID Sa_vec_blend(ULONG* pHdr, LONG Rate);

#endif      // SABUN_H
