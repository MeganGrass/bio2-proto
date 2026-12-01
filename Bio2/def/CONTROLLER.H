/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\CONTROLLER.H
 */

#ifndef CONTROLLER_H
#define CONTROLLER_H

// G.Padd -- the pad button bits as PadRead returns them (the high halfword holds the second pad)
#define PAD_L2        0x0001
#define PAD_R2        0x0002
#define PAD_L1        0x0004
#define PAD_R1        0x0008
#define PAD_TRIANGLE  0x0010
#define PAD_CIRCLE    0x0020
#define PAD_X         0x0040
#define PAD_SQUARE    0x0080
#define PAD_SELECT    0x0100
#define PAD_START     0x0800
#define PAD_UP        0x1000
#define PAD_RIGHT     0x2000
#define PAD_DOWN      0x4000
#define PAD_LEFT      0x8000

// G.Key -- the game keys, built from G.Padd by Pad_set with the masks of Key_type[]. Bits 10 and
// 11 are built too but have no name
#define KEY_UP          0x0001
#define KEY_RIGHT       0x0002
#define KEY_DOWN        0x0004
#define KEY_LEFT        0x0008
#define KEY_AIM_UP      0x0010  // up while aiming; pl_mv0a_pad tests it as up while pushing
#define KEY_AIM_DOWN    0x0020  // down while aiming
#define KEY_AIM_FIRE    0x0040  // fire while aiming
#define KEY_INSPECT     0x0080  // action: climb up or drop down, or use the area ahead
#define KEY_AIM         0x0100  // ready the weapon
#define KEY_RUN         0x0200  // with KEY_UP: run
#define KEY_PREV        0x1000  // menus and messages: left
#define KEY_NEXT        0x2000  // menus and messages: right
#define KEY_CONFIRM     0x4000  // menus and messages: accept
#define KEY_CANCEL      0x8000  // menus and messages: back out

#endif      // CONTROLLER_H
