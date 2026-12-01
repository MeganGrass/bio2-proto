/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MOVIE.H
 */

#ifndef MOVIE_H
#define MOVIE_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBCD.H>

// frame state, part of the movie work block
struct tagMOVIE_FRAME
{
    ULONG No;                   // frame number being shown
    ULONG Old_no;               // frame number before it; a lower No ends the movie
    ULONG Width;                // width of the frame
    ULONG Pic_h;                // height of the frame
};

// start of the movie work block; the structures that pVm_frm, pVm_disp, pMovie_bgdat,
// pMovie_disp_wk, pMovie_Loc and pAtv point to follow it
struct tagMOVIE_WORK
{
    ULONG* Rl_buff[2];          // buffers for DecDCTvlc's output, the MDEC's input
    ULONG* pImage_buff;         // MDEC output strip
    ULONG End_frame;            // frame number the movie ends at
    ULONG Cbuf_id;              // Rl_buff[] entry holding the newest decoded frame
    // header of the frame read last. frameCount is used as the frame number; width and height
    // are rounded to the nearest multiple of 16 after it is read
    StHEADER Head;
    ULONG Movie_volume;         // CD volume of the movie
    ULONG Stereo_flg;           // nonzero: each CD channel to its own side; 0: both mixed into both sides
    ULONG Disp_reset_flg;       // nonzero: Close_movie clears VRAM and sets a 320 wide, 16-bit display
    LONG Start_sector;          // movie's first sector; Movie_restart stores the restart position
};

// display state, part of the movie work block
struct tagMOVIE_ENV
{
    DISPENV Disp;               // display environment of the movie
    DRAWENV Draw;               // drawing environment of the movie
    RECT Rect;                  // VRAM area the overlay picture is drawn into
    USHORT Rgb24;               // 1: 24-bit display, 0: 16-bit
    USHORT Width;               // display width
};

// per movie (Movie_tbl)
struct tagMOVIE_TBL
{
    ULONG Filecode;             // CD file number
    USHORT N_frame;             // frame number the movie ends at
    USHORT Bg_no;               // overlay picture set, 0xFF = none
    USHORT unk08;               // unknown
    USHORT Disp_w;              // display width
};

// overlay picture record
struct tagMOVIE_PIC
{
    USHORT Frame;               // first movie frame
    USHORT unk02;               // unknown
    USHORT Len;                 // frames shown
    USHORT unk06;               // unknown
    USHORT Page;                // start of the pixels in the loaded data, in 18-line blocks
    USHORT H;                   // height in 18-line units
    USHORT X;                   // VRAM x of the picture, in halfwords
    USHORT Y;                   // position on the screen, y
};

// overlay picture state, part of the movie work block
struct tagMOVIE_BG
{
    MOVIE_PIC* pTbl;            // picture records of the set
    USHORT Start;               // first movie frame of the current picture
    USHORT End;                 // frame after its last
    USHORT X;                   // its position, x
    USHORT Y;                   // its position, y
    LONG H;                     // its height in lines
    UCHAR* pData;               // pixels of the current picture
    UCHAR* pData_top;           // pixels of the set's first picture
    UCHAR* pSave;               // buffer the VRAM area under the picture is read into
    USHORT Done;                // nonzero: no more pictures
};

// per overlay picture set (Movie_bg_tbl)
struct tagMOVIE_BG_TBL
{
    MOVIE_PIC* pTbl;            // picture records, ended by -1
    ULONG File_no;              // CD file number of the pixels
};

// decoded-strip transfer state, part of the movie work block
struct tagMOVIE_STRIP
{
    RECT Rect;                  // VRAM destination of the strip
    LONG Size;                  // DecDCTout size of a strip, in 32-bit words
    ULONG Count;                // strips of the frame decoded so far
    ULONG Loop;                 // strips per frame
    ULONG Busy;                 // nonzero: more strips of the frame are to come; not read
};

// globals
extern MOVIE_TBL Movie_tbl[];            // the movies, by movie id
extern MOVIE_BG_TBL Movie_bg_tbl[];      // overlay picture sets
extern ULONG Movie_cd_cur_sec;           // sector number of the movie, then of the position read back
extern volatile INT StCdIntrFlag;        // LIBCD's flag: a stream interrupt is pending
extern CdlFILTER Channel;                // XA filter of the movie
extern MOVIE_BG* pMovie_bgdat;           // overlay picture state
extern MOVIE_FRAME* pVm_frm;             // frame state
extern CdlLOC Loc;                       // position to seek to
extern MOVIE_STRIP* pVm_disp;            // strip transfer state
extern ULONG Mov_wait;                   // VSyncs waited for the first frame
extern MOVIE_WORK* pVm_work;             // the movie work block
extern VOID* pMovie_result;              // set to Cd_res_dat: receives the CdlGetlocP result
extern CdlATV* pAtv;                     // CD audio mix levels; the stream buffers are placed after it
extern ULONG Movie_str_file_size_out[1]; // receives the file size from Cd_file_sector; not read
extern MOVIE_ENV* pMovie_disp_wk;        // display state
extern CdlLOC* pMovie_Loc;               // disc position to restart reading from
extern UCHAR Mov_unk_yz9[4];             // unknown; no code names it
extern UCHAR Movie_unk_p9[4];            // unknown; no code names it
extern UCHAR Movie_unk_z9[4];            // unknown; no code names it
extern UCHAR Mov_unk_w9[0x2630];         // unknown; no code names it

