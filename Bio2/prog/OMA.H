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

// room object model work (Ob_model[]). its first part lines up with ENEMY_WORK, and SCE_TASK.pWork
// points at either
struct tagOBJ_MODEL_WORK
{
    ULONG Be_flg;           // OM_* bits (SCENARIO.H)
    UCHAR Routine_0;        // state of the object's routine
    UCHAR Routine_1;        // step of the routine
    UCHAR Routine_2;        // counter of the routine
    UCHAR Routine_3;        // use unknown
    UCHAR Id;               // OM_ID_* (SCENARIO.H); Om_move_tbl[Id - 1] is its routine
    UCHAR Sc_id;            // from Obj_model_set; for water, its entry in Mizu_size_tbl and Mizu_tbl
    UCHAR At_obj_no;        // work that pushed against it: 0x80 the player, else the enemy
    UCHAR At_sce_no;        // script area the object was found in (Sce_at_check)
    LONG Attribute;         // OM_SEMI_TRANSP, OM_LIGHT_OFF (SCENARIO.H);
                            // PresetObjectGT3_neo takes the work from here on as a MD_WORK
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
    SVECTOR Cdir;           // rotation
    CVECTOR Poly_rgb;       // colour given to the model's polygons
    MATRIX* pSuper;         // parent matrix
    AT_SIZE* pAt_size;      // hit size (OBA.H); for a script object it points into the script
    AT_POS* pAt_pos;        // turned hit offset
    UCHAR Tpage;            // texture page the model was mapped to
    UCHAR Clut;             // CLUT number the model was mapped to
    UCHAR nFloor;           // floor number
    UCHAR unk83[5];         // unknown
    SHORT Water;            // water surface height, 0 = none
    UCHAR unk8A[2];         // unknown
    UCHAR Push_cnt;         // frames the player has pushed it
    UCHAR unk8D[7];         // unknown
};

// prototypes

/*
    tests the work pEm against the object pOm and, when they overlap in x, y and
    z, notes each in the other's At_obj_no (0x80 for the player) and separates
    them by moving pEm (Mode 0) or the object (Mode 1). Returns 1 when the
    object was moved in x or z. Mode 2 only returns whether they overlap in x
    and z. Does nothing and returns 0 when pEm has Be_flg 0x40 or pOm has
    OM_NO_COLLISION
 */
INT Oma_ck_oba(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm, INT Mode);

/*
    pushes the object pOm2 out of the object pOm; returns 1 when they
    overlapped, 0 otherwise
 */
INT Oma_ck_om(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2);

/*
    keeps the work over the top of the object pOm: undoes a step past an edge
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
    returns 1 when the point just in front of the work is inside a square of
    side 1800 (1400 when Mode is not 0) centred on the object
 */
INT Oma_ck_front(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm, INT Mode);

/*
    while the player is not on an object, looks for an object with OM_ENABLED
    or OM_MV on the player's floor, in front of the player, that holds the point
    pPos. Stores it in G.pGet_on_om and returns 1, or returns 0
 */
INT Oma_on_check(VECTOR* pPos);

/*
    sets the direction a pushed box falls, away from the player along z when
    their x positions are closer than 900, otherwise along x, and keeps the
    box's rotation
 */
VOID Om_set_fall_dir(OBJ_MODEL_WORK* pOm);

/*
    starts the player's climb or drop (Routine_1 = 9) when the collision data
    or an object ahead allows it; returns 1 when it started, 0 otherwise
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
    applies the rotation pAdd to the object's matrix and sets Cdir from the
    result
 */
VOID Rot_add_matrix(OBJ_MODEL_WORK* pOm, SVECTOR* pAdd);

/*
    sets the work's Routine_1 to 0xD: while STAT_ON_OBJ is set, when
    the ground ahead is at the work's height; otherwise when an object with
    OM_MV, one floor down, is ahead (stored in G.pGet_on_om)
    no value is returned
 */
INT Oma_pl_step_ck(OBJ_MODEL_WORK* pEm);

#endif      // OMA_H
