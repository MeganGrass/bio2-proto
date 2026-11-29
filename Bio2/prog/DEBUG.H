/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\DEBUG.H
 */

#ifndef DEBUG_H
#define DEBUG_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// one room of the debug menu's room table
struct tagROOM_POS
{
    USHORT Be_flg;          // 0: the debug menu skips the room; it also skips a stage
                            // whose entry 0 holds 2
    SHORT X;                // start position x
    SHORT Z;                // start position z
    USHORT nFloor;          // start floor (the readers take the low byte)
    UCHAR Name[17];         // room name shown by the menu
};

// debug menu work
struct tagDMENU_WORK
{
    UCHAR Menu_flg;         // non-zero: the menu is open
    UCHAR Menu_no;          // selected line
    UCHAR J_stage;          // stage to jump to; Set_door takes the room change from J_stage and
                            // J_room when there is no door record (G.pSce_aot_on == 0)
    UCHAR J_room[7];        // room to jump to, per stage
    USHORT Wnd_col;         // window brightness
    USHORT Wnd_x;           // window x
    USHORT Wnd_y;           // window y
    USHORT Wnd_w;           // window width
    USHORT Wnd_h;           // window height
    TILE Tile[2];           // window tile per display buffer
    DR_MODE Mode[2];        // draw mode of the tile per display buffer
    ULONG Mem[16];          // [0]: G.pFree_work as Obj_model_set (SCE1) or Sce_em_set (SCE2) found it,
                            // kept while they count the free work they take; [1]-[5]: sizes shown
                            // by the memory viewer: stage program, room data, sprites, enemy work,
                            // object models
};

extern ROOM_POS Room_pos[6][49];    // the rooms, by stage and room
extern DMENU_WORK DbgMenu_wk;       // debug menu work

/*
    opens, runs and closes the debug menu: jumps to a room of a chosen stage
    and shows the memory viewer. Select opens and closes it
 */
VOID Debug_menu(VOID);

/*
    queues the menu's translucent background window
 */
VOID Back_tile_trans(VOID);

/*
    memory viewer page: free work use and the loaded data sizes. Returns 1 when
    Square is newly pressed on pad 1, else rtn
 */
ULONG Dmenu_mem_viewer(ULONG rtn);

#endif      // DEBUG_H