// prototypes

/*
    prepares for Movie, which needs this first: keeps the pointers to the work
    block and to the parts behind it, and sets G.Movie_id, G.Movie_Isrgb24
    (1: 24-bit display) and the block's Disp_reset_flg. The stream buffers
    follow the parts in the same area
 */
VOID Init_movie_work(UCHAR Id, USHORT Isrgb24, MOVIE_WORK* pWork, ULONG Disp_reset_flg);

/*
    plays movie G.Movie_id and returns when it is over, without giving up the
    processor to the task system: makes up to four attempts to open the stream,
    then runs the frame loop until the movie ends. Once Start has been pressed
    the loop stops at the next frame with G.Cbuf_id 0
    returns 0 if the stream could not be opened, 1 otherwise
 */
ULONG Movie(VOID);

/*
    starts overlay picture set No: sets up the state from its first record and
    reads the set's pixels to pBuff + 0x8000. The VRAM under a picture is saved
    at pBuff
 */
VOID Movie_bg_set(USHORT No, UCHAR* pBuff);

/*
    draws the overlay picture while Frame is inside its range. At the end of the
    range takes the values of the record after the set's first one, but the
    first record's Len, or ends the overlay when that record starts with -1
 */
VOID Movie_bg_move(ULONG Frame);

/*
    draws the overlay picture into VRAM at X, Y: every pixel that is not black
    replaces the one under it with its first byte in all three colours
 */
VOID Movie_bg_draw(LONG X, LONG Y);

/*
    clears the movie's VRAM area (Movie_clear_vram), sets the display width and
    colour depth and flips the buffer
 */
VOID Movie_disp_init(USHORT Width, USHORT Rgb24);

/*
    flips G.Cbuf_id and, after a VSync, swaps the draw and display buffers (at
    VRAM lines 0 and 240); the new draw buffer is cleared
 */
VOID Movie_swap_cbuff(VOID);

/*
    opens the stream of movie Id and decodes the variable-length data of its
    first frame. Callback, if not 0, replaces the player's own MDEC output
    callback
    returns 0 on success; 1 when the position read back is too far from the
    start of the movie or no frame arrives in time
 */
ULONG Open_movie(ULONG Id, VOID (*Callback)());

/*
    takes the next stream frame: starts the MDEC on the data decoded before,
    with output to VRAM from x X, centred in y in the buffer G.Cbuf_id gives,
    and decodes the new frame's variable-length data
    returns 1 at the end of the movie (the frame number shown has reached
    End_frame or is lower than the one before) or when no frame arrives within
    180 VSyncs
 */
ULONG Play_movie(USHORT X);

/*
    stops the movie: fades the volume out, waits for the last CD command to
    complete (setting CD mode 0x90 and pausing the drive while it has not),
    removes the callbacks and turns CD audio off. With Disp_reset_flg set, also
    clears the area that Movie_clear_vram clears and sets a 320 wide, 16-bit
    display
 */
VOID Close_movie(VOID);

/*
    fades the volume out, sets the XA filter, seeks to the position at
    pMovie_Loc and starts reading, then fades the volume in; returns 0. That
    position becomes pVm_work->Start_sector. Nothing calls it
 */
ULONG Movie_restart(VOID);

/*
    MDEC output callback: services a pending stream interrupt, sends the decoded
    strip to VRAM and starts the next one, or clears Busy after the last. Then
    runs trap(0x400) when Pollhost_flg is set
 */
VOID Mdec_callback(VOID);

/*
    restarts the stream at Frame, taken as 10 sectors per frame, counted from
    pVm_work->Start_sector. Nothing calls it
 */
VOID Movie_seek_frame(LONG Frame);

/*
    fades the CD volume in: steps the mix from 0 up to the movie's volume, with
    no wait between steps
 */
VOID Movie_xa_start(VOID);

/*
    fades the CD volume out: steps the mix down from the movie's volume by 2, to
    0, or to 1 for an odd volume
 */
VOID Movie_xa_stop(VOID);

/*
    stores Volume as the movie's volume and sets the CD mix to it
 */
VOID Set_movie_volume(ULONG Volume);

/*
    sets the CD audio mix: stereo at Volume with pVm_work->Stereo_flg set,
    otherwise mono, with all four mixer volumes at Volume / 2
 */
VOID Set_movie_volume2(ULONG Volume);

/*
    stores the stereo flag and applies the movie's volume again
 */
VOID Set_movie_stereo(ULONG Stereo_flg);

/*
    clears the 480 x 480 area at the top left of VRAM to black
 */
VOID Movie_clear_vram(VOID);

/*
    sets CD mode 0x90, then seeks to file 0 and pauses (Movie_cd_park); returns
    the first result byte of the mode command
 */
ULONG Movie_cd_reset_data(VOID);

/*
    does what Movie_cd_reset_data does, with CD mode 0xA8
 */
ULONG Movie_cd_reset_str(VOID);

/*
    seeks to the start of file 0 (STAGE1.BIN), then pauses, trying until both
    commands succeed; leaves that position in Loc
 */
VOID Movie_cd_park(VOID);

#endif      // MOVIE_H
