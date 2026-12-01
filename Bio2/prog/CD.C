/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CD.C
 */

#include "DEF\TYPES.H"
#include <LIBCD.H>
#include <LIBSND.H>
#include <STDIO.H>
#include "CD.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "SLD.H"
#include "SUB.H"

#include "DEF\FILE_LOC.H"   // position of this include fixes the data order within the object

// XA segment table used when Xa_play's mode is not 0 (see Xa_play); only the first four values are set
USHORT Xa_sector00[32] =
{
    0x8000,     // 0 //
    0x0021,     // 1 //
    0x8000,     // 2 //
    0x0035      // 3 //
};

ULONG Unknown_cd_00 = 0;    // unused

#include "DEF\SERIAL.H"     // position of this include fixes the data order within the object
#include "DEF\FLAG.H"

// globals without an initialiser
UCHAR Cd_drive_sts_last;    // last drive status byte read by Cd_command
ULONG Xa_active_sec;        // disc sector now being played
ULONG Xa_finish_adr;        // disc sector at which the XA segment ends
USHORT (*pBs_size)[16];     // background sizes by room and cut
ULONG Xa_bgn_sector;        // disc sector at which the XA segment starts
UCHAR Cd_fail_status;       // 0xFF after a check sum error; not read
UCHAR Xa_status;            // status code written by the XA functions, not read by them
UCHAR Cd_res_dat[8];        // CD command results: CdlNop (Cd_command), CdlGetlocP (MOVIE)
CD_WORK Cd_rd_ctrl;         // data-read work
XA_WORK XaCtrlWork;         // CD-XA playback state, driven by Xa_control
CdlLOC Xa_loc_buf;          // XA start position given to CdlSetloc
CdlLOC Cd_read_sec_pos;     // position of the sector being read
UCHAR Cd_unk_ak[4];         // unknown; no code names it
UCHAR Cd_unk_al[4];         // unknown; no code names it
UCHAR Cd_unk_pz[0x10E4];    // unknown; no code names it
UCHAR Cd_unk_aa7[4];        // unknown; no code names it
UCHAR Cd_unk_al9[0x20];     // unknown; no code names it
UCHAR Xa_unk_kz9[4];        // unknown; no code names it
UCHAR Xa_unk_qz9[4];        // unknown; no code names it

// file of the XA data; only [0] is read (Xa_play). It is 0 here, which is STAGE1.BIN in floc[]
USHORT Xa_file_no[8] =
{
    0
};

static ULONG Xa_ctr;                // CdSync result, then volume ramp counter
static UCHAR Xa_ready_result[8];    // CdlNop result of Xa_control_init
static UCHAR Xa_loc_result[16];     // CdlGetlocP / CdlNop result of Xa_control_end, which also clears [8]
static ULONG Xa_vol_ctr;            // volume ramp counter
static ULONG Xa_nop_ctr;            // Xa_control_end calls counted towards its next CdlNop
static UCHAR Cd_retry_ctr;          // attempts of Cd_command

VOID Cd_init(VOID)
{
    while (CdInit() == 0);

    Xa_status = 0;
    Cd_fail_status = 0;
    Cd_drive_sts_last = 0;
    Cd_rd_ctrl.Check_sum_flg = 0;
    XaCtrlWork.Vol = 0x80;
    XaCtrlWork.Xa_rtn_no = 0;
}

ULONG Cd_file_sector(ULONG file_no, ULONG* psize)
{
    if (psize != 0)
    {
        *psize = floc[file_no].size;
    }

    return (floc[file_no].sec_high << 16) | floc[file_no].sector;
}

