/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MAIN.H
 */

#ifndef MAIN_H
#define MAIN_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "EM_SUB.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "MEM_CARD.H"
#include "SCE_AT.H"

// PSX break instruction
#if defined(_MSC_VER)
#define trap(code) ((VOID)0)
#else
#define trap(code) __asm__ volatile ("break %0" : : "i"(code))
#endif // _MSC_VER

// one screen fade
struct tagFADE
{
    // brightness * 128, negative = off. A positive Add that takes it past 0x7FFF makes it
    // negative, so a fade with a step turns itself off at either end
    SHORT Kido;             // level, see above
    SHORT Add;              // added to Kido every frame
    UCHAR Hrate;            // GPU semi-transparency rate, 0-3: 1 adds the tile, 2 subtracts it
    UCHAR Mask_r;           // 0xFF when red takes the brightness, else 0
    UCHAR Mask_g;           // 0xFF when green takes the brightness, else 0
    UCHAR Mask_b;           // 0xFF when blue takes the brightness, else 0
    UCHAR Pri;              // ordering table slot
    UCHAR unk09[3];         // unknown
    TILE T[2];              // fade tile per display buffer
    DR_MODE Dr_mode[2];     // draw mode per display buffer
};

// main work
struct tagMAIN_WORK
{
    UCHAR Bg_mode;          // background mode, BG_MODE_* (FLAG.H)
    UCHAR unk001[3];        // unknown
    DRAWENV Draw[2];        // draw environment per display buffer
    DISPENV Disp[2];        // display environment per display buffer
    ULONG Pad_rmask;        // buttons that auto-repeat (Pad_rep_set)
    UCHAR Pad_wait_time;    // wait before the first repeat
    UCHAR Pad_repeat_time;  // repeat interval
    UCHAR Vloop;            // VSync argument of each frame: 2 = two vertical blanks per frame
    UCHAR Bg_chg_flg;       // non-zero: draw the background again; 2 from the data already loaded
    FADE Fade[4];           // the four screen fades
    UCHAR Curtain_kido;     // grey level of the curtain strips
};

// game state
struct tagGAME
{
    // set by an effect: Game_loop puts light 2 ahead of the player for one frame, then clears it
    UCHAR Plight_flg;
    UCHAR Doordemo_flg;     // DOORDEMO_* step of leaving the room view, see Game_loop
};

