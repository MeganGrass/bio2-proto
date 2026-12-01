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

// one colour-change animation: copies the 16-colour sets that lie side by side on a line of the
// model's CLUT, one after another, to the object's own CLUT in VRAM
struct tagOM_CC_WORK
{
    UCHAR Ctr;              // cleared at set up, not read
    UCHAR Cc_cnt;           // frame of the animation
    UCHAR Cc_wait;          // frames per colour set
    UCHAR Cc_num;           // number of colour sets
    OM_MOVE Cc_dr_move[2];  // the copy of the set, per display buffer
};

// the colour-change work
struct tagOM_CC
{
    OM_CC_WORK Cc_parts[8]; // the animations
    UCHAR unk1A0[2];        // unknown
    UCHAR Ccol_no;          // Cc_parts[] slots in use
};

#define OM_POS(p)       ((VECTOR*)(p)->M.t)             // an object's position as a VECTOR
#define OM_PL           ((OBJ_MODEL_WORK*)&G.Player)    // the player's work, as the Oma_* routines take it

// globals
extern UCHAR Om_cc_tbl[];           // {object Id, frames per colour set, colour sets}, 0xFF ends
extern VOID (*Om_move_tbl[])(OBJ_MODEL_WORK*);     // object routines, by object Id - 1
extern OM_CC Cc_work;               // the colour-change work
extern SHORT Om_fall_old_dir_x;     // the box's rotation when its fall was set up, x; not read
extern SHORT Om_fall_old_dir_y;     // not accessed
extern SHORT Om_fall_old_dir_z;     // the box's rotation when its fall was set up, z; not read
extern OBJ_MODEL_WORK Ob_model[32];   // the room object works
extern SHORT Om_fall_dir_x;         // direction the box falls along x: -1, 0 or +1
extern SHORT Om_fall_dir_y;         // not accessed
extern SHORT Om_fall_dir_z;         // direction the box falls along z: -1, 0 or +1
extern UCHAR Ob_unk_c[4];           // unknown; no code names it
extern UCHAR Om_unk_o[8];           // unknown; no code names it

// prototypes

/*
    sets up object Om_no for the model at pTmd_adr, a TMD of two objects, the
    triangles and the quadrangles: maps it to the object's texture page and
    CLUT (skipped when it is the model mapped last), clears Routine_0 and
    Routine_1, makes its colour mid grey and builds its packets in free work.
    Om_no is not checked
 */
VOID Om_init(UCHAR Om_no, ULONG* pTmd_adr);

/*
    sets up the animated colours of a room (water among them). For each active
    object of the room listed in Om_cc_tbl: gives its polygons a CLUT of their
    own, 16 colours on a VRAM line from 0x1E0 down at x 0x130, and sets up the
    VRAM move that animates it. The table values are read from offsets 1 and 2
    past the entry number, not past the entry's start. The count of Cc_parts
    slots is not checked
 */
VOID Col_chg_init(VOID);

/*
    steps the colour-change animations and queues their VRAM moves
 */
VOID Tex_ctr(VOID);

/*
    per frame, when the room has objects: clears STAT_PUSH_OBJ, calls Tex_ctr
    and, for every active object from the last down, runs its routine, pushes
    the enemies out of it and it out of the other active objects, and settles it
    with the player: an object with OM_MO is moved by him, the one he stands on
    keeps him over its top, a box he pushes moves, and any other pushes him out.
    A box (OM_ID_BOX) that is not falling starts to fall when the collision
    entry found at its position (radius 450) has Type bit 1, a drop. Clears
    Water of every object

    to push a box, the player holds KEY_UP in front of it on its floor. From
    the ninth frame the box moves, once he is in the push routine (Routine_1
    8), unless OM_NO_PUSH is set or a wall, an enemy or another object is in
    the way
 */
VOID Om_move(VOID);

/*
    per frame, for the room's active objects: builds M's rotation from Cdir and
    Workm from pSuper and M, sets up the lights, and draws water with
    Mizu_trans and each other object whose Workm position is inside the camera
    region G.Cccut, without lighting when it has OM_LIGHT_OFF. A box is drawn
    900 above its position. Does nothing while SYS_GAME_OVER is set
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
    one frame of a falling box, which goes the way Om_fall_dir_x and _z point:
    it slides and tips over, drops to the ground, with a splash if it meets
    water, hops and stops (Routine_0 back to 0). Routine_1 is the step. The
    speeds and the other state of the fall are static, so shared by all boxes
 */
VOID Om_move_box(OBJ_MODEL_WORK* pOm);

/*
    empty object routine, entry 4 of Om_move_tbl
 */
VOID Om_move04(VOID);

#endif      // OM_H
