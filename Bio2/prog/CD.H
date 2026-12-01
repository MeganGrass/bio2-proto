/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CD.H
 */

#ifndef CD_H
#define CD_H

#include "DEF\TYPES.H"
#include <LIBCD.H>

// CD file table entry
struct tagFPOS
{
    ULONG size;             // size in bytes
    USHORT sector;          // start sector, low 16 bits
    UCHAR sec_high;         // start sector, bits 16-23
    UCHAR sum;              // check sum compared by Cd_sum_ck
};

// data-read work
struct tagCD_WORK
{
    UCHAR Cd_rtn_no;            // read state of Cd_read_main, 0 = done, 1-4 its steps
    UCHAR Check_sum_flg;        // Cd_sum_ck: bit 0 skips the check, bit 1 selects the background check
    USHORT Fno;                 // index into floc[]
    ULONG Fsize;                // bytes to read
    ULONG* Tail_adr;            // destination of the last, partial sector
    ULONG Fsector;              // start sector
    ULONG* Read_adr;            // destination
    UCHAR Tail_buf[0x800];      // saved copy of the bytes the last sector overwrites
};

// CD-XA playback state
struct tagXA_WORK
{
    // cleared when state 1 or 2 is entered. State 2 counts the Xa_control_end calls that reach its end;
    // state 1 counts the Xa_control_init calls that find the motor on and no seek error
    ULONG Time_ctr;         // time counter of the current state
    ULONG Retry_ctr;        // passes through Xa_seek's retry loop since Xa_play
    CdlFILTER Filter;       // file and channel played
    CdlATV Cdvol;           // CD to SPU volume set by Set_volume
    ULONG Vol;              // CD volume the XA ramps rise to and fall from; Cd_init sets 0x80
    ULONG Stereo_flg;       // 1 = stereo, otherwise mixed to mono; nothing sets it
    ULONG Xa_rtn_no;        // index into xa_control_tbl
};

extern FPOS floc[334];              // CD file table (DEF\FILE_LOC.H)
extern USHORT Xa_sector00[32];      // XA segment table (form: see Xa_play)
extern USHORT Xa_file_no[8];        // file of the XA data
extern UCHAR Cd_drive_sts_last;     // last status byte read by Cd_command
extern ULONG Xa_active_sec;         // disc sector now being played
extern ULONG Xa_finish_adr;         // disc sector at which the XA segment ends
extern USHORT (*pBs_size)[16];      // background sizes by room and cut
extern ULONG Xa_bgn_sector;         // disc sector at which the XA segment starts
extern UCHAR Cd_fail_status;        // 0xFF after a check sum error; not read
extern UCHAR Xa_status;             // status code written by the XA functions, not read by them
extern UCHAR Cd_res_dat[8];         // CdlNop results (Cd_command); also CdlGetlocP results (MOVIE)
extern CD_WORK Cd_rd_ctrl;          // data-read work
extern XA_WORK XaCtrlWork;          // CD-XA playback state
extern CdlLOC Xa_loc_buf;           // XA start position
extern CdlLOC Cd_read_sec_pos;      // position of the sector being read
extern UCHAR Cd_unk_ak[4];          // unknown; no code names it
extern UCHAR Cd_unk_al[4];          // unknown; no code names it
extern UCHAR Cd_unk_pz[0x10E4];     // unknown; no code names it
extern UCHAR Cd_unk_aa7[4];         // unknown; no code names it
extern UCHAR Cd_unk_al9[0x20];      // unknown; no code names it
extern UCHAR Xa_unk_kz9[4];         // unknown; no code names it
extern UCHAR Xa_unk_qz9[4];         // unknown; no code names it

/*
    starts the CD library, trying until it succeeds, turns the check sum test
    on and resets the XA state, with the CD volume at 0x80
 */
VOID Cd_init(VOID);

/*
    returns the start sector of a file; stores its size through psize when
    psize is not 0
 */
ULONG Cd_file_sector(ULONG file_no, ULONG* psize);

