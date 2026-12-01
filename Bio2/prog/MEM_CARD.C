/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MEM_CARD.C
 */

#include "DEF\TYPES.H"
#include <KERNEL.H>
#include <LIBETC.H>
#include <MEMORY.H>
#include <STRINGS.H>
#include <STDIO.H>
#include "MAIN.H"
#include "CD.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SUB.H"
#include "MEM_CARD.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"

// texts of the card screen, in message codes (MOJIDISP.H), found through card_mes_ofs. By number:
//     0, 1      the first three characters of the leave entry, saving and loading
//     2, 3      card slots 1 and 2
//     4         three blanks and the rest of the leave entry, drawn at the same place as 0 or 1
//     5, 6      heading of the card slot choice, saving and loading
//     7         shown before the cards are accessed
//     8-10      the overwrite question and its two answers, to write and not to
//     11-13     the format question and its two answers, to format and not to
//     14, 15    the entries of step 1: check the card slots again, leave
//     16        an empty save slot: "NO DATA"
//     17-23     error messages 0-6 (Card_err_x lists them)
//     24, 25    "Leon" and "Elza" with a save count of 00 between separators; no end code: the
//               area name is put after the first 8 bytes
//     26        area name
UCHAR card_mes_data[332] =
{
    0xB4,    // 0 //
    0x3B,    // 1 //
    0xE6,    // 2 //
    0x01,    // 3 //
    0x00,    // 4 //
    0xD1,    // 5 //
    0x3B,    // 6 //
    0xE3,    // 7 //
    0x01,    // 8 //
    0x00,    // 9 //
    0xC8,    // 10 //
    0xC9,    // 11 //
    0xCE,    // 12 //
    0x3B,    // 13 //
    0xAC,    // 14 //
    0x3B,    // 15 //
    0xE3,    // 16 //
    0x0D,    // 17 //
    0x01,    // 18 //
    0x00,    // 19 //
    0xC8,    // 20 //
    0xC9,    // 21 //
    0xCE,    // 22 //
    0x3B,    // 23 //
    0xAC,    // 24 //
    0x3B,    // 25 //
    0xE3,    // 26 //
    0x0E,    // 27 //
    0x01,    // 28 //
    0x00,    // 29 //
    0x00,    // 30 //
    0x00,    // 31 //
    0x00,    // 32 //
    0x62,    // 33 //
    0x6B,    // 34 //
    0x58,    // 35 //
    0x01,    // 36 //
    0x00,    // 37 //
    0x93,    // 38 //
    0x67,    // 39 //
    0x7D,    // 40 //
    0x6F,    // 41 //
    0xC8,    // 42 //
    0xC9,    // 43 //
    0xCE,    // 44 //
    0x3B,    // 45 //
    0xAC,    // 46 //
    0x3B,    // 47 //
    0xE3,    // 48 //
    0x6C,    // 49 //
    0xB4,    // 50 //
    0x3B,    // 51 //
    0xE6,    // 52 //
    0x62,    // 53 //
    0x75,    // 54 //
    0x63,    // 55 //
    0x5C,    // 56 //
    0x01,    // 57 //
    0x00,    // 58 //
    0x93,    // 59 //
    0x67,    // 60 //
    0x7D,    // 61 //
    0x6F,    // 62 //
    0xC8,    // 63 //
    0xC9,    // 64 //
    0xCE,    // 65 //
    0x3B,    // 66 //
    0xAC,    // 67 //
    0x3B,    // 68 //
    0xE3,    // 69 //
    0x5C,    // 70 //
    0x7D,    // 71 //
    0xD1,    // 72 //
    0x3B,    // 73 //
    0xE3,    // 74 //
    0x62,    // 75 //
    0x75,    // 76 //
    0x63,    // 77 //
    0x5C,    // 78 //
    0x01,    // 79 //
    0x00,    // 80 //
    0xC8,    // 81 //
    0xC9,    // 82 //
    0xCE,    // 83 //
    0x3B,    // 84 //
    0xAC,    // 85 //
    0x3B,    // 86 //
    0xE3,    // 87 //
    0x83,    // 88 //
    0xB7,    // 89 //
    0xF1,    // 90 //
    0xF6,    // 91 //
    0xAE,    // 92 //
    0x0A,    // 93 //
    0xA2,    // 94 //
    0x92,    // 95 //
    0x63,    // 96 //
    0x01,    // 97 //
    0x00,    // 98 //
    0xE2,    // 99 //
    0x3B,    // 100 //
    0xB6,    // 101 //
    0x83,    // 102 //
    0x09,    // 103 //
    0x1E,    // 104 //
    0x0A,    // 105 //
    0x4E,    // 106 //
    0x5D,    // 107 //
    0x62,    // 108 //
    0x69,    // 109 //
    0x7C,    // 110 //
    0x81,    // 111 //
    0x62,    // 112 //
    0x58,    // 113 //
    0x92,    // 114 //
    0x63,    // 115 //
    0x5C,    // 116 //
    0x01,    // 117 //
    0x00,    // 118 //
    0x70,    // 119 //
    0x58,    // 120 //
    0x01,    // 121 //
    0x00,    // 122 //
    0x58,    // 123 //
    0x58,    // 124 //
    0x5A,    // 125 //
    0x01,    // 126 //
    0x00,    // 127 //
    0x60,    // 128 //
    0x6F,    // 129 //
    0xAC,    // 130 //
    0x3B,    // 131 //
    0xE3,    // 132 //
    0x70,    // 133 //
    0xC2,    // 134 //
    0xF2,    // 135 //
    0x3B,    // 136 //
    0xC5,    // 137 //
    0xF6,    // 138 //
    0xBA,    // 139 //
    0x61,    // 140 //
    0x80,    // 141 //
    0x69,    // 142 //
    0x58,    // 143 //
    0x75,    // 144 //
    0x64,    // 145 //
    0x84,    // 146 //
    0x01,    // 147 //
    0x00,    // 148 //
    0xC2,    // 149 //
    0xF2,    // 150 //
    0x3B,    // 151 //
    0xC5,    // 152 //
    0xF6,    // 153 //
    0xBA,    // 154 //
    0x63,    // 155 //
    0x7F,    // 156 //
    0x01,    // 157 //
    0x00,    // 158 //
    0xC2,    // 159 //
    0xF2,    // 160 //
    0x3B,    // 161 //
    0xC5,    // 162 //
    0xF6,    // 163 //
    0xBA,    // 164 //
    0x62,    // 165 //
    0x6B,    // 166 //
    0x58,    // 167 //
    0x01,    // 168 //
    0x00,    // 169 //
    0xC8,    // 170 //
    0xC9,    // 171 //
    0xCE,    // 172 //
    0x3B,    // 173 //
    0xAC,    // 174 //
    0x3B,    // 175 //
    0xE3,    // 176 //
    0x83,    // 177 //
    0x0A,    // 178 //
    0x66,    // 179 //
    0x59,    // 180 //
    0x01,    // 181 //
    0x00,    // 182 //
    0xC8,    // 183 //
    0xC9,    // 184 //
    0xCE,    // 185 //
    0x3B,    // 186 //
    0xAC,    // 187 //
    0x3B,    // 188 //
    0xE3,    // 189 //
    0x83,    // 190 //
    0x0A,    // 191 //
    0x66,    // 192 //
    0x82,    // 193 //
    0x6B,    // 194 //
    0x58,    // 195 //
    0x01,    // 196 //
    0x00,    // 197 //
    0x2A,    // 198 //
    0x2B,    // 199 //
    0x00,    // 200 //
    0x20,    // 201 //
    0x1D,    // 202 //
    0x30,    // 203 //
    0x1D,    // 204 //
    0x01,    // 205 //
    0x00,    // 206 //
    0xC2,    // 207 //
    0xF2,    // 208 //
    0x3B,    // 209 //
    0xC5,    // 210 //
    0xF6,    // 211 //
    0xBA,    // 212 //
    0x6C,    // 213 //
    0x0A,    // 214 //
    0x68,    // 215 //
    0x0A,    // 216 //
    0xBA,    // 217 //
    0x62,    // 218 //
    0x75,    // 219 //
    0x62,    // 220 //
    0x66,    // 221 //
    0x01,    // 222 //
    0x00,    // 223 //
    0xA7,    // 224 //
    0xAE,    // 225 //
    0xB4,    // 226 //
    0xB3,    // 227 //
    0xAA,    // 228 //
    0xCD,    // 229 //
    0x3B,    // 230 //
    0x01,    // 231 //
    0x00,    // 232 //
    0xC2,    // 233 //
    0xEE,    // 234 //
    0xA8,    // 235 //
    0xCF,    // 236 //
    0x85,    // 237 //
    0x58,    // 238 //
    0xA6,    // 239 //
    0x99,    // 240 //
    0x58,    // 241 //
    0x92,    // 242 //
    0x63,    // 243 //
    0x01,    // 244 //
    0x00,    // 245 //
    0xC2,    // 246 //
    0xEE,    // 247 //
    0xA8,    // 248 //
    0xCF,    // 249 //
    0x85,    // 250 //
    0x57,    // 251 //
    0x7E,    // 252 //
    0x75,    // 253 //
    0x64,    // 254 //
    0x84,    // 255 //
    0x01,    // 256 //
    0x00,    // 257 //
    0xC8,    // 258 //
    0xC9,    // 259 //
    0xCE,    // 260 //
    0x3B,    // 261 //
    0xAC,    // 262 //
    0x3B,    // 263 //
    0xE3,    // 264 //
    0x85,    // 265 //
    0xB4,    // 266 //
    0xF6,    // 267 //
    0xBA,    // 268 //
    0x61,    // 269 //
    0x80,    // 270 //
    0x69,    // 271 //
    0x58,    // 272 //
    0x75,    // 273 //
    0x64,    // 274 //
    0x84,    // 275 //
    0x01,    // 276 //
    0x00,    // 277 //
    0xB4,    // 278 //
    0x3B,    // 279 //
    0xE6,    // 280 //
    0x6C,    // 281 //
    0x0A,    // 282 //
    0x68,    // 283 //
    0x0A,    // 284 //
    0xBA,    // 285 //
    0x62,    // 286 //
    0x75,    // 287 //
    0x62,    // 288 //
    0x66,    // 289 //
    0x01,    // 290 //
    0x00,    // 291 //
    0xD1,    // 292 //
    0x3B,    // 293 //
    0xE3,    // 294 //
    0x6C,    // 295 //
    0x0A,    // 296 //
    0x68,    // 297 //
    0x0A,    // 298 //
    0xBA,    // 299 //
    0x62,    // 300 //
    0x75,    // 301 //
    0x62,    // 302 //
    0x66,    // 303 //
    0x01,    // 304 //
    0x00,    // 305 //
    0x28,    // 306 //
    0x41,    // 307 //
    0x4B,    // 308 //
    0x4A,    // 309 //
    0x38,    // 310 //
    0x0C,    // 311 //
    0x0C,    // 312 //
    0x38,    // 313 //
    0x21,    // 314 //
    0x48,    // 315 //
    0x56,    // 316 //
    0x3D,    // 317 //
    0x38,    // 318 //
    0x0C,    // 319 //
    0x0C,    // 320 //
    0x38,    // 321 //
    0xE4,    // 322 //
    0xA8,    // 323 //
    0xAB,    // 324 //
    0x0E,    // 325 //
    0x6F,    // 326 //
    0xE2,    // 327 //
    0x3B,    // 328 //
    0xB6,    // 329 //
    0x01,    // 330 //
    0x00     // 331 //
};

