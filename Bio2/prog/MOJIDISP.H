/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MOJIDISP.H
 */

#ifndef MOJIDISP_H
#define MOJIDISP_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>

// Moji.Mess_flg
#define MESS_FLG_ACTIVE     0x80    // a message is active

// text queue and message state
struct tagMOJIDISP
{
    DR_MODE Moji_mode[2][16];   // per display buffer: 8 priorities x 2 font pages
    UCHAR Moji_buff[0x100];     // queued Print8 packets
    UCHAR* pBuff_ptr;           // end of the queued packets
    UCHAR Mess_flg;             // MESS_FLG_ACTIVE; bit 0: the yes/no choice, 1 = No
    UCHAR Mess_r_no0;           // state of the active message: 0 start, 1 text,
                                // 2 wait for a button, 3 timed pause, 4 yes/no,
                                // 5 wait to close, 6 timed close
    UCHAR Mess_type;            // nonzero: holding KEY_CONFIRM speeds the text up
    UCHAR Mess_item;            // item id whose name control code 6 with argument 0 inserts
    UCHAR Mess_wait;            // frames per step of the text
    SCHAR Mess_time;            // frames left in the step or pause; blink counter in states 2 and 4
    UCHAR Mcol_init;            // copied from Mcol_next when the text goes on after a stop
    UCHAR Mcol_next;            // argument of the last control code 5 (colour)
    UCHAR* Mess_top;            // start of the shown part of the message
    UCHAR* Mess_end;            // end of the part revealed so far
    UCHAR* Mess_svp;            // position saved at an item name splice
    USHORT Pos_x_def;           // position of the message text, x
    USHORT Pos_y_def;           // position of the message text, y
    USHORT Mess_attr;           // bits 0-2: draw priority
    USHORT unk29E;              // unknown
    ULONG Stop_keep;            // G.Stop_flg before the message
    ULONG Stop_data;            // G.Stop_flg bits set while the message is active
};

// globals
extern MOJIDISP Moji;           // text queue and message state
extern UCHAR mess_tbl_data[];   // message table 0 (Mess_set)
extern USHORT mess_tbl_ofs[];   // offsets of its messages
extern UCHAR mess_sub_data[];   // message table 1
extern USHORT mess_sub_ofs[];   // offsets of its messages
extern UCHAR namelist_data[];   // item name strings
extern USHORT namelist_ofs[];   // offsets of the names, by item id
extern UCHAR mess_C00_data[];   // third message table
extern USHORT mess_C00_ofs[];   // offsets of its messages
extern UCHAR ascii_tbl[2][17];  // digit characters, upper and lower case
extern ULONG Moji_buff_max;     // most bytes of Moji_buff used so far

// prototypes

/*
    formats a string into the text queue as one packet: x, y and attribute as
    halfwords, then the 0-terminated text, padded to an even address. xy holds
    x and y, c the attribute, pPtr the format

    p is the only argument for the conversions %d, %x, %X, %b (binary) and %s;
    %d and %s change it, so it serves one of them. Digits before the letter set
    the number of characters of %d, which is padded with spaces, or of digits of
    %x and %b; %s ignores them. %x leaves lower case selected for the rest of
    the call. Nothing is queued for an empty format or when the queue is nearly
    full, and the text is cut at the end of the queue
 */
VOID Print8(ULONG xy, ULONG c, UCHAR* pPtr, LONG p);

/*
    starts a message. Attr bits 0x300 pick a preset position and table (message
    table 0, table 1 or the room's messages); when they are 0, the position
    comes from Pos_xy, the priority and speed setting from Attr, and Attr bits
    0xC00 pick the table (0 table 0, 0x400 table 1, 0xC00 the third table; 0x800
    leaves Mess_top as it is). Stop_data holds the G.Stop_flg bits to set while
    the message is active
    returns -1 if a message is already active, 0 otherwise
 */
LONG Mess_set(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data);

/*
    per frame: steps the active message, draws the queued text, records the
    most bytes the queue has held and empties it
 */
VOID Moji_trans_main(VOID);

/*
    steps the active message: reveals more text when the step's time is up,
    running the control codes on the way (end, wait for a button, timed pause,
    yes/no choice, speed, colour, item name), handles the waits and the choice,
    and draws the text
 */
VOID Mess_disp(VOID);

/*
    steps over the byte after Mess_end and, with the choice at No, over as many
    bytes more as that byte says. After a code 0xF9 found there, calls the
    Mess_func_tbl entry that the next byte selects
 */
VOID Mess_branch_exec(VOID);

/*
    returns the address of an item's name string
 */
UCHAR* name_ptr_set(UCHAR Item_id);

/*
    turns the active message's text, from Mess_top to Mess_end, into sprites
 */
VOID mess_trans(VOID);

/*
    draws item Item_id's name, which ends with 7, in the 14-dot font. Attr bits
    0-2 give the priority and bits 4-5 the colour
 */
VOID Name_disp(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id);

/*
    draws a string that ends with 1 or 7 in the 14-dot font at once, without the
    text queue. 0 is a blank, 0xFC advances half a character and 0xFB is
    skipped. After a 7 Trans.pSprt is not advanced past the sprites used. Attr
    is as for Name_disp
 */
VOID Mess_print(LONG Pos_x, LONG Pos_y, UCHAR* pMess, ULONG Attr);

/*
    turns every queued packet into sprites: attribute bit 7 picks the 14-dot
    font, otherwise the 8-dot font
 */
VOID moji_trans_main(VOID);

/*
    draws one packet in the 8-dot font; returns the address of the next packet,
    or the end of the queue, drawing nothing, when no sprite is left
 */
UCHAR* moji_trans_8(UCHAR* pBuff0, ULONG Pos);

/*
    draws one packet in the 14-dot font; returns the address of the next packet,
    or the end of the queue, drawing nothing, when no sprite is left
 */
UCHAR* moji_trans_14(UCHAR* pBuff0, ULONG Pos);

/*
    clears the text queue
 */
VOID Moji_buff_init(VOID);

/*
    sets up the draw-mode primitives of both font pages, clears the queue and
    links the primitives
 */
VOID Moji_init(VOID);

/*
    links this buffer's draw-mode primitives into G.Ot0
 */
VOID Moji_mode_init(VOID);

#endif      // MOJIDISP_H
