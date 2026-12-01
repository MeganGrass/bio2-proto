/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MOVIE.C
 */

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include <LIBGPU.H>
#include <LIBCD.H>
#include <LIBPRESS.H>
#include <LIBSND.H>
#include "MAIN.H"
#include "CD.H"
#include "PAD.H"
#include "MOVIE.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
ULONG Movie_cd_cur_sec;             // sector number of the movie, then of the position read back
CdlFILTER Channel;                  // XA filter of the movie
MOVIE_BG* pMovie_bgdat;             // overlay picture state
MOVIE_FRAME* pVm_frm;               // frame state
CdlLOC Loc;                         // position to seek to
MOVIE_STRIP* pVm_disp;              // strip transfer state
ULONG Mov_wait;                     // VSyncs waited for the first frame
MOVIE_WORK* pVm_work;               // the movie work block
VOID* pMovie_result;                // set to Cd_res_dat: receives the CdlGetlocP result
CdlATV* pAtv;                       // CD audio mix levels; the stream buffers are placed after it
ULONG Movie_str_file_size_out[1];   // receives the file size from Cd_file_sector; not read
MOVIE_ENV* pMovie_disp_wk;          // display state
CdlLOC* pMovie_Loc;                 // disc position to restart reading from
UCHAR Mov_unk_yz9[4];               // unknown; no code names it
UCHAR Movie_unk_p9[4];              // unknown; no code names it
UCHAR Movie_unk_z9[4];              // unknown; no code names it
UCHAR Mov_unk_w9[0x2630];           // unknown; no code names it

// the movies, by movie id: {file number, end frame, picture set, unk08, width}. All four are CAPCOM.STR
MOVIE_TBL Movie_tbl[4] =
{
    { CAPCOM_STR, 146, 0x00FF, 0x09F0, 320 },    // 0 //
    { CAPCOM_STR, 300, 0x00FF, 0x09F0, 320 },    // 1 //
    { CAPCOM_STR, 200, 0x00FF, 0x09F0, 320 },    // 2 //
    { CAPCOM_STR, 300, 0x00FF, 0x09F0, 320 }     // 3 //
};

// overlay picture sets; empty, and every Movie_tbl entry has Bg_no 0xFF
MOVIE_BG_TBL Movie_bg_tbl[] =
{
};

VOID Init_movie_work(UCHAR Id, USHORT Isrgb24, MOVIE_WORK* pWork, ULONG Disp_reset_flg)
{
    // the parts of the work block, at fixed offsets behind the MOVIE_WORK at its start
    pVm_frm = (MOVIE_FRAME*)((UCHAR*)pWork + 0x44);
    pVm_disp = (MOVIE_STRIP*)((UCHAR*)pWork + 0x54);
    pMovie_bgdat = (MOVIE_BG*)((UCHAR*)pWork + 0x6C);
    pMovie_disp_wk = (MOVIE_ENV*)((UCHAR*)pWork + 0x8C);
    pMovie_Loc = (CdlLOC*)((UCHAR*)pWork + 0x108);
    pAtv = (CdlATV*)((UCHAR*)pWork + 0x120);
    pVm_work = pWork;
    pMovie_result = Cd_res_dat;
    G.Movie_id = Id;
    G.Movie_Isrgb24 = Isrgb24;
    pWork->Disp_reset_flg = Disp_reset_flg;
}

ULONG Movie(VOID)
{
    ULONG i;                        // attempts to start the stream
    ULONG end;                      // 1 when the frame loop is to stop
    ULONG cancel;                   // 1 once Start was pressed

    end = 0;
    Set_movie_volume(100);
    Set_movie_stereo(1);
    SsSetSerialAttr(0, 0, 1);   // mix the CD input into the output
    cancel = 0;
    Movie_disp_init(Movie_tbl[G.Movie_id].Disp_w, G.Movie_Isrgb24);
    i = 0;
    if (Movie_tbl[G.Movie_id].Bg_no != 0xFF)
    {
        Movie_bg_set(Movie_tbl[G.Movie_id].Bg_no, MOVIE_BG_BUF);
    }
    else
    {
        pMovie_bgdat->Done = 1;
    }
retry:
    if (Open_movie(G.Movie_id, 0) != 0)
    {
        Close_movie();
        if (++i < 4)
        {
            goto retry;
        }
        return 0;
    }
    Pad_set();
    while (!end)
    {
        end = Play_movie(0);
        Movie_bg_move(pVm_frm->No);
        Movie_swap_cbuff();
        Pad_set();
        if (G.Padd1_trg & PAD_START)
        {
            cancel = 1;
        }
        if (cancel && G.Cbuf_id == 0)
        {
            end = 1;
        }
    }
    Close_movie();
    return 1;
}

