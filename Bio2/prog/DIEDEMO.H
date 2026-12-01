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

// one screen quarter of the sequence's background
struct tagDIE_BACK
{
    POLY_GT4 Poly;          // the quarter's quad
    UCHAR unk34[0x14];      // not accessed
};

// death sequence work
struct tagDIE_WORK
{
    SHORT Addpos;           // taken from the camera's y at each Die_set_view
    UCHAR unk02[4];         // not accessed
    USHORT Rno;             // index into pDie_move_tbl (DIEDEMO.C)
    SHORT Ctr;              // frame count of the step
    SHORT Flg;              // bit 15: the player data was not saved; low bits: views held
    RCUT Rcut;              // camera of the sequence
    MATRIX* pTarget;        // matrix the camera circles
    SHORT Center_x;         // eased toward the target's x; not read otherwise
    SHORT Center_z;         // eased toward the target's z; not read otherwise
    LONG Radius;            // camera distance in x and z
    USHORT Theta;           // camera angle about the target, 4096 = one turn
    USHORT Prad;            // taken from Theta at each Die_set_view
    LONG P_radius;          // taken from Radius at each Die_set_view
    // set in step 0, and only when the player data is saved
    LONG Cut_no;            // cut whose camera gives the starting distance and height
};

extern DIE_WORK Die_demo_ctrl;          // death sequence work
extern DIE_BACK Die_screen_tbl[4];      // the screen quarters
extern DIE_FONT Die_fonts[4];           // the four copies of the lettering
extern UCHAR Die_unk_z[4];              // unknown; no code names it

/*
    restarts the death sequence
 */
VOID Die_demo_init(VOID);

/*
    runs a step of the death sequence, once a frame, while the player is dying
    or dead: Routine_0 3 (death), 6 (death by the routine of the enemy in
    pEnemy_ptr) or 7 (dead)
 */
VOID Die_demo(VOID);

/*
    step 0: starts a music fade (anew on every frame of the step). On the first
    frame, unless the player is in routine 3, saves the works of the player and
    of pEnemy_ptr, the player's part 8 and the cut number. After 50 frames
    starts a fade toward white
 */
VOID Die_move_fade_out(VOID);

/*
    step 1: after 27 frames, starts a fade back from white, blacks the
    background and sets the flags that turn off the priority sprites, the room
    objects, the curtain, the menu buttons and the screen effects
 */
VOID Die_move_delay(VOID);

/*
    step 2: loads the picture, starts a camera circling the player, its distance
    and height taken from the camera of cut Cut_no, sets the Pos of light 2 of
    the current cut to a point by the look-at point and its colour to grey, and,
    when they were saved, puts back the works saved in step 0, which takes them
    back to how they were then
 */
VOID Die_move_set_cut(VOID);

/*
    step 3: holds the view until Ctr reaches 19, then goes to the flash step,
    or the third time to step 5
 */
VOID Die_move_hold(VOID);

/*
    step 4: flashes the screen white, moves the camera while it is white and
    returns to step 3
 */
VOID Die_move_flash(VOID);

/*
    step 5: a slower flash, about 15 frames each way; at its height sets a new
    camera angle and the speeds of a climbing circle for the last step
 */
VOID Die_move_out(VOID);

/*
    step 6: animates the lettering over the moving camera and fades to black
    from frame 80. From frame 109 it clears SYS_IN_GAME, which ends Game_loop,
    clears SYS_GAME_OVER and closes the sequences and sound banks
 */
VOID Die_move_end(VOID);

/*
    steps the camera: takes the speeds from its distance, height and angle,
    places it on the circle about pTarget, then makes part 0 of the player the
    target, eases the look-at point toward it (400 above it) and sets the view
 */
VOID Die_set_view(VOID);

/*
    sets up the four quads of the lettering and the four quarters of the
    background, from the death picture in VRAM
 */
VOID Die_poly_init(VOID);

/*
    animates the four copies of the lettering, red and added to the picture.
    No lettering shows before frame 16. From then each copy, at first stretched
    far past the screen and wobbling, shrinks toward a common place; from frame
    65 all four lie on one rectangle, and from frame 75 they fade. Also queues
    the background
 */
VOID Die_poly_move(VOID);

/*
    queues the four background quarters in Ot2, behind the scene
 */
VOID Die_back_trans(VOID);

/*
    loads the "you died" picture and maps it to VRAM
 */
VOID Die_spr_load(VOID);

#endif      // DIEDEMO_H
