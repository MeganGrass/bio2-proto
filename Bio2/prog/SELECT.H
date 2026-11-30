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
    UCHAR Step;             // step of Select_mask_move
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
    USHORT Mode;                // 2 sets up the move of the chosen name, 3 moves it
    USHORT Timer;               // frames of the move left
    SELECT_NAME_ELEM Elem[4];   // two sprites per player
    DR_MODE Dr_mode[2];         // per display buffer
};

// player select: one panel
struct tagSELECT_PANEL_ELEM
{
    ULONG On;           // set to 1
    SPRT S[2][2];       // per display buffer: opaque and semi-transparent
};

// player select: the panels at the bottom of the screen
struct tagSELECT_PANEL
{
    USHORT Mode;                // 0 opaque; 1 semi-transparent, fading out
    USHORT Timer;               // fade count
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
    USHORT Mode;                // 0 shading; 1 waiting for the change to end; 2 drawn only
    USHORT Kido;                // progress of the change of sides, up to 0x80
    SELECT_SHADE_ELEM Elem[2];  // left and right
    DR_MODE Dr_mode[2];         // per display buffer
};

// work of the player select screen, at SELECT_WORK_ADDR
struct tagSELECT_WORK
{
    SHORT Walk_spd;         // x speed of the chosen player's walk to the middle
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
    step 0 sets Mask.Mode; step 1 raises the grey level by 4 a call up to 0xFF
    and puts each tile in Ot2 when its Ot_flg byte is 2, else in Ot0; step 2
    clears Mask.Mode. Queues the two draw modes in every step
 */
static VOID Select_mask_move(VOID);

/*
    sets up the shades over the two halves of the screen below the top 40
    lines, semi-transparent with subtractive blending
 */
static VOID Select_shade_init(VOID);

/*
    Shade.Mode 0 changes and draws the shades; 1 does the same and goes on to 2
    once Shade.Kido has reached 0x80; 2 only draws them
 */
static VOID Select_shade_move(VOID);

/*
    queues the two shades at their grey levels
 */
static VOID Select_shade_trans(VOID);

/*
    raises Shade.Kido by 8 up to 0x80 and gives it to the half not chosen, and
    0x80 less it to the chosen half
 */
static VOID Select_shade_set(VOID);

/*
    sets up the four name sprites from Select_name_data
 */
static VOID Select_name_init(VOID);

/*
    Name.Mode 2 sends the two sprites of the chosen player toward their places
    of Select_name_pos0 or Select_name_pos1 over 40 frames, stops the other two
    and goes on to 3, which moves the sprites. Then draws them
 */
static VOID Select_name_move(VOID);

/*
    queues the first sprite of each player's pair while its On is not 0
 */
static VOID Select_name_disp(VOID);

/*
    sets up the two panels from Select_panel_data, each opaque and
    semi-transparent in both buffers
 */
static VOID Select_panel_init(VOID);

/*
    queues the two panels. While Panel.Mode is not 0, counts Panel.Timer down
    and draws the semi-transparent sprites at four times that grey level
 */
static VOID Select_panel_move(VOID);

/*
    task of the player select screen: sets up the geometry and the work, then
    each frame runs the Select_wk->Main_no routine, the names, the shades, the
    panels, the player models and Select_pos_disp
 */
static VOID Select_main(VOID);

/*
    loads the pictures and both player models, sets up the screen and fades it
    in
 */
static VOID Select_init(VOID);

/*
    a decision button goes to the next routine; left or right changes the
    chosen player once the shades have finished changing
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
    waits until the tiles are dark, then switches to a cleared background,
    removes the other player and starts the names moving
 */
static VOID Select_decide_mask_wait(VOID);

/*
    when Select_wk->Timer has run out, sets the speed of the chosen player toward
    the middle and the camera's, and the timer to 40
 */
static VOID Select_decide_walk_set(VOID);

/*
    moves the chosen player at the speed set, turns him, and moves the camera
    at a speed that rises each frame;
    when the timer has run out, sets it to 60 and goes to the next routine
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
    loads the two player models into G.Enemy[0] and G.Enemy[1], maps their
    textures, builds their parts and places the extra parts, then loads their
    weapon hands
 */
static VOID Select_pl_set(VOID);

/*
    builds in Select_wk the room, camera, lights and camera region of the screen
    and sets the view
 */
static VOID Select_view_init(VOID);

/*
    moves and draws the player models in use
 */
static VOID Select_pl_move(VOID);

/*
    loads each player's weapon hand file, takes its motion data and maps its
    picture and model. Both players' models are built in part 11 of G.Enemy[0]
 */
static VOID Select_weapon_set(VOID);

/*
    debug display of the position of pEm and of the camera z; switched off
 */
static VOID Select_pos_disp(ENEMY_WORK* pEm);

/*
    debug control: pad 1 turns pEm about x and y, and its three angles are
    printed. Not called
 */
static VOID Select_angle_disp(ENEMY_WORK* pEm);

#endif      // _SELECT_C_

#endif      // SELECT_H
