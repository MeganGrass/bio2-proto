/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STAGE.H
 */

#ifndef STAGE_H
#define STAGE_H

#include "DEF\TYPES.H"

// the table at the head of each stage unit that enemy sources read. Each STAGEn.C defines it, static, ahead of the
// sources it includes, by including DEF\EM_LIFE.H
extern USHORT Em_life_tbl[40][16];      // life an enemy starts with, by Id - 0x10 and a random number 0-15

#endif      // STAGE_H
