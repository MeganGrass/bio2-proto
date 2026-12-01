/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\MEM_OVL.H
 */

#ifndef MEM_OVL_H
#define MEM_OVL_H

#include "DEF\TYPES.H"

// globals: load-address cells, constant pointers; Ld_task_tbl refers to the overlay ones
extern ULONG* const Rview_adr;      // end of main RAM, unused
extern ULONG* const Block_adr;      // end of main RAM, unused
extern ULONG* const Floor_adr;      // end of main RAM, unused
extern ULONG* const T_Psp_adr;      // end of main RAM, unused
extern ULONG* const Light_adr;      // end of main RAM, unused
extern ULONG* const Sc_atari_adr;   // end of main RAM, unused
extern ULONG* const T_Snd_adr;      // end of main RAM, unused
extern ULONG* const T_Esp_adr;      // end of main RAM, unused
extern ULONG* const T_em_set_adr;   // end of main RAM, unused
extern ULONG* const T_sce_at_adr;   // end of main RAM, unused
extern ULONG* const Title_adr;      // TITLE.BIN load destination
extern ULONG* const Stage1_adr;     // STAGE1.BIN load destination
extern ULONG* const Stage2_adr;     // STAGE2.BIN load destination; Ld_task_tbl uses it for STAGE3.BIN too
extern ULONG* const Stage3_adr;     // overlay load address, unused
extern ULONG* const Stage4_adr;     // STAGE4.BIN load destination
extern ULONG* const Stage5_adr;     // STAGE5.BIN load destination
extern ULONG* const Stage6_adr;     // STAGE6.BIN load destination
extern ULONG* const Sbss_adr;       // start of .sbss, unused

#endif      // MEM_OVL_H
