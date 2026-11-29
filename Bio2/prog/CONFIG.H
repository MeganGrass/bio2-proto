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
    UCHAR Cur_type;             // cursor shape and backdrop layout
    SCHAR Cursor;               // cursor stop
    SCHAR Sel;                  // line of the open list
    UCHAR Sound;                // sound setting being chosen, 0 or 1
    CFG_POS* pCur_pos;          // positions of the cursor stops
    TILE Cur[2][3];             // per display buffer: cursor bar, key list bar and action list cursor
    TILE Back[2][4];            // per display buffer: dimmed rectangles
    DR_MODE Mode[2][2];         // per display buffer: draw modes
    SPRT Sprt[2][5];            // per display buffer: sprites
    SPRT* pSprt;                // next free sprite of this frame
};

extern USHORT Cfg_pad_data[];           // pad bits: by button 0-15, and by action - 2 for actions 14-25
extern UCHAR* Cfg_str_tbl[];            // strings of actions 18 and up
extern UCHAR Cfg_type_tbl[][16];        // the three preset assignments
extern UCHAR Cfg_key[];                 // 16 entries: action per button
extern UCHAR Cfg_name_ofs[];            // x offset of each action's name
extern CFG_POS Cfg_key_pos[];           // cursor stops of the 16 buttons
extern CFG_POS Cfg_top_pos[];           // cursor stops of the top menu
extern CFG_POS Cfg_type_pos[];          // cursor stops of the preset menu
extern UCHAR Cfg_list_x[];              // x of each line of the eight-action list, from its left edge
extern UCHAR Cfg_list_y[];              // y of each line of an action list
extern VOID (*Cfg_rtn_tbl[])(VOID);     // routines of the screen
extern VOID (*Cfg_menu_tbl[])(VOID);    // the menus
extern VOID (*Cfg_step_tbl[])(VOID);    // steps of the key assignment menu
extern CONFIG_WORK* pCfg_scr_work;      // the option screen's work

/*
    the option screen task: each frame, runs the current routine and queues the
    two draw mode packets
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
    menu 0: the top line of three items; the third one leaves the screen
 */
VOID Config_padd_opt(VOID);

/*
    menu 1: key assignment; draws the heading and runs the current step
 */
VOID Config_padd_con(VOID);

/*
    key assignment step 0: chooses one of the three preset assignments or the
    free assignment, or returns to the top menu
 */
VOID Config_con_type(VOID);

/*
    key assignment step 1, free assignment: moves over the key list, then picks
    the new action of the chosen button from a list
 */
VOID Config_con_key(VOID);

/*
    menu 2: sound output; a confirmed choice is saved and applied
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
    gives the highlighted button the action Sel; unless Sel is 7, any of
    buttons 0 to 11 that has it takes the highlighted button's old action
 */
VOID Config_act_set(VOID);

/*
    gives the highlighted button the action Sel + 14, swapping with whichever of
    buttons 12 to 15 has it
 */
VOID Config_sub_set(VOID);

/*
    the list of eight actions: draws it, moves Sel with up and down and queues
    the list cursor
 */
VOID Config_act_list(VOID);

/*
    the list of the twelve actions 14 to 25, in two columns of six: draws it,
    moves Sel and queues the list cursor
 */
VOID Config_sub_list(VOID);

/*
    writes the action of every button, and the four fixed captions
 */
VOID Config_key_trans(VOID);

/*
    queues the dimmed rectangles behind the current layout
 */
VOID Config_back_trans(VOID);

/*
    selects key setting 0, fills G.SaveData.Pad_conv (the table of setting 3)
    with default pad bits and clears G.Key
 */
VOID Config_key_default(VOID);

#endif      // CONFIG_H