INT Cd_sum_ck(VOID)
{
    ULONG i;                        // byte offset checked
    ULONG size;                     // size of the cut's background
    UCHAR sum;                      // XOR of the sampled bytes
    UCHAR ck;                       // value from the table
    UCHAR* adr;                     // next byte sampled

    if (!(Cd_rd_ctrl.Check_sum_flg & 1))
    {
        adr = (UCHAR*)Cd_rd_ctrl.Read_adr;
        i = 0;
        sum = 0;

        // both branches sample the first byte of every 0x200
        if (Cd_rd_ctrl.Check_sum_flg & 2)
        {
            size = pBs_size[G.SaveData.Room_no][G.SaveData.Cut_no];

            for (; i < size; i += 0x200)
            {
                sum ^= *adr;
                adr += 0x200;
            }

            ck = G.pBs_check_sum[G.SaveData.Room_no][G.SaveData.Cut_no];
        }
        else
        {
            for (; i < Cd_rd_ctrl.Fsize; i += 0x200)
            {
                sum ^= *adr;
                adr += 0x200;
            }

            ck = floc[Cd_rd_ctrl.Fno].sum;
        }

        if (sum != ck)
        {
            goto err;
        }
    }

    return 1;

err:
    printf("Check Sum Error!! No-%d %x:%x\n", Cd_rd_ctrl.Fno, sum, ck);
    Cd_fail_status = 0xFF;
    return 0;
}

INT Xa_play(ULONG mode, ULONG no)
{
    ULONG i;                        // segment counter, then receives the file size
    ULONG chan = 0;                 // filter channel
    ULONG sector;                   // start sector of the XA file
    USHORT* pwd;                    // next word of the segment table

    if (mode != 0)
    {
        pwd = Xa_sector00;
    }
    else
    {
        pwd = G.pXa_sector;
    }

    // step over the segments before "no" (the table's form is described at Xa_sector01, STAGE1.C)
    for (i = 0; i < no; i++)
    {
        if (*pwd & 0x8000)
        {
            chan++;
            pwd++;
        }
        pwd++;
    }

    XaCtrlWork.Filter.file = 1;
    XaCtrlWork.Filter.chan = chan;

    sector = Cd_file_sector(Xa_file_no[0], &i);
    Xa_bgn_sector = sector;
    Xa_finish_adr = sector;
    // the segment's start and the halfword after it, bit 15 removed, count groups of 16 sectors from the
    // start of the file; the channel number is added to both
    Xa_bgn_sector = (*pwd++ & 0x7FFF) * 16 + chan + sector;
    Xa_finish_adr = (*pwd & 0x7FFF) * 16 + chan + sector;

    CdIntToPos(Xa_bgn_sector, &Xa_loc_buf);

    XaCtrlWork.Retry_ctr = 0;
    Xa_seek();
}

VOID Xa_stop(VOID)
{
    INT i;                          // volume while ramping down

    for (i = XaCtrlWork.Vol; i >= 0; i--)
    {
        Set_volume(i);
    }

    Cd_command(CdlPause, 0, 0);
    XaCtrlWork.Xa_rtn_no = 0;
    G.Status_flg &= ~STAT_XA_VOICE;
}

VOID Xa_seek(VOID)
{
    UCHAR param[8];                 // CdlSetmode parameter

    SsSetSerialAttr(0, 0, 1);   // mix the CD input into the output
    // double speed, XA-ADPCM playback, only the sectors of the filter's file and channel
    param[0] = CdlModeSpeed | CdlModeRT | CdlModeSF;
    Cd_command(CdlNop, 0, 0);   // waits until the drive is not seeking and the shell-open bit is clear

retry:
    if (XaCtrlWork.Retry_ctr++ >= 5)
    {
        XaCtrlWork.Xa_rtn_no = 0;
        return;
    }

    if (CdControlB(CdlSetmode, param, 0) == 0) goto retry;
    if (CdControlB(CdlSetfilter, (UCHAR*)&XaCtrlWork.Filter, 0) == 0) goto retry;
    if (CdControlB(CdlSetloc, (UCHAR*)&Xa_loc_buf, 0) == 0) goto retry;
    if (CdControl(CdlReadS, 0, 0) == 0) goto retry;

    Xa_status = 1;
    XaCtrlWork.Time_ctr = 0;
    XaCtrlWork.Xa_rtn_no = 1;
}

