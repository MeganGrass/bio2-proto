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

// record of ROOM_WORK.pBlock; record n holds the rectangle of area n. The areas are the
// rectangles Root_ck routes through; the links are 16-bit masks and kara_rootck's stacks hold
// 16 entries, so a room can have at most 16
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
    route search: sets the point G.pEm should walk to next (Dest_x / Dest_z) to
    get to pDest through the room's areas, or, with Mode not 0, to the middle of
    area Dest_area. Returns 1 when it set the point, 2 when it left it alone.
    Every call counts Root_ck_cnt down; it returns 2 at once when bit 7 of the
    result is set or Routine_0 is 4. When G.pEm is in the target's area the
    point is the target and every such call sets it. Otherwise a route is only
    computed on the call that brings the count to 0 (one in seven). When that
    search finds no route, the point copied is whatever G.Root_dest_x / _z last
    held, possibly another work's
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
    returns the number of the area that holds (X, Z), the highest one when
    several do, or 0xFF. Each area includes its low edges, not its high ones.
    The room must have areas: with none, the search runs on backward from the
    table through 65536 records unless one matches
 */
INT Guide_check(SHORT X, SHORT Z);

/*
    for two areas that share an edge, stores in (pX, pZ) the middle of the part
    of the edge both cover; returns 1 when the edge runs along z, 0 when it runs
    along x. When the z edges do not meet, it takes an x edge without testing
    further
 */
INT Nari_pos_ck(USHORT From, USHORT To, SHORT* pX, SHORT* pZ);

/*
    does what Nari_pos_ck does, but takes G.pEm's own coordinate along the edge
    when that is more than twice its radius (pAt_size->W) inside both ends of
    the shared part, so that it can walk straight on
 */
INT Nari_pos_ck_em(USHORT From, USHORT To, SHORT* pX, SHORT* pZ);

/*
    searches every path through linked areas, depth first, for the shortest route
    from area From (where G.pEm is) to the point (X, Z) in area To, and leaves
    the first waypoint of the best route in G.Root_dest_x / Root_dest_z and the
    area that waypoint enters in G.Root_area_no. Waypoints lie on shared edges:
    the last step uses Nari_pos_ck_em, the others Nari_pos_ck, so the first
    waypoint is moved toward G.pEm only when To is next to From. When From is To,
    stores (X, Z) and To; with no route, leaves them unchanged. Neither number
    is checked: with To 0xFF no route is found, and with From 0xFF links are
    read from beyond the table
 */
VOID kara_rootck(UCHAR From, UCHAR To, SHORT X, SHORT Z);

#endif      // ROOT_CK_H
