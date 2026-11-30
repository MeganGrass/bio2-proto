/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE_AT.H
 */

#ifndef SCE_AT_H
#define SCE_AT_H

#include "DEF\TYPES.H"

// the door action record G.pSce_aot_on points at: destination (GAME.C) and door kind (DOOR.C)
struct tagIN_DOOR_WORK
{
    SHORT Next_pos_x;   // player position after the door, x
    SHORT Next_pos_y;   // player position after the door, y
    SHORT Next_pos_z;   // player position after the door, z
    SHORT Next_cdir_y;  // player direction after the door
    UCHAR Next_stage;   // destination stage
    UCHAR Next_room;    // destination room
    UCHAR Next_cut;     // destination cut
    UCHAR Next_nfloor;  // destination floor
    UCHAR Dtex_type;    // index into Dtex_file
    UCHAR Door_type;    // door kind
};

// script area record; the handler's data follows the width and depth, or the four corners of a
// four-point region
struct tagSCE_AOT
{
    UCHAR Id;       // index into Sce_at_jump_tbl; 0 = nothing
    UCHAR Type;     // SCE_* bits (SCENARIO.H)
    UCHAR nFloor;   // bit 7: any floor
    UCHAR Super;    // bit 7: attached, bit 6: to an enemy, bits 0-5: number
    SHORT X;        // rectangle, x (a four-point region is a SCE_AOT2)
    SHORT Z;        // z
    USHORT W;       // width
    USHORT D;       // depth
    USHORT Side;    // first data halfword of handlers 12 and 13
    UCHAR No;       // their byte for G.pEm->unk09E
};

// the start of a four-point area record
struct tagSCE_AOT2
{
    UCHAR Id;       // as SCE_AOT.Id
    UCHAR Type;     // as SCE_AOT.Type
    UCHAR nFloor;   // as SCE_AOT.nFloor
    UCHAR Super;    // as SCE_AOT.Super
    SHORT Xz[4][2]; // the corners, {x, z}; for an attached area, offsets from what it is on
};

// region tested by Hit_ck_box
struct tagHIT_BOX
{
    SHORT X;    // low corner, x
    SHORT Z;    // low corner, z
    USHORT W;   // width
    USHORT D;   // depth
};

// floor area record, after the count at ROOM_WORK.pFloor
struct tagFLOOR_AREA
{
    SHORT X;            // low corner, x; 0 ends the list
    SHORT Z;            // low corner, z
    SHORT W;            // width
    SHORT D;            // depth
    UCHAR Val;          // value of the floor area
    UCHAR unk09[3];     // unknown
};

// globals
extern ULONG (*Sce_at_jump_tbl[])();    // area handlers, by SCE_AOT.Id
extern SCE_AOT* pCAot;                  // area being handled
extern ULONG Old_Fatari[1];             // G.SaveData.F_atari before the hit test
extern ULONG Old_Uatari[1];             // G.SaveData.U_atari before the hit test
extern ULONG Bg_tim_wd;                 // width given to Bg_image_set; not read
extern ULONG Bg_tim_ht;                 // height given to Bg_image_set; not read
extern ULONG Bg_tim_on;                 // 1: the buffer holds a .tim, whose header is skipped

// prototypes

/*
    returns 1 if the point is inside the box in x and z
 */
USHORT Hit_ck_box(VECTOR* pPos, HIT_BOX* pBox);

/*
    tests the work pEm, made G.pEm, against the script areas of its floor (or of
    any floor) whose type has one of the attribute bits and whose SCE_MANUAL bit
    equals auto_flg, and runs the handlers with pCAot at the area. The SCE_UNDER
    and SCE_FRONT bits select the work's position and a point ahead of it for
    the test; the front point is not tried after an under hit. An under hit puts
    the area number in U_atari, a front hit in F_atari, and a
    handled hit also in At_sce_no. With auto_flg set, passes over areas of Id 0
    and returns after the first hit with the handler's result; else returns 0
 */
ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg);

/*
    handler 0: restores the two area numbers saved before the test
 */
ULONG Nothing(VOID* pData);

/*
    handler 1: shows a message
 */
ULONG Sce_Message(USHORT* pData);

/*
    handler 2: keeps the data pointer for the door, sets Game.Doordemo_flg and
    stops the game work
 */
ULONG Sce_Door(VOID* pData);

/*
    handler 3: starts an event script
 */
ULONG Sce_Event(UCHAR* pData);

/*
    handler 4: sets or clears a flag bit; data = { flag array, bit, on/off }
 */
ULONG Sce_Flg_chg(USHORT* pData);

/*
    handler 5: nothing
 */
ULONG Sce_Normal(VOID* pData);

/*
    handler 6: sets STAT_STATUS_SCREEN and sets the status screen to open its map
    screen at a given cut
 */
ULONG Sce_Map_screen(UCHAR* pData);

/*
    handler 7: stairs; sets the height of G.pEm from its distance along the area;
    data = { side, step width, step height }
 */
ULONG Sce_Step_height(SHORT* pData);

/*
    handler 8: sets G.pEm's Water, the water surface height
 */
ULONG Sce_Water(USHORT* pData);

/*
    handler 9: when no item is being picked up, starts picking up the area's item
 */
ULONG Sce_Item(UCHAR* pData);

/*
    handler 10: unless DAMAGE_FLG_BUSY is set, damages G.pEm. While Life is not
    negative it starts the hit routine and pushes the work away from the middle
    of the area; else it starts routine 3. Returns 1; data = { hit routine,
    unused byte, damage }
 */
ULONG Sce_Damage(UCHAR* pData);

/*
    handler 11: adds the three data halfwords, read unsigned, to G.pEm's
    position
 */
ULONG Sce_Move(USHORT* pData);

/*
    handler 12: sets Routine_1 11 and gives unk09E the area's byte. Routine_2 is
    1 when G.pEm is in the lower half of the area along x and Side is 0, or in
    the upper half and Side is 1, else 2. Sets STAT_PL_BUSY and returns 1
 */
ULONG Sce_Stairs_x(VOID* pData);

/*
    handler 13: does what handler 12 does along z, with bit 7 set in unk09E
 */
ULONG Sce_Stairs_z(VOID* pData);

/*
    returns 0; unused
 */
INT Sce_at_nop0(VOID);

/*
    empty; unused
 */
VOID Sce_at_nop1(VOID);

/*
    checks the script areas for one frame: the player, the enemies and the room
    object models
 */
VOID Sce_at(VOID);

/*
    returns the value of the floor area that holds the point; no return value is set
    when none does

    declared without a parameter list outside SCE_AT.C: SND and the zombie's
    overlay source pass whole words
 */
#ifdef SCE_AT_C
LONG Floor_check(SHORT x, SHORT z);
#else
LONG Floor_check();
#endif

/*
    keeps the picture's width, height and a flag; flag 1 tells Bg_image_load
    that the buffer holds a .tim
 */
VOID Bg_image_set(ULONG a, ULONG b, ULONG c);

/*
    loads a 320x240 picture from the TIM buffer to VRAM at (0, y); with flag 1
    (Bg_image_set), the picture starts 0x14 bytes into the buffer
 */
VOID Bg_image_load(SHORT y);

#endif      // SCE_AT_H