VOID Set_volume(UCHAR vol)
{
    // stereo sets val0 and val2 and clears val1 and val3; mono gives all four half the volume,
    // which puts both CD channels on both sides
    if (XaCtrlWork.Stereo_flg == 1)
    {
        XaCtrlWork.Cdvol.val0 = vol;
        XaCtrlWork.Cdvol.val1 = 0;
        XaCtrlWork.Cdvol.val2 = vol;
        XaCtrlWork.Cdvol.val3 = 0;
    }
    else
    {
        XaCtrlWork.Cdvol.val0 = vol >> 1;
        XaCtrlWork.Cdvol.val1 = vol >> 1;
        XaCtrlWork.Cdvol.val2 = vol >> 1;
        XaCtrlWork.Cdvol.val3 = vol >> 1;
    }

    CdMix(&XaCtrlWork.Cdvol);
}

VOID Xa_control(VOID)
{
    static CODE_PTR xa_control_tbl[3] =    // handler of each XaCtrlWork.Xa_rtn_no
    {
        Xa_control_stop,    // 0 //
        Xa_control_init,    // 1 //
        Xa_control_end      // 2 //
    };

    if (XaCtrlWork.Xa_rtn_no >= 3)
    {
        XaCtrlWork.Xa_rtn_no = 0;
        Xa_status = 0xFF;
    }

    xa_control_tbl[XaCtrlWork.Xa_rtn_no]();
}

VOID Xa_control_stop(VOID)
{
    Xa_status = 0;
    G.Status_flg &= ~STAT_XA_VOICE;
}

VOID Xa_control_init(VOID)
{
    Xa_ctr = CdSync(1, 0);

    if (Xa_ctr == 0)
    {
        return;
    }

    if (Xa_ctr == CdlDiskError)
    {
        goto error;
    }

    Xa_status = 2;      // waiting for the drive

    if (CdControlB(CdlNop, 0, Xa_ready_result) == 0)
    {
        return;
    }

    // the motor must be on with no seek error (bits 0x02 and 0x04 of the drive status)
    if ((Xa_ready_result[0] & 6) != CdlStatStandby || XaCtrlWork.Time_ctr++ > 180)
    {
error:
        Xa_seek();
        Xa_status = 10;     // seeking again
        return;
    }

    if (Xa_ready_result[0] & CdlStatSeek)
    {
        return;
    }

    if (!(Xa_ready_result[0] & CdlStatRead))
    {
        return;
    }

    // the ramp has no wait between its steps, here and in Xa_control_end
    for (Xa_ctr = 0; Xa_ctr < XaCtrlWork.Vol; Xa_ctr++)
    {
        Set_volume(Xa_ctr);
    }

    Set_volume(XaCtrlWork.Vol);
    XaCtrlWork.Time_ctr = 0;
    XaCtrlWork.Xa_rtn_no = 2;
    G.Status_flg |= STAT_XA_VOICE;
}

