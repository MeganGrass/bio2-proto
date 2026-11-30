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
extern SVECTOR SA_sv0;      // difference vector of the first frame
extern SVECTOR SA_sv1;      // difference vector of the second frame
extern SHORT* S_dat0;       // read position of the first frame
extern SHORT* S_dat1;       // read position of the second frame
extern ULONG* pT_head;      // pTmd of the part
extern SVECTOR* pOrg_sv;    // vertex being written
extern UCHAR* ko_link_ptr;  // start of the KO link data
extern ULONG* link_ptr;     // KO link entry of the part: part count (low half), list offset
extern UCHAR* kodata;       // list of linked part numbers

// prototypes

/*
    gives each body part of pEm its entry of the vertex difference data pSa. The
    first word is a mask of the parts that have one; their entries, two words
    each, follow the third word. Stores pSa in pEm->pSa_dat. With a mask of 0
    the parts are left unchanged; otherwise their Key_rot.pad and unk80 are
    cleared too
 */
VOID Sa_dat_set(ENEMY_WORK* pEm, ULONG* pSa);

/*
    blends two frames of a part's vertex difference data, with weight
    pP_ptr->Key_rot.pad on the second, into the part's vertices; then does the
    same for the positions of the parts that its KO link entry lists. pP_ptr
    must be a part of G.pEm that has an entry. The results replace the vertices
    and positions.

    declared without a parameter list outside SABUN.C: a character routine
    passes a second argument, which is not read
 */
#ifdef SABUN_C
VOID Sa_parts_mod(PARTS_W* pP_ptr);
#else
VOID Sa_parts_mod();
#endif

/*
    blends pHdr[1] short vectors: pDst = (pA * Rate + pB * (0x1000 - Rate)) >> 12.
    The three pointers are never set. Unused
 */
VOID Sa_vec_blend(ULONG* pHdr, LONG Rate);

#endif      // SABUN_H
