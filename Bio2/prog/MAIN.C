/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MAIN.C
 */

#include "DEF\TYPES.H"
#include <KERNEL.H>
#include <LIBETC.H>
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBPRESS.H>
#include "MAIN.H"
#include "CD.H"
#include "CUT.H"
#include "DEBUG.H"
#include "MEM_CARD.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "MOVIE.H"
#include "PAD.H"
#include "PSP.H"
#include "ROOM.H"
#include "SCE_AT.H"
#include "SLD.H"
#include "SND.H"
#include "SUB.H"
#include "TRANS.H"
#include "VIEW.H"
#include "LINE_SCR.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"
#include "DEF\SCENARIO.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
GLOBAL G;                   // global work area
GAME Game;                  // game state
MAIN_WORK Main;             // main work area
UCHAR Main_unk_a0[0xAC];    // unknown; no code names it

LONG Door_time_ctr = 0;     // vertical blanks the last room change took to load
LONG Door_time_disp = 0;    // frames left to show Door_time_ctr
LONG Pollhost_flg = 0;      // non-zero: main runs trap(0x400) every frame; nothing sets it

static DR_MODE Curtain_Dm[2];   // draw mode of the curtain strips, per display buffer

// the two curtain strips of each display buffer: y 0 - 24 and 216 - 240
POLY_F4 Curtain[2][2] =
{
    {
        { 0, 0, 0, 0, 0, 0, 0, 320, 0, 0, 24, 320, 24 },    // 0 //
        { 0, 0, 0, 0, 0, 0, 0, 320, 0, 0, 24, 320, 24 }     // 1 //
    },    // row 0 //
    {
        { 0, 0, 0, 0, 0, 0, 216, 320, 216, 0, 240, 320, 240 },    // 0 //
        { 0, 0, 0, 0, 0, 0, 216, 320, 216, 0, 240, 320, 240 }     // 1 //
    }     // row 1 //
};

VOID main(VOID)
{
    UCHAR Step_mode = 0;            // 1 while the debug frame step is on
    UCHAR Step_ctr = 0;             // frame count of the slow step

    Init_scheduler();
    Init_system();

    while (1)
    {
        if (Pollhost_flg)
        {
            trap(0x400);
        }

        if (G.System_flg & SYS_STR_MOVIE)
        {
            G.System_flg &= ~SYS_STR_MOVIE;
            Movie();
        }

        ClearOTagR(G.Ot0[G.Cbuf_id], 8);
        ClearOTagR(G.Ot1[G.Cbuf_id], 0x400);
        ClearOTagR(G.Ot2[G.Cbuf_id], 0x10);
        Pad_set();

        // soft reset
        if ((G.Padd1 & (PAD_L1 | PAD_R1 | PAD_SELECT | PAD_START)) == (PAD_L1 | PAD_R1 | PAD_SELECT | PAD_START))
        {
            RECT rect = { 0, 0, 320, 480 };  // the whole of both display buffers

            ClearImage(&rect, 0, 0, 0);
            DrawSync(0);
            Task_kill(0);
            Task_kill(1);
            Task_kill(2);
            Snd_sys_init2();
            Main.Vloop = 2;
            Init_global();
            ClearOTagR(G.Ot0[G.Cbuf_id], 8);
            ClearOTagR(G.Ot1[G.Cbuf_id], 0x400);
            ClearOTagR(G.Ot2[G.Cbuf_id], 0x10);
            Task_lexecute(0, 0);    // overlay task 0, the title, in slot 0
            continue;
        }

        if (G.System_flg & SYS_DEBUG_STOP_MODE)
        {
            if (G.Padd2_trg & PAD_TRIANGLE)
            {
                Step_mode ^= 1;
            }

            if (Step_mode)
            {
                VSync(0);

                // R2 held: Step_ctr goes round 1 to 8, and the pass goes on when it is 1
                if (G.Padd1 & PAD_R2)
                {
                    Step_ctr = (Step_ctr & 7) + 1;

                    if (Step_ctr != 1)
                    {
                        continue;
                    }
                }
                else
                {
                    Step_ctr = 0;
                    continue;
                }
            }
        }

        Moji_mode_init();
        Scheduler();

        if (G.System_flg & SYS_FADE_OUT)
        {
            // no buffer swap: the display shows the buffer last drawn and the ordering table goes
            // into that same buffer, so what each pass draws builds up. That holds when the last
            // Swap_Cbuff swapped (it did not take its Bg_draw path). With the subtractive rate
            // that Game_loop's fade in leaves in fade 0, the picture darkens in steps of 0x10.
            // While this branch runs, the level of fade 0 is only a count of the passes left
            if (Fade_status(0))
            {
                DrawSync(0);
                PutDispEnv(&Main.Disp[G.Cbuf_id]);
                Main.Fade[0].Kido = 0x14;
                Main.Fade[0].T[G.Cbuf_id].r0 = 0x10;
                Main.Fade[0].T[G.Cbuf_id].g0 = 0x10;
                Main.Fade[0].T[G.Cbuf_id].b0 = 0x10;
            }

            AddPrim(G.Ot0[G.Cbuf_id], &Main.Fade[0].T[G.Cbuf_id]);
            AddPrim(G.Ot0[G.Cbuf_id], &Main.Fade[0].Dr_mode[G.Cbuf_id]);
            DrawSync(0);
            VSync(0);
            DrawOTag(&G.Ot0[G.Cbuf_id][7]);

            if (--Main.Fade[0].Kido < 0)
            {
                G.System_flg &= ~SYS_FADE_OUT;
            }
        }
        else
        {
            Curtain_trans();
            Prim_trans_moji();
            System_trans();
            Swap_Cbuff();
        }
    }
}