// offsets of the texts in card_mes_data
USHORT card_mes_ofs[27] =
{
    0x0000,    // 0 //
    0x0005,    // 1 //
    0x000A,    // 2 //
    0x0014,    // 3 //
    0x001E,    // 4 //
    0x0026,    // 5 //
    0x003B,    // 6 //
    0x0051,    // 7 //
    0x0063,    // 8 //
    0x0077,    // 9 //
    0x007B,    // 10 //
    0x0080,    // 11 //
    0x0095,    // 12 //
    0x009F,    // 13 //
    0x00AA,    // 14 //
    0x00B7,    // 15 //
    0x00C6,    // 16 //
    0x00CF,    // 17 //
    0x00E0,    // 18 //
    0x00E9,    // 19 //
    0x00F6,    // 20 //
    0x0102,    // 21 //
    0x0116,    // 22 //
    0x0124,    // 23 //
    0x0132,    // 24 //
    0x013A,    // 25 //
    0x0142     // 26 //
};

// memory card work area
MWORK* pMwork = MCARD_WORK;

// screen x of each error message, by error number: 0 the format step failed; 1 card access error;
// 2 the card is full; 3 no saved data; 4 no memory card is set; 5 saving failed; 6 loading failed
USHORT Card_err_x[7] =
{
    0x0045,    // 0 //
    0x006F,    // 1 //
    0x0053,    // 2 //
    0x005A,    // 3 //
    0x0022,    // 4 //
    0x005A,    // 5 //
    0x005A     // 6 //
};

