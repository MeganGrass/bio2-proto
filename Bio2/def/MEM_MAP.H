/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\def\MEM_MAP.H
 */

#ifndef MEM_MAP_H
#define MEM_MAP_H

#include "TYPES.H"

// fixed RAM addresses; many buffers share or overlap an address

// scratchpad memory (0x400 bytes)
#define ScratchPad            0x1F800000
#define SPAD_STACK_TOP        0x1F8003FC                       // last word: SetSpadStack saves sp here, its stack is below

// MEM_OVL: the values of the load-address cells
#define OVERLAY_LOAD_ADDR     0x80100000                       // where every overlay loads
#define RAM_END_ADDR          0x80200000                       // end of main RAM

// shared load buffers
#define RDTFile               0x80100000                       // overlay load address and general load buffer (TEX_TIM,
                                                               // ST_00_TIM, door sound VB, item pictures); free work
                                                               // follows the stage overlay loaded here
#define EM_WORK_LIMIT         0x80190000                       // the debug menu counts free work up to here
#define TIMFile               0x80198000                       // general load buffer (TIMs of the title, player select
                                                               // and memory card screens, the title's movie work, arms
                                                               // sound VB, map screen scripts); Bg_image_load draws
                                                               // from here

// MAIN: background decoding (Bg_draw)
#define BG_BS_BUF             ((UCHAR*)0x80190000)             // BS chunk
#define BG_IMG_BUF            ((ULONG*)0x80198000)             // decoded slices, then a copy of the drawn background
#define BG_DCT_IN_BUF         ((ULONG*)0x80199E00)             // MDEC input
#define BG_TIM_BUF            ((ULONG*)0x801A5800)             // decompressed TIM

// CONFIG
#define CNF_WORK_ADDR         ((CONFIG_WORK*)0x80190000)       // the option screen's work
#define CNF_TIM_ADDR          ((ULONG*)0x80198000)             // Config.tim and C_back.tim

// DIEDEMO: death screen
#define DIE_PL_SAVE           ((UCHAR*)0x80190000)             // saved player work
#define DIE_SUB_SAVE          ((UCHAR*)0x801901D8)             // saved work of the one holding the player
#define DIE_PARTS_SAVE        ((UCHAR*)0x801903CC)             // saved player body part 8
#define DIE_TIM_ADDR          0x80198000                       // YOUDIED.TIM

// DOOR
#define DOOR_DATA_ADDR        0x801A1000                       // door file: three offsets, then data
#define DOOR_PACKET_ADDR      0x801AB000                       // primitive packet area
#define DOOR_TRANS_PACKET1    0x801B1000                       // Door_Trans packets while Cbuf_id is not 0
#define DOOR_TRANS_PACKET0    0x801B7000                       // Door_Trans packets while Cbuf_id is 0
#define DOOR_WORK_ADDR        0x801BD000                       // DOOR_WORK[4]
#define DOOR_VH_ADDR          0x801FDD00                       // copy of the door sound header

// ESP
#define ESP_CORE_BUF          0x801ECD00                       // CORE00.ESP
#define ESP_PM_MATW           ((MATRIX*)0x1F800000)            // Esp_move's work in the scratchpad
#define ESP_PM_VRES           ((VECTOR*)0x1F800020)            // transformed vector (its pad overlaps ESP_PM_TMP)
#define ESP_PM_TMP            ((SVECTOR*)0x1F80002C)           // vector to transform, or rotation angles

// GAME
#define SCRATCH_SV            ((SVECTOR*)0x1F80002C)           // Game_loop: offset of the light put ahead of the player

// MD_SUB
#define MD_PRIM_TOP           0x8018FFF0                       // Mapping_tmd moves a TMD's texture records to end here

// MEM_CARD
#define MCARD_WORK            ((MWORK*)0x801FF404)             // the card screen's work (pMwork)

// MONITOR: the kernel Table of Tables, and the initial stack tops of the three task threads
#define KERNEL_TOT_ADDR       0x100                            // the kernel Table of Tables
#define TASK0_STACK_TOP       0x801FF400                       // task slot 0
#define TASK1_STACK_TOP       0x801FF700                       // task slot 1
#define TASK2_STACK_TOP       0x801FFA00                       // task slot 2

// MOVIE
#define MOVIE_BG_BUF          ((UCHAR*)0x801AFC64)             // pictures drawn over a movie

// PLAYER, SELECT: the player files and the packets of their models
#define pPL00                 0x801BD814                       // the player file is read here
#define PL00_WORK             0x801DF100                       // packets of the player model's parts
#define pPL01                 ((UCHAR*)0x80120000)             // the second player's file is read here
#define PL01_WORK             ((UCHAR*)0x801384EC)             // packets of the second player's parts

// PL_WEP: weapon hand model
#define PL_WEP_PACKET_TOP     ((ULONG*)0x801D5D00)             // packets of the weapon hand model
#define PL_WEP_LOAD_TOP       ((UCHAR*)0x801D7700)             // the weapon hand file is read here

// TITLE: player select screen and load menu
#define SELECT_WORK_ADDR      ((SELECT_WORK*)0x80190000)       // the player select screen's work
#define SELECT_WEP1_LOAD_ADDR ((UCHAR*)0x801460EC)             // the second player's weapon hand file is read here
#define TITLE_CARD_BUF        ((UCHAR*)0x80180000)             // save buffer given to Card_access

// SND: sound header and sequence buffers
#define Bgm_sub_vh_buf        ((UCHAR*)0x801EED00)             // sub BGM VH and sequences
#define Bgm_main_vh_buf       ((UCHAR*)0x801F5500)             // main BGM VH and sequence
#define Core_edt_buf          ((UCHAR*)0x801FBD00)             // core EDT/VH
#define Arms_edt_buf          ((UCHAR*)0x801FCD00)             // arms EDT/VH
#define Door_edt_buf          ((UCHAR*)0x801FDD00)             // door EDT/VH, same address as DOOR_VH_ADDR

// STATUS and ST_SUB00: primitive pools (two buffers each) and load buffers
#define St_item_sprt          ((SPRT*)TIMFile)                 // item sprites (St_init_item_sprt)
#define St_num_sprt           ((SPRT*)0x80199800)              // number sprites (St_init_num_sprt)
#define St_prim_f             ((LINE_F2*)0x8019A000)           // ECG trace and sweep lines
#define St_map_ft4            ((POLY_FT4*)0x8019A800)          // map player marker
#define St_map_sprt           ((SPRT*)0x8019A900)              // map sprites
#define St_load_buf           0x801A0000                       // item picture load buffer and VRAM save buffer
#define St_map_img_buf        0x801A8000                       // map floor picture
// STATUS: the primitives of the sprite groups, St_sprt_tbl[].pPrim
#define ST_ITEM_GRP_SPRT(n)   ((SPRT*)(0x8019B000 + (n) * 0x600))    // item screen's n-th group
#define ST_MAP_GRP_SPRT(n)    ((SPRT*)(0x801BB014 + (n) * 0x600))    // map screen's n-th group
#define ST_HINT_GRP_SPRT(n)   ((SPRT*)(0x8019B000 + (n) * 0x800))    // unused map hint screen's n-th place

#endif      // MEM_MAP_H
