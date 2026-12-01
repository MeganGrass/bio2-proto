/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CONFIG.H
 */

#ifndef CONFIG_H
#define CONFIG_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// screen position of one cursor stop
struct tagCFG_POS
{
    USHORT x;                   // screen x
    USHORT y;                   // screen y
};

// the option screen's work, at CNF_WORK_ADDR (MEM_MAP.H)
struct tagCONFIG_WORK
{
    UCHAR Rtn_no;               // index into Cfg_rtn_tbl
    UCHAR Menu_no;              // index into Cfg_menu_tbl
    UCHAR Step_no;              // step of the menu (index into Cfg_step_tbl in menu 1)
    UCHAR Sub_no;               // step inside Step_no
    // 1 top menu, 2 preset menu, 3 key list, 4 sound menu (Config_cursor_trans, Config_back_trans)
    UCHAR Cur_type;             // cursor shape and backdrop layout, see above
    SCHAR Cursor;               // cursor stop; on the key list, the entry of Cfg_key
    SCHAR Sel;                  // line of the open list: 0-7 actions, 0-11 buttons
    UCHAR Sound;                // sound setting being chosen: 0 mono, 1 stereo
    CFG_POS* pCur_pos;          // positions of the cursor stops
    TILE Cur[2][3];             // per display buffer: cursor bar, key list bar and list cursor
    TILE Back[2][4];            // per display buffer: dimmed rectangles
    DR_MODE Mode[2][2];         // per display buffer: two copies of one draw mode
    SPRT Sprt[2][5];            // per display buffer: sprites
    SPRT* pSprt;                // next free sprite of this frame
};

// a key assignment is 16 entries.
// Entries 0-11 are the buttons L2, L1, Up, Left, Right, Down, R2, R1, Triangle, Square, Circle and X,
// and hold the button's action: 0 up, 1 down, 2 right, 3 left, 4 fire and inspect, 5 run, 6 aim,
// 7 nothing.
// Entries 12-15 are the keys aim up, aim down, confirm and cancel, and hold the button that works
// each, as a number from 14: Up, Down, Right, Left, L1, L2, Triangle, Square, Circle, X, R1, R2.
// The numbers of both kinds are called actions here
extern USHORT Cfg_pad_data[];           // pad bits: by button 0-11, and by action - 2 for actions 14-25
extern UCHAR* Cfg_str_tbl[];            // strings shown for actions 18 and up
extern UCHAR Cfg_type_tbl[][16];        // the three preset assignments
extern UCHAR Cfg_key[];                 // the assignment being edited
extern UCHAR Cfg_name_ofs[];            // x offset of each action's name
extern CFG_POS Cfg_key_pos[];           // cursor stops of the 16 key list entries
extern CFG_POS Cfg_top_pos[];           // cursor stops of the top menu
extern CFG_POS Cfg_type_pos[];          // cursor stops of the preset menu
extern UCHAR Cfg_list_x[];              // x of each line of the eight-action list, from its left edge
extern UCHAR Cfg_list_y[];              // y of each line of an action list
extern VOID (*Cfg_rtn_tbl[])(VOID);     // routines of the screen
extern VOID (*Cfg_menu_tbl[])(VOID);    // the menus
extern VOID (*Cfg_step_tbl[])(VOID);    // steps of the key assignment menu
extern CONFIG_WORK* pCfg_scr_work;      // the option screen's work
extern UCHAR Cfg_unk_7[4];              // unknown; no code names it

/*
    the option screen task (key assignment and sound output), run in task slot 1
    from the game or the title menu: each frame, runs the current routine and
    queues the two draw mode packets
 */
VOID Config(VOID);

/*
    routine 0: suspends task 0, loads "Config.tim" and "C_back.tim", builds the
    packets of both display buffers and starts the fade in
 */
VOID Config_init(VOID);

/*
    routine 1: runs the current menu and draws the backdrop and the key list
 */
VOID Config_main(VOID);

/*
    routine 2: fades out to a held black screen, turns the key assignment into
    G.SaveData.Pad_conv, in a game has the background drawn again, resumes task
    0 and ends the task
 */
VOID Config_exit(VOID);

/*
    menu 0: the top line of three items, chosen with Left, Right and Circle or
    Square: key assignment, sound output, and leaving the screen
 */
VOID Config_padd_opt(VOID);

/*
    menu 1: key assignment; draws the heading and runs the current step
 */
VOID Config_padd_con(VOID);

/*
    key assignment step 0: Left and Right move along five items: the three
    preset assignments, the free assignment and the way back to the top menu.
    Circle or Square takes one: a preset is copied to Cfg_key and this step
    stays; the free assignment goes on to step 1. X also goes back. Choosing a
    preset or the free assignment sets G.SaveData.Key_idx to the item's number,
    0-3
 */
VOID Config_con_type(VOID);

/*
    key assignment step 1, free assignment: moves over the key list; Circle or
    Square opens a list for the chosen entry, of actions for a button (entries
    0-11) and of buttons for a key (12-15), and takes a line of it. X closes the
    list, or leaves the step for step 0
 */
VOID Config_con_key(VOID);

/*
    menu 2: sound output, stereo or mono. Up and Down change the choice; Circle
    or Square saves it in G.SaveData.Sound_mode and applies it, X drops it.
    Draws both choices, the current one in another colour
 */
VOID Config_padd_snd(VOID);

/*
    queues the cursor bar, placed and sized by Cur_type and Cursor
 */
VOID Config_cursor_trans(VOID);

/*
    queues the second cursor bar, used on the key list
 */
VOID Config_key_cursor_trans(VOID);

/*
    queues the two heading sprites of the key assignment menu
 */
VOID Config_con_head_trans(VOID);

/*
    gives the highlighted button the action Sel; unless Sel is 7 (nothing), any
    of buttons 0 to 11 that has it takes the highlighted button's old action
 */
VOID Config_act_set(VOID);

/*
    gives the highlighted key (entries 12 to 15) the button Sel + 14, swapping
    with whichever of those entries has it
 */
VOID Config_sub_set(VOID);

/*
    the list of eight actions, on the side of the screen away from the chosen
    button: draws it, moves Sel with up and down and queues the list cursor
 */
VOID Config_act_list(VOID);

/*
    the list of the twelve buttons, actions 14 to 25, in two columns of six:
    draws it, moves Sel (up and down within a column, left and right between
    them) and queues the list cursor
 */
VOID Config_sub_list(VOID);

/*
    writes what each of the 16 entries of Cfg_key holds at its place on the key
    list, action 7 in colour 3, and the captions of the four keys
 */
VOID Config_key_trans(VOID);

/*
    queues the dimmed rectangles behind the current layout
 */
VOID Config_back_trans(VOID);

/*
    selects key setting 0, fills G.SaveData.Pad_conv (the table of setting 3)
    with default pad bits and clears G.Key. The bits for run, confirm and cancel
    differ from those of setting 0. No caller
 */
VOID Config_key_default(VOID);

#endif      // CONFIG_H