// save area names (Shift-JIS), appended to the file title; each ends with the bracket that closes
// the one the title opens. The English after each index is the area name
UCHAR Save_area[7][19] =
{
    { 0x8A, 0xD9, 0x81, 0x40, 0x8F, 0xAC, 0x95, 0x94, 0x89, 0xAE, 0x81, 0x40, 0x82, 0x50, 0x82, 0x65, 0x81, 0x76, 0x00 },    // 0 // Mansion, small room, 1F
    { 0x8A, 0xD9, 0x81, 0x40, 0x83, 0x7A, 0x81, 0x5B, 0x83, 0x8B, 0x81, 0x40, 0x82, 0x50, 0x82, 0x65, 0x81, 0x76, 0x00 },    // 1 // Mansion, hall, 1F
    { 0x92, 0x86, 0x92, 0xEB, 0x81, 0x40, 0x95, 0x94, 0x89, 0xAE, 0x81, 0x40, 0x82, 0x61, 0x82, 0x50, 0x81, 0x76, 0x00 },    // 2 // Courtyard, room, B1
    { 0x81, 0x40, 0x8A, 0xF1, 0x8F, 0x68, 0x8E, 0xC9, 0x81, 0x40, 0x81, 0x40, 0x82, 0x50, 0x82, 0x65, 0x81, 0x76, 0x00 },    // 3 // Dormitory, 1F
    { 0x81, 0x40, 0x8C, 0xA4, 0x8B, 0x86, 0x8F, 0x8A, 0x81, 0x40, 0x81, 0x40, 0x82, 0x61, 0x82, 0x52, 0x81, 0x76, 0x00 },    // 4 // Laboratory, B3
    { 0x8A, 0xD9, 0x81, 0x40, 0x81, 0x40, 0x95, 0xA8, 0x92, 0x75, 0x81, 0x40, 0x82, 0x50, 0x82, 0x65, 0x81, 0x76, 0x00 },    // 5 // Mansion, storeroom, 1F
    { 0x92, 0x86, 0x92, 0xEB, 0x81, 0x40, 0x92, 0xCA, 0x98, 0x48, 0x81, 0x40, 0x82, 0x61, 0x82, 0x50, 0x81, 0x76, 0x00 }     // 6 // Courtyard, passage, B1
};

// Card_rename: the old path, "bu00:" + file name
CHAR Card_old_name[28] = "bu00:";

// Card_rename: the new path
CHAR Card_new_name[28] = "bu00:";

static ULONG Ev0;           // SwCARD event: end of i/o
static ULONG Ev1;           // SwCARD event: time out
static ULONG Ev2;           // SwCARD event: new device
static ULONG Ev3;           // SwCARD event: error
static ULONG Ev10;          // HwCARD event: end of i/o
static ULONG Ev11;          // HwCARD event: time out
static ULONG Ev13;          // HwCARD event: error
static ULONG Card_unused;   // unused