VOID Init_system(VOID)
{
    ResetCallback();
    SetGraphDebug(0);
    InitGeom();
    SetGeomOffset(160, 120);
    Init_device();
    InitCARD(1);
    StartCARD();
    _bu_init();
    ChangeClearPAD(0);
    Card_event_set();
    SetDefDrawEnv(&Main.Draw[0], 0, 0, 320, 240);
    SetDefDrawEnv(&Main.Draw[1], 0, 240, 320, 240);
    // two buffers, at y 0 and 240 of VRAM: while one is drawn into, the other is displayed
    SetDefDispEnv(&Main.Disp[0], 0, 240, 320, 240);
    SetDefDispEnv(&Main.Disp[1], 0, 0, 320, 240);
    Main.Draw[0].dfe = Main.Draw[1].dfe = 1;    // allow drawing into the displayed area
    // semi-transparency rate 2: the curtain strips are subtracted from the picture
    SetDrawMode(&Curtain_Dm[0], 0, 0, getTPage(1, 2, 0, 0), 0);
    SetDrawMode(&Curtain_Dm[1], 0, 0, getTPage(1, 2, 0, 0), 0);
    Moji_init();
    ResetGraph(0);
    Init_global();
    G.Cbuf_id = 0;
    Task_execute(0, Init_main);
}

VOID Init_main(VOID)
{
    INT i;                          // fade, then curtain strip
    INT j;                          // display buffer

    Vram_clr(0, 0, 0x400, 0x200);
    SetDispMask(1);
    Snd_sys_init();
    Bg_set_mode(BG_MODE_CLEAR, 0);

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 2; j++)
        {
            Main.Fade[i].T[j].w = 320;
            Main.Fade[i].T[j].x0 = 0;
            Main.Fade[i].T[j].y0 = 0;
            Main.Fade[i].T[j].h = 240;
            SetTile(&Main.Fade[i].T[j]);
            SetSemiTrans(&Main.Fade[i].T[j], 1);
            setRGB0(&Main.Fade[i].T[j], 0, 0, 0);
        }

        // rate 1, green and blue (mask 3); each fade starts off
        Fade_set((UCHAR)i | 0x100, 0x100, 3, 0);
        Fade_off(i);
    }

    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            SetPolyF4(&Curtain[i][j]);
            SetSemiTrans(&Curtain[i][j], 1);
        }
    }

    Cd_read(TEX_TIM, RDTFile, 1, "TEX TIM");
    *(USHORT*)&G.Ctpage = 0x1B;    // Ctpage = texture page 27, Cclut = CLUT row 0
    Mapping_tim((ULONG*)RDTFile);
    Cd_read(ST_00_TIM, RDTFile, 0);
    *(USHORT*)&G.Ctpage = 0x41A;    // texture page 26, CLUT row 4
    Mapping_tim((ULONG*)RDTFile);
    Trans_work_init();
    Line_work_init();
    Main.Vloop = 2;
    Task_lchain(0);
}

