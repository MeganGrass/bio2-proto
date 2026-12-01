/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SLD.H
 */

#ifndef SLD_H
#define SLD_H

#include "DEF\TYPES.H"

// prototypes

// the functions are in ASM.S. Desld unpacks LZ-compressed data that is fed to it through the
// scratchpad, 0x400 bytes at a time; the token format is described there

/*
    starts a stream: the input begins 6 bytes into the first scratchpad window;
    pBuf receives the output
 */
VOID Desld_init(ULONG* pBuf);

/*
    decodes the current 0x400-byte window; returns 0 when it needs the next one, or
    0xFFFF at the end marker. The caller puts each following 0x400 bytes of input
    in the scratchpad before calling again. The output size is not checked
 */
LONG Desld_proc(VOID);

/*
    copies n bytes, rounded up to a multiple of 16 and at least 16, a word at a
    time; both addresses must be word aligned
 */
VOID memcpy16(VOID* dst, VOID* src, ULONG n);

#endif      // SLD_H