INT Card_access(INT Mode, UCHAR* pSave, INT Param2, UCHAR Param3)
{
    UCHAR Rno;                      // step of the screen
    UCHAR blink_cnt;                // frame counter of the blinking cursor
    UCHAR cursor;                   // selected entry
    UCHAR cursor_max;               // last entry of the current menu
    UCHAR rpt_cnt;                  // frames left before the cursor buttons are read again
    UCHAR cursor_prev;              // cursor of the last frame
    UCHAR err_code;                 // number of the error message to show
    UCHAR sel_cursor;               // save slot kept while a message or question is shown
    UCHAR r;                        // Card_check result before formatting
    ULONG slot;                     // save slot being written
    ULONG Wslot;                    // bit per slot whose status is odd (Wslot_check)
    MWORK* pMc;                     // the card screen's work
    CFILE_INFO File_info;           // directory listing; its names also hold the name of a new save
    UCHAR Mess[72];                 // title of the save file
    LONG Total_size;                // sum of the sizes of the files that step 5's search lists
    UCHAR* pBuf;                    // unused

    pMc = pMwork;
    Rno = 0;
    blink_cnt = 0;
    Cardaccess_init(Param3);
    pMc->pSave = pSave;
    cursor = 0;

    while (1)
    {
        // the cursor buttons are read on a new press, then 20 frames later and every 6 frames
        // after that
        if (G.Padd1_trg & (PAD_SELECT | PAD_UP | PAD_DOWN))
        {
            rpt_cnt = 0x13;
        }
        else
        {
            if (rpt_cnt != 0)
            {
                goto rpt_dec;
            }
            rpt_cnt = 5;
        }
        // Select moves down like Down. The cursor wraps in the slot choices (steps 2 and 6) and
        // on the frame Select is pressed; otherwise it stops at the ends
        if (Rno == 6 || Rno == 2 || (G.Padd_trg & PAD_SELECT))
        {
            if (G.Padd1 & PAD_UP)
            {
                blink_cnt = 0;
                cursor--;
            }
            if (G.Padd1 & (PAD_SELECT | PAD_DOWN))
            {
                blink_cnt = 0;
                cursor++;
            }
            if ((SCHAR)cursor < 0)
            {
                cursor = cursor_max;
            }
            if (cursor > cursor_max)
            {
                cursor = 0;
            }
        }
        else
        {
            if ((G.Padd1 & PAD_UP) && cursor != 0)
            {
                blink_cnt = 0;
                cursor--;
            }
            if ((G.Padd1 & (PAD_SELECT | PAD_DOWN)) && cursor < cursor_max)
            {
                blink_cnt = 0;
                cursor++;
            }
        }
        if (cursor_max != 0 && cursor_max < cursor)
        {
            cursor = cursor_max;
        }
        pMc->Cdisp = 0;
        goto pad_done;
rpt_dec:
        rpt_cnt--;
pad_done:
        // the cursor shows for 16 frames and hides for 16, starting over when it moves
        if (cursor != cursor_prev)
        {
            blink_cnt = 0;
        }
        blink_cnt = (blink_cnt + 1) & 0x1F;
        pMc->Cdisp = blink_cnt >> 4;
        cursor_prev = cursor;

        switch (Rno)
        {
        case 0:
            // check both card slots. A slot with an odd status is unusable: with one such slot
            // take the other, with two show error 4, with none let the player choose
            Wslot = Wslot_check();
            if (Wslot == 1 || Wslot == 2)
            {
                pMc->Port = Wslot & 1;
                Rno = 4;
                break;
            }
            if (Wslot == 3)
            {
                pMc->Port = 0;
                Rno = 3;
                err_code = 4;
                break;
            }
            Rno = 2;
            break;

        case 1:
            // after a message: check the slots again (entry 0) or leave
            cursor_max = 1;
            if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_START))
            {
                if (cursor == 1)
                {
                    goto cancel;
                }
                Rno = 0;
                cursor = 0;
            }
            else if (G.Key_trg & KEY_CANCEL)
            {
                goto cancel;
            }
            break;

        case 2:
            // choose a card slot (entries 0 and 1) or leave
            cursor_max = 2;
            if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_START))
            {
                if (cursor == 2)
                {
                    goto cancel;
                }
                Rno = 4;
                pMc->Port = cursor;
            }
            else if (G.Key_trg & KEY_CANCEL)
            {
                goto cancel;
            }
            break;

        case 3:
            // show error message err_code until a button, then go to step 1
            cursor_max = 0;
            cursor = 0;
            if ((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) || (G.Padd_trg & PAD_START))
            {
                Rno = 1;
            }
            break;

        case 4:
            // get the waiting message on screen before step 5 reads the card
            Mess_print(0x37, 0xC0, MESS_STR(7), 0);
            Rno = 5;
            Task_sleep(1);
            break;

        case 5:
            // read the chosen card: the save slots, and for Total_size the sizes of the files
            // that an empty pattern lists
            cursor_max = 5;
            Card_check(pMc->Port);
            err_code = Card_format_check(pMc->Port);
            if (err_code == 0)
            {
                err_code = Check_card(pMc->F_num, pSave);
                Card_search(pMc->Port, &File_info, "");
                Total_size = File_info.total_size;
            }
            // err_code here is a card event: 0 end of i/o, 1 time out, 2 new card, 3 error
            switch (err_code)
            {
            case 1:
                Rno = 3;
                err_code = 4;
                break;
            case 0:
                // when saving, not when loading, a card with no save of this game gets error 3,
                // the message for no saved data
                if (Mode == 0 && pMc->File_info.num == 0)
                {
                    Rno = 3;
                    err_code = 3;
                    break;
                }
                cursor = 0;
                Rno = 6;
                break;
            case 2:
                cursor = 0;
                Rno = 10;
                break;
            case 3:
                Rno = 3;
                err_code = 1;
                break;
            }
            break;

        case 6:
            // choose a save slot (entries 0-4) or leave; cancel goes back to step 0
            cursor_max = 5;
            if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_START))
            {
                if (cursor == 5)
                {
                    goto cancel;
                }
                if (Mode == 0)
                {
                    Card_search(pMc->Port, &File_info, "BISLPS-00222*");
                    if (File_info.num == 0)
                    {
                        VSync(0);
                        err_code = Card_check(pMc->Port);
                        if (err_code != 0)
                        {
                            Rno = 3;
                            err_code = 4;
                            break;
                        }
                    }
                }
                Rno = 7;
            }
            else if (G.Key_trg & KEY_CANCEL)
            {
                cursor = 0;
                Rno = 0;
            }
            break;

        case 7:
            // act on the chosen slot
            if (Mode == 0)
            {
                // the new file's name: the game's prefix and the slot digit
                strcpy(File_info.title[cursor], "BISLPS-002220");
                File_info.title[cursor][12] += cursor;
                if (pMc->F_num[cursor] < 5)
                {
                    sel_cursor = cursor;
                    cursor = 0;
                    Rno = 13;
                }
                // 0x1E000 is 15 blocks of 8 KB: with that much in use there is no room
                else if (Total_size != 0x1E000)
                {
                    Rno = 8;
                }
                else
                {
                    err_code = 2;
                    Rno = 12;
                    sel_cursor = cursor;
                }
            }
            else
            {
                if (pMc->F_num[cursor] != 5)
                {
                    Rno = 9;
                }
                else
                {
                    err_code = 3;
                    Rno = 12;
                    sel_cursor = cursor;
                }
            }
            break;

        case 8:
            // save
            Save_push();
            slot = cursor;
            // update the slot's entry in the buffer; this copies all of the game state after the
            // card header, far more than the entry's 0x80 bytes
            Memcpy(pSave + (slot * 0x80 + 0x1430), &G.SaveData.Max_item_num, 0x1230);
            Card_mess_make(Mess, (UCHAR*)&G.SaveData);
            if ((UCHAR)Card_write((_CARD*)&G.SaveData, pMc->Port, (CHAR*)File_info.title[slot], (CHAR*)Mess, 0x800) == 0)
            {
                goto saved;
            }
            Rno = 3;
            err_code = 5;
            break;

        case 9:
            // load: 0x800 bytes are read, but the whole 0x1430-byte block is copied back
            if ((UCHAR)Card_read(pSave, (CHAR*)pMc->File_info.title[pMc->F_num[cursor]], 0x800, 0) != 0)
            {
                err_code = 6;
                Rno = 12;
                sel_cursor = cursor;
                break;
            }
            Memcpy((UCHAR*)&G.SaveData, pSave, 0x1430);
            goto done;

        case 10:
            // format question: format (entry 0), or go to step 1; cancel goes to step 0
            cursor_max = 1;
            if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_START))
            {
                if (cursor == 0)
                {
                    Rno = 11;
                }
                else
                {
                    cursor = 0;
                    Rno = 1;
                }
            }
            else if (G.Key_trg & KEY_CANCEL)
            {
                Rno = 0;
                cursor = 0;
            }
            break;

        case 11:
            // format the card if loading its directory reports a new card, then read it again
            r = Card_check(pMc->Port);
            if (r == 0)
            {
                err_code = Card_format_check(pMc->Port);
                if (err_code == 2 && Card_format(pMc->Port) == 0)
                {
                    Rno = 4;
                    break;
                }
                err_code = 0;
                Rno = 3;
            }
            else
            {
                // error 4 for a time out, 0 otherwise
                err_code = (r == 1) << 2;
                cursor = 0;
                Rno = 3;
            }
            break;

        case 12:
            // show error message err_code under the save slots until a button, then back to them
            cursor_max = 0;
            cursor = 0;
            if ((G.Key_trg & (KEY_CONFIRM | KEY_CANCEL)) || (G.Padd_trg & PAD_START))
            {
                cursor = sel_cursor;
                cursor_max = cursor;
                Rno = 6;
            }
            Mess_print(Card_err_x[err_code], 0xC4, MESS_STR(17 + err_code), 0x10);
            break;

        case 13:
            // overwrite question: entry 0 saves (step 8); entry 1 or cancel goes back
            cursor_max = 1;
            if ((G.Key_trg & KEY_CONFIRM) || (G.Padd_trg & PAD_START))
            {
                if (cursor == 1)
                {
                    cursor = sel_cursor;
                    cursor_max = cursor;
                    Rno = 6;
                }
                else
                {
                    cursor = sel_cursor;
                    cursor_max = cursor;
                    Rno = 8;
                }
            }
            else if (G.Key_trg & KEY_CANCEL)
            {
                cursor = sel_cursor;
                cursor_max = cursor;
                Rno = 6;
            }
            break;
        }

        Card_mess_disp(Rno, Mode, cursor, err_code);
        Task_sleep(1);
    }

