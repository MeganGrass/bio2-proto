/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SUB.H
 */

#ifndef SUB_H
#define SUB_H

#include "DEF\TYPES.H"

// lights of one cut (ROOM_WORK.pLight[Cut_no]), as Set_light reads them
struct tagLIGHT_CUT_DATA
{
    UCHAR Mag;          // factor on the light direction matrix
    UCHAR Mode[3];      // per light: 0 = at Pos, fading with the x, z distance from it
    UCHAR Col[3][3];    // colour per light: red, green, blue
    UCHAR Ambient[3];   // ambient colour: red, green, blue
    SHORT Pos[3][3];    // per light: x, y, z of its position, or when Mode is not 0 the way it shines
    USHORT L[3];        // per light with Mode 0: distance at which it has faded to nothing
};

// prototypes

/*
    fills a VRAM rectangle with black
 */
VOID Vram_clr(USHORT x, USHORT y, USHORT w, USHORT h);

/*
    copies r bytes from q to p, at least one
 */
VOID Memcpy(VOID* p, VOID* q, LONG r);

/*
    clears r words from p, at least one
 */
VOID Memclr(VOID* p, LONG r);

/*
    loads a TIM into VRAM at texture page G.Ctpage and, if it has a CLUT, at
    CLUT row G.Cclut, and moves each on past what it used. Waits for each
    transfer to finish. The positions in the TIM's header are overwritten,
    except the CLUT's x
 */
VOID Mapping_tim(ULONG* addr);

/*
    sets bit no of a flag array (bit 0 is the top bit of the first word)
 */
VOID Flg_on(ULONG* flg, ULONG no);

/*
    clears bit no of a flag array
 */
VOID Flg_off(ULONG* flg, ULONG no);

/*
    returns bit no of a flag array (not 0 when set)
 */
ULONG Flg_ck(ULONG* flg, ULONG no);

/*
    rotates the vector p about the y axis by dir (4096 = one turn) into the x,
    y and z of q; q may be p

    declared without a parameter list for GAME, where Item_get_poly_set passes
    its USHORT Dir unconverted
 */
#ifdef GAME_C
VOID Rot_vector();
#else
VOID Rot_vector(SHORT dir, SVECTOR* p, SVECTOR* q);
#endif

/*
    saves the stack pointer in the last scratchpad word and moves it to the word
    below.
    SetSpadStack, ResetSpadStack, SetSpadStack2 and ResetSpadStack2 switch the
    stack pointer between the main stack and the scratchpad. Moving $sp can't
    be expressed in C, so each does it in inline asm, with no C locals and no
    calls
 */
VOID SetSpadStack(VOID);

/*
    goes back to the main stack: loads the stack pointer from the word above the
    current one, where SetSpadStack saved it
 */
VOID ResetSpadStack(VOID);

/*
    temporary switch back while on the scratchpad stack: saves the stack pointer
    in G.Sp_bak and loads the one saved in the last scratchpad word
 */
VOID SetSpadStack2(VOID);

/*
    restores the stack pointer saved in G.Sp_bak by SetSpadStack2
 */
VOID ResetSpadStack2(VOID);

#endif      // SUB_H