VOID Movie_bg_set(USHORT No, UCHAR* pBuff)
{
    MOVIE_BG* pBg;                  // the overlay picture state
    MOVIE_PIC* pPic;                // first record of the set

    pBg = pMovie_bgdat;
    pPic = Movie_bg_tbl[No].pTbl;
    pBg->pTbl = pPic;
    pBg->Start = pPic->Frame;
    pBg->End = pPic->Frame + pPic->Len;
    pBg->H = pPic->H * 18;
    pBg->X = pPic->X;
    pBg->Y = pPic->Y;
    pBg->pSave = pBuff;     // 0x8000 bytes for the VRAM copy, then the pixels
    pBg->pData_top = pBg->pData = pBuff + 0x8000;
    pBg->Done = 0;
    Cd_read(Movie_bg_tbl[No].File_no, pBuff + 0x8000, 0);
}

VOID Movie_bg_move(ULONG Frame)
{
    MOVIE_BG* pBg;                  // the overlay picture state
    MOVIE_PIC* pNext;               // the set's first record, then the one after it
    INT x;                          // VRAM x of the picture
    INT y;                          // VRAM y of the picture in the buffer being drawn

    pBg = pMovie_bgdat;
    if (pBg->Done == 0)
    {
        if (Frame >= pBg->Start)
        {
            pNext = pBg->pTbl;
            if (Frame >= pBg->End)
            {
                pNext++;
                if (*(LONG*)pNext == -1)
                {
                    pBg->Done = 1;
                }
                else
                {
                    pBg->Start = pNext->Frame;
                    pBg->End = pNext->Frame + pBg->pTbl->Len;
                    // 0x4380 bytes = 18 lines of 320 pixels, 3 bytes each
                    pBg->pData = pBg->pData_top + pNext->Page * 0x4380;
                    pBg->H = pNext->H * 18;
                    pBg->X = pNext->X;
                    pBg->Y = pNext->Y;
                }
            }
            else
            {
                x = pBg->X;
                y = pBg->Y;
                if (G.Cbuf_id)
                {
                    y += 0xF0;      // frame buffer 1 starts at line 240
                }
                Movie_bg_draw(x, y);
            }
        }
    }
}

VOID Movie_bg_draw(LONG X, LONG Y)
{
    UCHAR* pSrc;                    // pixel of the overlay picture
    UCHAR* pDst;                    // pixel of the VRAM copy
    ULONG i;                        // byte position, three bytes per pixel

    pMovie_disp_wk->Rect.x = X;
    pMovie_disp_wk->Rect.y = Y;
    pMovie_disp_wk->Rect.w = 0x1E0;     // 480 halfwords: 320 pixels of 3 bytes
    pMovie_disp_wk->Rect.h = pMovie_bgdat->H;
    // the copy is edited below without a DrawSync after StoreImage
    StoreImage(&pMovie_disp_wk->Rect, (ULONG*)pMovie_bgdat->pSave);
    pSrc = pMovie_bgdat->pData;
    pDst = pMovie_bgdat->pSave;
    for (i = 0; i < pMovie_bgdat->H * 0x3C0; i += 3, pDst += 3, pSrc += 3)
    {
        if (pSrc[0] || pSrc[1] || pSrc[2])
        {
            pDst[0] = pDst[1] = pDst[2] = pSrc[0];
        }
    }
    LoadImage(&pMovie_disp_wk->Rect, (ULONG*)pMovie_bgdat->pSave);
}

VOID Movie_disp_init(USHORT Width, USHORT Rgb24)
{
    Movie_clear_vram();
    pMovie_disp_wk->Width = Width;
    pMovie_disp_wk->Rgb24 = Rgb24;
    Movie_swap_cbuff();
}