/*
    checks the data just read: XORs the first byte of every 0x200 and compares
    the result with the current cut's entry of G.pBs_check_sum, over the size in
    pBs_size (Check_sum_flg bit 1), or with floc[Fno].sum, over Fsize bytes.
    Check_sum_flg bit 0 skips the check. Returns 1 on success; on a mismatch
    prints both values, sets Cd_fail_status to 0xFF and returns 0
 */
INT Cd_sum_ck(VOID);

/*
    starts XA segment "no" of file Xa_file_no[0]: looks it up (in Xa_sector00
    when mode is not 0, else in G.pXa_sector), sets the filter channel and the
    start and end sectors, and calls Xa_seek. Every segment skipped that has
    bit 15 set in its start value adds one to the filter channel and is one
    halfword longer. The segment number is not range checked. Returns no value
 */
INT Xa_play(ULONG mode, ULONG no);

/*
    ramps the volume down, pauses the drive, returns to the idle state and
    clears STAT_XA_VOICE. Nothing calls it
 */
VOID Xa_stop(VOID);

/*
    starts or restarts the stream set up by Xa_play: turns the mixing of the CD
    input on, sends mode, filter, position and ReadS, then enters the init
    state; a command that fails starts the list again. Gives up and goes idle
    once XaCtrlWork.Retry_ctr has reached 5
 */
VOID Xa_seek(VOID);

/*
    sets the CD to SPU volume, as stereo or mixed to mono
 */
VOID Set_volume(UCHAR vol);

/*
    runs the handler of the current XA state; a state out of range goes idle.
    Nothing calls it, so the handlers of states 1 and 2 do not run
 */
VOID Xa_control(VOID);

/*
    XA state 0 (idle): clears Xa_status and STAT_XA_VOICE
 */
VOID Xa_control_stop(VOID);

/*
    XA state 1: waits for streaming to start, then ramps the volume up, enters
    state 2 and sets STAT_XA_VOICE. Seeks again on a disk error, a drive status
    with the motor off or a seek error, or after more than 180 status checks
 */
VOID Xa_control_init(VOID);

/*
    XA state 2 (playing): polls the play position and stops past the end
    sector, seeking again when it is more than 0x1194 sectors past it. When the
    low 9 bits of Time_ctr are 0x100 (once in 512 calls), gets the drive status
    instead and stops unless its bits 0x34 equal 0x20. Stops when Time_ctr
    passes 2250 and sends a Nop every 17th call
 */
VOID Xa_control_end(VOID);

/*
    issues a CD command once the drive status has bits 0x50 clear, trying up
    to 80 times. Returns 1 on success, 0 otherwise
 */
INT Cd_command(UCHAR com, UCHAR* param, UCHAR* result);

/*
    reads a whole file to adr and returns its size, ending the XA state
    machine's playback. Mode 0 busy-waits; otherwise the task sleeps between
    steps. A failed read or check is started again, with no limit. mess is not
    used
    declared without a parameter list: some callers pass no mess
 */
ULONG Cd_read();

/*
    reads part of a file: the caller sets Fsize and Fsector in Cd_rd_ctrl, and
    Fno and Check_sum_flg for Cd_sum_ck. Returns the size. Mode, retries and the
    XA playback are as in Cd_read
    declared without a parameter list: some callers pass a third argument,
    which is not read
 */
ULONG Cd_read_adr();

/*
    reads the background of the current cut: each cut takes 32 sectors of the
    file, and pBs_size gives the bytes to read. Leaves Check_sum_flg as it is.
    Mode, retries and the XA playback are as in Cd_read. Nothing calls it
 */
VOID Cd_read_bg(ULONG file_no, ULONG* adr, ULONG mode);

/*
    runs the read state machine: set mode, set position, read, check; a disk
    error, a read error or a failed check goes back to the first step. When loop
    is 0 runs one step, otherwise steps until the read is done
 */
VOID Cd_read_main(ULONG loop);

/*
    saves the 0x800 bytes at the destination of the last sector when the size
    is not a multiple of the sector size
 */
VOID Cd_tail_save(VOID);

/*
    puts back the saved bytes that lie past the end of the file
 */
VOID Cd_tail_restore(VOID);

#endif      // CD_H
