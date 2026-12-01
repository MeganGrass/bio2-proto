/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ST_SUB04.H
 */

#ifndef ST_SUB04_H
#define ST_SUB04_H

#include "DEF\TYPES.H"
#include "STATUS.H"

// globals
extern ITEM_DATA Item_data_tbl[72];         // item table, by item id
// the sprite records of the groups in St_sprt_tbl (STATUS)
extern ST_SPRT_DATA St_sprt_frame[26];      // frame of the three screens, groups 0, 12 and 19
extern ST_SPRT_DATA St_sprt_item_list[15];  // item list, groups 1, 13 and 20
extern ST_SPRT_DATA St_sprt_life_panel[1];  // group 10
extern ST_SPRT_DATA St_sprt_life[2];        // the player's condition, group 2
extern ST_SPRT_DATA St_sprt_face[9];        // face panel, group 3
extern ST_SPRT_DATA St_sprt_wall[1];        // group 4
extern ST_SPRT_DATA St_cursor_pos[13];      // command menu, group 6; also the menu cursor positions
extern ST_SPRT_DATA St_sprt_item_cmd[11];   // item command window, group 7
extern ST_SPRT_DATA St_sprt_menu_cursor[2]; // menu cursor, groups 5, 15 and 21
extern ST_SPRT_DATA St_cursor_ofs0[24];     // item cursor pieces, 3 sets of 8, by kind of slot
extern ST_SPRT_DATA St_cursor_ofs1[6];      // second item cursor pieces, 3 sets of 2, likewise
extern ST_SPRT_DATA St_sprt_group11[4];     // group 11, drawn while the item screen shows the map
extern ST_SPRT_DATA St_sprt_map_cursor[1];  // map cursor, group 14
extern ST_SPRT_DATA St_sprt_map_menu[11];   // the map screen's menu, group 16
extern ST_SPRT_DATA St_sprt_hint_menu[11];  // unused map hint screen's menu, group 22
extern SHORT* St_ecg_wave_tbl[6];           // y and height pairs, one wave per condition
extern UCHAR St_ecg_color_tbl[6][4];        // r, g, b, and which of them fade along the wave
extern USHORT St_item_uv[12][2];            // texture position of each item picture cell
extern SHORT St_item_pos[11][2];            // item slot and cursor positions, from St.Itemlist_pos_x/y
extern ST_MAP_FLOOR St_map_floor_tbl[14];   // map sprites by floor
extern ST_MAP_POS St_map_pos_tbl[106];      // player marker placement by room (St.map_room_no)

#endif      // ST_SUB04_H
