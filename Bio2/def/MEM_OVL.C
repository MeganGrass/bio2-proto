/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\MEM_OVL.C
 */

#include "DEF\TYPES.H"
#include "DEF\MEM_OVL.H"

// the start of .sbss, a label that SBSS.S puts there
// extern kept: it marks a place in the link, so no module's header owns it
extern ULONG __sbss_obj;

ULONG* const Rview_adr = (ULONG*)RAM_END_ADDR;          // end of main RAM, unused
ULONG* const Block_adr = (ULONG*)RAM_END_ADDR;          // end of main RAM, unused
ULONG* const Floor_adr = (ULONG*)RAM_END_ADDR;          // end of main RAM, unused
ULONG* const T_Psp_adr = (ULONG*)RAM_END_ADDR;          // end of main RAM, unused
ULONG* const Light_adr = (ULONG*)RAM_END_ADDR;          // end of main RAM, unused
ULONG* const Sc_atari_adr = (ULONG*)RAM_END_ADDR;       // end of main RAM, unused
ULONG* const T_Snd_adr = (ULONG*)RAM_END_ADDR;          // end of main RAM, unused
ULONG* const T_Esp_adr = (ULONG*)RAM_END_ADDR;          // end of main RAM, unused
ULONG* const T_em_set_adr = (ULONG*)RAM_END_ADDR;       // end of main RAM, unused
ULONG* const T_sce_at_adr = (ULONG*)RAM_END_ADDR;       // end of main RAM, unused
ULONG* const Title_adr = (ULONG*)OVERLAY_LOAD_ADDR;     // TITLE.BIN load destination
ULONG* const Stage1_adr = (ULONG*)OVERLAY_LOAD_ADDR;    // STAGE1.BIN load destination
ULONG* const Stage2_adr = (ULONG*)OVERLAY_LOAD_ADDR;    // STAGE2.BIN and STAGE3.BIN load destination
ULONG* const Stage3_adr = (ULONG*)OVERLAY_LOAD_ADDR;    // overlay load address, unused
ULONG* const Stage4_adr = (ULONG*)OVERLAY_LOAD_ADDR;    // STAGE4.BIN load destination
ULONG* const Stage5_adr = (ULONG*)OVERLAY_LOAD_ADDR;    // STAGE5.BIN load destination
ULONG* const Stage6_adr = (ULONG*)OVERLAY_LOAD_ADDR;    // STAGE6.BIN load destination
ULONG* const Sbss_adr = &__sbss_obj;                    // start of .sbss, unused