VOID Movie_swap_cbuff(VOID)
{
    G.Cbuf_id ^= 1;
    SetDefDrawEnv(&pMovie_disp_wk->Draw, 0, G.Cbuf_id ? 0xF0 : 0, pMovie_disp_wk->Width, 0xF0);
    SetDefDispEnv(&pMovie_disp_wk->Disp, 0, G.Cbuf_id == 0 ? 0xF0 : 0, pMovie_disp_wk->Width, 0xF0);
    pMovie_disp_wk->Draw.dtd = 0;
    pMovie_disp_wk->Disp.isrgb24 = pMovie_disp_wk->Rgb24;
    pMovie_disp_wk->Draw.isbg = 1;
    VSync(0);
    PutDrawEnv(&pMovie_disp_wk->Draw);
    PutDispEnv(&pMovie_disp_wk->Disp);
}

ULONG Open_movie(ULONG Id, VOID (*Callback)())
{
    ULONG* pAddr;                   // data of the first stream frame
    StHEADER* pHead;                // its header
    ULONG size;                     // width, then height, rounded to the nearest 16

    pVm_work->End_frame = Movie_tbl[Id].N_frame;
    pVm_work->Rl_buff[0] = (ULONG*)((UCHAR*)pAtv + 0x9004);
    pVm_work->Rl_buff[1] = (ULONG*)((UCHAR*)pVm_work->Rl_buff[0] + 0xB000);
    pVm_work->pImage_buff = (ULONG*)((UCHAR*)pVm_work->Rl_buff[1] + 0xB000);
    pVm_work->Cbuf_id = pVm_disp->Busy = pVm_frm->No = pVm_frm->Old_no = 0;
    DecDCTReset(0);
    if (!Callback)
    {
        DecDCToutCallback(Mdec_callback);
    }
    else
    {
        DecDCToutCallback(Callback);
    }
    // behind the mix levels (4 bytes): the ring buffer of 18 sectors (0x9000 bytes), the two VLC
    // buffers of 0xB000 bytes each (set above), then the strip buffer
    StSetRing((ULONG*)((UCHAR*)pAtv + 4), 0x12);
    StSetStream(1, 2, 0x0FFFFFFF, 0, 0);
    pVm_work->Start_sector = Movie_cd_cur_sec = Cd_file_sector(Movie_tbl[Id].Filecode, Movie_str_file_size_out);
    CdIntToPos(Movie_cd_cur_sec, &Loc);
    Movie_xa_stop();
    Channel.chan = 1;
    Channel.file = 1;
    do
    {
        while (CdSync(0, 0) != 2)
        {
            while (!Movie_cd_reset_str())
            {
            }
        }
    } while (!CdControlB(CdlSetfilter, (UCHAR*)&Channel, 0)
             || !CdControlB(CdlSeekL, (UCHAR*)&Loc, 0)
             || !CdRead2(0x1C8));   // streaming, double speed, XA-ADPCM and sector filter
    while (!CdControlB(CdlGetlocP, 0, pMovie_result))
    {
    }
    // bytes 5-7 of the result: the position on the disc. It must not be more than 100 sectors before
    // the movie's start (for a start of 100 or less: not sector 0) or more than 5 after it
    Movie_cd_cur_sec = CdPosToInt((CdlLOC*)((UCHAR*)pMovie_result + 5));
    if ((ULONG)pVm_work->Start_sector > 100 ? Movie_cd_cur_sec < pVm_work->Start_sector - 100 : Movie_cd_cur_sec == 0)
    {
        return 1;
    }
    if (pVm_work->Start_sector + 5 < Movie_cd_cur_sec)
    {
        return 1;
    }
    for (Mov_wait = 0; Mov_wait < 0xB5; Mov_wait++)
    {
        if (StGetNext(&pAddr, (ULONG**)&pHead) == 0)
        {
            Movie_xa_start();
            // the MDEC works in 16-pixel blocks: width and height are rounded to the nearest multiple
            // of 16
            pVm_work->Head = *pHead;
            size = (pVm_work->Head.width + 8) & 0xFFF0;
            pVm_work->Head.width = size;
            pVm_frm->Width = size;
            size = (pVm_work->Head.height + 8) & 0xFFF0;
            pVm_work->Head.height = size;
            pVm_frm->Pic_h = size;
            DecDCTvlc(pAddr, pVm_work->Rl_buff[pVm_work->Cbuf_id]);
            StFreeRing(pAddr);
            return 0;
        }
        VSync(0);
    }
    return 1;
}

