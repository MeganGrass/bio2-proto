/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\TITLE.C
 */

#define _TITLE_C_
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "CD.H"
#include "MONITOR.H"
#include "MOJIDISP.H"
#include "MOVIE.H"
#include "MEM_CARD.H"
#include "CONFIG.H"
#include "GAME.H"
#include "TITLE.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

// the player select builds as one single object with this file
#include "SELECT.C"

// Title_task: routines by Title_state.Main_rtn
static CODE_PTR Title_routine_0[4] =
{
    &Title_movie,       // 0 //
    &Title_init,        // 1 //
    &Title_main,        // 2 //
    &Title_main_game    // 3 //
};

// Title_main: routines by Title_state.Sub_rtn0
static CODE_PTR Title_main_tbl[5] =
{
    &Title_main_wait,      // 0 //
    &Title_main_select,    // 1 //
    &Title_main_pl_sel,    // 2 //
    &Title_main_load,      // 3 //
    &Title_main_option     // 4 //
};

static TITLE_STATE Title_state;    // state of the title menu

VOID Title_task(VOID)
{
    Title_state.Main_rtn = 0;
    while (1)
    {
        Title_routine_0[Title_state.Main_rtn]();
        Task_sleep(1);
    }
}

static VOID Title_movie(VOID)
{
    Init_movie_work(0, 1, (MOVIE_WORK*)TIMFile, 1);    // movie 0, with a 24-bit display
    G.System_flg |= SYS_STR_MOVIE;    // the main loop plays it
    Title_state.Main_rtn++;
}

static VOID Title_init(VOID)
{
    Cd_read(TITLEJ_TIM, (ULONG*)TIMFile, 0);
    // fade in: fade 0, subtractive (rate 2), on all three colours. With a negative step Fade_adjust starts the level
    // at 0x7FFF (the other arguments of that call have no effect here). The level then falls by 0x400 a frame until
    // the fade is off
    Fade_set(0x200, 0xFC00, 7, 3);
    Fade_adjust(0, 0x2200, 0x101010, 0);
    Task_sleep(1);
    Bg_image_set(320, 240, 1);
    Bg_set_mode(BG_MODE_PICTURE, 0);
    Title_state.Pl_cursor = 0;
    Title_state.Cur = 0;
    Title_state.unk7 = 0;
    Title_state.Sub_rtn0 = 0;
    Title_state.unk2 = 0;
    Title_state.unk3 = 0;
    Title_state.unk4 = 0;
    Title_state.Main_rtn++;
}

static VOID Title_main(VOID)
{
    Title_main_tbl[Title_state.Sub_rtn0]();
}

static VOID Title_main_game(VOID)
{
    Bg_set_mode(BG_MODE_CLEAR, 0);
    Task_chain(Game_loop);
}

static VOID Title_main_wait(VOID)
{
    if ((G.Padd1_trg & (PAD_START | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE)) != 0)
    {
        Title_state.Sub_rtn0++;
    }
}

static VOID Title_main_select(VOID)
{
    if ((G.Padd1_trg & PAD_DOWN) != 0 && Title_state.Cur < 2)
    {
        Title_state.Cur++;
    }
    if ((G.Padd1_trg & PAD_UP) != 0 && Title_state.Cur != 0)
    {
        Title_state.Cur--;
    }
    // positions are y << 16 | x. Attribute 0x10, on the line under the cursor, selects another text colour
    Print8(0xA00078, (Title_state.Cur == 0) << 4, "NEW GAME", 0);
    Print8(0xB00078, (Title_state.Cur == 1) << 4, "LOAD DATA", 0);
    Print8(0xC00078, (Title_state.Cur == 2) << 4, "CONFIG", 0);
    if ((G.Padd1_trg & (PAD_START | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE)) != 0)
    {
        Title_state.Sub_rtn0 = Title_state.Cur + 2;    // the chosen entry's routine in Title_main_tbl
        // fade out: the level rises from 0 by 0x400 a frame until the fade turns off
        Fade_set(0x200, 0x400, 7, 3);
        Fade_adjust(0, 0x200, 0x101010, 0);
        while (Fade_status(0) == 0)
        {
            Task_sleep(1);
        }
        // then keep the screen black: no step, full level
        Fade_set(0x200, 0, 7, 0);
        Fade_adjust(0, 0x7FFF, 0xFFFFFF, 0);
        Task_sleep(1);
        Bg_image_set(320, 240, 0);
        if (Title_state.Sub_rtn0 == 2)
        {
            G.System_flg |= SYS_NEW_GAME;
            Bg_set_mode(BG_MODE_CLEAR, 0);
            Task_chain(Select_main);    // the player select takes over this task; the call does not return
            Title_state.Main_rtn++;
        }
    }
}

static VOID Title_main_pl_sel(VOID)
{
    static const UCHAR Leon_str[] = "LEON";             // first line of the menu
    static const UCHAR Elza_str[8] = "ELZA\0" "3fa";    // second line; "3fa" is not printed

    if ((G.Padd1_trg & (PAD_UP | PAD_DOWN)) != 0)
    {
        Title_state.Pl_cursor ^= 1;
    }
    Print8(0xA00078, (Title_state.Pl_cursor == 0) << 4, (UCHAR*)Leon_str, 0);
    Print8(0xB00078, (Title_state.Pl_cursor == 1) << 4, (UCHAR*)Elza_str, 0);
    if ((G.Padd1_trg & (PAD_START | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE)) != 0)
    {
        G.System_flg |= SYS_NEW_GAME;
        Title_state.Main_rtn++;
        if (Title_state.Pl_cursor == 0)
        {
            G.Player.Id = 0;
            G.Status_flg &= ~STAT_PLAYER;
        }
        else
        {
            G.Player.Id = 4;
            G.Status_flg |= STAT_PLAYER;
        }
        Fade_set(0x200, 0x400, 7, 3);
        Fade_adjust(0, 0x200, 0x101010, 0);
        while (Fade_status(0) == 0)
        {
            Task_sleep(1);
        }
        Fade_set(0x200, 0, 7, 0);
        Fade_adjust(0, 0x7FFF, 0xFFFFFF, 0);
        Task_sleep(1);
        Bg_image_set(320, 240, 0);
    }
}

static VOID Title_main_load(VOID)
{
    // mode 1 loads; a result other than 0 means the card screen was left without loading
    if (Card_access(1, TITLE_CARD_BUF, 0, 0) != 0)
    {
        Title_state.Main_rtn = 1;
    }
    else
    {
        Title_state.Main_rtn++;    // on to Title_main_game
    }
}

static VOID Title_main_option(VOID)
{
    Task_execute(1, Config);
    Title_state.Main_rtn = 1;
}
