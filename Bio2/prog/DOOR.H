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
    MATRIX Workm;           // world matrix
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
    CVECTOR Rgb;            // DOOR_WORK.Poly_rgb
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
    USHORT Attribute2;      // bits 0-2 parent work, bit 3 has a parent
    SHORT Attribute;        // copied to DOOR_WORK.Attribute
    SHORT Pos_x;            // position x
    SHORT Pos_y;            // position y
    SHORT Pos_z;            // position z
    USHORT Cdir_x;          // rotation about x
    USHORT Cdir_y;          // rotation about y
    USHORT Cdir_z;          // rotation about z
};

// DOOR_WORK.Attribute2 bits. bits 6 and 7 select DoorSort's ordering table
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

/*
    task entry of the door sequence run between rooms: runs the procedures of
    pDoor_proc_tbl in order
 */
VOID Door_main(VOID);

/*
    sets SYS_DOOR_PROCESS, sets up the door works, relocates the door file,
    loads its sound, texture and models, starts its script and sets the camera
 */
VOID Door_init(VOID);

/*
    runs the door script and draws the door while script task 10 is active
 */
VOID Door_move(VOID);

/*
    selects the door script (Sce.Type 1) and runs the active ones of tasks 10 to
    13 until each yields. A task whose next opcode is then Evt_end is stopped
 */
VOID Door_scheduler_main(VOID);

/*
    waits until fade 0 is off, then restores Vloop, clears SYS_DOOR_PROCESS and
    ends the door task
 */
VOID Door_exit(VOID);

/*
    picks this frame's packet buffer, then builds each active door model's
    matrix and draws it
 */
VOID Door_Trans(VOID);

/*
    projects a door model's triangles and links the front facing ones into the
    ordering table that bits 6 and 7 of Attribute2 select, or subdivides them
    (DOOR_ATTR2_SUBDIV_ACTIVE). With both bits clear the ordering table entry
    is not set
 */
VOID DoorSort(DOOR_MW* pMw, DOOR_WORK* pw);

/*
    script opcode: fills a door work from the record and builds its model.
    Returns 1
 */
INT Door_model_set(SCE_TASK* pSce);

/*
    binds a door work to a model of the door TMD and builds its packets
 */
VOID Door_model_init(UCHAR no, ULONG model_no);

/*
    copies the door sound header out of the door file, opens it as the VAB of
    slot 0 in place of any open there, and sends the sample body to the SPU,
    waiting until it has arrived
 */
VOID Door_snd_load(ULONG size);

/*
    copies size bytes, from the offset table entry DrOfs_tbl points to (not
    from the data the entry points to), to just below the packet area
 */
VOID Door_scd_copy(ULONG size);

/*
    reads the door file selected by the door's texture type
 */
VOID Door_texture_load(VOID);

#endif      // DOOR_H