ULONG Play_movie(USHORT X)
{
    ULONG* pAddr;                   // data of the next stream frame
    StHEADER* pHead;                // its header
    ULONG i;                        // VSyncs waited for the frame
    ULONG Ret;                      // 1 at the end of the movie
    ULONG y;                        // VRAM y that centres the frame

    i = 0;
    do
    {
        if (StGetNext(&pAddr, (ULONG**)&pHead) == 0)
        {
            goto found;
        }
        VSync(0);
    } while (++i < 0xB4);
    return 1;

found:
    // the frame shown now is the one whose header and decoded data were kept by the last call (or by
    // Open_movie)
    pVm_frm->Width = pVm_work->Head.width;
    pVm_frm->Pic_h = pVm_work->Head.height;
    pVm_frm->No = pVm_work->Head.frameCount;
    if (pVm_frm->No >= pVm_work->End_frame || pVm_frm->Old_no > pVm_frm->No)
    {
        Ret = 1;
    }
    else
    {
        Ret = 0;
    }
    pVm_frm->Old_no = pVm_frm->No;
    pVm_disp->Rect.x = X & 0x3FF;
    y = (0xF0 - pVm_frm->Pic_h) >> 1;
    if (G.Cbuf_id)
    {
        y += 0xF0;
    }
    pVm_disp->Rect.y = y;
    pVm_disp->Rect.h = pVm_frm->Pic_h;
    // the MDEC output is taken in vertical strips 16 pixels wide: 24 halfwords of VRAM at 3 bytes a
    // pixel, 16 at 2. Size is a strip's length in 32-bit words
    pVm_disp->Rect.w = pMovie_disp_wk->Rgb24 == 1 ? 0x18 : 0x10;
    pVm_disp->Count = 0;
    pVm_disp->Loop = pVm_frm->Width >> 4;
    pVm_disp->Size = pVm_work->Head.height * 4 * (pMovie_disp_wk->Rgb24 == 1 ? 3 : 2);
    DecDCTReset(1);
    DecDCTin(pVm_work->Rl_buff[pVm_work->Cbuf_id], pMovie_disp_wk->Rgb24);
    DecDCTout(pVm_work->pImage_buff, pVm_disp->Size);   // the first strip; Mdec_callback asks for the rest
    pVm_work->Cbuf_id ^= 1;
    pVm_work->Head = *pHead;
    {
        ULONG w = (pVm_work->Head.width + 8) & 0xFFF0;  // width rounded to the nearest 16
        pVm_work->Head.width = w;
    }
    {
        ULONG h = (pVm_work->Head.height + 8) & 0xFFF0;  // height rounded to the nearest 16
        pVm_work->Head.height = h;
    }
    DecDCTinSync(0);
    DecDCToutSync(0);
    DecDCTvlc(pAddr, pVm_work->Rl_buff[pVm_work->Cbuf_id]);
    StFreeRing(pAddr);
    return Ret;
}

VOID Close_movie(VOID)
{
    Movie_xa_stop();
    while (CdSync(0, 0) != 2)
    {
        while (!Movie_cd_reset_data())
        {
        }
    }
    DecDCToutCallback(0);
    CdDataCallback(0);
    CdReadyCallback(0);
    StUnSetRing();
    SsSetSerialAttr(0, 0, 0);
    if (pVm_work->Disp_reset_flg)
    {
        Movie_disp_init(0x140, 0);
        Movie_clear_vram();
    }
}

ULONG Movie_restart(VOID)
{
    Movie_xa_stop();
    Channel.chan = 1;
    Channel.file = 1;
    pVm_work->Start_sector = CdPosToInt(pMovie_Loc);
    do
    {
        while (CdSync(0, 0) == 5)
        {
            while (!Movie_cd_reset_str())
            {
            }
        }
    } while (!CdControlB(CdlSetfilter, (UCHAR*)&Channel, 0)
             || !CdControlB(CdlSeekL, (UCHAR*)pMovie_Loc, 0)
             || !CdRead2(0x1C8));
    Movie_xa_start();
    return 0;
}

