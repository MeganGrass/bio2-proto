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
extern VOID (*St_map_tbl[])(VOID);          // map number and floor routines, one per stage
extern VOID (*St_cmd_tbl[])(VOID);          // item command routines, by St.rtn[3]
extern VOID (*St_combine_tbl[])(VOID);      // sub routines that use or equip an item, by St.rtn[4]
extern VOID (*St_mix_tbl[])(VOID);          // sub routines that combine two items, by St.rtn[4]
extern USHORT St_map_file[];                // map picture file number of each floor
extern INT (*Map_aot_func_tbl[])();         // map area handlers, by MAP_AOT.Type
extern VOID (*St_map_screen_tbl[])(VOID);   // map screen routines, by St.rtn[2]
extern INT Map_Uatari;                      // U_atari before a map area hit

// prototypes

/*
    sets up the item screen: primitives, panel positions and the fade in
 */
VOID St_init_item_screen(VOID);

/*
    runs the item screen for a frame: the command menu or the chosen command,
    and draws. Triangle on pad 2 fills the equipped slot to its largest count
 */
VOID St_item_screen(VOID);

/*
    draws the item screen for one frame
 */
VOID St_disp_item_screen(VOID);

/*
    runs the item command of the item screen: the item cursor, the command
    window and the chosen command. Select starts a debug mode that changes the
    item in the slot under the cursor; Triangle on pad 2 fills the equipped slot
    to its largest count
 */
VOID St_item_cmd(VOID);

/*
    runs the routine of St_cmd_tbl that St.rtn[3] selects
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
    chooses the St_combine_tbl routine for the selected item: equip, take off,
    change the weapon, use, or cannot be used
 */
VOID St_combine_check(VOID);

/*
    equips the selected weapon when none is equipped, sliding its picture in
 */
VOID St_equip_in(VOID);

/*
    takes the weapon off, sliding its picture out
 */
VOID St_equip_out(VOID);

/*
    uses a healing item: plays the sweep over the life gauge, then removes the item
    and changes the life and PL_STAT_POISON of the player
 */
VOID St_use_item(VOID);

/*
    does nothing
 */
VOID St_nothing(VOID);

/*
    changes the equipped weapon to the selected one
 */
VOID St_equip_change(VOID);

/*
    shows a message for an item that cannot be used
 */
VOID St_cant_use(VOID);

/*
    runs the current sub routine of combining two items
 */
VOID St_mix(VOID);

/*
    picks the second item and tries to combine the two
 */
VOID St_mix_select(VOID);

/*
    moves the two pieces of the second item cursor toward each other over 8
    steps, then back over 8 steps with that cursor on the first one, and closes
    the command window
 */
VOID St_mix_anime(VOID);

/*
    sets St.map_no (the room's St_map_pos_tbl entry) and St.map_floor (its map
    sprites and picture), first stage; a room with no case changes neither
 */
VOID St_map_stage0(VOID);

/*
    sets St.map_no (the room's St_map_pos_tbl entry) and St.map_floor (its map
    sprites and picture), second stage; a room with no case changes neither
 */
VOID St_map_stage1(VOID);

/*
    sets St.map_no (the room's St_map_pos_tbl entry) and St.map_floor (its map
    sprites and picture), third stage; a room with no case changes neither
 */
VOID St_map_stage2(VOID);

/*
    sets St.map_no (the room's St_map_pos_tbl entry) and St.map_floor (its map
    sprites and picture), fourth stage; a room with no case changes neither
 */
VOID St_map_stage3(VOID);

/*
    sets St.map_no (the room's St_map_pos_tbl entry) and St.map_floor (its map
    sprites and picture), fifth stage; a room with no case changes neither
 */
VOID St_map_stage4(VOID);

/*
    sets St.map_no (the room's St_map_pos_tbl entry) and St.map_floor (its map
    sprites and picture), sixth stage; a room with no case changes neither
 */
VOID St_map_stage5(VOID);

/*
    runs the map opened from the item screen: slides the item screen away, waits
    for St_map_read_task, shows the map picture until cancel or L1 is pressed,
    and slides back
 */
VOID St_map(VOID);

/*
    task: reads the picture of the floor shown on the map
 */
VOID St_map_read_task(VOID);

/*
    runs the file screen: slides the item screen away, waits for cancel or R1,
    and slides back
 */
VOID St_file(VOID);

/*
    sets up the map screen: changes to cut St.cut_no, sets up the sprites, runs
    the room script that places the map areas and fades in over 30 frames. A
    script file is read for the first and fifth stages only; the others run what
    the load buffer already holds
 */
VOID St_init_map_screen(VOID);

/*
    draws the map screen: panels, item counts, item cursors and the picked item
 */
VOID St_disp_map_screen(VOID);

/*
    runs the map screen for a frame: input unless the script holds it, then the room
    script and drawing
 */
VOID St_map_screen(VOID);

/*
    runs the chosen entry of the map screen menu, or moves the menu cursor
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
    back to the first step; cancel on the list closes it and returns to the menu
 */
VOID Map_cursor_move(VOID);

/*
    runs script tasks 10 to 13 until each yields, and stops a task whose next opcode
    is 1
 */
VOID Map_sce_scheduler_main(VOID);

/*
    runs the handler of every map area whose rectangle, edges included, holds
    the point (x, y), after storing the area's number in U_atari
 */
VOID Map_aot_check(INT x, INT y);

/*
    map area handler 0: restores the area number saved by Map_aot_check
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
    map area handler 3: starts the event that the data gives, while St.rtn[2] is 1
 */
INT Aot_hint_event(USHORT* pData);

/*
    map area handler 4: starts the event when the picked item is the one the data names
 */
INT Aot_hint_key(USHORT* pData);

/*
    saves the VRAM under the map screen, sets up its sprites and fades it in
 */
VOID Map_screen_init(VOID);

/*
    draws the map screen; when Start or cancel is newly pressed, goes on to
    St_exit (St.rtn[0])
 */
VOID Map_screen_wait(VOID);

/*
    queues the status screen sprites of the map screen for the current display buffer
 */
VOID Map_screen_draw(VOID);

#endif      // ST_SUB00_H
