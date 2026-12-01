/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CLUT.H
 */

#ifndef CLUT_H
#define CLUT_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// a block of CLUT entries in RAM, one of which Clut_load copies to VRAM
struct tagCLUT_SRC
{
    UCHAR unk00;        // first byte of the block's header, no other use found
    UCHAR Num;          // CLUT width in units of 8 colours
    USHORT Y;           // entry loaded; entries are Num * 8 words apart
    USHORT unk04;       // cleared by Clut_src_set, no other use found
    UCHAR unk06[2];     // unused
    ULONG* Adr;         // CLUT data
};

// a VRAM move of one line of part of a CLUT
struct tagCLUT_MOVE
{
    DR_MOVE Move[2];    // move packet, one per display buffer
    USHORT Clut;        // source position: pixel x in bits 0-5 (not scaled by 16), y in bits 6-14
    UCHAR W;            // width copied
    UCHAR unk33[3];     // unused
    SHORT Ofs;          // step; times W gives the source x offset
};

// prototypes

// nothing in the project calls the functions of CLUT.C

/*
    queues a VRAM move of one line, pm->W wide, from the CLUT at step pm->Ofs (on
    the next line past 256 pixels) to (x, y). The move goes in slot 0 of Ot2, so
    it is made before Ot1 and Ot0 are drawn
 */
VOID Clut_move(CLUT_MOVE* pm, SHORT x, SHORT y);

/*
    sets up a CLUT_SRC from a two byte header; the CLUT data starts four bytes in
 */
VOID Clut_src_set(CLUT_SRC* s, UCHAR* data);

/*
    loads entry Y of a CLUT block to VRAM at (x, y) and waits for it: Num * 8
    colours wide, one line when that is below 256, else two
 */
VOID Clut_load(CLUT_SRC* s, SHORT x, SHORT y);

/*
    loads the pixels of a TIM image to the VRAM rectangle rect. For a TIM with a
    CLUT the load starts three words into the pixel data
 */
VOID Tim_pixel_load(ULONG* tim, RECT* rect);

#endif      // CLUT_H
