/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STATUS.H
 */

#ifndef STATUS_H
#define STATUS_H

#include "DEF\TYPES.H"

// one item slot (G.SaveData.Item_work[])
struct tagITEM_WORK
{
    UCHAR Id;       // item id, 0 = empty
    UCHAR Num;      // item count
    // 0 single width, 1 or 2: first or second half of a double width item
    UCHAR Size;
    UCHAR unk3;     // unknown
};

// one mix entry of an item
struct tagITEM_MIX_DATA
{
    UCHAR Object_item_id;   // the item it mixes with
    UCHAR Result_item;      // id of the result, stored in St.Mixed_id by Check_item_mix
    UCHAR Mix_type;         // way of mixing (Mix_item), returned by Check_item_mix
    UCHAR Mixed_pix_no;     // picture number of the result, stored in St.mix_pix_no
};

// item table entry, one per item id
struct tagITEM_DATA
{
    UCHAR Item_max;                 // largest count of one slot
    UCHAR unk01[3];                 // unknown, 0 in every row of Item_data_tbl
    ITEM_MIX_DATA* Item_mix_data;   // its mix entries
    UCHAR Color;                    // colour of the count digits: they use St.clut[Color + 2]
    UCHAR Item_mix_num;             // number of mix entries
    UCHAR unk0A[2];                 // unknown
};

// the status screen work
struct tagST_WORK
{
    UCHAR cursor;           // menu cursor
    UCHAR icursor;          // item cursor; 10 = the equipped weapon
    UCHAR icursor2;         // second item cursor (mix partner)
    UCHAR rtn[5];           // routine number of each level
    UCHAR step;             // step of the running sub routine
    UCHAR unk09[3];         // unknown
    UCHAR equip_no;         // slot of the equipped item, 0x80 = none
    UCHAR equip_no_old;     // equip_no before the last change
    UCHAR cursor_on;        // 1 while the item or map cursor is active
    UCHAR unk0F[1];         // unknown
    UCHAR cut_no;           // cut shown on the map screen
    UCHAR face_col;         // brightness of the face panel's sprite
    UCHAR equip_id_old;     // item id equipped when the screen was opened
    UCHAR file_no;          // item slot picked on the map screen, 0x80 = none
    SCHAR ofs_x0;           // x offset of the first piece of the second item cursor
    SCHAR ofs_y0;           // y offset of the first piece
    SCHAR ofs_x1;           // x offset of the second piece
    SCHAR ofs_y1;           // y offset of the second piece
    UCHAR ecg_mode;         // sweep over the life gauge: 0 none, 1, 2
    UCHAR Mixed_id;         // mix: id of the result; Mix_item writes it to the slots
    UCHAR cursor_sub;       // cursor of the item command window
    UCHAR icursor_bak;      // item cursor kept while icursor is 10
    SHORT menu_x;           // face panel, screen x
    SHORT menu_y;           // face panel, screen y
    SHORT equip_x;          // picture of the equipped item, x
    SHORT equip_y;          // picture of the equipped item, y
    SHORT items_x;          // item list, x
    SHORT items_y;          // item list, y
    SHORT list_x;           // life gauge panel, x
    SHORT list_y;           // life gauge panel, y
    SHORT sel_x;            // command menu, x
    SHORT sel_y;            // command menu, y
    SHORT sub_x;            // item command window, x
    SHORT sub_y;            // item command window, y
    SHORT wall_x;           // first background panel, x
    SHORT wall_y;           // first background panel, y
    SHORT wall_x2;          // set by Status, not read
    SHORT wall_y2;          // set by Status, not read
    SHORT map_cx;           // map cursor position, x
    SHORT map_cy;           // map cursor position, y
    SHORT scan_y;           // y of the horizontal sweep (ecg_mode 2)
    SHORT ecg_cnt;          // x of the vertical sweep (ecg_mode 1)
    SHORT ecg_cnt2;         // x of the heartbeat wave
    SCHAR bright;           // pulsing brightness (map player marker, second sprite of St_sprt_life)
    SCHAR bright_cnt;       // its counter, 0 to 63
    USHORT map_x;           // marker x as St_init_map_sprt placed it
    USHORT map_y;           // player marker position on the map, y
    SHORT face_y;           // y offset of the face panel
    UCHAR unk4E[2];         // unknown
    UCHAR mix_pix_no;       // picture number of a mix result, 0 = none
    UCHAR map_no;           // St_map_pos_tbl entry of the current room
    UCHAR map_floor;        // floor shown on the map
    UCHAR unk53[1];         // unknown
    USHORT clut[8];         // the CLUTs of the screen
    DR_MODE dmode[3][2];    // draw modes, per display buffer
    UCHAR dbg_rtn;          // debug item editor: step, 0 = off
    UCHAR dbg_id;           // debug item editor: item id
};

// source rectangle and position of one status screen sprite
struct tagST_SPRT_DATA
{
    USHORT X;   // screen position, x
    USHORT Y;   // screen position, y
    USHORT W;   // width
    USHORT H;   // height
    USHORT U;   // texture position, u
    USHORT V;   // texture position, v
};

// one sprite group
struct tagST_SPRT_TBL
{
    USHORT Clut;            // index into St.clut
    USHORT Num;             // sprites in the group
    ST_SPRT_DATA* pData;    // one record per sprite
    SPRT* pPrim;            // two buffers per sprite
};

