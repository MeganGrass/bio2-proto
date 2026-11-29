/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\OM.H
 */

#ifndef OM_H
#define OM_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "OMA.H"

// VRAM move packet; the fields are filled by hand after SetDrawMove
struct tagOM_MOVE
{
    ULONG tag;              // primitive tag
    ULONG code[2];          // GPU command words
    SHORT sx;               // source position, x
    SHORT sy;               // source position, y
    SHORT x0;               // destination position, x
    SHORT y0;               // destination position, y
    SHORT w;                // width
    SHORT h;                // height
};

// one colour-change animation
struct tagOM_CC_WORK
{
    UCHAR Ctr;              // cleared at set up
    UCHAR Cnt;              // frame of the animation
    UCHAR Wait;             // frames per colour set
    UCHAR Num;              // number of colour sets
    OM_MOVE Move[2];        // per display buffer
};

// the colour-change work
struct tagOM_CC
{
    OM_CC_WORK Part[8];     // the animations
    UCHAR unk1A0[2];        // unknown
    UCHAR Num;              // Part[] slots in use
};

#define OM_POS(p)       ((VECTOR*)(p)->M.t)
#define OM_PL           ((OBJ_MODEL_WORK*)&G.Player)

// globals
extern UCHAR Om_cc_tbl[];           // {object Id, frames per colour set, colour sets}, 0xFF ends
extern VOID (*Om_move_tbl[])(OBJ_MODEL_WORK*);     // object routines, by object Id - 1
extern OM_CC Cc_work;               // the colour-change work
extern SHORT Om_fall_old_dir_x;     // the box's rotation before it fell, x
extern SHORT Om_fall_old_dir_y;     // not accessed
extern SHORT Om_fall_old_dir_z;     // the box's rotation before it fell, z
extern OBJ_MODEL_WORK Ob_model[32];   // the room object works
extern SHORT Om_fall_dir_x;         // direction the box falls along x: -1, 0 or +1
extern SHORT Om_fall_dir_y;         // not accessed
extern SHORT Om_fall_dir_z;         // direction the box falls along z: -1, 0 or +1

// prototypes

/*
    sets up object Om_no for the model at pTmd_adr: maps its texture (skipped
    when it is the model mapped last) and builds the packets in free work
 */
VOID Om_init(UCHAR Om_no, ULONG* pTmd_adr);

/*
    for each active object of the room listed in Om_cc_tbl: gives its polygons
    a CLUT row of their own and sets up the VRAM move that animates the row.
    The table values are read from offsets 1 and 2 past the entry number, not
    past the entry's start
 */
VOID Col_chg_init(VOID);

/*
    steps the colour-change animations and queues their VRAM moves
 */
VOID Tex_ctr(VOID);

/*
    per frame, when the room has objects: clears STAT_PUSH_OBJ, calls Tex_ctr
    and, for every active object, runs its routine, pushes the enemies out of it
    and it out of the other active objects, handles the player's pushing and
    standing on it, and starts the fall of an object of Id 4 whose Routine_0 is
    0 where the collision data at its position has bit 1. Clears Water of every
    object
 */
VOID Om_move(VOID);

/*
    lights the room's active objects and draws water with Mizu_trans and each
    other object that is inside the camera region G.Cccut. Does nothing while
    SYS_GAME_OVER is set
 */
VOID Om_trans(VOID);

/*
    empty object routine, entry 0 of Om_move_tbl
 */
VOID Om_move00(VOID);

/*
    empty object routine, entry 1 of Om_move_tbl
 */
VOID Om_move01(VOID);

/*
    empty object routine, entry 2 of Om_move_tbl
 */
VOID Om_move02(VOID);

/*
    object routine of the box: runs its fall while Routine_0 is 1
 */
VOID Om_move03(OBJ_MODEL_WORK* pOm);

/*
    one frame of a falling box: it moves and tips over, drops to the ground,
    with a splash if it meets water, hops and stops
 */
VOID Om_move_box(OBJ_MODEL_WORK* pOm);

/*
    empty object routine, entry 4 of Om_move_tbl
 */
VOID Om_move04(VOID);

#endif      // OM_H
