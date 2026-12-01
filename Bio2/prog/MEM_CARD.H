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

#define SAVE_DATA_SIZE 0x1430   // size of the save data block in bytes

// the save data block, G.SaveData: the card header and the saved game state. Card_access writes only
// its first 0x800 bytes to a save file, which end inside Shitai; after a load it copies the whole
// block from the save buffer, the part past 0x800 being whatever the buffer holds there
struct tagSAVE_DATA
{
    _CARD Card_head;            // card header
    UCHAR Max_item_num;         // number of item slots; Status_init sets 10
    UCHAR Save_cnt;             // number of completed saves
    UCHAR Pl_id;                // saved player id; the file title tests bit 0, the slot list bits 0-1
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
    USHORT Door_type;           // door kind of the door being used (Door_init)
    SHORT Stage_no;             // current stage number
    SHORT Room_no;              // current room number
    SHORT Cut_no;               // current cut number
    SHORT Room_no_old;          // previous room number
    SHORT Cut_no_old;           // previous cut number
    USHORT Sce_random;          // low halfword of the script random state (Sce_rnd_set)
    USHORT Player_life;         // copy of the player's life
    UCHAR unk232[2];            // unknown
    SHORT Change_player;        // player id: when it differs from Player.Id & 0xF, Set_room switches
                                // the player model
    SHORT Em_set_num;           // enemies set (Sce_em_set, Sce_em_wait_set) less those Shitai_save_set removes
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
    PL_MOVE_PRIM Pl_move_prim[8];   // VRAM copies into the player's texture page (PL_WEP)
    SHITAI_SAVE Shitai[0x200];  // bodies of removed enemies, by Em_set_flg
    USHORT Pad_conv[16];        // pad bits used by the game (CONFIG); after Shitai, so not saved
};

// text n of the card screen
#define MESS_STR(n)     (&card_mes_data[card_mes_ofs[n]])

// directory search result, filled by Card_search
struct tagCFILE_INFO
{
    UCHAR title[15][22];        // file names
    UCHAR num;                  // number of files found
    LONG total_size;            // sum of their sizes in bytes
    LONG size[15];              // size of each file in bytes
};

