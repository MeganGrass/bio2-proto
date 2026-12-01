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

// script area record ("AOT"), which lies in the script; the handler's data follows the width and
// depth, or the four corners of a four-point region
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
    UCHAR No;       // their byte for G.pEm->unk09E; the stairs routines take bits 0-2 as the
                    // count of floors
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
    UCHAR Type;         // value of the floor area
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
    equals auto_flg, and runs the handlers with pCAot at the area. auto_flg is 0
    for the checks made every frame and SCE_MANUAL for the check the player asks
    for with a button. The SCE_UNDER and SCE_FRONT bits select the work's
    position and a point 620 ahead of it for the test; the front point is not
    tried after an under hit. An under hit puts the area number in U_atari, a
    front hit in F_atari, and a handled hit also in At_sce_no. With auto_flg set,
    passes over areas of Id 0 and returns after the first hit with the handler's
    result; else handles every hit and returns 0
 */
ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg);

/*
    handler 0, for an area with no event: restores U_atari and F_atari to what
    they were before the area was tested. The per-frame check calls it, so such a
    hit leaves only At_sce_no; the check with auto_flg set passes over the area
    without calling it
 */
ULONG Nothing(VOID* pData);

/*
    handler 1: shows a message of the room's; data = { message number,
    bits 16-31 of the G.Stop_flg bits set while it is active }, as halfwords
 */
ULONG Sce_Message(USHORT* pData);

/*
    handler 2: a door. Keeps the data pointer (an IN_DOOR_WORK) in
    G.pSce_aot_on, starts the leaving of the room view (Game.Doordemo_flg) and
    stops the game work by setting G.Stop_flg bits 24-31
 */
ULONG Sce_Door(VOID* pData);

/*
    handler 3: starts an event script with Event_exec; data = halfword task
    number at [0], event number in byte [3]
 */
ULONG Sce_Event(UCHAR* pData);

/*
    handler 4: sets or clears a flag bit; data = { flag array, bit, on/off }, as
    halfwords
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
    handler 7: steps walked on without a stairs routine. Puts G.pEm, and its
    Ground, at the height of the step it is on: (distance / step width + 1) *
    step height, the distance measured into a rectangular area from the edge that
    side names (0 low x, 1 high z, 2 high x, 3 low z). Other sides are not
    checked for. Any offset of an attached area is not applied.
    data = { side, step width, step height }, as halfwords; the height is
    negative for steps that rise
 */
ULONG Sce_Step_height(SHORT* pData);

/*
    handler 8: sets G.pEm's Water, the water surface height, to the data halfword
 */
ULONG Sce_Water(USHORT* pData);

/*
    handler 9: when no item is being picked up, starts picking up the area's item
    (its id is data byte [0])
 */
ULONG Sce_Item(UCHAR* pData);

/*
    handler 10: unless DAMAGE_FLG_BUSY is set, damages G.pEm. While Life is not
    negative it starts the hit routine (routine 2) and moves the work 200 away
    from the middle of the area, taken as a rectangle; else it starts death
    (routine 3) if that is not running. Returns 1; data = { hit routine, unused
    byte, halfword damage }
 */
ULONG Sce_Damage(UCHAR* pData);

/*
    handler 11: adds the three data halfwords to G.pEm's position. They are read
    unsigned, so each adds 0 to 0xFFFF
 */
ULONG Sce_Move(USHORT* pData);

/*
    handler 12: stairs that run along x, in a rectangular area. Puts G.pEm in
    Routine_1 11, with Routine_2 1 to go up or 2 to go down, and gives unk09E
    the area's byte. It goes up when it is in the half that Side names (0 the
    low x half, 1 the high one) and down otherwise. Sets STAT_PL_BUSY and
    returns 1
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
    the areas' per-frame check (not the SCE_MANUAL ones): the player, the live
    enemies and the room object models, whether those are live or not
 */
VOID Sce_at(VOID);

/*
    returns the Type of the first floor area of the room that holds the point.
    Snd_se_walk takes it for the footstep sound: bit 7 starts an effect at the
    foot, and bits 0-6 are added to the sound number. The first record is tested
    even in an empty list, and no return value is set when no area holds the
    point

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
