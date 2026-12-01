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
    UCHAR Mixed_pix_no;     // the result's MIXITEM.PIX picture (from 1, 0 none), for St.Mixed_pix_no
};

// item table entry, one per item id
struct tagITEM_DATA
{
    UCHAR Item_max;                 // largest count of one slot
    UCHAR unk01[3];                 // unknown, 0 in every row of Item_data_tbl
    ITEM_MIX_DATA* Item_mix_data;   // its mix entries
    UCHAR Item_num_col;             // colour of the count digits: they use St.clut[Item_num_col + 2]
    UCHAR Item_mix_num;             // number of mix entries
    UCHAR unk0A[2];                 // unknown
};

// the status screen work
struct tagST_WORK
{
    UCHAR Mcursol0;          // command menu cursor: 0 top, 1 left, 2 bottom, 3 right, 4 centre
    // 10 = the position on the face panel's sprite, where confirm takes the equipped item off
    UCHAR Icursol_main;      // item cursor (slot number, or 10)
    UCHAR Icursol_sub;       // second item cursor (mix partner)
    // routine numbers, a level each: [0] St_proc_tbl, [1] the screen (0 item, 1 map, 2 the unused
    // map hint screen), [2] to [4] levels inside the screen; the map and file slides count frames
    // in [4]
    UCHAR rtn[5];
    UCHAR step;              // step of the running sub routine
    UCHAR unk09[3];          // unknown
    UCHAR Equip_item_no;     // slot of the equipped item, 0x80 = none
    UCHAR equip_no_old;      // Equip_item_no as it was before the last equip or weapon change
    UCHAR cursor_on;         // 1 while the item or map cursor is active
    UCHAR unk0F[1];          // unknown
    UCHAR cut_no;            // cut shown on the map screen
    UCHAR face_col;          // brightness of the face panel's sprite
    UCHAR Equip_item_id_old; // item id equipped when the screen was opened
    UCHAR file_no;           // item slot picked on the map screen, 0x80 = none
    SCHAR ofs_x0;            // x offset of the first piece of the second item cursor
    SCHAR ofs_y0;            // y offset of the first piece
    SCHAR ofs_x1;            // x offset of the second piece
    SCHAR ofs_y1;            // y offset of the second piece
    UCHAR Recover_type;      // sweep over the life gauge: 0 none, 1 green rightwards, 2 blue upwards
    UCHAR Mixed_id;          // mix: id of the result; Mix_item writes it to the slots
    UCHAR Mcursol1;          // cursor of the item command window
    UCHAR icursor_bak;       // item cursor kept while Icursol_main is 10
    SHORT menu_x;            // face panel, screen x
    SHORT menu_y;            // face panel, screen y
    SHORT equip_x;           // large item picture (equipped item; map screen: picked item), x
    SHORT equip_y;           // large item picture, y
    SHORT Itemlist_pos_x;    // item list, x
    SHORT Itemlist_pos_y;    // item list, y
    SHORT Status_pos_x;      // life gauge panel, x
    SHORT Status_pos_y;      // life gauge panel, y
    SHORT Menu0_pos_x;       // command menu, x
    SHORT Menu0_pos_y;       // command menu, y
    SHORT Menu1_pos_x;       // item command window, x
    SHORT Menu1_pos_y;       // item command window, y
    SHORT wall_x;            // the item screen's 128 by 63 panel and sprite group 4, x
    SHORT wall_y;            // the same, y
    SHORT wall_x2;           // set by Status, not read
    SHORT wall_y2;           // set by Status, not read
    SHORT map_cx;            // map cursor position, x
    SHORT map_cy;            // map cursor position, y
    SHORT Cure_y;            // bottom line of the upward sweep, y from Status_pos_y
    SHORT Heal_x;            // leading edge of the rightward sweep; screen x is Heal_x - 19 + Status_pos_x
    SHORT Ecg_x;             // leading edge of the heartbeat wave, on the same x scale as Heal_x
    SCHAR bright;            // pulsing brightness (map player marker, second sprite of St_sprt_life)
    SCHAR bright_cnt;        // its counter, 0 to 63
    USHORT Map_pos_x;        // marker x as St_init_map_sprt placed it
    USHORT Map_pos_y;        // player marker position on the map, y
    SHORT face_y;            // y offset of the face panel's lower part and sprite
    UCHAR unk4E[2];          // unknown
    UCHAR Mixed_pix_no;      // picture of a mix result in MIXITEM.PIX, from 1; 0 = none
    UCHAR map_room_no;       // St_map_pos_tbl entry of the current room
    UCHAR Map_no;            // floor shown on the map (St_map_floor_tbl, St_map_file)
    UCHAR unk53[1];          // unknown
    USHORT clut[8];          // the CLUTs of the screen
    DR_MODE Dmode[3][2];     // [page: 0 pictures and background, 1 sprite groups and digits, 2 map][buffer]
    UCHAR dbg_rtn;           // debug item editor: step, 0 = off
    UCHAR dbg_id;            // debug item editor: item id
};

