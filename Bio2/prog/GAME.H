/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\GAME.H
 */

#ifndef GAME_H
#define GAME_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// the part of an object that the timed packet drawing uses
struct tagMODEL_PACKET
{
    ULONG Attribute;        // not read here
    TMD_HEAD* pTmd;         // triangle part
    POLY_GT3* pPacket;      // triangle packets, two per polygon
    TMD_HEAD* pTmd2;        // quadrangle part
    POLY_GT4* pPacket2;     // quadrangle packets, two per polygon
    UCHAR unk14[0x50];      // not read here
    CVECTOR Poly_rgb;       // colour given to the drawing functions
};

// globals
extern RECT Vram_rect_unk;          // 32 x 480 VRAM rectangle, unused
extern UCHAR Item_pix_sum[0x47];    // check byte of each item picture in file 0x2A, by item id
extern UCHAR Item_get_step;         // step of the item pick-up display
extern SHORT Map_quad_x[4];         // corner x of the pick-up display's quad before scaling
extern SHORT Map_quad_y[4];         // corner y of the pick-up display's quad before scaling
extern LONG Model_tr_time_hcnt[2];  // VSync(1) line count before and after the timed drawing

// prototypes

/*
    the in-game main task. Game.Doordemo_flg (DOORDEMO_*) steps through leaving
    the room view: DOORDEMO_FADE_OUT waits for the message, then starts a room
    change, or a fade out for the status, option or card screen;
    DOORDEMO_ROOM_SWAP waits for the fade, runs that screen and goes on into
    DOORDEMO_PLAYER_RESET, which starts the fade in; DOORDEMO_STOP_FLG_ONLY
    takes one frame and DOORDEMO_FADE_IN waits for the fade. Then, unless
    STOP_DEBUG_MENU is set, it runs one frame of the game objects.

    The loop ends when SYS_IN_GAME is cleared; the task then resets the global
    work and chains to entry 0
 */
VOID Game_loop(VOID);

/*
    sets up the game before the main loop: graphics, the player's start
    position and the subsystems

    with SYS_NEW_GAME set, the position comes from Room_pos for the stage
    and room just set (it overwrites the fixed positions written before it);
    otherwise it comes from the save data
 */
VOID Title_game_init(VOID);

/*
    changes room: through the door sequence to the destination of the door
    record used or, with no door record, to the room and Room_pos entry chosen
    in the debug menu. Waits until SYS_DOOR_PROCESS is cleared.
 */
VOID Set_door(VOID);

/*
    the item pick-up display, one step per frame (Item_get_step)

    1   set up the two quads and start the picture read
    2   grow in
    3   wait for the read task
    4   flip to the picture
    5   start the message
    6   wait for the message
    7   take the item, or go on to 8
    8   shrink away

    step 5 stores a local that was never set into G.Stop_flg
 */
VOID Item_get_move(VOID);

/*
    builds the pick-up display's quad in both display buffers: the corners
    Map_quad_x/y, scaled by 17 / (Scale + 1) when Mode is 0 and by Scale / 16
    otherwise, turned by Dir and centred on (160, 108), with grey level Col
 */
VOID Item_get_poly_set(USHORT Scale, USHORT Dir, INT Mode, INT Col);

/*
    task: reads the picture of item G.Get_item_id, six sectors of file 0x2A,
    into free work and exits. Item_pix_sum gives the expected check byte.
 */
VOID Item_get_pix_load(VOID);

/*
    draws the triangles and quadrangles of an object into the current buffer
    with the lit drawing functions, timing the drawing by the VSync(1) count
    read before and after it
 */
VOID Model_trans_time(MODEL_PACKET* pM);

#endif      // GAME_H
