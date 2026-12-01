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

// Message codes. Messages, item names and screen labels are strings of bytes. The message font has
// cells of 14 x 14 dots, 18 to a row, on two font pages:
//     0x00         a blank
//     0x0C-0xF7    a character: byte g is cell g % 18 of row g / 18 + 2 of the first page. This is the
//                  cell that a packet in the 14-dot font shows for its character g + 36
//     9, g         cell g % 18 of row g / 18 of another set on the first page: v = row * 14 - 46
//     10, g        the same on the second page: v = row * 14
//     11, g        another set on the second page: v = row * 14 - 60
// v is kept to 8 bits, so a negative value counts from the bottom of the page.
//
// Control codes of a message (Mess_set), which Mess_disp obeys as it reveals the text. Its frame
// counts are doubled when Main.Vloop is 0:
//     1, n         end: n 0, closes on confirm or cancel; otherwise closes after n frames
//     2, n         page break: waits for confirm or cancel (n 0) or for n frames, then clears the
//                  text and goes on with what follows
//     3            yes/no question; Mess_branch_exec describes the bytes after it
//     4, n         speed: n frames per step from here on. In 4, 0, text, 4, n the text between
//                  appears at once
//     5, n         colour: bits 0-1 the colour, bit 2 the second CLUT row of that colour
//     6, n         inserts the name of item n - 1, or of Moji.Mess_item when n is 0
//     7            ends an item name: back to the message after its 6
//     8            goes to the second line, 16 dots below the first
//     0xF8-0xFF    Mess_disp does not step over these: its reveal loop would not end on one
//
// Mess_print draws a string up to a 1 or 7; it skips 0xFB, advances half a character for 0xFC and
// draws any other byte that is not 0 or a prefix (9-11) as a character. Name_disp draws a name up to
// its 7, and every byte of it but the prefixes as a character, 0 included. Neither obeys the other
// control codes

// text queue and message state
struct tagMOJIDISP
{
    DR_MODE Moji_mode[2][16];   // per display buffer: draw modes, [priority * 2 + font page]
    UCHAR Moji_buff[0x100];     // the text queue: Print8 packets
    UCHAR* pBuff_ptr;           // end of the queued packets
    UCHAR Mess_flg;             // MESS_FLG_ACTIVE; bit 0: the yes/no answer, 0 = Yes, 1 = No
    UCHAR Mess_r_no0;           // state of the active message: 0 start, 1 text,
                                // 2 page break waiting for a button, 3 timed pause, 4 yes/no,
                                // 5 wait to close, 6 timed close
    UCHAR Mess_type;            // nonzero: holding KEY_CONFIRM speeds the text up
    UCHAR Mess_item;            // item id that code 6 with argument 0 names
    UCHAR Mess_wait;            // frames per step of the text
    SCHAR Mess_time;            // frames left in the step or pause; blink counter in states 2 and 4
    UCHAR Mcol_init;            // copied from Mcol_next when the text goes on after a stop; nothing reads it
    UCHAR Mcol_next;            // argument of the last code 5 (colour) that Mess_disp passed
    UCHAR* Mess_top;            // start of the page being shown
    UCHAR* Mess_end;            // end of the part revealed so far; can lie inside an item name
    UCHAR* Mess_svp;            // the last code 6 passed, to return to at the name's 7
    USHORT Pos_x_def;           // screen x of the message text
    USHORT Pos_y_def;           // screen y of its first line
    USHORT Mess_attr;           // bits 0-2: draw priority, 0 meaning 3
    USHORT unk29E;              // unknown
    ULONG Stop_keep;            // G.Stop_flg before the message, put back when it closes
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
    queues formatted text for this frame; moji_trans_main draws it. xy is the
    screen position, x in the low halfword and y in the high one. The low
    halfword of c is the attribute:
        bits 0-2    draw priority, 0 meaning 3
        bits 4-5    colour
        bit 6       semi-transparent, from the colour's second CLUT row
        bit 7       the 14-dot font; otherwise the 8-dot font
    A packet is x, y and the attribute as halfwords, then the 0-terminated
    text; the next packet starts at an even address

