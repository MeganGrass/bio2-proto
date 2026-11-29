/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM_SET.H
 */

#ifndef EM_SET_H
#define EM_SET_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "JOINT.H"

// enemy placement record of a room's enemy table
struct tagROOM_ENEMY_TBL
{
    SHORT Pos_x;            // x position
    SHORT Pos_y;            // y position, a multiple of -1800 (a floor) in almost every record
    SHORT Pos_z;            // z position
    SHORT unk06;            // 100, 120 or 0
    SHORT unk08;            // always 0
    SHORT Cdir_y;           // y rotation
    SHORT unk0C;            // always 0
    UCHAR Id;               // enemy type id, 0x10 - 0x4B
    UCHAR Type;             // enemy subtype
    UCHAR nFloor;           // floor number, 0 - 3
    UCHAR unk11;            // 0 or 1
    UCHAR unk12;            // 0 or 1
    UCHAR unk13;            // always 0
};

// one room's entry in the per-stage enemy table
struct tagSET_EM_JMP
{
    ULONG Num;              // number of entries in pAdr; some tables hold more records
    ROOM_ENEMY_TBL* pAdr;   // room enemy table
};

extern AT_SIZE Em_at_size_dmy;      // hit size Sce_em_set gives a new enemy
extern VOID (*Em_move_tbl[64])();   // enemy routines, indexed by ENEMY_WORK.Id - 0x10; the stage
                                    // overlays store their routines in it

/*
    marks the 20 enemy slots free
 */
VOID Enemy_work_clr(VOID);

/*
    does nothing
 */
VOID Em_set(VOID);

/*
    runs the routine of every enemy in use, with G.pEm set to it, and clears its
    Water afterwards
 */
VOID Enemy_move(VOID);

/*
    takes ofs from the space of a body part to world space and stores that
    position in pos. Returns nonzero when it is, in x and z, closer to pEm than
    the sum of pEm's hit radius and the radius passed in pos->vx
 */
INT Parts_hit_ck(PARTS_W* parts, SVECTOR* ofs, SVECTOR* pos, ENEMY_WORK* pEm);

#endif      // EM_SET_H
