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

// Bg_set_mode modes (Main.Bg_mode). In BG_MODE_PICTURE, Swap_Cbuff shows the background with Bg_draw
// for a pending change, else with Bg_image_load
#define BG_MODE_PICTURE             0            // Swap_Cbuff shows a background picture
#define BG_MODE_NONE                1            // neither the picture nor a clear colour
#define BG_MODE_CLEAR               2            // both draw environments clear to a colour

// G.System_flg, G.Status_flg and G.Stop_flg are flag banks 0-2 (Flg_addr in SCE1.C). The script
// opcodes and Flg_ck, Flg_on and Flg_off count from the top bit: number n is bit 31 - n. "Not used"
// below means that neither the code nor a shipped script addresses the bit by itself; only writes
// that cover several bits reach it.

// G.System_flg
// bits 0-13 (0x00003FFF): not used
#define SYS_DOOR_INIT               (1UL << 14)  // set from leaving the room view to the fade in; hides the curtain
#define SYS_STR_MOVIE               (1UL << 15)  // the main loop clears it and runs Movie()
#define SYS_FADE_OUT                (1UL << 16)  // until the first fade ends, the main loop draws only Ot0 and its tile
#define SYS_NEW_GAME                (1UL << 17)  // Title_game_init takes a set start position instead of the saved one
#define SYS_SAVE_GAME               (1UL << 18)  // the room view is left for the memory card screen; never set
// bit 19 (0x00080000): not used
#define SYS_PSP_TRANS               (1UL << 20)  // set: Psp_set and Psp_trans are not called
#define SYS_BG_DRAW_HOLD            (1UL << 21)  // Swap_Cbuff leaves a pending background change pending; never set
#define SYS_DEBUG_MENU_GATE         (1UL << 22)  // Game_loop calls Debug_menu
#define SYS_DEBUG_STOP_MODE         (1UL << 23)  // the main loop offers the frame-step mode
// bit 24 (0x01000000): not used
#define SYS_DOOR_PROCESS            (1UL << 25)  // set while the door demo runs
#define SYS_GAME_OVER               (1UL << 26)  // set while the death sequence has the screen; Om_trans draws nothing
#define SYS_CONFIG                  (1UL << 27)  // the option screen is opened in place of the status screen
#define SYS_MAP_SCR_HOLD            (1UL << 28)  // St_map_screen hides the cursor and skips its step routine; never set
#define SYS_BS_READ_SKIP            (1UL << 29)  // Bg_draw skips the CD read of the background
#define SYS_IN_GAME                 (1UL << 30)  // Game_loop runs while it is set
#define SYS_PAD_REPEAT              (1UL << 31)  // Pad_set: a new press of an auto-repeating button, or a repeat of it

// G.Status_flg. Set_room clears bits 0-15; Title_game_init keeps only STAT_PLAYER.
// set by a room script: a zombie set up while it is set gets effect 8 on eight parts and dies
// after 600 to 1110 frames in its normal state (Routine_0 1), not counting frames in a grab
// (EM10_FLG_LIE)
#define STAT_EM10_LIE_BLOOD         (1UL << 0)   // zombies set up now die on a timer
#define STAT_QUAKE_RASTA            (1UL << 1)   // Scr_rasta, also during a quake; nothing sets it
#define STAT_QUAKE_LARGE            (1UL << 2)   // screen quake, Scr_quake(2); set by room scripts
#define STAT_QUAKE_SMALL            (1UL << 3)   // screen quake, Scr_quake(1); set by room scripts
#define STAT_CINESCO                (1UL << 4)   // raises the grey level of the curtain strips; set by room scripts
#define STAT_XA_VOICE               (1UL << 5)   // an XA stream is playing
#define STAT_PL_BUSY                (1UL << 6)   // Game_loop does not read the buttons that open a menu screen
#define STAT_BG_HOLD                (1UL << 7)   // Swap_Cbuff does not request a background change
#define STAT_CAM_LOCK               (1UL << 8)   // Game_loop does not call Cut_check
#define STAT_STATUS_EXIT            (1UL << 9)   // cleared by St_exit; nothing sets or tests it
#define STAT_ROOM_ENTRY_A           (1UL << 10)  // cleared by Sce_work_clr_set; nothing sets or tests it
#define STAT_ROOM_ENTRY_B           (1UL << 11)  // cleared by Sce_work_clr_set; nothing sets or tests it
// bit 12 (0x00001000): not used
#define STAT_PUSH_OBJ               (1UL << 13)  // an object is being pushed
#define STAT_ON_OBJ                 (1UL << 14)  // the player is on the object G.pOn_om
#define STAT_STATUS_SCREEN          (1UL << 15)  // the room view is to be left for a menu screen
// bits 16-30 (0x7FFF0000): not used
#define STAT_PLAYER                 (1UL << 31)  // OFF=PL0, ON=PL1

#define STAT_XA_VOICE_NO            26           // STAT_XA_VOICE as a Flg_ck number

