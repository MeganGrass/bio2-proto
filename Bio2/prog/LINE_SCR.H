/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\LINE_SCR.H
 */

#ifndef LINE_SCR_H
#define LINE_SCR_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// screen line effect work
struct tagLINE_SCR
{
    UCHAR r_no_0;               // unused
    UCHAR r_no_1;               // unused
    UCHAR Line_ctr0;            // rasta wave phase, 256 = one period
    UCHAR Quake_ctr0;           // quake step, 0 to 15
    ULONG Keep_tag0;            // tag of the chain head as line_mode_set left it
    ULONG* pPrim_keep0;         // last primitive of the chain
    ULONG* pOt;                 // ordering table slot of the chain
    DR_MOVE Line_move[2][240];  // one-row VRAM moves per display buffer and line
    ULONG Null_prim[2];         // chain head per display buffer
};

// globals
extern SCHAR sin_tbl[256];      // sine wave of the rasta effect, -127 to 127
extern UCHAR quake_tbl1[32];    // (x, y) offset pairs of quake amplitude 1
extern UCHAR quake_tbl2[32];    // (x, y) offset pairs of any other amplitude
extern LINE_SCR Line;           // screen line effect work

// prototypes

/*
    runs the screen effect chosen by G.Status_flg: with STAT_QUAKE_SMALL a
    quake of amplitude 1, else with STAT_QUAKE_LARGE one of amplitude 2, else
    with STAT_QUAKE_RASTA the wave. The effects distort the picture already drawn
    by queuing one VRAM move per screen line
 */
VOID Scr_effect(VOID);

/*
    shakes the screen by the next offset pair of a quake table: the one for
    amplitude 1 when Amp is 1, the other otherwise. While STAT_QUAKE_RASTA is
    set the offsets are handed to Scr_rasta.
 */
VOID Scr_quake(ULONG Amp);

/*
    wave effect: each line takes its source row from a row offset by a moving
    sine plus Amp_y, and is shifted left by Amp_x pixels
 */
VOID Scr_rasta(ULONG Amp_x, ULONG Amp_y);

/*
    queues the one-row VRAM move for screen line Line_no. The move starts
    -Slide_ofs pixels into the source row and is that much narrower; the source
    row is Copy_ofs rows away, held within the display buffer. Nothing is
    queued when both offsets are 0 or Slide_ofs is above 0. A move with a
    negative Copy_ofs goes in at the head of the slot, others at the tail of
    the chain.
 */
VOID line_trans(LONG Line_no, LONG Slide_ofs, LONG Copy_ofs);

/*
    closes the chain: the last primitive takes the link saved by line_mode_set
 */
VOID line_scr_end(VOID);

/*
    starts a line chain in slot Prio of this buffer's Ot0, Ot1 or Ot2 (Ot_no
    0, 1 or 2)
 */
VOID line_mode_set(ULONG Ot_no, ULONG Prio);

/*
    sets up the line move primitives of both display buffers, one row high with
    destination x 0, and clears the chain heads
 */
VOID Line_work_init(VOID);

#endif      // LINE_SCR_H