cancel:
    Cardaccess_exit(Mode, Param3);
    return 1;

saved:
    pMc->F_num[slot] = 0;
    G.SaveData.Save_cnt++;
done:
    Cardaccess_exit(Mode, Param3);
    return 0;
}

VOID Cardaccess_init(VOID)
{
    Memclr(pMwork, 0x66);           // in words: the whole MWORK
    Main.Vloop = 0;
    Bg_image_set(0x140, 0xF0, 1);
    Cd_read(TITLEU_TIM, (ULONG*)TIMFile, "MEMORY CARD BG");
    Fade_set(0x200, -0x1800, 7, 0);
    Fade_adjust(0, 0, 0xFFFFFF, 0);
    while (!Fade_status(0))
    {
        Task_sleep(1);
    }
    Task_sleep(2);
}

VOID Cardaccess_exit(INT Mode)
{
    Fade_set(0x200, 0x1800, 7, 0);
    Fade_adjust(0, 0, 0, 0);
    while (!Fade_status(0))
    {
        Task_sleep(1);
    }
    Fade_set(0x200, 0, 7, 0);
    Fade_adjust(0, 0x7FFF, 0xFFFFFF, 0);
    Task_sleep(1);
    Main.Vloop = 2;
    if (Mode == 0)
    {
        Main.Bg_chg_flg = 2;
        Bg_image_set(0x140, 0xF0, 0);
    }
}

