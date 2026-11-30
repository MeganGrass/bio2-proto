/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\FLAG.H
 */

#ifndef FLAG_H
#define FLAG_H

#define BG_MODE_CLEAR               2           // Bg_set_mode: both draw environments clear to a colour

// G.System_flg
#define SYS_DOOR_INIT               (1UL << 14)  // set while the room view is left, until the fade back in; hides the curtain
#define SYS_STR_MOVIE               (1UL << 15)  // the main loop clears it and runs Movie()
#define SYS_FADE_OUT                (1UL << 16)  // the main loop draws only the first fade's tile until it runs out
#define SYS_NEW_GAME                (1UL << 17)  // Title_game_init takes a set start position instead of the saved one
#define SYS_SAVE_GAME               (1UL << 18)  // the room view is left for the memory card screen
#define SYS_PSP_TRANS               (1UL << 20)  // set: Psp_set and Psp_trans are not called
#define SYS_BG_DRAW_HOLD            (1UL << 21)  // Swap_Cbuff neither draws nor drops a pending background change
#define SYS_DEBUG_MENU_GATE         (1UL << 22)  // Game_loop calls Debug_menu
#define SYS_DEBUG_STOP_MODE         (1UL << 23)  // the main loop offers the frame-step mode
#define SYS_DOOR_PROCESS            (1UL << 25)  // set while the door demo runs
#define SYS_GAME_OVER               (1UL << 26)  // set while the death sequence has the screen; Om_trans draws nothing
#define SYS_CONFIG                  (1UL << 27)  // the option screen is opened in place of the status screen
#define SYS_MAP_SCR_HOLD            (1UL << 28)  // St_map_screen hides the cursor and skips its step routine
#define SYS_BS_READ_SKIP            (1UL << 29)  // Bg_draw skips the CD read of the background
#define SYS_IN_GAME                 (1UL << 30)  // Game_loop runs while it is set
#define SYS_PAD_REPEAT              (1UL << 31)  // set by Pad_set on a new press of an auto-repeating button and each repeat

// G.Status_flg
#define STAT_QUAKE_RASTA            (1UL << 1)   // Scr_rasta, also during a quake
#define STAT_QUAKE_LARGE            (1UL << 2)   // screen quake, Scr_quake(2)
#define STAT_QUAKE_SMALL            (1UL << 3)   // screen quake, Scr_quake(1)
#define STAT_CINESCO                (1UL << 4)   // raises the grey level of the curtain strips
#define STAT_XA_VOICE               (1UL << 5)   // an XA stream is playing
#define STAT_PL_BUSY                (1UL << 6)   // Game_loop does not read the buttons that open a menu screen
#define STAT_BG_HOLD                (1UL << 7)   // Swap_Cbuff does not request a background change
#define STAT_CAM_LOCK               (1UL << 8)   // Game_loop does not call Cut_check
#define STAT_ROOM_ENTRY_A           (1UL << 10)  // cleared by Sce_work_clr_set
#define STAT_ROOM_ENTRY_B           (1UL << 11)  // cleared by Sce_work_clr_set
#define STAT_PUSH_OBJ               (1UL << 13)  // an object is being pushed
#define STAT_ON_OBJ                 (1UL << 14)  // the player is on the object G.pOn_om
#define STAT_STATUS_SCREEN          (1UL << 15)  // the room view is to be left for a menu screen
#define STAT_PLAYER                 (1UL << 31)  // OFF=PL0, ON=PL1

// Game.Doordemo_flg
#define DOORDEMO_IDLE               0  // not leaving the room view
#define DOORDEMO_FADE_OUT           1  // waits for the message, then starts the door or the fade out
#define DOORDEMO_ROOM_SWAP          2  // waits for the fade, then runs the status, option or memory card screen
#define DOORDEMO_PLAYER_RESET       3  // restarts the player's routine and starts the fade in
#define DOORDEMO_STOP_FLG_ONLY      4  // saves and sets G.Stop_flg, then goes to DOORDEMO_FADE_IN
#define DOORDEMO_FADE_IN            5  // waits for the fade in, then returns to DOORDEMO_IDLE

// G.Stop_flg
#define STOP_DEBUG_MENU             (1UL << 23)  // set while the debug menu is open; Game_loop skips the game's processing
#define STOP_PAD_LOCK               (1UL << 24)  // Pad_set keeps only KEY_PREV/NEXT/CONFIRM/CANCEL; no menu screen is opened
#define STOP_SCE_SCHEDULER          (1UL << 25)  // Sce_scheduler does nothing
#define STOP_ESP_FX                 (1UL << 28)  // Esp_move does nothing
#define STOP_ENEMY_MOVE             (1UL << 29)  // the characters do not run; their shadows are still drawn
#define STOP_PLAYER_MOVE            (1UL << 31)  // Player_move runs only the shadow

// G.Room_player_flg
#define ROOM_PF_FIRE                (1U << 0)    // the player ran a weapon's fire routine this frame

#endif      // FLAG_H