// source rectangle and position of one status screen sprite
struct tagST_SPRT_DATA
{
    USHORT X;   // position, x: on the screen, or from the point St_disp_sprt places the group at
    USHORT Y;   // position, y, likewise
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
    SPRT* pPrim;            // two per sprite; the second is used while G.Cbuf_id is 0
};

// where the map puts the player marker for one room
struct tagST_MAP_POS
{
    SHORT X;            // marker origin on the screen, x
    USHORT Y;           // marker origin on the screen, y
    USHORT Scale_x;     // world to map scale, x: map pixels per world unit * 2^20 in St_disp_map_marker
    USHORT Scale_z;     // world to map scale, z, likewise
};

// sprites of the map of one floor
struct tagST_MAP_FLOOR
{
    USHORT Num;              // number of sprites
    USHORT unk02;            // unknown
    ST_SPRT_DATA* pMap_data; // one record per sprite
};

// globals
extern ST_SPRT_TBL St_sprt_tbl[25];     // the sprite groups
extern UCHAR St_init_item0[10];         // item ids of the first six slots, player Id < 4
extern UCHAR St_init_item1[10];         // item ids of the first six slots, other players
extern UCHAR St_init_num[10];           // item counts of the first six slots
extern VOID (*St_proc_tbl[])(VOID);     // status task routines, by St.rtn[0]
extern VOID (*St_init_tbl[])(VOID);     // screen set-up, by St.rtn[1]
extern VOID (*St_main_tbl[])(VOID);     // screen main routine, by St.rtn[1]
extern VOID (*St_exit_tbl[])(VOID);     // screen drawing while fading out, by St.rtn[1]
extern ST_WORK St;                      // the status screen work

// prototypes

/*
    sets up the starting inventory: ten slots, the starting items of the
    player (chosen by G.Player.Id) with their pictures in the first six, the
    other four empty, slot 0 equipped. Loads the item pictures through the
    RDTFile buffer and clears the status screen's routine numbers
 */
VOID Status_init(VOID);

/*
    the status screen task. Runs the St_proc_tbl routine of St.rtn[0] (set up,
    main, leave) once a frame, starting at set up. St.rtn[1], the screen to
    open, is left as the caller set it
 */
VOID Status_task(VOID);

/*
    enters the status screen: suspends task 0, makes the directions
    auto-repeat, sets Main.Vloop to 0, sets up the cut's view, the CLUTs, draw
    modes and St, closes the first gap in the item list (Sort_item), sets up
    screen St.rtn[1] and goes on to St_main
 */
VOID Status(VOID);

/*
    runs a frame of the current screen (St_main_tbl)
 */
VOID St_main(VOID);

/*
    leaves the status screen: fades it out, loads the new weapon's model and
    sounds if the equipped item changed, restores the room view (the cut after
    the map screen, else the background) and Main.Vloop, restarts the player's
    routine, resumes task 0 and ends the task
 */
VOID St_exit(VOID);