VOID Card_mess_disp(ULONG Rno, INT Mode, ULONG Cursor, ULONG Err_code)
{
    UCHAR Mess[0x30];               // text of one save slot's line
    ULONG i;                        // save slot
    UCHAR* pInfo;                   // head of that slot's save in the save buffer
    MWORK* p;                       // the card screen's work

    p = pMwork;
    // steps 0, 4, 5 and 11 draw nothing here. Menu rows are 24 dots apart, save slot rows 20 and
    // the overwrite question's answers 18
    switch (Rno)
    {
    case 0:
        break;

    case 2:
        // card slot choice
        if (Mode == 0)
        {
            Mess_print(0x1B, 0x40, MESS_STR(5), 0);
            Mess_print(0x68, 0x90, MESS_STR(0), 0);
        }
        else
        {
            Mess_print(0x14, 0x40, MESS_STR(6), 0);
            Mess_print(0x68, 0x90, MESS_STR(1), 0);
        }
        Mess_print(0x68, 0x60, MESS_STR(2), 0);
        Mess_print(0x68, 0x78, MESS_STR(3), 0);
        Mess_print(0x68, 0x90, MESS_STR(4), 0);
        Cursor_disp(0x58, Cursor * 0x18 + 0x60);
        break;

    case 13:
        // the overwrite question, over the save slots
        Mess_print(0x30, 0xB2, MESS_STR(8), 0x10);
        Mess_print(0x8B, 0xC4, MESS_STR(9), 0);
        Mess_print(0x8B, 0xD6, MESS_STR(10), 0);
        Cursor_disp(0x7B, Cursor * 0x12 + 0xC4);
        // fall through
    case 6:
    case 7:
    case 8:
    case 9:
    case 12:
        for (i = 0; i < 5; i++)
        {
            if (p->F_num[i] < 5)
            {
                // the slot's saved game state: [1] is Save_cnt and [2] Pl_id
                pInfo = p->pSave + (i * 0x80 + 0x1430);
                if (pInfo[2] & 3)
                {
                    Memcpy(Mess, MESS_STR(25), 9);
                }
                else
                {
                    Memcpy(Mess, MESS_STR(24), 9);
                }
                Memcpy(Mess + 8, MESS_STR(26 + (UCHAR)Save_area_no(pInfo)), 0x10);
                // add the save count to the two '0' characters
                Mess[5] += pInfo[1] / 10;
                Mess[6] += pInfo[1] % 10;
            }
            else
            {
                Memcpy(Mess, MESS_STR(16), 0x12);
            }
            Mess_print(0x29, 0x38 + i * 0x14, Mess, 0);
        }
        // the leave entry below the slots: text 4, with text 0 or 1 in its three leading blanks
        Mess_print(0x29, 0x9C, MESS_STR(4), 0);
        if (Mode == 0)
        {
            Mess_print(0x29, 0x9C, MESS_STR(0), 0);
        }
        else
        {
            Mess_print(0x29, 0x9C, MESS_STR(1), 0);
        }
        if (p->Port == 0)
        {
            Mess_print(0x68, 0x18, MESS_STR(2), 0);
        }
        else
        {
            Mess_print(0x68, 0x18, MESS_STR(3), 0);
        }
        if (Rno != 12 && Rno != 13)
        {
            Cursor_disp(0x19, Cursor * 0x14 + 0x38);
        }
        break;

    case 10:
        if (p->Port == 0)
        {
            Mess_print(0x68, 0x18, MESS_STR(2), 0);
        }
        else
        {
            Mess_print(0x68, 0x18, MESS_STR(3), 0);
        }
        Mess_print(0x1B, 0x40, MESS_STR(11), 0x10);
        Mess_print(0x61, 0x60, MESS_STR(12), 0);
        Mess_print(0x61, 0x78, MESS_STR(13), 0);
        Cursor_disp(0x51, Cursor * 0x18 + 0x60);
        break;

    case 1:
        Mess_print(0x4C, 0x60, MESS_STR(14), 0);
        Mess_print(0x4C, 0x78, MESS_STR(15), 0);
        Cursor_disp(0x3C, Cursor * 0x18 + 0x60);
        break;

    case 3:
        if (pMwork->Port == 0)
        {
            Mess_print(0x68, 0x18, MESS_STR(2), 0);
        }
        else
        {
            Mess_print(0x68, 0x18, MESS_STR(3), 0);
        }
        Mess_print(Card_err_x[Err_code], 0x60, MESS_STR(17 + Err_code), 0x10);
        break;
    }
}

VOID Cursor_disp(ULONG X, ULONG Y)
{
    if (pMwork->Cdisp == 0)
    {
        Print8((Y << 16) | X, 0x80, "&", 0);
    }
}

VOID Search_f_num(UCHAR* F_num)
{
    ULONG i;                        // save slot, then file index
    INT n;                          // save slot given by the digit in the file name

    for (i = 0; i < 5; i++)
    {
        F_num[i] = 5;
    }
    for (i = 0; i < 5; i++)
    {
        if (pMwork->File_info.num <= i)
        {
            return;
        }
        n = pMwork->File_info.title[i][12] - 0x30;
        F_num[n] = i;
    }
}

