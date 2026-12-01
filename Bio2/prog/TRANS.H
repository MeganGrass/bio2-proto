/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\TRANS.H
 */

#ifndef TRANS_H
#define TRANS_H

#include "DEF\TYPES.H"
#include "ESP.H"

// the sprite and polygon packet buffers
struct tagTRANS_WORK
{
    SPRT Prim_sprt[2][128];          // text sprites, per display buffer
    SPRT_8 Prim_sprt_8[2][128];      // 8x8 sprites, per display buffer
    SPRT_16 Sprt_16[2][128];         // 16x16 sprites, per display buffer; nothing queues one
    POLY_FT4 Prim_poly_ft4[2][1024]; // textured quads, per display buffer
    SPRT* pSprt_keep;                // next free text sprite
    SPRT_8* pSprt_8_keep;            // next free 8x8 sprite
    SPRT_16* pSprt_16;               // next free 16x16 sprite
    POLY_FT4* pPoly_ft4_keep;        // next free textured quad
    UCHAR Id;                        // buffer of the last text pass
};

// globals
extern ULONG Sprt_max;      // largest number of text sprites queued in a frame
extern ULONG Sprt_8_max;    // largest number of 8x8 sprites queued in a frame
extern ULONG Sprt_16_max;   // largest number of 16x16 sprites queued in a frame
extern ULONG Poly_ft4_max;  // largest number of textured quads queued in a frame
extern TRANS_WORK Trans;    // the packet buffers

// prototypes

/*
    the effect pass of a frame, called by the game loop and the map screen.
    When the display buffer has changed since the last text pass, draws the effects
    and records the largest numbers of 16x16 sprites and textured quads queued.
    On every call, then points their write pointers at the packets of the buffer
    that G.Cbuf_id does not select
 */
VOID Prim_trans(VOID);

/*
    when the display buffer has changed, queues the text sprites, records the
    largest numbers of sprites and 8x8 sprites queued and points their write
    pointers at the packets of the other buffer
 */
VOID Prim_trans_moji(VOID);

/*
    draws, from the last slot back, the effect slots with Be_flg bits 0 and 1
    whose position is inside the camera region of the cut; bit 3 draws a slot
    twice. A slot whose sprites do not fit in the packet buffer is freed. Uses
    the GTE
 */
VOID Eff_sprt_trans(VOID);

/*
    projects an effect's position with the matrices in the GTE and builds the
    nSpr + 1 sprites of one animation step as POLY_FT4 packets from pP on, each
    placed around that point by its group entry and scaled by depth, all linked
    into the entry of pOt for that depth; nothing is built when the depth is
    below 4. Be_flg bit 4 makes them semi-transparent. Projection is the cut's
    projection distance. Returns the next free packet
 */
POLY_FT4* Esp_trans_main(POLY_FT4* pP, ESP_WORK* pEff, ESP_ANM* pAnm, ULONG nSpr, LONG Projection, ULONG* pOt);

/*
    sets up every sprite and polygon packet and points the write pointers at the
    current buffer
 */
VOID Trans_work_init(VOID);

/*
    decodes a w by h picture from the bit stream bs into img, through the buffer
    vlc, and waits for it. mode is 0 for 16-bit pixels, non-zero for 24-bit.
    No caller
 */
VOID Mdec_decode(ULONG* bs, ULONG* vlc, ULONG* img, INT w, INT h, INT mode);

/*
    decodes a picture one 16-pixel-wide vertical slice at a time into img and
    loads each slice into VRAM, left to right from rect. rect->w is the width
    in pixels; mode is 0 for 16-bit pixels, non-zero for 24-bit
 */
VOID Mdec_decode_load(RECT* rect, ULONG* bs, ULONG* vlc, ULONG* img, INT mode);

/*
    loads an already decoded picture, stored as one vertical slice after
    another, into VRAM at rect; rect and mode as for Mdec_decode_load. No caller
 */
VOID Mdec_slice_load(RECT* rect, ULONG* img, INT mode);

#endif      // TRANS_H