// Game.Doordemo_flg
#define DOORDEMO_IDLE               0            // not leaving the room view
#define DOORDEMO_FADE_OUT           1            // waits for the message, then starts the door or the fade out
#define DOORDEMO_ROOM_SWAP          2            // waits for the fade; runs the status, option or memory card screen
#define DOORDEMO_PLAYER_RESET       3            // restarts the player's routine and starts the fade in
#define DOORDEMO_STOP_FLG_ONLY      4            // saves and sets G.Stop_flg, then goes to DOORDEMO_FADE_IN
#define DOORDEMO_FADE_IN            5            // waits for the fade in, then returns to DOORDEMO_IDLE

// G.Stop_flg. Mess_set ORs its stop mask into the word, and the message puts the old word back
// when it ends. A room's message mask covers bits 16-31 (16 bits of its data, shifted up); the code's
// own mask, 0xFF000000, sets bits 24-31 together.
// bits 0-2 (0x00000007): nothing reads them; Game_loop stores 7 in the word before the fade in
// bits 3-15 (0x0000FFF8): not used
#define STOP_MESS_A                 (1UL << 16)  // set by a room's message mask, even alone; nothing reads it
// bits 17-20 (0x001E0000): nothing reads them; set only inside room message masks
#define STOP_MAP_SCD                (1UL << 21)  // used by map screen scripts and message masks; nothing reads it
// bit 22 (0x00400000): nothing reads it; set only inside room message masks
#define STOP_GAME_PROCESS           (1UL << 23)  // skips Game_loop's cut checks to item pick-up (debug menu, messages)
#define STOP_PAD_LOCK               (1UL << 24)  // Pad_set keeps only KEY_PREV/NEXT/CONFIRM/CANCEL; no menu screens
#define STOP_SCE_SCHEDULER          (1UL << 25)  // Sce_scheduler does nothing
// bit 26 (0x04000000): nothing reads it; set only inside 0xFF000000 and room message masks
#define STOP_MESS_B                 (1UL << 27)  // set by 0xFF000000 and by room message masks, even alone; not read
#define STOP_ESP_FX                 (1UL << 28)  // Esp_move does nothing
#define STOP_ENEMY_MOVE             (1UL << 29)  // enemies do not run (EM21, EM24, EM26: Type bit 5 overrides it)
// bit 30 (0x40000000): nothing reads it; set only inside 0xFF000000 and room message masks
#define STOP_PLAYER_MOVE            (1UL << 31)  // Player_move only sets G.pEm, saves health, places shadow

// G.Room_enemy_flg, which the zombies, the dogs and the crows use each in their own way.
// Init_global, Sce_work_clr_set and Em20_Init clear it. Em21_Init stores the number of crows << 4
// in it and each crow death adds 1 to it, which also changes bit 0; nothing reads that number. The
// crows clear bits 12-15 with 0xFFF and bits 8-11 with 0xF0FF.
#define EM10_ROOM_BITE              (1U << 0)    // zombies: a bite was broken off; short bites until Bite_timer ends
#define EM20_ROOM_ALERT             (1U << 0)    // dogs: set by a howling dog, the others give chase
// bits 1-7 (0x00FE): no flags; only the crows' number reaches them
// bits 8-10 (0x0700): no flags; inside Em21_Move's 0xFF00 test and the 0xF0FF clear. The crows' number
// reaches bit 8 with 16 or more crows.
#define EM21_SIG_NEW_ATK            (1U << 11)   // a crow with Atk_flg died: one without it takes it over
#define EM21_SIG_FEED               (1U << 12)   // after a player death: perched crows change to moves 1-3
#define EM21_SIG_PL_DEAD            (1U << 13)   // the player was killed
#define EM21_SIG_RELEASE            (1U << 14)   // the grab ended
#define EM21_SIG_GRAB               (1U << 15)   // a crow grabbed the player

// G.Room_player_flg
#define ROOM_PF_FIRE                (1U << 0)    // the player ran a weapon's fire routine this frame
// bit 1 (0x0002): not used; Pl_init clears it with bit 0
// bits 2-15 (0xFFFC): not used

// G.SaveData.Room_flg (bank 5), numbers for Flg_ck, Flg_on and Flg_off. Room scripts use these four
// too. No other number is fixed in the code: the rest come from room scripts and Set_flg_no.
// EM30 sets 29 to 31. EM26 sets 29, 30 or 31, adding bits 0-6 of its Type (0-2) to 29.
#define ROOM_EVENT_28               28           // set by Em21_sce_rush and Em30_die00; only room scripts read it
#define ROOM_EVENT_29               29           // a held player is let go; scripted crows circle
#define ROOM_EVENT_30               30           // starts the flight of Em21_sce_crash
#define ROOM_EVENT_31               31           // Em21 and Em2d act on it and clear it

// The code fixes no number in the other flag arrays:
//     Scenario_flg, Common_flg (banks 3, 4)    cleared by the code, used by room scripts
//     unk274, Map_flg (banks 6, 10)            only cleared
//     Enemy_flg, Enemy_flg2 (banks 7, 8)       numbers from the enemies' set data and room scripts
//     Item_flg (bank 9)                        numbers from the item data and room scripts
//     G.Use_flg (bank 11)                      not used, only cleared
//     Map_scr_flg (bank 13)                    the map screen's scripts use numbers 0 and 1; St_map_screen
//                                              clears numbers 16-31 every frame
// Bank 12 is the 32-bit word that starts at Moji.Mess_flg (MOJIDISP.H); Mess_flg's own bits are numbers
// 24-31.

#endif      // FLAG_H
