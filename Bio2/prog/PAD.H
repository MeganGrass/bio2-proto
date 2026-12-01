/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PAD.H
 */

#ifndef PAD_H
#define PAD_H

#include "DEF\TYPES.H"

// globals
extern USHORT Key_type0[];      // button masks of the 16 game keys, configuration 0
extern USHORT Key_type1[];      // button masks, configuration 1
extern USHORT Key_type2[];      // button masks, configuration 2
extern USHORT* Key_type[];      // the 16 button masks of each configuration
extern UCHAR Key_wait;          // key-repeat countdown

// prototypes

/*
    reads the pads into G.Padd and builds the 16 game-key bits from the masks
    of configuration G.SaveData.Key_idx, with the newly pressed bits of both.
    While STOP_PAD_LOCK is set, only KEY_PREV, KEY_NEXT, KEY_CONFIRM and
    KEY_CANCEL are kept

    sets SYS_PAD_REPEAT when a button of Main.Pad_rmask is newly pressed, and
    when the countdown Key_wait is found at 0; otherwise clears it. The
    countdown runs only while a button of the mask is held. For a button held
    down, the first repeat comes Pad_wait_time + 1 calls after the press and
    later ones every Pad_repeat_time + 1 calls
 */
VOID Pad_set(VOID);

/*
    sets the buttons that auto-repeat, the wait before the first repeat and the
    repeat interval
 */
VOID Pad_rep_set(ULONG Mask, UCHAR Wait, UCHAR Repeat);

#endif      // PAD_H
