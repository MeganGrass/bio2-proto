/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\OVERLAY.H
 */

#ifndef OVERLAY_H
#define OVERLAY_H

#include "DEF\TYPES.H"

// overlay IDs: the first word of each overlay file
#define OVL_ID_TITLE    0x0E
#define OVL_ID_STAGE1   0x0F
#define OVL_ID_STAGE2   0x10
#define OVL_ID_STAGE3   0x11
#define OVL_ID_STAGE4   0x12
#define OVL_ID_STAGE5   0x13
#define OVL_ID_STAGE6   0x14

// put this first in the overlay's source, so that the ID is the first word of the overlay's .rdata
#define OVERLAY_ID(name) const ULONG Ovl_id_##name = OVL_ID_##name

#endif      // OVERLAY_H
