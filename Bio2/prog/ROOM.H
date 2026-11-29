/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ROOM.H
 */

#ifndef ROOM_H
#define ROOM_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"

// camera cut record (ROOM_WORK.pRcut[Cut_no])
struct tagRCUT
{
    UCHAR unk00[2];     // unknown
    USHORT ViewR;       // projection distance * 128
    LONG View_p[3];     // camera position
    LONG View_r[3];     // look-at point
    ULONG* pSp;         // background priority sprite table
};

// header of the loaded room file at G.pRoom. Set_room turns the members from pEdt0 to pRbj from
// file offsets into pointers
struct tagROOM_WORK
{
    UCHAR nSprite;              // priority sprites of the cut, set by Psp_set
    UCHAR nCut;                 // number of camera cuts
    UCHAR nOmodel;              // number of room object models
    UCHAR unk03[3];             // unknown
    UCHAR Reverb_lv;            // reverb setting given to the sound effect tones
    UCHAR nSprite_max;          // priority sprite works to allocate
    ULONG* pEdt0;               // sound effect table of the room's first sound bank
    ULONG* pVh0;                // VAB header of the first bank
    ULONG* pVb0;                // sample data of the first bank; free work is reused from here
    ULONG* pEdt1;               // sound effect table of the enemy sound bank
    ULONG* pVh1;                // VAB header of the enemy bank
    ULONG* pVb1;                // sample data of the enemy bank
    SCA_HEAD* pSca;             // collision data
    RCUT* pRcut;                // camera cut records
    VCUT* pVcut;                // camera switch table
    LIGHT_CUT_DATA* pLight;     // lights of each cut
    MODEL_LINK_INFO* pOmodel;   // files of the room object models
    SHORT* pFloor;              // a count, then the FLOOR_AREA records
    SHORT* pBlock;              // route areas: a count, then 6-halfword records
    UCHAR* pMessage;            // message data
    UCHAR* pScdx;               // script run once by Sce_scheduler_set
    UCHAR* pScd;                // main script
    ULONG* unk48;               // unknown; turned into a pointer, no other access
    ULONG* pEsp_hed;            // effect data
    ULONG* pEsp_end;            // end of the effect data
    ULONG* pEsp_tim;            // effect pictures
    ULONG* pEsp_tim_end;        // end of the effect picture data
    ULONG* pRbj;                // room motion data
    RCUT Cut[1];                // the cut records, one per cut
};

// one body ("SHITAI") object: G.Shitai[], G.Shitai_num in use
struct tagSHITAI_WORK
{
    ULONG Attribute;    // OM_LIGHT_OFF: drawn without lighting; the MD_WORK starts here
    TMD_HEAD* pTmd;     // triangle part of the model
    POLY_GT3* pPacket;  // its packets, two per polygon, one per display buffer
    TMD_HEAD* pTmd2;    // quadrangle part of the model
    POLY_GT4* pPacket2; // its packets, two per polygon, one per display buffer
    MATRIX Mat;         // local matrix; Mat.t is the position
    SHORT Old_x;        // saved position, x
    SHORT Old_y;        // saved position, y
    SHORT Old_z;        // saved position, z
    UCHAR unk3A[2];     // unknown
    MATRIX Lmat;        // world matrix
    SVECTOR Rot;        // rotation
    ULONG Poly_rgb;     // colour given to the polygons
    MATRIX* pSuper;     // parent matrix
};

// a removed enemy's body: G.SaveData.Shitai[], by Em_set_flg
struct tagSHITAI_SAVE
{
    USHORT Id;          // enemy Id
    UCHAR unk02[2];     // unknown
    UCHAR Dir;          // Cdir_y / 16
    SCHAR X;            // Pos_x / 256
    SCHAR Y;            // Pos_y / 256
    SCHAR Z;            // Pos_z / 256
};

// globals
extern USHORT Rdt_tbl1[];   // room file numbers, stage 1
extern USHORT Rdt_tbl2[];   // room file numbers, stage 2
extern USHORT Rdt_tbl3[];   // room file numbers, stage 3
extern USHORT Rdt_tbl4[];   // room file numbers, stage 4
extern USHORT Rdt_tbl5[];   // room file numbers, stage 5
extern USHORT Rdt_tbl6[];   // room file numbers, stage 6
// per stage: room file numbers; Set_room reads the next file with STAT_PLAYER set
extern USHORT* Rdt_tbl[];

// prototypes

/*
    empties free work and the body list, clears bits 0-15 of G.Status_flg and
    changes the player model when Change_player differs from Player.Id & 0xF.
    Then loads the room file, turns the file offsets in it into pointers and
    sets up collision, cut, models, sounds, priority sprites, scripts, motion
    data and enemies
 */
VOID Set_room(VOID);

/*
    loads the stage's overlay and requests that task slot 2 start its entry
    function; the room files and free work start after it
 */
VOID Set_stage(VOID);

/*
    removes an enemy, saving where its body lies, and lets an enemy that waits for
    a free place take its place
 */
VOID Shitai_save_set(ENEMY_WORK* pEm);

/*
    makes a body object from saved record No
 */
VOID Shitai_set(INT No);

/*
    loads the body model into free work and maps it to texture page 15 and CLUT
    row 8
 */
VOID Shitai_tmd_load(VOID);

/*
    lights and draws the body objects that are inside the camera region G.Cccut;
    those with OM_LIGHT_OFF are drawn without lighting
 */
VOID Shitai_trans(VOID);

#endif      // ROOM_H