VOID Init_device(VOID)
{
    PadInit(0);
    DecDCTReset(0);
    Cd_init();
}

VOID Swap_Cbuff(VOID)
{
    DrawSync(0);

    if (Door_time_disp)
    {
        // seconds, then the tenth: hundredths of a second plus 5, over 10. From 95 hundredths on
        // this prints 10 and the seconds are not carried
        Print8(0xE000F0, 0, "Door:%2d.", (ULONG)Door_time_ctr / 60);
        Print8(0xE00130, 0, "%d", (((ULONG)Door_time_ctr * 10 / 6) % 100 + 5) / 10);
        Door_time_disp--;
    }

    VSync(Main.Vloop);
    Snd_se_call();
    PutDrawEnv(&Main.Draw[G.Cbuf_id]);
    PutDispEnv(&Main.Disp[G.Cbuf_id]);

    if (!(G.Status_flg & STAT_BG_HOLD) && G.SaveData.Cut_no != G.Next_cut_no)
    {
        Main.Bg_chg_flg = 1;
    }

    if (Main.Bg_mode == BG_MODE_PICTURE)
    {
        if (Main.Bg_chg_flg && !(G.System_flg & SYS_BG_DRAW_HOLD))
        {
            // this pass's ordering tables are not drawn and the buffers are not swapped
            Bg_draw();
            goto end;
        }

        Bg_image_load((G.Cbuf_id != 0) ? 240 : 0);
    }

    Main.Disp[G.Cbuf_id].isrgb24 = 0;
    // reverse ordering tables are drawn from their last entry down: Ot2, then Ot1, then Ot0 on top
    DrawOTag(&G.Ot2[G.Cbuf_id][15]);
    DrawOTag(&G.Ot1[G.Cbuf_id][0x3FF]);
    DrawOTag(&G.Ot0[G.Cbuf_id][7]);
    G.Cbuf_id ^= 1;

end:
    if (!(G.System_flg & SYS_BG_DRAW_HOLD))
    {
        Main.Bg_chg_flg = 0;
    }
}

VOID Bg_set_mode(ULONG Mode, ULONG Rgb)
{
    Main.Bg_mode = Mode;

    if (Mode == BG_MODE_CLEAR)
    {
        Main.Draw[0].r0 = Rgb;
        Main.Draw[0].g0 = Rgb >> 8;
        Main.Draw[0].b0 = Rgb >> 16;
        Main.Draw[1].r0 = Rgb;
        Main.Draw[1].g0 = Rgb >> 8;
        Main.Draw[1].b0 = Rgb >> 16;
        Main.Draw[0].isbg = Main.Draw[1].isbg = 1;
    }
    else
    {
        Main.Draw[0].isbg = Main.Draw[1].isbg = 0;
    }
}

ULONG Bg_get_mode(VOID)
{
    return Main.Draw[0].r0 + (Main.Draw[0].g0 << 8) + (Main.Draw[0].b0 << 16) | (Main.Bg_mode << 24);
}

VOID Fade_adjust(ULONG No, ULONG Kido, ULONG Rgb, RECT* Rect)
{
    FADE* pF = &Main.Fade[No];      // the fade

    if (pF->Add)
    {
        // a rising fade starts at 0, a falling one at the full level
        pF->Kido = (pF->Add <= 0) ? 0x7FFF : 0;
    }
    else
    {
        pF->Kido = Kido;

        if (Rect)
        {
            // x and y, then w and h, each pair as one word
            *(ULONG*)&pF->T[0].x0 = *(ULONG*)&Rect->x;
            *(ULONG*)&pF->T[1].x0 = *(ULONG*)&Rect->x;
            *(ULONG*)&pF->T[0].w = *(ULONG*)&Rect->w;
            *(ULONG*)&pF->T[1].w = *(ULONG*)&Rect->w;
        }
    }
}

