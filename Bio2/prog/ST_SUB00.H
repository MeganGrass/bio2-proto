/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ST_SUB00.H
 */

#ifndef ST_SUB00_H
#define ST_SUB00_H

#include "DEF\TYPES.H"
#include "SCE1.H"
#include "STATUS.H"

// globals
extern VOID (*St_map_tbl[])(VOID);          // routines that set map_room_no and Map_no, one per stage
extern VOID (*St_cmd_tbl[])(VOID);          // item command routines, by St.rtn[3]
extern VOID (*St_combine_tbl[])(VOID);      // sub routines that use or equip an item, by St.rtn[4]
extern VOID (*St_mix_tbl[])(VOID);          // sub routines that combine two items, by St.rtn[4]
extern USHORT St_map_file[];                // map picture file number of each floor, by St.Map_no
extern INT (*Map_aot_func_tbl[])();         // map area handlers, by MAP_AOT.Type
extern VOID (*St_map_screen_tbl[])(VOID);   // map screen routines, by St.rtn[2]
extern INT Map_Uatari;                      // U_atari before a map area hit

// prototypes

/*
    sets up the item screen: primitives, panel positions and the fade in. Draws
    it each frame and returns when the fade has ended
 */
VOID St_init_item_screen(VOID);

/*
    runs the item screen for a frame and draws it. St.rtn[2] is 0 for the menu
    (item command, map, file or leave; L1 and R1 open the map and the file
    screen, Start or cancel leaves), 1 the map, 2 the file screen and 3 the item
    command. Leaving steps St.rtn[0]. Triangle on pad 2 sets the count of the
    equipped slot to its item's largest; St.Equip_item_no is not checked for
    0x80 (nothing equipped)
 */
VOID St_item_screen(VOID);

/*
    draws the item screen for one frame: the sprite groups, the life gauge, the
    item counts and pictures and, while it is shown, the map
 */
VOID St_disp_item_screen(VOID);

/*
    runs the item command of the item screen for a frame, stepped by St.rtn[3]:
    moving the item cursor, the command window (use or equip, combine, or leave
    the item command) and the chosen command. On the item cursor, cancel returns
    to the menu and Start leaves the status screen.
    Select on pad 1 starts a debug editor that puts any item id, with count 10,
    into the slot under the cursor. Triangle on pad 2 does what it does in
    St_item_screen
 */
VOID St_item_cmd(VOID);

/*
    runs the routine of St_cmd_tbl that St.rtn[3] selects; the table has one
    entry and nothing calls this
 */
VOID St_cmd(VOID);

/*
    moves the item cursor; cancel goes back to the menu
 */
VOID St_cmd_move(VOID);

/*
    runs the current sub routine of using or equipping the selected item
 */
VOID St_combine(VOID);

/*
    chooses the St_combine_tbl routine for the selected item. An id below 0x15
    is a weapon: take off when the equipped item has the same id, else equip, or
    change when something is equipped. 0x22 to 0x2F, except 0x25, are used;
    other ids cannot be used
 */
VOID St_combine_check(VOID);

/*
    equips the selected weapon when none is equipped, over 11 frames: the lower
    part of the face panel slides down, and the weapon's picture appears at the
    sixth and moves down. Then closes the command window
 */
VOID St_equip_in(VOID);

/*
    takes the weapon off over 11 frames: its picture moves up and is gone from
    the sixth, and the lower part of the face panel slides up. Then closes the
    command window
 */
VOID St_equip_out(VOID);

/*
    uses a healing item: plays the sweep over the life gauge (none for ids 0x2E
    and 0x2F), then removes the item, closes the gap in the slots and, by item
    id, changes the player's life and/or clears PL_STAT_POISON. Amounts added to
    the life are not limited here, and item 0x2F sets it to 77, which can lower
    it
 */
VOID St_use_item(VOID);

/*
    does nothing
 */
VOID St_nothing(VOID);

/*
    changes the equipped weapon to the selected one: its picture moves into
    place over 11 frames, a single width one from the right and a double width
    one from above. Then closes the command window
 */
VOID St_equip_change(VOID);

/*
    for an item that cannot be used: closes the command window, shows a message
    and goes back to the item cursor when the message has ended
 */
VOID St_cant_use(VOID);

/*
    runs the current sub routine of combining two items
 */
VOID St_mix(VOID);

/*
    moves the second item cursor; confirm tries to combine the items under the
    two cursors. When they combine, closes a gap left in the slots (Sort_item)
    and goes on to St_mix_anime; otherwise, and on cancel, closes the command
    window
 */
VOID St_mix_select(VOID);

/*
    moves the two pieces of the second item cursor toward each other over 8
    steps, then puts that cursor on the slot of the first one and moves them
    back over 8 steps, and closes the command window
 */
VOID St_mix_anime(VOID);

/*
    sets St.map_room_no (the room's St_map_pos_tbl entry) and St.Map_no (the
    floor, for its map sprites and picture), first stage: the entry is the room
    number. A room with no case changes neither
 */
