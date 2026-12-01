/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CUT.H
 */

#ifndef CUT_H
#define CUT_H

#include "DEF\TYPES.H"

// cut region record of the room's pVcut table. The records of one cut stand together: the first
// is the region that bounds what is drawn in the cut (G.Cccut), the others are its switch
// regions (Cut_check). A record with Fcut 0xFF ends the table
struct tagVCUT
{
    UCHAR unk00;            // not read here
    UCHAR nFloor;           // player floor the switch region applies to, 0xFF = any floor
    UCHAR Fcut;             // cut the record belongs to
    UCHAR Tcut;             // cut switched to
    SHORT Xz[4][2];         // region quad, x/z pairs, in order around it
};

/*
    camera switching: when the player, on a record's floor, is inside a switch
    region of cut G.Next_cut_no, changes to that record's Tcut (the first match
    wins). The first record at G.Cccut_next is skipped
    declared without a parameter list: Game_loop passes an argument, which is
    not read
 */
VOID Cut_check();

/*
    makes "cut" the next cut (G.Next_cut_no) and points G.Cccut_next at its
    records; it draws nothing itself
    declared INT but returns no value
 */
INT Cut_change(ULONG cut);

/*
    returns the first VCUT record of a cut; the table must hold one
 */
VCUT* Ccut_serach(ULONG cut);

/*
    returns 1 when the point (pos[0], pos[2]), x and z, lies inside or on the
    convex quad cp->Xz, 0 otherwise. Only Xz is read. The corners must go around
    the quad clockwise as seen with +x to the right and +z upward
 */
INT Hit_ck_point4(LONG* pos, VCUT* cp);

#endif      // CUT_H
