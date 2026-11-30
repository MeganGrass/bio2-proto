/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ROOT_CK.H
 */

#ifndef ROOT_CK_H
#define ROOT_CK_H

#include "DEF\TYPES.H"

// record of ROOM_WORK.pBlock; record n holds the rectangle of area n
struct tagROOT_AREA
{
    USHORT Num;     // number of areas (read from record 0 only)
    USHORT Link;    // mask of neighbour areas; area n uses that of record n + 1
    SHORT X0;       // low x of the area
    SHORT Z0;       // low z
    SHORT X1;       // high x
    SHORT Z1;       // high z
};

#define BLOCK   ((ROOT_AREA*)G.pRoom->pBlock)

// globals
extern UCHAR Em_cur_area_id;    // area of the current work
extern UCHAR Em_dst_area_id;    // area it is routed to

// prototypes

/*
    sets the destination of G.pEm for walking toward pDest through the room's
    areas; with Mode not 0, toward the middle of area Dest_area. Returns 2
    without doing so when Root_ck_cnt bit 7 is set or Routine_0 is 4. In the
    target's area it sets the destination at once and returns 1; else it
    computes a route only when the countdown in Root_ck_cnt reaches 0 (returns
    1), and returns 2 until then
    declared without a parameter list outside ROOT_CK.C: the zombie's overlay
    source passes its Mode unconverted
 */
#ifdef ROOT_CK_C
INT Root_ck(VECTOR* pDest, UCHAR Dest_area, UCHAR Mode);
#else
INT Root_ck();
#endif

/*
    returns a random area number, or 0xFF when the room has no areas
 */
INT Rnd_area(VOID);

/*
    returns the number of the area that holds (X, Z), or 0xFF. The room must
    have areas: with none, the search runs on past the table
 */
INT Guide_check(SHORT X, SHORT Z);

/*
    stores the middle of the edge that two areas share in (pX, pZ); returns 1 when
    the edge runs along z, 0 when it runs along x
 */
INT Nari_pos_ck(USHORT From, USHORT To, SHORT* pX, SHORT* pZ);

/*
    does what Nari_pos_ck does, but takes the coordinate of G.pEm along the edge
    when it is inside the edge by more than twice its radius
 */
INT Nari_pos_ck_em(USHORT From, USHORT To, SHORT* pX, SHORT* pZ);

/*
    searches the room's areas depth first for the shortest route from area From
    to area To, and leaves the first waypoint of the best route in G.Root_dest_x
    / Root_dest_z and the area that waypoint enters in G.Root_area_no. When From
    is To, stores (X, Z) and To; with no route, leaves the destination unchanged
 */
VOID kara_rootck(UCHAR From, UCHAR To, SHORT X, SHORT Z);

#endif      // ROOT_CK_H
