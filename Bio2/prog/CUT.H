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

// cut region record of the room's pVcut table
struct tagVCUT
{
    UCHAR unk00;            // not read here
    UCHAR nFloor;           // player floor the switch region applies to, 0xFF = any floor
    UCHAR Fcut;             // cut the record belongs to
    UCHAR Tcut;             // cut switched to
    SHORT Xz[4][2];         // region quad, x/z pairs
};

/*
    changes the cut when the player is inside a switch region of the next cut
    declared without a parameter list: Game_loop passes an argument, which is
    not read
 */
VOID Cut_check();

/*
    makes "cut" the next cut and looks up its switch records
    declared INT but returns no value
 */
INT Cut_change(ULONG cut);

/*
    returns the first VCUT record of a cut; the table must hold one
 */
VCUT* Ccut_serach(ULONG cut);

/*
    returns 1 when the x and z of pos lie inside the four-point region of a
    VCUT record, 0 otherwise
 */
INT Hit_ck_point4(LONG* pos, VCUT* cp);

#endif      // CUT_H
