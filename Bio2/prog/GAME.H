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

// the part of a model that Model_trans_time draws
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
extern UCHAR Item_pix_sum[0x47];    // check byte of each item's entry in ITPS_ITP, by item id
extern UCHAR Item_get_step;         // step of the item pick-up display, 0 = none (Item_get_move)
extern SHORT Map_quad_x[4];         // corner x of the pick-up display's quad from its centre, full size
extern SHORT Map_quad_y[4];         // corner y of the pick-up display's quad from its centre, full size
extern LONG Model_tr_time_hcnt[2];  // VSync(1) line count before and after the timed drawing

// prototypes

/*
    the in-game main task: one pass of its loop per frame. It starts with the
    set-up (Title_game_init) and a fade in.

    Game.Doordemo_flg (DOORDEMO_*) steps through leaving the room view and
    coming back. DOORDEMO_FADE_OUT waits for the message to end, then either
    changes room (Set_door) and fades in again, or, for the status, option or
    card screen, starts a fade to black. DOORDEMO_ROOM_SWAP waits for that
    fade and runs the screen. DOORDEMO_PLAYER_RESET restarts the player's
    routine and starts the fade in; the frame that does this runs with nothing
    stopped. DOORDEMO_STOP_FLG_ONLY then sets Stop_flg bits 24-31, and
    DOORDEMO_FADE_IN puts the saved word back when the fade in is over.

    While STOP_GAME_PROCESS is clear each pass checks for a camera cut and for
    the menu buttons, and runs the scripts, the death sequence, the enemies,
    the player, the room objects, the script areas, the effects and the item
    pick-up display, several of which have stop flags of their own. Stopped or
    not, it draws the scene and then sleeps one frame.

    The loop ends when SYS_IN_GAME is cleared; the task then resets the global
    work and chains to overlay task 0, the title
 */
VOID Game_loop(VOID);

/*
    sets up the game before the main loop: graphics, the script and item state,
    the stage overlay, the player and the first room

    with SYS_NEW_GAME set, the stage and room are fixed ones, chosen by
    STAT_PLAYER, and the player's x, z and floor come from their Room_pos entry
    (which overwrites the fixed positions written just before); otherwise the
    player's id and position come from the save data. In both cases it then
    calls Sce_test_init and Status_init, which reset the script flags and give
    the player the starting items. So a game started after the title's load
    screen has copied a save into G.SaveData also has those flags cleared and
    its first ten item slots replaced
 */
VOID Title_game_init(VOID);

/*
    changes room. With a door record (G.pSce_aot_on) it reads the door file,
    starts the door sequence as task 1, waits for the old picture to fade out
    (SYS_FADE_OUT, which the caller sets) and moves the player to the record's
    destination; with none it takes the stage and room chosen in the debug menu
    and their Room_pos entry. Then loads the stage overlay if the stage changed,
    and the room. When the door sequence is still running at that point, it also
    reads the new background and waits for the sequence to end. Turns
    Door_time_ctr from the VSync count that the caller stored there into the
    vertical blanks passed since, and has it shown for 60 frames
 */
VOID Set_door(VOID);

/*
    the item pick-up display, one step per frame (Item_get_step). An item area
    starts it at step 1

    1   stops the game work, sets up the quad, black and half transparent, and
        starts the read of the item's picture
    2   the quad turns half a turn while it shrinks from 17 times its size to
        its size (17 frames)
    3   waits for the read task
    4   the quad flips over (9 frames); edge on, in the middle, it changes to
        the opaque picture
    5   starts the message: message 0, whose Yes takes the item off the floor
        (Item_aot_off), or message 1 when there is no room for it. There is room
        when a slot is empty; for a double width item the first empty slot must
        also not be the last one. Goes on from step 4 in the same frame
    6   waits for the message
    7   with room and the answer Yes, puts the item in the list and ends;
        otherwise goes on to step 8. Goes on from step 6 in the same frame
    8   the quad shrinks away (17 frames)

    step 5 stores into G.Stop_flg a USHORT local that was never set, so bits
    16-31, the ones that stop things, come out clear; the message then sets its
    own stop bits and puts this value back when it ends
 */
VOID Item_get_move(VOID);

/*
    shapes and shades the pick-up display's quad in both display buffers: the
    corners Map_quad_x/y, scaled by 17 / (Scale + 1) when Mode is 0 (17 times
    at Scale 0, full size at 16) and by Scale / 16 otherwise, turned by Dir
    (4096 = one turn) and centred on screen at (160, 108), with grey level Col
 */
VOID Item_get_poly_set(USHORT Scale, USHORT Dir, INT Mode, INT Col);

/*
    task: reads the entry of item G.Get_item_id in ITPS_ITP, six sectors, to
    G.pFree_work, and exits. The entry starts with the TIM that the pick-up
    display shows, 112 by 72; the item list picture that Set_item takes follows
    it. First stores the entry's check byte, from Item_pix_sum, in the file
    table
 */
VOID Item_get_pix_load(VOID);

/*
    draws the triangles and quadrangles of a model into the current buffer
    with the lit drawing functions for standard TMD packets, and keeps the
    VSync(1) count read before and after the drawing. No caller
 */
VOID Model_trans_time(MODEL_PACKET* pM);

#endif      // GAME_H