VOID Mdec_callback(VOID)
{
    pVm_disp->Count++;
    if (StCdIntrFlag)
    {
        StCdInterrupt();
        StCdIntrFlag = 0;
    }
    LoadImage(&pVm_disp->Rect, pVm_work->pImage_buff);
    if (pVm_disp->Count < pVm_disp->Loop)
    {
        pVm_disp->Rect.x += pMovie_disp_wk->Rgb24 == 1 ? 0x18 : 0x10;
        DecDCTout(pVm_work->pImage_buff, pVm_disp->Size);
        pVm_disp->Busy = 1;
    }
    else
    {
        pVm_disp->Busy = 0;
    }
    if (Pollhost_flg)
    {
        trap(0x400);
    }
}

VOID Movie_seek_frame(LONG Frame)
{
    StClearRing();
    // 10 sectors a frame: 15 frames a second at 150 sectors a second (double speed)
    CdIntToPos(Frame * 10 + pVm_work->Start_sector, &Loc);
    do
    {
        while (CdSync(1, 0) != 2)
        {
        }
    } while (!CdControlB(CdlSeekL, (UCHAR*)&Loc, 0) || !CdRead2(0x1C8));
}

VOID Movie_xa_start(VOID)
{
    ULONG i;                        // volume

    i = 0;
    do
    {
        Set_movie_volume2(i);
        i++;
    } while (i <= pVm_work->Movie_volume);
}

VOID Movie_xa_stop(VOID)
{
    LONG i;                         // volume

    for (i = pVm_work->Movie_volume; i >= 0; i -= 2)
    {
        Set_movie_volume2(i);
    }
}

VOID Set_movie_volume(ULONG Volume)
{
    pVm_work->Movie_volume = Volume;
    Set_movie_volume2(Volume);
}

VOID Set_movie_volume2(ULONG Volume)
{
    // stereo sets val0 and val2 and clears val1 and val3; mono gives all four half the volume,
    // which puts both CD channels on both sides
    if (pVm_work->Stereo_flg)
    {
        pAtv->val0 = pAtv->val2 = Volume;
        pAtv->val1 = pAtv->val3 = 0;
    }
    else
    {
        pAtv->val0 = pAtv->val1 = pAtv->val2 = pAtv->val3 = Volume >> 1;
    }
    CdMix(pAtv);
}

VOID Set_movie_stereo(ULONG Stereo_flg)
{
    pVm_work->Stereo_flg = Stereo_flg;
    Set_movie_volume2(pVm_work->Movie_volume);
}

VOID Movie_clear_vram(VOID)
{
    RECT Rect;                      // the display area

    VSync(0);
    *(ULONG*)&Rect = 0;                 // x and y
    *(ULONG*)&Rect.w = 0x01E001E0;      // w and h, 480 each
    ClearImage(&Rect, 0, 0, 0);
    DrawSync(0);
}

ULONG Movie_cd_reset_data(VOID)
{
    UCHAR Param;                    // CD mode
    UCHAR Result;                   // result of the command

    Param = 0x90;   // CdlModeSpeed | CdlModeSize0
    CdControlB(CdlSetmode, &Param, &Result);
    VSync(3);
    Movie_cd_park();
    return Result;
}

ULONG Movie_cd_reset_str(VOID)
{
    UCHAR Param;                    // CD mode
    UCHAR Result;                   // result of the command

    Param = 0xA8;   // CdlModeSpeed | CdlModeSize1 | CdlModeSF
    CdControlB(CdlSetmode, &Param, &Result);
    VSync(3);
    Movie_cd_park();
    return Result;
}

VOID Movie_cd_park(VOID)
{
    CdIntToPos(Cd_file_sector(0, Movie_str_file_size_out), &Loc);
    do
    {
        while (CdSync(1, 0) != 2)
        {
        }
    } while (!CdControlB(CdlSeekL, (UCHAR*)&Loc, 0) || !CdControlB(CdlPause, 0, 0));
}