VOID Fade_off(ULONG No)
{
    Main.Fade[No].Kido = -1;
}

ULONG Fade_status(ULONG No)
{
    return Main.Fade[No].Kido < 0;
}

VOID Fade_set(USHORT A0, SHORT Add, ULONG Mask, ULONG Pri)
{
    FADE* pF = &Main.Fade[(UCHAR)A0];  // the fade

    pF->Add = Add;
    pF->Hrate = A0 >> 8;
    pF->Pri = Pri;
    pF->Mask_r = (Mask & FADE_MASK_RED) ? 0xFF : 0;
    pF->Mask_g = (Mask & FADE_MASK_GREEN) ? 0xFF : 0;
    pF->Mask_b = (Mask & FADE_MASK_BLUE) ? 0xFF : 0;
    SetDrawMode(&pF->Dr_mode[0], 1, 0, pF->Hrate << 5, 0);    // the rate is texture page bits 5-6
    SetDrawMode(&pF->Dr_mode[1], 1, 0, pF->Hrate << 5, 0);
}

VOID System_trans(VOID)
{
    LONG i;                         // fades left, counting down from 4
    LONG mask;                      // brightness level
    FADE* pF = Main.Fade;           // the fade

    for (i = 4; i > 0; pF++, i--)
    {
        if (pF->Kido >= 0)
        {
            mask = pF->Kido >> 7;
            pF->T[G.Cbuf_id].r0 = mask & pF->Mask_r;
            pF->T[G.Cbuf_id].g0 = mask & pF->Mask_g;
            pF->T[G.Cbuf_id].b0 = mask & pF->Mask_b;
            pF->Kido += pF->Add;

            if (i < 2)    // the last one, fade 3
            {
                AddPrim(&G.Ot2[G.Cbuf_id][pF->Pri], &pF->T[G.Cbuf_id]);
                AddPrim(&G.Ot2[G.Cbuf_id][pF->Pri], &pF->Dr_mode[G.Cbuf_id]);
            }
            else
            {
                AddPrim(&G.Ot0[G.Cbuf_id][pF->Pri], &pF->T[G.Cbuf_id]);
                AddPrim(&G.Ot0[G.Cbuf_id][pF->Pri], &pF->Dr_mode[G.Cbuf_id]);
            }
        }
    }
}

VOID Curtain_trans(VOID)
{
    if (G.Status_flg & STAT_CINESCO)
    {
        if (Main.Curtain_kido < 0xF0)
        {
            Main.Curtain_kido += 0x10;
        }
    }
    else if (Main.Curtain_kido >= 0x10)
    {
        Main.Curtain_kido -= 0x10;
    }

    Curtain[0][G.Cbuf_id].b0 = Curtain[0][G.Cbuf_id].g0 = Curtain[0][G.Cbuf_id].r0 = Main.Curtain_kido;
    Curtain[1][G.Cbuf_id].b0 = Curtain[1][G.Cbuf_id].g0 = Curtain[1][G.Cbuf_id].r0 = Main.Curtain_kido;

    if (!(G.System_flg & SYS_DOOR_INIT) && Main.Curtain_kido)
    {
        AddPrim(&G.Ot0[G.Cbuf_id][4], &Curtain[0][G.Cbuf_id]);
        AddPrim(&G.Ot0[G.Cbuf_id][4], &Curtain[1][G.Cbuf_id]);
        AddPrim(&G.Ot0[G.Cbuf_id][4], &Curtain_Dm[G.Cbuf_id]);
    }
}