VOID St_map_stage0(VOID);

/*
    St_map_stage0 for the second stage: the entry is the room number + 38
 */
VOID St_map_stage1(VOID);

/*
    St_map_stage0 for the third stage: the entry is the room number + 50
 */
VOID St_map_stage2(VOID);

/*
    St_map_stage0 for the fourth stage: the entry is the room number + 65, so
    its entries are also entries of the third stage
 */
VOID St_map_stage3(VOID);

/*
    St_map_stage0 for the fifth stage: the entry is the room number + 77
 */
VOID St_map_stage4(VOID);

/*
    St_map_stage0 for the sixth stage: the entry is the room number + 98
 */
VOID St_map_stage5(VOID);

/*
    runs the map opened from the item screen for a frame, stepped by St.rtn[3]:
    slides the item screen away, waits for St_map_read_task, shows the map until
    cancel or L1 is pressed, and slides back. The VRAM that the map picture
    takes is saved before and restored after
 */
VOID St_map(VOID);

/*
    task: reads the picture of the floor St.Map_no into St_map_img_buf and ends
 */
VOID St_map_read_task(VOID);

/*
    runs the file screen for a frame, stepped by St.rtn[3]: slides the item
    screen away, waits for cancel or R1, and slides back. No file is shown
 */
VOID St_file(VOID);

/*
    sets up the map screen: saves the cut number and changes to cut St.cut_no,
    sets up the sprites, runs event 0 of the map screen's script, which places
    the map areas, and draws 31 frames while it fades in. A script file is read
    into TIMFile for the first and fifth stages only; the others run what TIMFile
    already holds
 */
VOID St_init_map_screen(VOID);

/*
    draws the map screen: its sprite groups, item counts and pictures and, while
    the cursor is on the map with a picked item, that item's picture
 */
VOID St_disp_map_screen(VOID);

/*
    runs the map screen for a frame: the St_map_screen_tbl routine of St.rtn[2]
    (while SYS_MAP_SCR_HOLD is set, only hides the cursor instead), then event 1
    of the map screen's script, effects, drawing and the room objects. Clears
    script flags 16 to 31 of Map_scr_flg before the script and U_atari after it
 */
VOID St_map_screen(VOID);

/*
    runs the menu of the map screen for a frame: confirm runs the entry under
    the cursor (move the map cursor, pick an item or leave), cancel leaves, and
    the directions move the cursor
 */
VOID St_map_menu(VOID);

/*
    slides the menu away, moves the map cursor with the pad (not while R1 is
    held), selects the map areas under it on confirm, and slides back on cancel
 */
VOID St_map_cursor(VOID);

/*
    runs the item and map cursor of the map screen, stepped by St.rtn[3]: slides
    the item list in, picks an item into St.file_no, slides the list off, then
    moves the cursor over the map and selects map areas. Cancel on the map goes
    back to the first step; cancel on the list closes it and returns to the
    menu. While R1 is held the cursor moves only left and right, twice as fast
 */
VOID Map_cursor_move(VOID);

/*
    Sce_scheduler_main for the map screen's script tasks, 10 to 13: runs each
    busy one until it gives up the frame, and stops a task whose next opcode is
    1 (Evt_end). Does not clear the script results
 */
VOID Map_sce_scheduler_main(VOID);

/*
    runs the handler of every map area whose rectangle, edges included, holds
    the point (x, y), after storing the area's slot number in U_atari. It looks
    through Map_aot_ary until it has seen Map_aot_ctr used slots, with no bound
    on the slot number
 */
VOID Map_aot_check(INT x, INT y);

/*
    map area handler 0: puts back the U_atari value from before this area was
    tested, so that an area of this type leaves no number
 */
INT Aot_hint_exit(USHORT* pData);

/*
    map area handler 1: nothing
 */
INT Aot_hint_nop0(USHORT* pData);

/*
    map area handler 2: nothing
 */
INT Aot_hint_nop1(USHORT* pData);

/*
    map area handler 3: while St.rtn[2] is 1 (the map cursor without an item),
    starts event pData[1] on script task pData[0]
 */
INT Aot_hint_event(USHORT* pData);

/*
    map area handler 4: when an item is picked and its id is pData[2], starts
    event pData[1] on script task pData[0]
 */
INT Aot_hint_key(USHORT* pData);

/*
    sets up the unused map hint screen (St.rtn[1] 2, which no code selects):
    saves part of VRAM into the load buffer, sets up the sprites and draws 31 frames while
    it fades in
 */
VOID Map_screen_init(VOID);

/*
    draws the unused map hint screen; when Start or cancel is newly pressed, goes on to
    St_exit (St.rtn[0])
 */
VOID Map_screen_wait(VOID);

/*
    queues the unused map hint screen for the current display buffer: its
    sprite groups, 19 to 24, and the item counts and pictures
 */
VOID Map_screen_draw(VOID);

#endif      // ST_SUB00_H