    pPtr is the format and p the only argument of its conversions: %d
    (decimal), %x and %X (hex), %b (binary, with a space after each digit whose
    bit number is a multiple of 8, bit 0 included) and %s (p is the address of
    a string). %d and %s change p as they print, so p serves only one of them.
    A number before the letter is a width. For %d it counts characters, the
    minus sign included: a shorter value is padded on the left with spaces and
    a longer one loses its low digits. For %x and %b it is the number of low
    digits printed; without it they print as many as the value needs. %s
    ignores it. %x leaves lower case selected for the rest of the call. Nothing
    is queued when the format is empty or fewer than 8 bytes of the queue are
    left, and the text is cut at the end of the queue
 */
VOID Print8(ULONG xy, ULONG c, UCHAR* pPtr, LONG p);

/*
    starts a message, which Mess_disp reveals over the following frames, and
    sets the Stop_data bits in G.Stop_flg; closing the message puts G.Stop_flg
    back as it was. Attr bits 0x300 pick the table that Mess_no indexes and the
    position:
        0x100   message table 0, at (34, 180)
        0x200   message table 1, at (34, 186)
        0x300   the room's messages, at (34, 180)
    These three ignore Pos_xy, use priority 3 and let KEY_CONFIRM speed the
    text up. With bits 0x300 clear, Pos_xy is the position (x in the low
    halfword, y in the high one), Attr bits 0-2 are the priority (0 meaning
    3), bit 7 lets KEY_CONFIRM speed the text up, and bits 0xC00 pick the
    table: 0 table 0, 0x400 table 1, 0xC00 the third table; 0x800 leaves
    Mess_top as it was
    returns -1, changing nothing, if a message is already active, 0 otherwise
 */
LONG Mess_set(ULONG Pos_xy, USHORT Attr, ULONG Mess_no, ULONG Stop_data);

/*
    the text pass of a frame (Prim_trans_moji): steps the active message, draws
    the queued packets, records in Moji_buff_max the most bytes the queue has
    held and empties it
 */
VOID Moji_trans_main(VOID);

/*
    runs one frame of the active message, by Mess_r_no0, and draws its revealed
    text. When the time of a step is up it reveals the next character, obeying
    the control codes on the way. If Mess_type allows it, holding KEY_CONFIRM
    shortens the steps, and a step cut short at under 4 frames per step reveals
    two characters. It also handles the waits, the yes/no choice (KEY_PREV and
    KEY_NEXT toggle it) and closing; the frame that closes the message draws no
    text
 */
VOID Mess_disp(VOID);

/*
    acts on the answer to a yes/no question; Mess_disp calls it as it closes
    the message, with Mess_end at the 3. After the 3 comes a length n, then the
    n bytes of the Yes part, then the No part. A chosen part that starts with
    0xF9 calls the Mess_func_tbl routine that the next byte selects (the index
    is not checked); any other first byte does nothing
 */
VOID Mess_branch_exec(VOID);

/*
    returns the address of item Item_id's name in namelist_data; the id is not
    checked
 */
UCHAR* name_ptr_set(UCHAR Item_id);

/*
    queues sprites for the active message's text from Mess_top up to Mess_end,
    following item name codes into the names. It stops when it has used the
    last text sprite of the buffer, but does not check for a free one before
    its first
 */
VOID mess_trans(VOID);

/*
    draws item Item_id's name, which ends with 7, at once in the message font,
    14 dots a character, without the text queue. Attr bits 0-2 give the
    priority (0 meaning 3) and bits 4-5 the colour. It checks for free sprites
    as mess_trans does
 */
VOID Name_disp(LONG Pos_x, LONG Pos_y, ULONG Attr, ULONG Item_id);

/*
    draws a string of message codes that ends with 1 or 7 at once, on one line,
    without the text queue. 0 is a blank, 0xFC advances half a character and
    0xFB is skipped. At a 7 it returns without advancing Trans.pSprt_keep past
    the sprites it has linked, so whatever next takes text sprites gets the
    same packets. Attr and the check for free sprites are as for Name_disp
 */
VOID Mess_print(LONG Pos_x, LONG Pos_y, UCHAR* pMess, ULONG Attr);

/*
    turns every queued packet into sprites: attribute bit 7 picks the 14-dot
    font, otherwise the 8-dot font
 */
VOID moji_trans_main(VOID);

/*
    draws one packet's text in the 8-dot font, using no sprite for a space.
    pBuff0 is at the packet's attribute; Pos is x in the low halfword and y in
    the high one. Returns the address of the next packet. With no 8x8 sprite
    left at entry it draws nothing and returns the end of the queue; when they
    run out within a text it stops there and returns an address worked out
    from that point, which need not be the next packet
 */
UCHAR* moji_trans_8(UCHAR* pBuff0, ULONG Pos);

/*
    does what moji_trans_8 does in the 14-dot font, with text sprites
 */
UCHAR* moji_trans_14(UCHAR* pBuff0, ULONG Pos);

/*
    zeroes the text queue and empties it
 */
VOID Moji_buff_init(VOID);

/*
    sets up for both buffers and all priorities the draw modes of the two font
    pages (4-bit texture pages at VRAM (768, 256) and (832, 256)), empties the
    queue and links this buffer's draw modes
 */
VOID Moji_init(VOID);

/*
    links this buffer's draw modes into G.Ot0, the two of priority n into entry
    n (entry 7 is drawn first). Text sprites are linked behind these
    primitives, so the main loop calls this every frame before it runs the
    tasks
 */
VOID Moji_mode_init(VOID);

#endif      // MOJIDISP_H
