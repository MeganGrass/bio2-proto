/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\DIEDEMO.H
 */

#ifndef DIEDEMO_H
#define DIEDEMO_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include "ROOM.H"

// one of the four copies of the death screen's lettering, which close in on one place
struct tagDIE_FONT
{
    POLY_GT4 Poly;          // its quad
    LONG X;                 // 16.16 screen x
    LONG Y;                 // 16.16 screen y
    LONG Add_x;             // 16.16 x step per frame
    LONG Add_y;             // 16.16 y step per frame
    LONG Angle;             // wobble angle
};

// one screen quarter
struct tagDIE_BACK
{
    POLY_GT4 Poly;          // the quarter's quad
    UCHAR unk34[0x14];      // not accessed
};

// death sequence work
struct tagDIE_WORK
{
    SHORT Y_step;           // camera height change per frame
    UCHAR unk02[4];         // not accessed
    USHORT Rtn_no;          // index into pDie_move_tbl (DIEDEMO.C)
    SHORT Ctr;              // frame count of the step
    SHORT Flg;              // bit 15: the player data was not saved; low bits: pass count
    RCUT Camera;            // camera of the sequence
    MATRIX* pTarget;        // matrix the camera circles
    SHORT Center_x;         // eased toward the target's x
    SHORT Center_z;         // eased toward the target's z
    LONG Dist;              // camera distance
    USHORT Dir;             // camera angle
    USHORT Dir_add;         // angle change per frame
    LONG Dist_step;         // distance change per frame
    LONG Cut_no;            // cut shown when the player died
};

extern DIE_WORK Die_demo_ctrl;          // death sequence work
extern DIE_BACK Die_screen_tbl[4];      // the screen quarters
extern DIE_FONT Die_fonts[4];           // the four copies of the lettering

/*
    restarts the death sequence
 */
VOID Die_demo_init(VOID);

/*
    runs one step of the death sequence while the player is in routine 3, 6
    or 7
 */
VOID Die_demo(VOID);

/*
    step 0: fades the music out and saves the player's data (not in player
    routine 3); starts a screen fade after 50 frames
 */
VOID Die_move_fade_out(VOID);

/*
    step 1: after 27 frames fades again, blacks the background and sets the
    flags that stop the other work
 */
VOID Die_move_delay(VOID);

/*
    step 2: loads the picture, places the circling camera and one light of the
    cut, and puts back the saved player data
 */
VOID Die_move_set_cut(VOID);

/*
    step 3: holds the view for 19 frames; the third pass skips the flash step
 */
VOID Die_move_hold(VOID);

/*
    step 4: flashes, moves the camera and returns to step 3
 */
VOID Die_move_flash(VOID);

/*
    step 5: a longer flash, then sets the speeds of the final camera move
 */
VOID Die_move_out(VOID);

/*
    step 6: animates the lettering over the moving camera and fades out from
    frame 80. From frame 109 it clears SYS_IN_GAME, which ends Game_loop, clears
    SYS_GAME_OVER and closes the sequences and sound banks
 */
VOID Die_move_end(VOID);

/*
    moves the camera one step along its circle, eases the look-at point toward
    the player and sets the view
 */
VOID Die_set_view(VOID);

/*
    sets up the four quads of the lettering and the four screen quarters
 */
VOID Die_poly_init(VOID);

/*
    animates the four copies of the lettering: from frame 16 they close in on a
    common place, from frame 65 they lie on it and from frame 75 they fade.
    Also queues the screen quarters
 */
VOID Die_poly_move(VOID);

/*
    queues the four screen quarters
 */
VOID Die_back_trans(VOID);

/*
    loads the "you died" picture and maps it to VRAM
 */
VOID Die_spr_load(VOID);

#endif      // DIEDEMO_H
