/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\TITLE.H
 */

#ifndef TITLE_H
#define TITLE_H

#include "DEF\TYPES.H"

// state of the title menu
struct tagTITLE_STATE
{
    UCHAR Main_rtn;     // routine number of the title task (Title_routine_0)
    UCHAR Sub_rtn0;     // routine number of Title_main (Title_main_tbl)
    UCHAR unk2;         // cleared by Title_init
    UCHAR unk3;         // cleared by Title_init
    UCHAR unk4;         // cleared by Title_init
    UCHAR Pl_cursor;    // cursor of Title_main_pl_sel: 0 LEON, 1 ELZA
    UCHAR Cur;          // cursor of Title_main_select: 0 NEW GAME, 1 LOAD DATA, 2 CONFIG
    UCHAR unk7;         // cleared by Title_init
};

// prototypes

/*
    entry function of the title overlay, run as a task from Ld_task_tbl: the
    opening movie and the title menu. Clears Title_state.Main_rtn, then runs the
    routine it selects once a frame
 */
VOID Title_task(VOID);

#ifdef _TITLE_C_

/*
    requests movie 0 and goes to the next routine
 */
static VOID Title_movie(VOID);

/*
    loads the title picture, starts its fade in and clears the menu state
 */
static VOID Title_init(VOID);

/*
    runs the Title_state.Sub_rtn0 routine of the menu
 */
static VOID Title_main(VOID);

/*
    chains to Game_loop with a cleared background
 */
static VOID Title_main_game(VOID);

/*
    waits for a decision button (Start, triangle, circle, X or square), then
    goes on to the menu
 */
static VOID Title_main_wait(VOID);

/*
    menu of NEW GAME, LOAD DATA and CONFIG: after a choice and a fade out, goes
    to the chosen routine; NEW GAME chains to the player select screen
 */
static VOID Title_main_select(VOID);

/*
    text menu of LEON and ELZA: sets the player and SYS_NEW_GAME, goes to the
    next routine and fades out. Its slot of Title_main_tbl is that of NEW GAME,
    whose Task_chain does not return
 */
static VOID Title_main_pl_sel(VOID);

/*
    runs the card screen to load a game: when it is left without loading,
    returns to Title_init, else goes on to Title_main_game
 */
static VOID Title_main_load(VOID);

/*
    starts the option screen as task 1 and sets Title_init as the next routine.
    The option screen suspends the title's task, task 0, until it is left
 */
static VOID Title_main_option(VOID);

#endif      // _TITLE_C_

#endif      // TITLE_H