LONG Check_card(UCHAR* F_num, UCHAR* pSave)
{
    MWORK* p;                       // the card screen's work
    ULONG i;                        // save slot
    ULONG Status;                   // Card_check result after a failure
    ULONG n;                        // file index of the slot

    p = pMwork;
    Card_search(p->Port, &p->File_info, "BISLPS-00222*");
    Search_f_num(F_num);

    if (p->File_info.num != 0)
    {
        for (i = 0; i < 5; i++)
        {
            n = F_num[i];
            if (n != 5)
            {
                if (Card_read(pSave + 0x200, p->File_info.title[n], 0x80, 0x200) != 0)
                {
                    goto Failed;
                }
                Memcpy(pSave + 0x1430 + i * 0x80, pSave + 0x200, 0x80);
            }
        }
        return 0;
    }

Failed:
    Status = Card_check(p->Port);
    if (Status != 0)
    {
        if (Status == 3)
        {
            return 3;
        }
        return Card_format_check(p->Port);
    }
    return 0;
}

ULONG Wslot_check(VOID)
{
    UCHAR Slot0;                    // bit 0 of slot 0's status
    ULONG Slot1;                    // status of slot 1

    printf("Wslot_check:\n");
    Mess_print(0x37, 0xC0, MESS_STR(7), 0);
    Task_sleep(2);
    Slot0 = Card_check(0) & 1;
    Slot1 = Card_check(1);
    return Slot0 | ((Slot1 & 1) << 1);
}

LONG Save_area_no()
{
    return 0;
}

VOID Card_mess_make(UCHAR* Mess, VOID* pSave)
{
    // 0x2A bytes of full-width characters: "BIO HAZARD", an opening bracket, "Elza" or "Leon" and
    // "00" between slashes
    if (G.SaveData.Pl_id & 1)
    {
        Memcpy(Mess, "\x82\x61\x82\x68\x82\x6e\x81\x40\x82\x67\x82\x60\x82\x79\x82\x60\x82\x71\x82\x63\x81\x40\x81\x75\x82\x64\x82\x8c\x82\x9a\x82\x81\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x2A);
    }
    else
    {
        Memcpy(Mess, "\x82\x61\x82\x68\x82\x6e\x81\x40\x82\x67\x82\x60\x82\x79\x82\x60\x82\x71\x82\x63\x81\x40\x81\x75\x82\x6b\x82\x85\x82\x8f\x82\x8e\x81\x40\x81\x5e\x82\x4f\x82\x4f\x81\x5e", 0x2A);
    }
    // add the save count to the second byte of each of the two full-width zeros
    Mess[0x25] += G.SaveData.Save_cnt / 10;
    Mess[0x27] += G.SaveData.Save_cnt % 10;
    Memcpy(Mess + 0x2A, Save_area[(UCHAR)Save_area_no(pSave)], 0x13);
}

VOID Save_push(VOID)
{
    G.SaveData.Pl_id = G.Player.Id;
    G.SaveData.Pl_pos_x = G.Player.Pos_x;
    G.SaveData.Pl_pos_y = G.Player.Pos_y;
    G.SaveData.Pl_pos_z = G.Player.Pos_z;
}

VOID Card_event_set(VOID)
{
    EnterCriticalSection();
    // classes: 0xF4000001 software card, 0xF0000011 hardware card. Events: 4 end of i/o, 0x100
    // time out, 0x2000 new card, 0x8000 error. Mode 0x2000: no interrupt, polled with TestEvent
    Ev0 = OpenEvent(0xF4000001, 4, 0x2000, 0);
    Ev1 = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    Ev2 = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    Ev3 = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    Ev10 = OpenEvent(0xF0000011, 4, 0x2000, 0);
    Ev11 = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    Ev13 = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    ExitCriticalSection();
    EnableEvent(Ev0);
    EnableEvent(Ev1);
    EnableEvent(Ev2);
    EnableEvent(Ev3);
    EnableEvent(Ev10);
    EnableEvent(Ev11);
    EnableEvent(Ev13);
}

VOID Clear_event(VOID)
{
    // testing an event that has occurred resets it
    TestEvent(Ev0);
    TestEvent(Ev1);
    TestEvent(Ev2);
    TestEvent(Ev3);
}

VOID Clear_event2(VOID)
{
    TestEvent(Ev10);
    TestEvent(Ev11);
    TestEvent(Ev13);
}

ULONG Card_write(_CARD* Head, UCHAR Port, CHAR* Name, CHAR* Title, ULONG Cap)
{
    UCHAR Verify[512];              // the first sector, read back
    CHAR Fname[20] = "bu00:";       // "bu00:" path of the file
    INT Fd;                         // file descriptor
    INT Try;                        // retries left for one open or write
    ULONG Attempt;                  // write attempts made
    LONG Got;                       // bytes read back
    ULONG Blocks;                   // card blocks the file takes

    Blocks = Cap >> 13;
    Blocks += (Cap & 0x1FFF) != 0;
    Head->blockEntry = Blocks;
    Fname[2] += Port;               // "bu00:" or "bu10:"
    strcpy(Fname + 5, Name);
    strcpy(Head->title, Title);

    // create the file (0x200), with its number of blocks in the high halfword. The result is not
    // tested: opening for writing below shows whether the file is there
    Fd = open(Fname, (Head->blockEntry << 16) | 0x200);
    close(Fd);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        Try = 30;
        while ((Fd = open(Fname, 2)) == -1)     // 2: write; below, 1: read
        {
            VSync(2);
            if (--Try == 0)
            {
                return 1;
            }
        }
        Try = 30;
        while (write(Fd, Head, Cap) != Cap)
        {
            VSync(2);
            if (--Try == 0)
            {
                return 2;
            }
        }
        close(Fd);

        Fd = open(Fname, 1);
        if (Fd == -1)
        {
            return 2;
        }
        Got = read(Fd, Verify, 0x200);
        close(Fd);

        if (Got == 0x200)
        {
            return 0;
        }
    }
    return 2;
}