/*
    sets up the sprites of St_sprt_tbl group no from its records, a pair each;
    returns the end of what it set up
 */
SPRT* St_init_sprt(UCHAR no);

/*
    sets up at p the pairs of 8x8 digit sprites that St_disp_num draws with:
    33 on the item screen, 30 otherwise; returns the end
 */
SPRT* St_init_num_sprt(SPRT* p);

/*
    sets up at p the pairs of sprites of the pictures: the ten item slots and
    two for the large item picture; on the item screen also the face panel's
    sprite (ahead of those two), two panel sprites and the 8 by 6 background
    pieces. Returns the end
 */
SPRT* St_init_item_sprt(SPRT* p);

/*
    sets up at p 64 pairs of semi-transparent lines for St_disp_ecg; returns
    the end
 */
LINE_F2* St_init_line(LINE_F2* p);

/*
    sets up the primitives of the map picture of floor St.Map_no: the player
    marker quads at St_map_ft4, and two fixed sprites and the floor's sprites at
    St_map_sprt. Stores a first marker position in St.Map_pos_x/y; returns the
    end of the sprites
 */
SPRT* St_init_map_sprt(VOID);

/*
    draws the map picture: places the player marker from the player's x and z
    and the room's St_map_pos_tbl entry, storing St.Map_pos_y, and queues it
    with the two fixed sprites and the floor's sprites, over which it is drawn.
    The sprites queued are the first of each pair for either display buffer
 */
SPRT* St_disp_map_marker(VOID);

/*
    places the sprites of St_sprt_tbl group no for the current buffer and
    queues those that are to show; the group number selects how (see
    St_sprt_tbl). Group 4 is placed but not queued. Returns the sprite of the
    current buffer that follows the group
 */
SPRT* St_disp_sprt(UCHAR no);

/*
    places and queues the picture of item slot no, when the player has that
    slot. p is that slot's sprite for the current buffer; returns the next
    slot's
 */
SPRT* St_disp_slot(UCHAR no, SPRT* p);

/*
    moves the item cursor over the two columns of slots, by the directions held
    on frames with SYS_PAD_REPEAT set; every call puts the second cursor on it
 */
VOID St_move_cursor(VOID);

/*
    moves the second item cursor in the same way
 */
VOID St_move_cursor2(VOID);

/*
    draws the life gauge's moving lines with those of St_init_line at p: the
    heartbeat wave of condition no (Life_status_ck) and the sweep that
    St.Recover_type selects, which sets it back to 0 when it ends. Each call
    also steps the wave and the pulsing brightness St.bright
 */
LINE_F2* St_disp_ecg(UCHAR no, LINE_F2* p);

/*
    draws the count of slot no on its picture: type 0 in the item list, 1 on the
    large picture of the equipped item (not drawn when St.Equip_item_no is
    0x80). color picks the digits' CLUT, St.clut[color + 2]. An empty slot, a
    slot the player does not have and ids of 0x22 and up get none; in the list
    the second half of a double width item gets none, and type 1 reads the
    count from the first half. p is the current buffer's first of three digit
    sprites; returns the same for the next count
 */
SPRT* St_disp_num(SPRT* p, UCHAR no, UCHAR color, UCHAR type);

/*
    loads an item picture from addr into VRAM cell set_no (cells 0 to 9 belong
    to the item slots of those numbers). type 0 is one cell, 40 by 30 pixels of
    8 bits; type 1 is a double width picture, 80 by 30, over cells set_no and
    set_no + 1; other types do nothing
 */
VOID Pix_trans(USHORT set_no, USHORT type, ULONG* addr);

/*
    copies the picture of cell base to cell object, one cell wide

    ST_SUB01.C, which defines ST_SUB01_C, sees base declared as an INT
 */
#ifdef ST_SUB01_C
VOID Pix_move(INT base, USHORT object);
#else
VOID Pix_move(UCHAR base, USHORT object);
#endif

/*
    clears cell set_no by copying cell 11, the empty cell, over it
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