// memory card screen work, *pMwork
struct tagMWORK
{
    UCHAR Port;                 // card slot in use
    UCHAR Cdisp;                // non-zero: cursor hidden
    UCHAR unk002;               // unknown
    UCHAR F_num[5];             // index in File_info of each save slot's file, 5 = empty
    CFILE_INFO File_info;       // this game's save files on the card (Check_card)
    // save buffer given to Card_access. A file being loaded is read to its start; Check_card uses
    // part of that area as scratch space. After the first SAVE_DATA_SIZE bytes it holds, 0x80 bytes
    // per save slot, the start of that slot's saved game state (from Max_item_num on)
    UCHAR* pSave;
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
    the memory card screen: saves the game (Mode 0) or loads one (any other
    Mode). It runs in the calling task, one step a frame, until the player has
    saved or loaded or leaves: a card slot is chosen, then one of five save
    slots, with questions about overwriting and formatting and error messages
    on the way. pSave is its work buffer (MWORK.pSave). A save writes the
    first 0x800 bytes of G.SaveData; a load reads 0x800 bytes into pSave and
    copies SAVE_DATA_SIZE bytes from there to G.SaveData. Param2 and Param3 do
    nothing (Param3 is passed to Cardaccess_init and Cardaccess_exit, which do
    not take it). Returns 1 when the screen is left without saving or loading,
    0 otherwise
 */
INT Card_access(INT Mode, UCHAR* pSave, INT Param2, UCHAR Param3);

/*
    clears the card work, loads the screen's background, sets Main.Vloop to 0
    and fades in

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
    draws this frame's text and cursor of the card screen for step Rno of
    Card_access. Cursor is the entry the cursor is at and Err_code the error
    message of step 3. The error message of step 12 is drawn by Card_access
 */
VOID Card_mess_disp(ULONG Rno, INT Mode, ULONG Cursor, ULONG Err_code);

/*
    draws the selection cursor at (X, Y) unless it is in the hidden half of its
    blink (pMwork->Cdisp)
 */
VOID Cursor_disp(ULONG X, ULONG Y);

/*
    fills F_num with the file index of each of the five save slots, 5 for an
    empty one, from the first five files in pMwork->File_info. The 13th
    character of a file name is the digit of its slot; it is not range checked
 */
VOID Search_f_num(UCHAR* F_num);

/*
    lists this game's save files on the card in use (pMwork->File_info), maps
    them to the save slots in F_num and, for each slot that has one, reads the
    first 0x80 bytes of its saved game state, which follow the 0x200-byte
    card header, into the slot's entry of the save buffer pSave (MWORK.pSave);
    returns 0. When there are no files or a read fails, it calls Card_check:
    a status of 0 or 3 is returned as it is, and for any other it returns
    Card_format_check's result
 */
LONG Check_card(UCHAR* F_num, UCHAR* pSave);

/*
    shows the card screen's waiting message, then checks both card slots; bit 0
    or 1 of the result is set when the Card_check status of that slot is odd
    (time out or error)
 */
ULONG Wslot_check(VOID);

/*
    returns the area number of a save, which picks its area name in Save_area
    and, counted from text 26, in card_mes_data; always 0

    declared without a parameter list: the callers pass an argument that the
    definition does not take
 */
LONG Save_area_no();

/*
    builds in Mess the Shift-JIS title of a save file: the game's name, the
    player's name (bit 0 of G.SaveData.Pl_id), the save count as two digits
    (counts above 99 are not handled) and the area name. pSave is only passed
    to Save_area_no
 */
VOID Card_mess_make(UCHAR* Mess, VOID* pSave);

/*
    copies the player's id and position into the save data
 */
VOID Save_push(VOID);

/*
    opens and enables the memory card events: four software card events (end of
    i/o, time out, new card, error) and three hardware ones (without new card)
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
    writes the file Name of Cap bytes from Head to the card in Port. It first
    stores in the header at Head the number of 8 KB blocks the file needs and
    the title Title, and creates the file with that many blocks. Then, up to
    three times, it writes the file and reads its first 0x200 bytes back to see
    that they can be read (they are not compared). Opening for writing and
    writing are each tried up to 30 times. Returns 0 on success, 1 when the
    file cannot be opened for writing, 2 on other failures
 */
ULONG Card_write(_CARD* Head, UCHAR Port, CHAR* Name, CHAR* Title, ULONG Cap);

/*
    reads Cap bytes at Offset of the file Name on the card in pMwork->Port into
    Head, trying up to three times; returns 0 on success, 2 on failure. A
    failed try does not close a file it has opened
 */
ULONG Card_read(VOID* Head, CHAR* Name, ULONG Cap, LONG Offset);

/*
    lists in Buff the files on the card in Port that fit Pattern: their names,
    ended after 20 characters, their sizes, the number of files and the total
    size. The unused name entries are emptied
 */
VOID Card_search(ULONG Port, CFILE_INFO* Buff, CHAR* Pattern);

/*
    asks for the status of the card in a slot (a Get_card_event result), up to
    16 times, until an even status comes twice in a row. A new card (2) is
    cleared with Card_clear and reported as 0. Returns the last status
 */
ULONG Card_check(LONG Port);

/*
    loads the card directory, trying up to three times; returns 0 on success,
    otherwise the last card event (a Get_card_event result)
 */
LONG Card_format_check(LONG Port);

/*
    formats the card in a slot; returns 0 on success, 1 on failure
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
    renames a file on a card; unused. It adds '0' + Port to the port character
    of both path buffers, which already hold '0' there, so the result is not
    the port's digit, and every call adds again
 */
VOID Card_rename(LONG Port, CHAR* Old_name, CHAR* New_name);

#endif      // MEM_CARD_H