VOID Xa_control_end(VOID)
{
    Xa_status = 3;      // playing

    if ((XaCtrlWork.Time_ctr & 0x1FF) != 0x100)
    {
        if (CdControlB(CdlGetlocP, 0, Xa_loc_result) != 0)
        {
            // bytes [5]-[7] of the result are the position on the disc (minute, second, sector); with [8]
            // they are used as a CdlLOC, whose fourth byte is cleared
            Xa_loc_result[8] = 0;
            Xa_active_sec = CdPosToInt((CdlLOC*)&Xa_loc_result[5]);

            if (Xa_finish_adr + 0x1194 < Xa_active_sec)
            {
                for (Xa_vol_ctr = XaCtrlWork.Vol; Xa_vol_ctr != 0; Xa_vol_ctr--)
                {
                    Set_volume(Xa_vol_ctr);
                }

                Xa_seek();
                Xa_status = 6;      // far past the end: seeking again
                return;
            }

            if (Xa_finish_adr < Xa_active_sec)
            {
                for (Xa_vol_ctr = XaCtrlWork.Vol; Xa_vol_ctr != 0; Xa_vol_ctr--)
                {
                    Set_volume(Xa_vol_ctr);
                }

                Set_volume(0);
                Xa_status = 4;      // end of the segment
                Cd_command(CdlPause, 0, 0);
                XaCtrlWork.Xa_rtn_no = 0;
                SsSetSerialAttr(0, 0, 0);
            }
        }
    }
    else
    {
        // the drive must be reading (0x20), with the shell-open (0x10) and seek error (0x04) bits clear
        if (CdControlB(CdlNop, 0, Xa_loc_result) != 0
            && (Xa_loc_result[0] & 0x34) != 0x20)
        {
            Xa_status = 8;      // bad drive status

            for (Xa_vol_ctr = XaCtrlWork.Vol; Xa_vol_ctr != 0; Xa_vol_ctr--)
            {
                Set_volume(Xa_vol_ctr);
            }

            Set_volume(0);
            Cd_command(CdlPause, 0, 0);
            XaCtrlWork.Xa_rtn_no = 0;
            SsSetSerialAttr(0, 0, 0);
        }
    }

    if (++XaCtrlWork.Time_ctr > 2250)
    {
        Xa_status = 5;      // time limit

        for (Xa_vol_ctr = XaCtrlWork.Vol; Xa_vol_ctr != 0; Xa_vol_ctr--)
        {
            Set_volume(Xa_vol_ctr);
        }

        Set_volume(0);
        Cd_command(CdlPause, 0, 0);
        XaCtrlWork.Xa_rtn_no = 0;
        SsSetSerialAttr(0, 0, 0);
    }

    if (++Xa_nop_ctr > 16)
    {
        Xa_nop_ctr = 0;
        Cd_command(CdlNop, 0, 0);
    }
}

INT Cd_command(UCHAR com, UCHAR* param, UCHAR* result)
{
    // busy wait while the drive is seeking (0x40) or the shell-open bit (0x10) is set, with no time limit
    do
    {
        while (CdSync(1, 0) == 0);
        while (CdControl(CdlNop, 0, Cd_res_dat) == 0);
        Cd_drive_sts_last = Cd_res_dat[0];
    } while (Cd_drive_sts_last & 0x50);

    for (Cd_retry_ctr = 0; Cd_retry_ctr < 80; Cd_retry_ctr++)
    {
        if (CdControlB(com, param, result) != 0)
        {
            return 1;
        }
    }

    return 0;
}

ULONG Cd_read(ULONG file_no, ULONG* adr, ULONG mode, CHAR* mess)
{
    Cd_rd_ctrl.Fno = file_no;
    XaCtrlWork.Xa_rtn_no = 0;
    Cd_rd_ctrl.Cd_rtn_no = 1;
    Cd_rd_ctrl.Read_adr = adr;
    Cd_rd_ctrl.Fsize = floc[file_no].size;
    Cd_rd_ctrl.Fsector = (floc[file_no].sec_high << 16) + floc[file_no].sector;

    Cd_tail_save();

    if (mode == 0)
    {
        Cd_read_main(1);
    }
    else
    {
        Cd_read_main(0);

        do
        {
            Task_sleep(1);
            Cd_read_main(0);
        } while (Cd_rd_ctrl.Cd_rtn_no != 0);
    }

    Cd_tail_restore();

    return Cd_rd_ctrl.Fsize;
}

ULONG Cd_read_adr(ULONG* adr, ULONG mode)
{
    XaCtrlWork.Xa_rtn_no = 0;
    Cd_rd_ctrl.Cd_rtn_no = 1;
    Cd_rd_ctrl.Read_adr = adr;

    Cd_tail_save();

    if (mode == 0)
    {
        Cd_read_main(1);
    }
    else
    {
        Cd_read_main(0);

        do
        {
            Task_sleep(1);
            Cd_read_main(0);
        } while (Cd_rd_ctrl.Cd_rtn_no != 0);
    }

    Cd_tail_restore();

    return Cd_rd_ctrl.Fsize;
}

