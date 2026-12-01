/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\OMA.H
 */

#ifndef OMA_H
#define OMA_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// room object model work (Ob_model[]). its first part lines up with ENEMY_WORK, so SCE_TASK.pWork
// can point at either, and the Oma_* routines take the player's or an enemy's work as one of these
struct tagOBJ_MODEL_WORK
{
    ULONG Be_flg;           // OM_* bits (SCENARIO.H)
    UCHAR Routine_0;        // state of the object's routine
    UCHAR Routine_1;        // step of the routine
    UCHAR Routine_2;        // counter of the routine
    UCHAR Routine_3;        // use unknown
    UCHAR Id;               // OM_ID_* (SCENARIO.H); unless 0, Om_move_tbl[Id - 1] is its routine
    UCHAR Type;             // from Obj_model_set; for water, its entry in Mizu_size_tbl and Mizu_tbl
    UCHAR At_obj_no;        // work found overlapping it: 0x80 the player, else the enemy; 0xFF none
    UCHAR At_sce_no;        // script area the object was found in (Sce_at_check)
    LONG Attribute;         // OM_SEMI_TRANSP, OM_LIGHT_OFF (SCENARIO.H);
                            // PresetObjectGT3_neo and GT4_neo take the work from here on as a
                            // MD_WORK
    ULONG* pTmd;            // triangle part of the model
    ULONG* pPacket;         // its two packet buffers
    ULONG* pTmd2;           // quadrangle part of the model
    ULONG* pPacket2;        // its two packet buffers
    MATRIX M;               // local matrix; M.t is the position
    SHORT Old_x;            // position of the last frame, x
    SHORT Old_y;            // position of the last frame, y
    SHORT Old_z;            // position of the last frame, z
    UCHAR unk46[2];         // unknown
    MATRIX Workm;           // world matrix
    SVECTOR Cdir;           // rotation, 4096 to a turn; Om_trans builds M's rotation from it
    CVECTOR Poly_rgb;       // colour given to the model's polygons
    MATRIX* pSuper;         // parent matrix
    AT_SIZE* pAt_size;      // hit size (OBA.H); for a script object it points into the script
    AT_POS* pAt_pos;        // turned hit offset
    UCHAR Tpage;            // texture page the model was mapped to
    UCHAR Clut;             // CLUT number the model was mapped to
    UCHAR nFloor;           // floor number
    UCHAR unk83[5];         // unknown
    SHORT Water;            // water surface height, 0 = none; Om_move clears it
    UCHAR unk8A[2];         // unknown
    UCHAR Push_cnt;         // frames the player has pushed at the box; 8 pushing, 10 and up refused
    UCHAR unk8D[7];         // unknown
};

// prototypes

/*
    collision of the work pEm with the object pOm, taken as a box that is not
    turned, and the work as a square of half side its radius W. When they
    overlap in x, y and z, puts the object's number in pEm's At_obj_no and the
    work's (0x80 for the player) in the object's, and separates them by moving
    pEm (Mode 0) or the object (Mode 1): in y when they did not overlap in y at
    last frame's heights, else along x or z. Returns 1 when the object was moved
    in x or z. Mode 2 only returns whether they overlap in x and z. Does nothing
    and returns 0 when pEm has Be_flg 0x40 or pOm has OM_NO_COLLISION
 */
INT Oma_ck_oba(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm, INT Mode);

/*
    pushes the object pOm2 out of the object pOm, in y when they did not overlap
    in y at last frame's heights, else along x or z; returns 1 when they
    overlapped, 0 otherwise. Skipped, returning 0, when either has
    OM_SKIP_OM_HIT
 */
INT Oma_ck_om(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2);

/*
    keeps the work over the top of the object pOm: the top, drawn in on each
    side by half the work's radius, is an area centred on the object's
    position. On an axis where the centre of the work's hit cylinder was inside
    it by last frame's position and is outside it now, the work is put back on
    that edge. The heights are not tested. Does nothing when pEm has Be_flg
    0x40 or pOm has OM_NO_COLLISION
    returns 0
 */