// the global work area G: the ordering tables, the pad words and everything after them
struct tagGLOBAL
{
    ULONG Ot0[2][8];                // ordering table drawn last, per display buffer
    ULONG Ot1[2][0x400];            // main ordering table
    ULONG Ot2[2][0x10];             // ordering table drawn first
    ULONG Padd;                     // buttons held
    ULONG Padd_trg;                 // newly pressed buttons
    USHORT Padd1;                   // pad 1 held, PAD_* bits (CONTROLLER.H)
    USHORT Padd1_trg;               // pad 1 newly pressed
    USHORT Padd2;                   // pad 2 held
    USHORT Padd2_trg;               // pad 2 newly pressed
    ULONG Key;                      // game keys held, KEY_* bits (CONTROLLER.H)
    ULONG Key_trg;                  // newly pressed game keys
    ULONG Key_old;                  // game keys of the frame before
    ULONG Random;                   // random-number state
    ROOM_WORK* pRoom;               // loaded room file
    UCHAR* pFree_work;              // free-work allocation pointer
    UCHAR* pFree_work_head;         // start of free work
    ENEMY_WORK* pEm;                // current work
    OBJ_MODEL_WORK* pOn_om;         // object the player is on
    OBJ_MODEL_WORK* pGet_on_om;     // object found ahead for the player to climb or step onto
    VCUT* Cccut;                    // VCUT record of the cut being drawn
    VCUT* Cccut_next;               // set by Cut_change
    CODE_PTR pPldamage_Em[64];      // player damage routines, by enemy Id - 0x10
    CODE_PTR pPldie_Em[64];         // player death routines, by enemy Id - 0x10
    UCHAR (*pBs_check_sum)[16];     // background check sums by room and cut
    USHORT* pXa_sector;             // segment table used when Xa_play's mode is 0
    ULONG* pOld_tim;                // last TIM mapped by the model set-up (SCE0)
    ULONG* pOld_tmd;                // last TMD mapped (OM, SCE0)
    IN_DOOR_WORK* pSce_aot_on;      // door record of the door being used
    ULONG* Sp_bak;                  // scratchpad stack pointer saved by SetSpadStack2
    SCE_AOT* Sce_aot[32];           // script area table, cleared by Sce_aot_init
    SCE_AOT* pAot_data;             // current area record
    UCHAR Cbuf_id;                  // display buffer index
    UCHAR unk239D[3];               // unknown
    ULONG System_flg;               // script flag bank 0, SYS_* bits (FLAG.H)
    ULONG Status_flg;               // bank 1, STAT_* bits
    ULONG Stop_flg;                 // bank 2, STOP_* bits
    ULONG Use_flg[2];               // bank 11; cleared by Sce_test_init
    UCHAR Ctpage;                   // texture page for Mapping_tim; Ctpage and Cclut are also
                                    // stored as one halfword
    UCHAR Cclut;                    // CLUT row
    UCHAR Enemy_num;                // number of active enemies
    UCHAR unk23B7;                  // unknown
    USHORT Room_enemy_flg;          // the enemies' room flags (FLAG.H); cleared by Sce_work_clr_set
    // ROOM_PF_FIRE (FLAG.H): set where PLAYER runs a weapon's fire routine, cleared by
    // Player_move; SPL_AUTO and EM21 test it. Sce_work_clr_set clears the word
    USHORT Room_player_flg;
    PLAYER_WORK Player;             // the player's work
    ENEMY_WORK Enemy[20];           // enemy works
    SHITAI_WORK Shitai[20];         // body ("SHITAI") objects
    SHORT unk5514;                  // no use found
    USHORT Root_area_no;            // area Root_ck stores as the one to go to
    SHORT Root_dest_x;              // x of the point Root_ck gives as the destination
    SHORT Root_dest_z;              // z of that point
    UCHAR nSce_aot;                 // number of Sce_aot[] entries in use. Init_global clears
                                    // from here to the end of G
    UCHAR Next_cut_no;              // cut number to switch to
    UCHAR Get_item_id;              // id of the item just picked up
    UCHAR Shitai_num;               // Shitai[] entries in use, cleared by Set_room
    UCHAR unk5520;                  // unknown
    UCHAR Movie_id;                 // current movie id
    USHORT Movie_Isrgb24;           // RGB24 argument of the current movie: 1 24-bit, 0 16-bit
    UCHAR unk5524[0x1200];          // unknown
    SAVE_DATA SaveData;             // save data (MEM_CARD.H)
};

// globals
// vertical blanks the last room change took to load; before that, the VSync count at its start
extern LONG Door_time_ctr;
extern LONG Door_time_disp;     // frames left to show Door_time_ctr
extern LONG Pollhost_flg;       // non-zero: main runs trap(0x400) every frame; nothing sets it
extern POLY_F4 Curtain[2][2];   // curtain quads, [top or bottom strip][display buffer]
extern GLOBAL G;                // global work area
extern MAIN_WORK Main;          // main work area
extern GAME Game;               // game state
extern UCHAR Main_unk_a0[0xAC]; // unknown; no code names it

/*
    LIBAPI routine, declared here because no SDK header declares it
 */
VOID ChangeClearPAD(LONG val);

// prototypes

/*
    sets up the task slots and the system, then runs the main loop for ever.
    Each pass runs Movie when SYS_STR_MOVIE is set, empties this buffer's
    ordering tables and reads the pad. While pad 1 holds L1, R1, Select and
    Start, it soft resets: clears the screen buffers, ends the tasks, shuts down
    the loaded sound, resets the global work and starts the title again.

    Otherwise it runs the tasks and draws the frame. While SYS_FADE_OUT is set
    the buffers are not swapped: the picture last drawn stays up and the first
    fade's tile is drawn over it each pass, until, from the pass that finds that
    fade off, 21 passes are done and the flag is cleared.

    While SYS_DEBUG_STOP_MODE is set, Triangle on pad 2 turns a frame-step mode
    on and off. In it a pass stops after reading the pad unless R2 is held on
    pad 1; while it is held, the first pass and every eighth one after it go on
 */