VOID Cd_read_bg(ULONG file_no, ULONG* adr, ULONG mode)
{
    INT cut = G.SaveData.Cut_no;    // cut number

    Cd_rd_ctrl.Cd_rtn_no = 1;
    Cd_rd_ctrl.Read_adr = adr;
    Cd_rd_ctrl.Fno = file_no;
    XaCtrlWork.Xa_rtn_no = 0;
    Cd_rd_ctrl.Fsize = pBs_size[G.SaveData.Room_no][cut];
    Cd_rd_ctrl.Fsector = (floc[file_no].sec_high << 16) + floc[file_no].sector + cut * 32;

    Cd_tail_save();

    if (mode == 0)
    {
        Cd_read_main(1);
    }
    else
    {
        Cd_read_main(0);

        do
        {
            Task_sleep(1);
            Cd_read_main(0);
        } while (Cd_rd_ctrl.Cd_rtn_no != 0);
    }

    Cd_tail_restore();
}

VOID Cd_read_main(ULONG loop)
{
    INT ret;                        // result of CdSync / CdReadSync

step:
    switch (Cd_rd_ctrl.Cd_rtn_no)
    {
    case 0:
        return;

    case 1:     // set double speed
        {
            UCHAR param[8];     // CdlSetmode parameter

            param[0] = CdlModeSpeed;
            CdControl(CdlSetmode, param, 0);
            Cd_rd_ctrl.Cd_rtn_no++;
        }
        break;

    case 2:     // once that is done, send the start position
        ret = CdSync(1, 0);

        if (ret == CdlComplete)
        {
            CdIntToPos(Cd_rd_ctrl.Fsector, &Cd_read_sec_pos);
            CdControl(CdlSetloc, (UCHAR*)&Cd_read_sec_pos, 0);
            Cd_rd_ctrl.Cd_rtn_no++;
        }
        else if (ret == CdlDiskError)
        {
            Cd_rd_ctrl.Cd_rtn_no = 1;
        }
        break;

    case 3:     // start reading
        ret = CdSync(1, 0);

        if (ret == CdlComplete)
        {
            // whole 0x800-byte sectors, rounded up
            CdRead((Cd_rd_ctrl.Fsize + 0x7FF) >> 11, Cd_rd_ctrl.Read_adr, CdlModeSpeed);
            Cd_rd_ctrl.Cd_rtn_no++;
        }
        else if (ret == CdlDiskError)
        {
            Cd_rd_ctrl.Cd_rtn_no = 1;
        }
        break;

    case 4:     // wait for the data and check it
        ret = CdReadSync(1, 0);     // sectors still to be read, or -1 on an error

        if (ret == 0)
        {
            if (Cd_sum_ck() != 0)
            {
                Cd_rd_ctrl.Cd_rtn_no = 0;
            }
            else
            {
                Cd_rd_ctrl.Cd_rtn_no = 1;
            }
        }
        else if (ret == -1)
        {
            Cd_rd_ctrl.Cd_rtn_no = 1;
        }
        break;

    case 5:     // does nothing; no code here sets this state
        break;
    }

    if (loop != 0)
    {
        goto step;
    }
}

VOID Cd_tail_save(VOID)
{
    // CdRead stores whole sectors, so the last one would overwrite what follows the file's end in RAM
    if (Cd_rd_ctrl.Fsize & 0x7FF)
    {
        Cd_rd_ctrl.Tail_adr = (ULONG*)((Cd_rd_ctrl.Fsize & ~0x7FF) + (ULONG)Cd_rd_ctrl.Read_adr);
        memcpy16(Cd_rd_ctrl.Tail_buf, Cd_rd_ctrl.Tail_adr, 0x800);
    }
}

VOID Cd_tail_restore(VOID)
{
    ULONG rest = Cd_rd_ctrl.Fsize & 0x7FF;  // bytes the file uses of its last sector

    if (rest != 0)
    {
        Memcpy((UCHAR*)Cd_rd_ctrl.Tail_adr + rest, Cd_rd_ctrl.Tail_buf + rest, 0x800 - rest);
    }
}