VOID Bg_draw(VOID)
{
    static RECT Rect = { 0, 0, 320, 240 };  // VRAM area of the background
    USHORT (*pBsize)[16];           // background sizes by room and cut
    LONG i;                         // offset of the compressed texture, then of its next 0x400 bytes
    USHORT Tpage_clut;              // G.Ctpage and G.Cclut saved over Mapping_tim

    if (Main.Bg_chg_flg != 2)
    {
        G.SaveData.Cut_no_old = G.SaveData.Cut_no;
        G.SaveData.Cut_no = G.Next_cut_no;
        G.Cccut = Ccut_serach(G.SaveData.Cut_no);

        if (!(G.System_flg & SYS_PSP_TRANS))
        {
            Psp_set();
        }

        pBsize = (USHORT (*)[16])pBs_size;

        if (G.System_flg & SYS_BS_READ_SKIP)
        {
            G.System_flg &= ~SYS_BS_READ_SKIP;
        }
        else
        {
            Cd_rd_ctrl.Check_sum_flg = 2;
            Cd_rd_ctrl.Fsize = pBsize[G.SaveData.Room_no][G.SaveData.Cut_no];
            Cd_rd_ctrl.Fno = Rdt_tbl[G.SaveData.Stage_no][G.SaveData.Room_no] - 1;
            Cd_rd_ctrl.Fsector = (floc[Cd_rd_ctrl.Fno].sec_high << 16) + floc[Cd_rd_ctrl.Fno].sector
                                + G.SaveData.Cut_no * 32;
            Cd_read_adr(BG_BS_BUF, 0, "BS");
            Cd_rd_ctrl.Check_sum_flg = 0;
        }

        // when the data's last word is not 0, it holds a compressed TIM, at the offset that the
        // word before gives. Desld takes it through the scratchpad 0x400 bytes at a time. The TIM
        // goes to texture page 21 and CLUT row 0, which the priority sprites use (Psp_trans)
        if (*(LONG*)(BG_BS_BUF + pBsize[G.SaveData.Room_no][G.SaveData.Cut_no] - 4))
        {
            Desld_init(BG_TIM_BUF);
            i = *(LONG*)(BG_BS_BUF + pBsize[G.SaveData.Room_no][G.SaveData.Cut_no] - 8);

            do
            {
                memcpy16((VOID*)ScratchPad, BG_BS_BUF + i, 0x400);
                i += 0x400;
            } while (!Desld_proc());

            Tpage_clut = *(USHORT*)&G.Ctpage;
            *(USHORT*)&G.Ctpage = 0x15;
            Mapping_tim(BG_TIM_BUF);
            *(USHORT*)&G.Ctpage = Tpage_clut;
        }
    }

    Rect.y = (G.Cbuf_id != 0) ? 240 : 0;
    Mdec_decode_load(&Rect, BG_BS_BUF, BG_DCT_IN_BUF, BG_IMG_BUF, 0);
    // read the picture back: BG_IMG_BUF is TIMFile, from which Bg_image_load redraws it
    StoreImage(&Rect, BG_IMG_BUF);
    SetGeomScreen(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR >> 7);    // ViewR is distance * 128
    Set_view(&G.pRoom->pRcut[G.SaveData.Cut_no]);
    Main.Bg_chg_flg = 0;
}

VOID Init_global(VOID)
{
    UCHAR unused[16];               // unused

    // these three are in SaveData, which the second Memclr below clears again
    G.SaveData.Cut_no_old = -1;
    G.SaveData.Room_no_old = -1;
    G.SaveData.Key_idx = 0;
    Memclr(&G.System_flg, 7);    // 7 words: System_flg to Room_player_flg
    Memclr(&G.nSce_aot, 0x98E);    // 0x98E words: from nSce_aot to the end of G
    DbgMenu_wk.Menu_flg = 0;
    DbgMenu_wk.Menu_no = 0;
    DbgMenu_wk.J_stage = 0;
    DbgMenu_wk.J_room[0] = 0;
    DbgMenu_wk.J_room[1] = 0;
    DbgMenu_wk.J_room[2] = 0;
    DbgMenu_wk.J_room[3] = 0;
    DbgMenu_wk.J_room[4] = 0;
    DbgMenu_wk.J_room[5] = 0;
    G.System_flg |= SYS_DEBUG_STOP_MODE;
    G.System_flg |= SYS_DEBUG_MENU_GATE;
}
