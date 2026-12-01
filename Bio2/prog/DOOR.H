/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\DOOR.H
 */

#ifndef DOOR_H
#define DOOR_H

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>

// one door model
struct tagDOOR_WORK
{
    ULONG Be_flg;           // non-zero: drawn
    UCHAR unk04[4];         // not accessed by name
    UCHAR Id;               // from the script record
    UCHAR Type;             // from the script record
    UCHAR unk0A[2];         // not accessed by name
    // from here to pPacket2 is an MD_WORK (MD_SUB.H). Of the flags, bits 2-3 give the
    // semi-transparency mode of new packets; with bit 4 Door_Trans also loads Workm as the light
    // matrix; it clears bits 9-11 of each drawn model
    LONG Attribute;         // flags; the model work (DOOR_MW) starts here
    ULONG* pTmd;            // GT3 part of the model
    ULONG* pPacket;         // its packets
    ULONG* pTmd2;           // second part of the model
    ULONG* pPacket2;        // packets of the second part
    SHORT M[3][3];          // rotation; with Pos_x..z a MATRIX
    USHORT unk32;           // unknown
    LONG Pos_x;             // position x
    LONG Pos_y;             // position y
    LONG Pos_z;             // position z
    UCHAR unk40[8];         // unknown
    MATRIX Workm;           // M composed with the parent: the transform used to project
    SHORT Cdir_x;           // rotation about x
    SHORT Cdir_y;           // rotation about y
    SHORT Cdir_z;           // rotation about z
    UCHAR unk6E[2];         // unknown
    ULONG Poly_rgb;         // packet colour
    MATRIX* pSuper;         // parent matrix, 0 = the camera
    UCHAR unk78[0x14];      // unknown
    USHORT Attribute2;      // draw flags (DOOR_ATTR2_*) read by Door_Trans and DoorSort
    UCHAR Model_no;         // model in the door TMD
    UCHAR Free;             // brightness counter
};

// the start of a model work as DoorSort sees it: &DOOR_WORK.Attribute
struct tagDOOR_MW
{
    ULONG Attribute;        // DOOR_WORK.Attribute
    ULONG* pTmd;            // model header: word 0 vertices, word 4 index records, word 5 their count
    ULONG* pPacket;         // POLY_GT3, two per record
    UCHAR unk0C[0x58];      // not accessed through this type
    CVECTOR Poly_rgb;       // DOOR_WORK.Poly_rgb
};

// door drawing work
struct tagDOOR
{
    ULONG* pPrepacket;      // where Door_model_init builds the next packets
    ULONG* pTmd_adr;        // object table of the door TMD
    ULONG* pPackettop;      // next free byte of the DivideGT3 packet buffer
    DIVPOLYGON3 Divp;       // DivideGT3 work
};

// camera record given to Set_view; Door_init clears it
struct tagDOOR_CAMERA
{
    USHORT unk00;           // only cleared
    USHORT ViewR;           // only cleared
    LONG View_p[3];         // view point
    LONG View_r[3];         // reference point
    ULONG* pSp;             // only cleared
    USHORT unk20[8];        // only cleared
};

// Door_model_set script record
struct tagDOOR_MODEL_SET_REC
{
    UCHAR Opcode;           // script opcode
    UCHAR No;               // pDwork index
    UCHAR Id;               // copied to DOOR_WORK.Id
    UCHAR Type;             // copied to DOOR_WORK.Type
    UCHAR Be_flg;           // copied to DOOR_WORK.Be_flg
    UCHAR Model_no;         // model in the door TMD
    // copied to DOOR_WORK.Attribute2: bits 0-2 parent work, bit 3 has a parent, and the
    // DOOR_ATTR2_* bits
    USHORT Attribute2;      // parent and draw flags
    SHORT Attribute;        // copied to DOOR_WORK.Attribute
    SHORT Pos_x;            // position x
    SHORT Pos_y;            // position y
    SHORT Pos_z;            // position z
    USHORT Cdir_x;          // rotation about x
    USHORT Cdir_y;          // rotation about y
    USHORT Cdir_z;          // rotation about z
};

