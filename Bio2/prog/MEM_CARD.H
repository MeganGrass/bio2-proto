/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MEM_CARD.H
 */

#ifndef MEM_CARD_H
#define MEM_CARD_H

#include "DEF\TYPES.H"
#include "STATUS.H"
#include "PLAYER.H"
#include "ROOM.H"

#define SAVE_DATA_SIZE 0x1430   // size of the save data block

// the save data block, G.SaveData: the card header and the saved game state
struct tagSAVE_DATA
{
    _CARD Card_head;            // card header
    UCHAR Max_item_num;         // number of item slots, 8 or 10
    UCHAR Save_cnt;             // save count
    UCHAR Pl_id;                // saved player id; bit 0 chooses the name in the file title
    UCHAR unk203;               // unknown
    SHORT Pl_pos_x;             // saved player position x
    SHORT Pl_pos_y;             // saved player position y
    SHORT Pl_pos_z;             // saved player position z
    UCHAR unk20A[6];            // unknown
    USHORT Key_idx;             // row of Key_type that Pad_set uses; CONFIG stores its cursor here
    USHORT Sound_mode;          // the option screen's sound setting (CONFIG)
    // script variables: variable n is the halfword n places after F_atari (no range check).
    // Sce_work_clr sets the first four to -1
    SHORT F_atari;              // variable 0: area hit by the point in front of the work
    SHORT U_atari;              // variable 1: area hit at the work's position; on the map screen, the
                                // map area number
    SHORT Use_id;               // variable 2: no use found apart from the reset
    SHORT Get_id;               // variable 3: id of the item taken
    SHORT Sce_work[3];          // variables 4-6
    USHORT Door_type;           // door style of the door being used (Door_init)
    SHORT Stage_no;             // current stage number
    SHORT Room_no;              // current room number
    SHORT Cut_no;               // current cut number
    SHORT Room_no_old;          // previous room number
    SHORT Cut_no_old;           // previous cut number
    USHORT Sce_random;          // stored by Sce_rnd_set
    USHORT Player_life;         // copy of the player's life
    UCHAR unk232[2];            // unknown
    SHORT Change_player;        // player id: when it differs from Player.Id & 0xF, Set_room switches
                                // the player model
    SHORT Em_set_num;           // enemies counted by Sce_em_set up to Em_set_max, less those removed
    SHORT Em_set_max;           // limit of Em_set_num
    UCHAR unk23A[2];            // unknown
    ULONG Scenario_flg[8];      // script flag bank 3
    ULONG Common_flg[4];        // script flag bank 4
    ULONG Room_flg[2];          // script flag bank 5; Sce_work_clr_set clears [0], Sce_work_clr [1]
    ULONG unk274[2];            // script flag bank 6
    ULONG Enemy_flg[8];         // bank 7: enemy flags while Stage_no is below 3
    ULONG Enemy_flg2[8];        // bank 8: enemy flags of the other stages
    ULONG Item_flg[8];          // bank 9: items taken
    ULONG Map_flg[4];           // script flag bank 10, cleared by Sce_test_init
    ULONG Map_scr_flg;          // script flag bank 13: flags of the map screen's scripts
    ITEM_WORK Item_work[11];    // inventory items
    UCHAR unk31C[0x14];         // unknown
    // VRAM copies into the player's texture page
    PL_MOVE_PRIM Pl_move_prim[8];
    SHITAI_SAVE Shitai[0x200];  // bodies of removed enemies, by Em_set_flg
    USHORT Pad_conv[16];        // pad bits used by the game (CONFIG)
};

// text n of the card screen
#define MESS_STR(n)     (&card_mes_data[card_mes_ofs[n]])

// directory search result, filled by Card_search
struct tagCFILE_INFO
{
    UCHAR title[15][22];        // file names
    UCHAR num;                  // number of files found
    LONG total_size;            // sum of their sizes
    LONG size[15];              // size of each file
};

// memory card screen work, *pMwork
struct tagMWORK
{
    UCHAR Port;                 // card slot in use
    UCHAR Cdisp;                // non-zero: cursor hidden
    UCHAR unk002;               // unknown
    UCHAR F_num[5];             // file index of each save slot, 5 = empty
    CFILE_INFO File_info;       // files found on the card
    UCHAR* pSave;               // save buffer given to Card_access
};

// globals
extern UCHAR card_mes_data[];       // texts of the card screen
extern USHORT card_mes_ofs[];       // offsets of the texts in card_mes_data
extern MWORK* pMwork;               // the card screen's work
extern USHORT Card_err_x[];         // x position of each error message
extern UCHAR Save_area[][0x13];     // area names appended to the file title
extern CHAR Card_old_name[];        // "bu00:" and the old file name (Card_rename)
extern CHAR Card_new_name[];        // "bu00:" and the new file name (Card_rename)

