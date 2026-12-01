/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SELECT.H
 */

#ifndef SELECT_H
#define SELECT_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "CUT.H"
#include "EM_SUB.H"
#include "ROOM.H"
#include "SUB.H"

// a 16.16 screen coordinate
typedef union SELECT_FIXED
{
    LONG L;             // whole value
    struct
    {
        USHORT Dec;     // fraction
        SHORT Int;      // integer part
    } S;
} SELECT_FIXED;

// one name sprite of Select_name_data
struct tagSELECT_NAME_DATA
{
    UCHAR X;            // screen x
    UCHAR Y;            // screen y
    UCHAR W;            // width
    UCHAR H;            // height
    UCHAR U;            // texture u
    UCHAR V;            // texture v
};

// one panel of Select_panel_data
struct tagSELECT_PANEL_DATA
{
    SHORT X;            // screen x
    SHORT Y;            // screen y
    SHORT U;            // texture u
    SHORT V;            // texture v
};

// player select: the tiles that darken the screen once a player is chosen
struct tagSELECT_MASK
{
    USHORT Mode;            // 1 while the tiles are darkening, then 0
    UCHAR Kido;             // grey level subtracted
    UCHAR Step;             // step of Select_mask_move: 0 start, 1 darken, 2 done
    union
    {
        ULONG All;          // all four, for clearing
        UCHAR B[4];         // by tile: 2 puts it in Ot2, otherwise in Ot0
    } Ot_flg;
    TILE T[2][3];           // top bar, left half and right half, per display buffer
    DR_MODE Dr_mode[2][2];  // per display buffer: the draw mode for Ot0 and the one for Ot2
};

// player select: one name sprite
struct tagSELECT_NAME_ELEM
{
    ULONG On;           // not 0: moves and may be drawn
    SELECT_FIXED X;     // screen x
    SELECT_FIXED Y;     // screen y
    LONG Dx;            // x speed, 16.16
    LONG Dy;            // y speed, 16.16
    SPRT S[2];          // per display buffer
};

// player select: the name sprites
struct tagSELECT_NAME
{
    USHORT Mode;                // 0 still; 2 sets up the move of the chosen name; 3 moves it; 4 moved
    USHORT Timer;               // counts the move down from 40
    SELECT_NAME_ELEM Elem[4];   // two sprites per player: 0 and 1 left, 2 and 3 right
    DR_MODE Dr_mode[2];         // per display buffer
};

// player select: one panel
struct tagSELECT_PANEL_ELEM
{
    ULONG On;           // set to 1; nothing reads it
    SPRT S[2][2];       // per display buffer: opaque and semi-transparent
};

// player select: the panels at the bottom of the screen
struct tagSELECT_PANEL
{
    USHORT Mode;                // 0 opaque; 1 semi-transparent, fading out
    USHORT Timer;               // frames of the fade left; the grey level is 4 times it
    SELECT_PANEL_ELEM Elem[2];  // one per player
    DR_MODE Dr_mode[2];         // per display buffer
};

// player select: the shade over one half of the screen
struct tagSELECT_SHADE_ELEM
{
    UCHAR Kido;         // grey level subtracted
    UCHAR unk01[3];     // unknown
    TILE T[2];          // per display buffer
};

// player select: the shades over the two halves of the screen
struct tagSELECT_SHADE
{
    USHORT Mode;                // 0 shading; 1 waiting for the change to end; 2 drawn only; 3 not drawn
    USHORT Kido;                // progress of the change of sides, up to 0x80
    SELECT_SHADE_ELEM Elem[2];  // left and right
    DR_MODE Dr_mode[2];         // per display buffer
};

// work of the player select screen, at SELECT_WORK_ADDR
struct tagSELECT_WORK
{
    SHORT Walk_spd;         // taken from the chosen player's x each frame of the move to the middle
    SHORT unk002;           // unknown
    SHORT Cam_spd;          // z speed of the camera
    SHORT unk006;           // unknown
    ROOM_WORK Room;         // stands in for the room file as G.pRoom; Cut[0] is the camera
    LIGHT_CUT_DATA Light;   // lights of the scene
    VCUT Vcut;              // camera region of the scene
    SELECT_MASK Mask;       // darkening tiles
    SELECT_NAME Name;       // name sprites
    SELECT_PANEL Panel;     // panels
    SELECT_SHADE Shade;     // shades over the halves
    USHORT Main_no;         // routine number of Select_main
    USHORT Decide_no;       // routine number of Select_decide
    USHORT Cursor_no;       // chosen player, 0 left or 1 right
    USHORT Timer;           // frame countdown
};

// prototypes

#ifdef _SELECT_C_

/*
    sets up the darkening tiles of the player select screen, a bar across the
    top and the two halves below it, black, with subtractive blending
 */
static VOID Select_mask_init(VOID);

/*
    one frame of darkening the screen. Step 0 sets Mask.Mode; step 1 raises
    the grey level subtracted by 4 a call up to 0xFF and queues the tiles, a
    tile with Ot_flg byte 2 in Ot2 and the others in Ot0; step 2 clears
    Mask.Mode and queues no tiles. Ot2 is drawn before Ot1, where this screen's
    models, names, shades and panels go, and Ot0 after it, so a tile in Ot2
    darkens none of those, while a tile in Ot0 darkens what lies under it.
    Queues the two draw modes in every step
 */