// DOOR_WORK.Attribute2 bits. Bits 6 and 7 select DoorSort's ordering table: 0x40 Ot2, 0x80 Ot1,
// 0xC0 Ot0 while fade 0 is off and Ot1 while it is on
#define DOOR_ATTR2_SUBDIV_ACTIVE    0x0020  // DoorSort subdivides the triangles
#define DOOR_ATTR2_FRAME_ANIM       0x0200  // Free counts up by 4, wrapping, and sets the packet colour

// one step of the door task
typedef VOID (*DOOR_PROC)(VOID);

extern USHORT Dtex_file[1];             // door file number, by door texture type
extern DOOR_PROC pDoor_proc_tbl[4];     // steps run by Door_main, 0 ends the list
extern DOOR_CAMERA Door_Camera_Work;    // camera of the door sequence
extern DOOR_WORK* pDwork[10];           // door work slot pointers; Door_init sets the first four
extern ULONG* DrOfs_tbl;                // walks the door file's offset table
extern DOOR Door;                       // door drawing work
extern UCHAR Door_unk_am[4];            // unknown; no code names it
extern UCHAR Door_unk_as[4];            // unknown; no code names it
extern UCHAR Door_unk_lz[4];            // unknown; no code names it

/*
    task entry of the door sequence, the animation of a door shown while the
    next room loads: runs the procedures of pDoor_proc_tbl in order. The last
    one ends the task
 */
VOID Door_main(VOID);

/*
    sets SYS_DOOR_PROCESS and Vloop 0, clears the door works and the camera,
    relocates the door file (read by Door_texture_load), loads its sound,
    texture and models, starts event 0 of its script on task 10, sets the
    camera and stores the door record's Door_type in SaveData
 */
VOID Door_init(VOID);

/*
    once a frame while script task 10 is active: runs the door script and draws
    the door
 */
VOID Door_move(VOID);

/*
    selects the door script (Sce.Type 1) and runs the active ones of tasks 10 to
    13 until each yields. A task whose next opcode is then Evt_end is stopped
 */
VOID Door_scheduler_main(VOID);

/*
    waits until fade 0 is off, then sets Vloop back to 2, clears
    SYS_DOOR_PROCESS and ends the door task
 */
VOID Door_exit(VOID);

/*
    picks this frame's DivideGT3 packet buffer, builds the rotation of each of
    the four door works and, for those with Be_flg set, the projection
    transform, then draws the model. A model with DOOR_ATTR2_FRAME_ANIM changes
    brightness
 */
VOID Door_Trans(VOID);

/*
    projects a door model's triangles with the matrices in the GTE, unlit, and
    links those not facing away into the ordering table that bits 6 and 7 of
    Attribute2 select, or subdivides them (DOOR_ATTR2_SUBDIV_ACTIVE). With both
    bits clear the ordering table entry is not set. The quadrangles of the
    model are not drawn
 */
VOID DoorSort(DOOR_MW* pMw, DOOR_WORK* pw);

/*
    script opcode: fills a door work from the record (a DOOR_MODEL_SET_REC),
    builds its model and moves the script past the record. Neither the work
    number nor the parent number is range checked. Returns 1
 */
INT Door_model_set(SCE_TASK* pSce);

/*
    binds door work no to model model_no of the door TMD, a pair of object
    entries (triangles, then quadrangles), gives it a mid grey colour and builds
    its packets at Door.pPrepacket
 */
VOID Door_model_init(UCHAR no, ULONG model_no);

/*
    copies the door sound header section of the door file, size bytes, to
    DOOR_VH_ADDR, opens the VAB header in it as the VAB of slot 0 in place of
    any open there, and sends the sample body to the SPU, waiting until it has
    arrived
 */
VOID Door_snd_load(ULONG size);

/*
    copies size bytes, from the offset table entry DrOfs_tbl points to (not
    from the data the entry points to), to just below the packet area.
    Door_init passes the size of the script, which then runs from where it was
    loaded; no use of the copy found
 */
VOID Door_scd_copy(ULONG size);

/*
    reads the door file that the door record's Dtex_type selects to
    DOOR_DATA_ADDR, sleeping the task between the steps of the read
 */
VOID Door_texture_load(VOID);

#endif      // DOOR_H