// prototypes

/*
    the save and load screen: runs one step per frame until it is done. Mode 0
    saves; otherwise a saved game is loaded through pSave. Param3 is passed to
    Cardaccess_init and Cardaccess_exit; Param2 is not used. Returns 1 when
    the screen is left without saving or loading, 0 otherwise.
 */
INT Card_access(INT Mode, UCHAR* pSave, INT Param2, UCHAR Param3);

/*
    clears the card work, loads the background and fades in

    declared without a parameter list: Card_access passes an argument that the
    definition does not take
 */
VOID Cardaccess_init();

/*
    fades out, leaving fade 0 holding the screen black, and sets Main.Vloop to
    2; with Mode 0 it also has the room's background drawn again

    declared without a parameter list: Card_access passes one argument more
    than the definition takes
 */
VOID Cardaccess_exit();

/*
    draws the text and cursor of the card screen for step Rno
 */
VOID Card_mess_disp(ULONG Rno, INT Mode, ULONG Cursor, ULONG Err_code);

/*
    draws the selection cursor unless it is in the hidden half of its blink
 */
VOID Cursor_disp(ULONG X, ULONG Y);

/*
    maps the five save slots to the first five files found; a digit of the file
    name gives the slot, which is not range checked
 */
VOID Search_f_num(UCHAR* F_num);

/*
    lists the save files of the card in use and, for each save slot that has
    one, reads into the save buffer the 0x80 bytes that follow the first 0x200
    bytes of its file; returns 0. When there are no files or a read fails, it
    calls Card_check and returns 0 or 3 when that gives 0 or 3, otherwise the
    result of Card_format_check.
 */
LONG Check_card(UCHAR* F_num, UCHAR* pSave);

/*
    checks both card slots; bit 0 or 1 of the result is set when the status of
    that slot is odd
 */
ULONG Wslot_check(VOID);

/*
    returns the Save_area entry for the current save, always 0

    declared without a parameter list: the callers pass an argument that the
    definition does not take
 */
LONG Save_area_no();

/*
    builds the title of a save file: the game and player name, the save count
    and the area name
 */
VOID Card_mess_make(UCHAR* Mess, VOID* pSave);

/*
    copies the player's id and position into the save data
 */
VOID Save_push(VOID);

/*
    opens and enables the memory card events
 */
VOID Card_event_set(VOID);

/*
    clears any pending software card events
 */
VOID Clear_event(VOID);

/*
    clears any pending hardware card events
 */
VOID Clear_event2(VOID);

/*
    creates a save file of Cap bytes on the card in Port, writes it from Head
    with Title in the header, then reads the first 0x200 bytes back, up to three
    times. Returns 0 on success, 1 when the file cannot be opened for writing, 2
    on other failures.
 */
ULONG Card_write(_CARD* Head, UCHAR Port, CHAR* Name, CHAR* Title, ULONG Cap);

/*
    reads Cap bytes at Offset from a file on the card in use, trying three
    times; returns 0 on success, 2 on failure
 */
ULONG Card_read(VOID* Head, CHAR* Name, ULONG Cap, LONG Offset);

/*
    lists the files that fit Pattern on a card, with their sizes
 */
VOID Card_search(ULONG Port, CFILE_INFO* Buff, CHAR* Pattern);

/*
    polls a card slot, up to 16 times, until an even status comes twice in a
    row, and clears a new card. Returns the status, 0 for a new card.
 */
ULONG Card_check(LONG Port);

/*
    loads the card directory, trying up to three times; returns 0 on success,
    otherwise the last card event
 */
LONG Card_format_check(LONG Port);

/*
    formats the card in a slot; returns 0 on success
 */
ULONG Card_format(LONG Port);

/*
    waits for a software card event: returns 0 for end of i/o, 1 for time out,
    2 for a new card, 3 for an error or when the wait runs out
 */
ULONG Get_card_event(VOID);

/*
    waits for a hardware card event: returns 0 for end of i/o, 1 for time out,
    2 for an error, 3 when the wait runs out
 */
ULONG Get_card_event2(VOID);

/*
    clears the new card state of a slot, trying up to ten times; returns the
    last hardware card event
 */
LONG Card_clear(LONG Port);

/*
    renames a file on a card. It adds '0' + Port to the port digit of both
    path buffers in place, which already holds '0'.
 */
VOID Card_rename(LONG Port, CHAR* Old_name, CHAR* New_name);

#endif      // MEM_CARD_H