ULONG Card_read(VOID* Head, CHAR* Name, ULONG Cap, LONG Offset)
{
    CHAR Fname[20] = "bu00:";       // "bu00:" path of the file
    INT Fd;                         // file descriptor
    ULONG Attempt;                  // read attempts made

    Fname[2] += pMwork->Port;
    strcpy(Fname + 5, Name);

    for (Attempt = 0; Attempt < 3; Attempt++)
    {
        Fd = open(Fname, 1);
        if (Fd != -1 && lseek(Fd, Offset, 0) != -1 && read(Fd, Head, Cap) == Cap)
        {
            close(Fd);
            return 0;
        }
    }
    return 2;
}

VOID Card_search(ULONG Port, CFILE_INFO* Buff, CHAR* Pattern)
{
    struct DIRENTRY Dir;            // directory entry being listed
    CHAR Fname[32] = "bu00:";       // "bu00:" path with the pattern
    ULONG i;                        // file name slot

    strcpy(Fname + 5, Pattern);
    Fname[2] += Port;

    Buff->num = 0;
    Buff->total_size = 0;
    if (firstfile(Fname, &Dir) == &Dir)
    {
        do
        {
            strcpy(Buff->title[Buff->num], Dir.name);
            Buff->size[Buff->num] = Dir.size;
            Buff->total_size += Dir.size;
            Buff->num++;
        } while (nextfile(&Dir) == &Dir);
    }
    else
    {
        printf("--------- Port:%d path:%s\n", Port, Fname);
    }

    // end each name after 20 characters and empty the unused entries
    for (i = 0; i < 15; i++)
    {
        if (i < Buff->num)
        {
            Buff->title[i][20] = 0;
        }
        else
        {
            Buff->title[i][0] = 0;
        }
    }
}

ULONG Card_check(LONG Port)
{
    LONG Tries;                     // polls left
    ULONG Status;                   // status of this poll
    ULONG Last;                     // status of the poll before

    Tries = 16;
    Last = 0xFF;
    Clear_event();
    do
    {
        // the card functions take a channel number, the port in bits 4-7
        if (_card_info(Port << 4) != 0)
        {
            Status = Get_card_event();
            if ((Status & 1) == 0 && Status == Last)
            {
                break;
            }
            Last = Status;
            printf("status:%d\n", Status);
        }
    } while (--Tries != 0);

    if (Status == 2)
    {
        Card_clear(Port);
        Status = 0;
    }
    printf("Card check exit <%d>:\n", Status);
    return Status;
}

LONG Card_format_check(LONG Port)
{
    LONG Tries;                     // attempts left
    LONG Event;                     // result of the last card event

    Tries = 3;
    Clear_event();
    do
    {
        if (_card_load(Port << 4) != 0)
        {
            Event = Get_card_event();
            if (Event == 0)
            {
                return 0;
            }
        }
    } while (--Tries != 0);
    return Event;
}

ULONG Card_format(LONG Port)
{
    CHAR Key[6] = "bu00:";          // "bu00:" device name

    Key[2] += Port;
    return format(Key) ^ 1;         // format returns 1 on success
}

ULONG Get_card_event(VOID)
{
    LONG Tries;                     // polls left before the time out

    Tries = 249999;
    do
    {
        if (TestEvent(Ev0) != 0)
        {
            return 0;
        }
        if (TestEvent(Ev1) != 0)
        {
            return 1;
        }
        if (TestEvent(Ev2) != 0)
        {
            return 2;
        }
        if (TestEvent(Ev3) != 0)
        {
            return 3;
        }
    } while (--Tries != 0);
    printf("Event loop time out\n");
    return 3;
}

ULONG Get_card_event2(VOID)
{
    LONG Tries;                     // polls left before the time out

    for (Tries = 249999; Tries != 0; Tries--)
    {
        if (TestEvent(Ev10) != 0)
        {
            return 0;
        }
        if (TestEvent(Ev11) != 0)
        {
            return 1;
        }
        if (TestEvent(Ev13) != 0)
        {
            return 2;
        }
    }
    printf("Event2 loop time out\n");
    return 3;
}

LONG Card_clear(LONG Port)
{
    LONG Tries;                     // attempts left
    LONG Event;                     // result of the last card event

    Tries = 10;
    Event = 2;
    Clear_event2();
    do
    {
        if (_card_clear(Port << 4) != 0)
        {
            Event = Get_card_event2();
            if (Event == 0)
            {
                break;
            }
        }
    } while (--Tries != 0);
    printf("Card Clear Exit <%d>:\n", Event);
    return Event;
}

VOID Card_rename(LONG Port, CHAR* Old_name, CHAR* New_name)
{
    Card_old_name[2] = Card_old_name[2] + '0' + Port;
    Card_new_name[2] = Card_new_name[2] + '0' + Port;
    strcpy(Card_old_name + 5, Old_name);
    strcpy(Card_new_name + 5, New_name);
    rename(Card_old_name, Card_new_name);
}