INT Oma_pull(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm);

/*
    returns an active object whose floor rectangle, widened by R, holds the
    work, or 0; floors are not compared. The height compared is the work's, so
    the one found first, scanning from the highest index, is kept
 */
OBJ_MODEL_WORK* Oma_get_in_om(OBJ_MODEL_WORK* pEm, INT R);

/*
    returns 1 when the point 563 ahead of the work is inside a square of side
    1800 (1400 when Mode is not 0) centred on the object's hit box
 */
INT Oma_ck_front(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm, INT Mode);

/*
    while the player is not on an object, looks for an object with OM_ENABLED
    or OM_MV on the player's floor, in front of the player, whose floor
    rectangle, drawn in by 112, holds the point pPos. Stores it in
    G.pGet_on_om and returns 1, or returns 0
 */
INT Oma_on_check(VECTOR* pPos);

/*
    sets the direction a box falls (Om_fall_dir_x and _z), away from the player:
    along z when their x positions are closer than 900, otherwise along x. Also
    saves the box's rotation about x and z
 */
VOID Om_set_fall_dir(OBJ_MODEL_WORK* pOm);

/*
    looks 800 ahead of the player, along the nearest quarter turn of his
    heading, and starts the climb or the jump down there (Routine_1 = 9) if it
    is allowed; returns 1 when it started, 0 otherwise

    climb: when the collision entry there has Type bit 0, or an object is there
    to climb onto (Oma_on_check), unless an object stands there one floor above
    the player's or two below. Else a jump down, unless an object one floor
    below, or one on the player's floor other than the one he stands on, holds
    the point (rectangles widened by 450). It is from the object he stands on
    when the point Oma_ck_front uses (Mode 1) is off it, and then needs lower
    ground ahead; otherwise it needs Type bit 1 and lower ground. Routine_2
    tells pl_mv08 which: 1 climb, 0x81 climb onto an object, 2 jump off an
    object, the entry's Type bits 1-3 for a jump by the collision data
 */
INT Oma_pl_updown_ck(VOID);

/*
    a test like Oma_pl_updown_ck's for a work pEm, which is not changed, without
    the climb onto an object and the drop from one. Returns 1 when the collision
    data ahead has bit 0 and no active object one floor up or two down is there;
    without bit 0, returns 2 when it has bit 1, no active object is there on the
    work's floor or one down and the ground ahead is lower; else 0
 */
INT Oma_Spl_updown_ck(OBJ_MODEL_WORK* pEm);

/*
    returns 1 when the object is on the floor Floor and the point is inside its
    floor rectangle widened by R
    declared without a parameter list for EM_SUB2.C: its calls pass their
    arguments unconverted
 */
#ifdef EM_SUB2_C
INT Omd_in_check();
#else
INT Omd_in_check(VECTOR* pPos, OBJ_MODEL_WORK* pOm, INT R, UCHAR Floor);
#endif

/*
    turns the object by the rotation pAdd, applied after its own rotation (so
    about the parent's axes), and sets Cdir to the angles of the result, from
    which Om_trans rebuilds the matrix
 */
VOID Rot_add_matrix(OBJ_MODEL_WORK* pOm, SVECTOR* pAdd);

/*
    starts the level step between a floor and the top of an object
    (Routine_1 = 0xD, pl_mv_step); Player_move calls it each frame. While
    STAT_ON_OBJ is set it steps off, with Routine_2 = 0, when the ground 290
    ahead is at the work's height. Otherwise it steps on, with Routine_2 = 1,
    when an object with OM_MV standing one floor below, whose top is then level
    with the work's floor, holds the point 740 ahead in its floor rectangle
    drawn in by 260 (the object is stored in G.pGet_on_om)
    no value is returned
 */
INT Oma_pl_step_ck(OBJ_MODEL_WORK* pEm);

#endif      // OMA_H