VOID main(VOID);

/*
    brings up the hardware, sets up the two display buffers and starts
    Init_main as task 0
 */
VOID Init_system(VOID);

/*
    first task: clears VRAM, sets up the fade and curtain primitives, loads the
    system textures and chains to overlay task 0, the title
 */
VOID Init_main(VOID);

/*
    starts the pad, the MDEC and the CD
 */
VOID Init_device(VOID);

/*
    ends the frame: waits for drawing and VSync, calls Snd_se_call and sets this
    buffer's environments. Unless STAT_BG_HOLD is set, a cut number that differs
    from Next_cut_no requests a background change. In BG_MODE_PICTURE a
    pending change is drawn with Bg_draw and the buffers stay as they are.
    Otherwise it loads the stored background picture in that mode, draws the three
    ordering tables and swaps the buffers. While SYS_BG_DRAW_HOLD is set
    a change is neither drawn nor dropped. Prints Door_time_ctr, in seconds,
    while Door_time_disp is not 0.
 */
VOID Swap_Cbuff(VOID);

/*
    selects the background mode. BG_MODE_CLEAR also sets both draw environments to
    clear to Rgb; other modes turn the clearing off.
 */
VOID Bg_set_mode(ULONG Mode, ULONG Rgb);

/*
    returns the clear colour (r in the low byte, then g and b) with the
    background mode in bits 24-31
 */
ULONG Bg_get_mode(VOID);

/*
    sets a fade's level to Kido and, when Rect is not 0, the rectangle of its
    tiles. For a fade whose step is not 0 it sets only the level, to the value
    the step starts from: 0 for a positive step, 0x7FFF for a negative one.
    Rgb is not used.
 */
VOID Fade_adjust(ULONG No, ULONG Kido, ULONG Rgb, RECT* Rect);

/*
    turns a fade off
 */
VOID Fade_off(ULONG No);

/*
    returns 1 when a fade is off, 0 otherwise
 */
ULONG Fade_status(ULONG No);

/*
    sets up a fade; its level is left alone (Fade_adjust and Fade_off set it).
    A0 holds the fade number (low byte) and semi-transparency rate (high byte);
    Add is the step of the level per frame; the FADE_MASK_* bits (SCENARIO.H) of
    Mask select the colours; Pri is the ordering table slot.
    declared without a parameter list in TITLE, which passes Add as 0xFC00
 */
#ifdef _TITLE_C_
VOID Fade_set();
#else
VOID Fade_set(USHORT A0, SHORT Add, ULONG Mask, ULONG Pri);
#endif      // _TITLE_C_

/*
    for each fade that is on, colours this buffer's tile with the level's
    brightness, queues it, fade 3 in Ot2 and the others in Ot0, and then adds
    the step to the level
 */
VOID System_trans(VOID);

/*
    raises (STAT_CINESCO set) or lowers the grey level of the two curtain
    strips by one step, within 0 to 0xF0, and queues them with subtractive
    blending unless the level is 0 or SYS_DOOR_INIT is set
 */
VOID Curtain_trans(VOID);

/*
    draws the background of a cut into the current buffer, keeps a copy of the
    picture in RAM (BG_IMG_BUF) for the following frames and sets the cut's
    camera. Unless Bg_chg_flg is 2 it first switches to Next_cut_no, looks up
    the cut's VCUT record, builds its priority sprites (not when SYS_PSP_TRANS
    is set), reads the cut's picture (not when SYS_BS_READ_SKIP is set, which
    it clears) and, if the last word of the data is not 0, unpacks and maps the
    texture it holds. With 2 it decodes the data already at BG_BS_BUF again.
    Clears Bg_chg_flg
 */
VOID Bg_draw(VOID);

/*
    resets parts of the global work: clears the seven words from System_flg to
    the room flags, and everything from nSce_aot to the end of G, which includes
    the whole of SaveData. Then closes the debug menu, zeroes its jump stage and
    the rooms of the six stages, and sets SYS_DEBUG_MENU_GATE and
    SYS_DEBUG_STOP_MODE. It first stores -1 in SaveData's old room and cut
    numbers and 0 in Key_idx; the clearing then leaves all three 0
 */
VOID Init_global(VOID);

#endif      // MAIN_H