static VOID Select_mask_move(VOID);

/*
    sets up the shades over the two halves of the screen below the top 40
    lines, semi-transparent with subtractive blending
 */
static VOID Select_shade_init(VOID);

/*
    runs the shades for a frame. Shade.Mode 0 changes and draws them; 1 does
    the same and goes on to 2 once Shade.Kido has reached 0x80; 2 only draws
    them; any other mode draws nothing
 */
static VOID Select_shade_move(VOID);

/*
    queues the two shades at their grey levels
 */
static VOID Select_shade_trans(VOID);

/*
    cross-fades the shades, so that the half not chosen darkens: raises
    Shade.Kido by 8 up to 0x80 and gives it to that half, and 0x80 less it to
    the chosen half
 */
static VOID Select_shade_set(VOID);

/*
    sets up the four name sprites from Select_name_data
 */
static VOID Select_name_init(VOID);

/*
    runs the name sprites for a frame and draws them. Name.Mode 2 gives the
    two sprites of the chosen player speeds that cover the way to their places
    in Select_name_pos0 or Select_name_pos1 in 40 steps, turns the other two
    off and goes on to 3. Mode 3 moves the sprites; it takes 41 steps before
    it goes on to 4, so they end one step past those places
 */
static VOID Select_name_move(VOID);

/*
    queues the first sprite of each player's pair while its On is not 0; the
    second sprites are never drawn
 */
static VOID Select_name_disp(VOID);

/*
    sets up the two panels from Select_panel_data, each opaque and
    semi-transparent in both buffers
 */
static VOID Select_panel_init(VOID);

/*
    queues the two panels. While Panel.Mode is not 0 it fades them out: it
    counts Panel.Timer down and draws the semi-transparent (additive) sprites
    at a grey level of four times Panel.Timer
 */
static VOID Select_panel_move(VOID);

/*
    task of the player select screen, where the left (Leon) or right (Elza)
    player is chosen: sets up the geometry and the work, then each frame runs
    the Select_wk->Main_no routine, the names, the shades, the panels, the
    player models and Select_pos_disp. It ends when Select_exit chains to
    Game_loop
 */
static VOID Select_main(VOID);

/*
    the first Main_no routine: loads the pictures and both player models, sets
    up the screen and starts the fade in
 */
static VOID Select_init(VOID);

/*
    the choosing routine: left or right changes the chosen player once the
    shades have finished changing; Start or one of the four face buttons
    decides
 */
static VOID Select_cursor_move(VOID);

/*
    runs the Select_wk->Decide_no routine of the sequence after the choice
 */
static VOID Select_decide(VOID);

/*
    starts the darkening tiles, with the chosen half's tile in Ot2, and the
    fading of the panels
 */
static VOID Select_decide_mask_start(VOID);

/*
    waits until the tiles are dark (Mask.Mode 0), then switches to a cleared
    background, stops drawing the shades, removes the other player and starts
    the names moving
 */
static VOID Select_decide_mask_wait(VOID);

/*
    when Select_wk->Timer has run out (at once, as it is 0), sets the speed of
    the chosen player toward the middle and the camera's, and the timer to 40
 */
static VOID Select_decide_walk_set(VOID);

/*
    each frame moves the chosen player at the speed set, turns the model, and
    moves the camera forward at a speed that rises by 10 a frame. The frame
    that finds the timer at 0 sets it to 60 and goes to the next routine, so
    there are 41 frames of movement for a timer of 40
 */
static VOID Select_decide_walk(VOID);

/*
    when the timer has run out, starts the fade out
 */
static VOID Select_decide_fade_out(VOID);

/*
    when the fade is over, removes both models, sets Player.Id (0 or 4) and
    STAT_PLAYER from the choice and chains to Game_loop
 */
static VOID Select_exit(VOID);

/*
    sets up the two player models in the enemy works G.Enemy[0] (left, Leon)
    and G.Enemy[1] (right, Elza): loads the player files, maps their textures,
    builds their parts and places the extra parts, then loads their weapon
    hands. It leaves G.Ctpage and G.Cclut as they were and sets G.Random
 */
static VOID Select_pl_set(VOID);

/*
    builds in Select_wk a stand-in room for the screen, with its camera,
    lights and camera region, makes it G.pRoom and sets the view
 */
static VOID Select_view_init(VOID);

/*
    animates and draws the player models in use
 */
static VOID Select_pl_move(VOID);

/*
    loads each player's weapon hand file, takes its motion data and maps its
    picture and model. Both hand models are put into part 11, the weapon hand,
    of G.Enemy[0], with the same packet area, so G.Enemy[0] is left with the
    second file's model and G.Enemy[1] keeps its player file's
 */
static VOID Select_weapon_set(VOID);

/*
    debug display of the position of pEm and of Select_cam_z, which nothing
    changes; switched off
 */
static VOID Select_pos_disp(ENEMY_WORK* pEm);

/*
    debug control: pad 1 turns pEm about x and y, and its three angles are
    printed. Not called
 */
static VOID Select_angle_disp(ENEMY_WORK* pEm);

#endif      // _SELECT_C_

#endif      // SELECT_H