// where each map picture puts the player marker
struct tagST_MAP_POS
{
    SHORT X;            // marker origin on the screen, x
    USHORT Y;           // marker origin on the screen, y
    USHORT Scale_x;     // world to map scale, x
    USHORT Scale_z;     // world to map scale, z
};

// sprites of the map of one floor
struct tagST_MAP_FLOOR
{
    USHORT Num;             // number of sprites
    USHORT unk02;           // unknown
    ST_SPRT_DATA* pData;    // one record per sprite
};

// globals
extern ST_SPRT_TBL St_sprt_tbl[25];     // the sprite groups
extern UCHAR St_init_item0[10];         // item ids of the first six slots, player Id < 4
extern UCHAR St_init_item1[10];         // item ids of the first six slots, other players
extern UCHAR St_init_num[10];           // item counts of the first six slots
extern VOID (*St_proc_tbl[])(VOID);     // status task routines, by St.rtn[0]
extern VOID (*St_init_tbl[])(VOID);     // screen set-up, by St.rtn[1]
extern VOID (*St_main_tbl[])(VOID);     // screen main routine, by St.rtn[1]
extern VOID (*St_exit_tbl[])(VOID);     // drawn while fading out, by St.rtn[1]
extern ST_WORK St;                      // the status screen work

// prototypes

/*
    reads the item pictures into RDTFile and gives the player the starting items
    in the first six of ten item slots, with their pictures, emptying the
    others. Sets ten slots, equips slot 0 and clears the screen's routine
    numbers
 */
VOID Status_init(VOID);

/*
    runs the status screen task: clears St.rtn[0] and St.rtn[2] to St.rtn[4],
    then runs the St_proc_tbl routine of St.rtn[0] once a frame
 */
VOID Status_task(VOID);

/*
    enters the status screen: suspends task 0, sets the pad repeat, Main.Vloop,
    the cut's view, draw modes, CLUTs and work, sorts the items, sets up screen
    St.rtn[1] and goes on to St_main
 */
VOID Status(VOID);

/*
    calls the main routine of the current screen
 */
VOID St_main(VOID);

/*
    fades the screen out, reloads the weapon data if the equipped item changed,
    restores the room view and the player's routine, resumes task 0 and ends the
    task
 */
VOID St_exit(VOID);

/*
    sets up both buffers of the sprites of one St_sprt_tbl entry
 */
SPRT* St_init_sprt(UCHAR no);

/*
    sets up the 8x8 digit sprites
 */
SPRT* St_init_num_sprt(SPRT* p);

/*
    sets up the pictures of the ten item slots and two for the large item
    picture; on the item screen also the face panel's sprite, two panel sprites
    and the 8 by 6 background pieces
 */
SPRT* St_init_item_sprt(SPRT* p);

/*
    sets up the semi-transparent lines at the line buffer
 */
LINE_F2* St_init_line(LINE_F2* p);

/*
    sets up the map screen sprites: the player marker quads, two fixed sprites
    and the floor's map sprites; stores the marker position in St.map_x/y
 */
SPRT* St_init_map_sprt(VOID);

/*
    places the player marker on the map, storing St.map_y, and queues it with
    the two fixed sprites and the floor's map sprites; the marker is added
    first, so it is drawn over them
 */
SPRT* St_disp_map_marker(VOID);

/*
    places one group of status screen sprites for the current buffer and queues
    those that are to show; the group number selects how. Group 4 is placed but
    not queued
 */
SPRT* St_disp_sprt(UCHAR no);

/*
    draws the sprite of one item slot, when the player has that slot
 */
SPRT* St_disp_slot(UCHAR no, SPRT* p);

/*
    moves the item cursor over the two columns of slots on frames with
    SYS_PAD_REPEAT set; every call puts the second cursor on it
 */
VOID St_move_cursor(VOID);

/*
    moves the second item cursor over the two columns of slots on frames with
    SYS_PAD_REPEAT set
 */
VOID St_move_cursor2(VOID);

/*
    draws the life gauge: the heartbeat wave of condition no and the sweep that
    ecg_mode selects, which clears ecg_mode when it ends. Each call also steps
    the wave and the pulsing brightness St.bright
 */
LINE_F2* St_disp_ecg(UCHAR no, LINE_F2* p);

/*
    draws the count under one item picture: type 0 in the item list, 1 on the
    equipped weapon. An empty slot and ids of 0x22 and up get none; in the list
    the second half of a double width item gets none, and type 1 reads the count
    from the first half. Returns p past three digits of two buffers
 */
SPRT* St_disp_num(SPRT* p, UCHAR no, UCHAR color, UCHAR type);

/*
    loads an item picture to its cell in VRAM; type 1 is a double width picture
 */
VOID Pix_trans(USHORT set_no, USHORT type, ULONG* addr);

/*
    copies the picture of cell base to cell object

    ST_SUB01 passes an int source slot, and sees these parameter types
 */
#ifdef ST_SUB01_C
VOID Pix_move(INT base, USHORT object);
#else
VOID Pix_move(UCHAR base, USHORT object);
#endif

/*
    copies the empty cell to cell set_no
 */
VOID Pix_clear(USHORT set_no);

#ifdef _STATUS_C_

/*
    returns the number of item slots the player has
 */
static inline UCHAR St_item_num_max(VOID);

/*
    returns St.cursor_on
 */
static inline UCHAR St_cursor_on(VOID);

#endif
#endif      // STATUS_H
