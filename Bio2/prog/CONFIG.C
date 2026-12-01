/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CONFIG.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "CD.H"
#include "CONFIG.H"
#include "MOJIDISP.H"
#include "MONITOR.H"
#include "SCE_AT.H"
#include "SND.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
CONFIG_WORK* pCfg_scr_work; // the option screen's work
UCHAR Cfg_unk_7[4];         // unknown; no code names it

// pad bits (PAD_*, CONTROLLER.H). Entries 0-11 are those of buttons 0-11. Read by action - 2,
// entries 12-23 are those of actions 14-25. The buttons and actions are listed in CONFIG.H
USHORT Cfg_pad_data[24] =
{
    0x0001,    // 0 //
    0x0004,    // 1 //
    0x1000,    // 2 //
    0x8000,    // 3 //
    0x2000,    // 4 //
    0x4000,    // 5 //
    0x0002,    // 6 //
    0x0008,    // 7 //
    0x0010,    // 8 //
    0x0080,    // 9 //
    0x0020,    // 10 //
    0x0040,    // 11 //
    0x1000,    // 12 //
    0x4000,    // 13 //
    0x2000,    // 14 //
    0x8000,    // 15 //
    0x0004,    // 16 //
    0x0001,    // 17 //
    0x0010,    // 18 //
    0x0080,    // 19 //
    0x0020,    // 20 //
    0x0040,    // 21 //
    0x0008,    // 22 //
    0x0002     // 23 //
};

// Print8 strings of actions 18 to 25 (the buttons L1 to R2 of the list in CONFIG.H)
UCHAR* Cfg_str_tbl[8] =
{
    (UCHAR*)")",    // 0 //
    (UCHAR*)"'",    // 1 //
    (UCHAR*)"+",    // 2 //
    (UCHAR*)".",    // 3 //
    (UCHAR*)",",    // 4 //
    (UCHAR*)"-",    // 5 //
    (UCHAR*)"*",    // 6 //
    (UCHAR*)"("     // 7 //
};

// the three preset assignments, in the form of Cfg_key. The game keys of preset n itself come
// from Key_type entry n (PAD.C)
UCHAR Cfg_type_tbl[3][16] =
{
    { 0x07, 0x07, 0x00, 0x03, 0x02, 0x01, 0x07, 0x06, 0x07, 0x04, 0x07, 0x05, 0x0E, 0x0F, 0x15, 0x17 },    // 0 //
    { 0x07, 0x07, 0x00, 0x03, 0x02, 0x01, 0x07, 0x06, 0x07, 0x07, 0x04, 0x05, 0x0E, 0x0F, 0x16, 0x17 },    // 1 //
    { 0x07, 0x03, 0x00, 0x07, 0x07, 0x01, 0x06, 0x02, 0x07, 0x07, 0x04, 0x05, 0x0E, 0x0F, 0x16, 0x17 }     // 2 //
};

// the assignment being edited (CONFIG.H); it starts as preset 0. No code rebuilds it from
// G.SaveData, so loading a save leaves it as it was
UCHAR Cfg_key[16] =
{
    0x07,    // 0 //
    0x07,    // 1 //
    0x00,    // 2 //
    0x03,    // 3 //
    0x02,    // 4 //
    0x01,    // 5 //
    0x07,    // 6 //
    0x06,    // 7 //
    0x07,    // 8 //
    0x04,    // 9 //
    0x07,    // 10 //
    0x05,    // 11 //
    0x0E,    // 12 //
    0x0F,    // 13 //
    0x15,    // 14 //
    0x17     // 15 //
};

// x offset of each action's name
UCHAR Cfg_name_ofs[20] =
{
    0x16,    // 0 //
    0x16,    // 1 //
    0x0F,    // 2 //
    0x0F,    // 3 //
    0x02,    // 4 //
    0x09,    // 5 //
    0x0F,    // 6 //
    0x0F,    // 7 //
    0x00,    // 8 //
    0x00,    // 9 //
    0x00,    // 10 //
    0x00,    // 11 //
    0x00,    // 12 //
    0x00,    // 13 //
    0x00,    // 14 //
    0x00,    // 15 //
    0x00,    // 16 //
    0x00,    // 17 //
    0x00,    // 18 //
    0x00     // 19 //
};

// cursor stops of the 16 entries of Cfg_key on the key list: buttons 0-5 on the left and 6-11 on
// the right, each six laid out in rows, and the four keys below them
CFG_POS Cfg_key_pos[16] =
{
    {  31,  52 },    // 0 //
    {  31,  71 },    // 1 //
    {  46,  91 },    // 2 //
    {   9, 111 },    // 3 //
    {  84, 111 },    // 4 //
    {  46, 131 },    // 5 //
    { 217,  52 },    // 6 //
    { 217,  71 },    // 7 //
    { 203,  91 },    // 8 //
    { 164, 111 },    // 9 //
    { 239, 111 },    // 10 //
    { 203, 131 },    // 11 //
    { 137, 182 },    // 12 //
    { 137, 200 },    // 13 //
    { 281, 182 },    // 14 //
    { 281, 200 }     // 15 //
};

// cursor stops of the top menu
CFG_POS Cfg_top_pos[3] =
{
    { 147,  24 },    // 0 //
    { 198,  24 },    // 1 //
    { 248,  24 }     // 2 //
};

// cursor stops of the preset menu
CFG_POS Cfg_type_pos[5] =
{
    { 147,  24 },    // 0 //
    { 164,  24 },    // 1 //
    { 181,  24 },    // 2 //
    { 198,  24 },    // 3 //
    { 248,  24 }     // 4 //
};

// x of each line of the eight-action list, from its left edge
UCHAR Cfg_list_x[8] =
{
    0x22,    // 0 //
    0x22,    // 1 //
    0x1A,    // 2 //
    0x1A,    // 3 //
    0x0D,    // 4 //
    0x15,    // 5 //
    0x1A,    // 6 //
    0x1A     // 7 //
};

// y of each line of an action list
UCHAR Cfg_list_y[8] =
{
    0x37,    // 0 //
    0x47,    // 1 //
    0x57,    // 2 //
    0x67,    // 3 //
    0x77,    // 4 //
    0x87,    // 5 //
    0x97,    // 6 //
    0xA7     // 7 //
};

// routines of the screen
VOID (*Cfg_rtn_tbl[3])(VOID) =
{
    Config_init,    // 0 //
    Config_main,    // 1 //
    Config_exit     // 2 //
};

// the menus
VOID (*Cfg_menu_tbl[3])(VOID) =
{
    Config_padd_opt,    // 0 //
    Config_padd_con,    // 1 //
    Config_padd_snd     // 2 //
};

// steps of the key assignment menu
VOID (*Cfg_step_tbl[2])(VOID) =
{
    Config_con_type,    // 0 //
    Config_con_key      // 1 //
};

VOID Config(VOID)
{
    pCfg_scr_work = CNF_WORK_ADDR;
    pCfg_scr_work->Rtn_no = pCfg_scr_work->Menu_no = pCfg_scr_work->Step_no = pCfg_scr_work->Sub_no = 0;
    for (;;)
    {
        pCfg_scr_work->pSprt = pCfg_scr_work->Sprt[G.Cbuf_id];
        Cfg_rtn_tbl[pCfg_scr_work->Rtn_no]();
        addPrim(&G.Ot0[G.Cbuf_id][6], &pCfg_scr_work->Mode[G.Cbuf_id][0]);
        addPrim(&G.Ot0[G.Cbuf_id][3], &pCfg_scr_work->Mode[G.Cbuf_id][1]);
        Task_sleep(1);
    }
}

VOID Config_init(VOID)
{
    USHORT Clut;                    // CLUT id of the sprites
    ULONG i;                        // packet index

    pCfg_scr_work->Rtn_no++;
    Task_suspend(0);    // the task that opened the screen waits until Config_exit
    Cd_read(CONFIG_TIM, CNF_TIM_ADDR, 0, "Config.tim");
    *(USHORT*)&G.Ctpage = 0x15;    // Ctpage = texture page 21, at VRAM (320, 256); CLUT row 0
    Mapping_tim(CNF_TIM_ADDR);
    // C_back.tim stays in the buffer that Bg_image_load draws from; 1: skip its TIM header
    Bg_image_set(0x140, 0xF0, 1);
    Cd_read(C_BACK2_TIM, CNF_TIM_ADDR, 0, "C_back.tim");
    // 8-bit texture page (320, 256), semi-transparency rate 0 (half and half)
    SetDrawMode(&pCfg_scr_work->Mode[0][0], 0, 0, GetTPage(1, 0, 0x140, 0x100), 0);
    pCfg_scr_work->Mode[1][0] = pCfg_scr_work->Mode[0][1] = pCfg_scr_work->Mode[1][1] = pCfg_scr_work->Mode[0][0];

    // the cursor tiles: blue bar, yellow key list bar, blue list cursor
    SetTile(&pCfg_scr_work->Cur[0][0]);
    pCfg_scr_work->Cur[0][0].r0 = 0;
    pCfg_scr_work->Cur[0][0].g0 = 0;
    pCfg_scr_work->Cur[0][0].b0 = 0x80;
    setSemiTrans(&pCfg_scr_work->Cur[0][0], 1);
    pCfg_scr_work->Cur[1][0] = pCfg_scr_work->Cur[0][0];

    SetTile(&pCfg_scr_work->Cur[0][1]);
    pCfg_scr_work->Cur[0][1].r0 = 0xC0;
    pCfg_scr_work->Cur[0][1].g0 = 0xC0;
    pCfg_scr_work->Cur[0][1].b0 = 0;
    setSemiTrans(&pCfg_scr_work->Cur[0][1], 1);
    pCfg_scr_work->Cur[1][1] = pCfg_scr_work->Cur[0][1];

    SetTile(&pCfg_scr_work->Cur[0][2]);
    pCfg_scr_work->Cur[0][2].r0 = 0;
    pCfg_scr_work->Cur[0][2].g0 = 0;
    pCfg_scr_work->Cur[0][2].b0 = 0xC0;
    setSemiTrans(&pCfg_scr_work->Cur[0][2], 1);
    pCfg_scr_work->Cur[1][2] = pCfg_scr_work->Cur[0][2];

    // black and semi-transparent: what is behind them is shown at half brightness
    for (i = 0; i < 4; i++)
    {
        SetTile(&pCfg_scr_work->Back[0][i]);
        i[pCfg_scr_work->Back[0]].r0 = 0;
        i[pCfg_scr_work->Back[0]].g0 = 0;
        i[pCfg_scr_work->Back[0]].b0 = 0;
        setSemiTrans(&pCfg_scr_work->Back[0][i], 1);
        pCfg_scr_work->Back[1][i] = pCfg_scr_work->Back[0][i];
    }

    Clut = GetClut(0, 0x1E0);
    for (i = 0; i < 5; i++)
    {
        SetSprt(&pCfg_scr_work->Sprt[0][i]);
        i[pCfg_scr_work->Sprt[0]].r0 = 0x80;
        i[pCfg_scr_work->Sprt[0]].g0 = 0x80;
        i[pCfg_scr_work->Sprt[0]].b0 = 0x80;
        pCfg_scr_work->Sprt[0][i].clut = Clut;
        pCfg_scr_work->Sprt[1][i] = pCfg_scr_work->Sprt[0][i];
    }

    // fade in from black (subtractive); the step sets the start level, so 0x2200 is not used
    Fade_set(0x200, -6144, 7, 3);
    Fade_adjust(0, 0x2200, 0x101010, 0);
}

VOID Config_main(VOID)
{
    Cfg_menu_tbl[pCfg_scr_work->Menu_no]();
    Config_back_trans();
    Config_key_trans();
}

VOID Config_exit(VOID)
{
    ULONG i;                        // entry of Cfg_key

    Fade_set(0x200, 6144, 7, 3);
    Fade_adjust(0, 0x200, 0x101010, 0);
    while (Fade_status(0) == 0)
    {
        Config_back_trans();
        addPrim(&G.Ot0[G.Cbuf_id][3], &pCfg_scr_work->Mode[G.Cbuf_id][0]);
        Config_key_trans();
        Task_sleep(1);
    }
    Fade_set(0x200, 0, 7, 0);    // hold the screen black
    Fade_adjust(0, 0x7FFF, 0xFFFFFF, 0);
    Task_sleep(1);

    // Pad_conv is indexed by game key bit (KEY_*, CONTROLLER.H). Each action of buttons 0-11
    // gives its pad bits to one key: up to key 0, right to 1, down to 2, left to 3, fire and
    // inspect to 6 and 7, aim to 8, run to 9. A key whose action no button holds keeps its bits
    for (i = 0; i < 16; i++)
    {
        switch (Cfg_key[i])
        {
        case 0:
            G.SaveData.Pad_conv[0] = Cfg_pad_data[i];
            break;
        case 2:
            G.SaveData.Pad_conv[1] = Cfg_pad_data[i];
            break;
        case 1:
            G.SaveData.Pad_conv[2] = Cfg_pad_data[i];
            break;
        case 3:
            G.SaveData.Pad_conv[3] = Cfg_pad_data[i];
            break;
        case 4:
            G.SaveData.Pad_conv[6] = G.SaveData.Pad_conv[7] = Cfg_pad_data[i];
            break;
        case 6:
            G.SaveData.Pad_conv[8] = Cfg_pad_data[i];
            break;
        case 5:
            G.SaveData.Pad_conv[9] = Cfg_pad_data[i];
            break;
        }
    }
    // entries 12-15: keys 4 and 5 (aim up and down), 14 (confirm) and 15 (cancel). The bits of
    // keys 10 to 13 are not changed here
    G.SaveData.Pad_conv[4] = Cfg_pad_data[Cfg_key[12] - 2];
    G.SaveData.Pad_conv[5] = Cfg_pad_data[Cfg_key[13] - 2];
    G.SaveData.Pad_conv[14] = Cfg_pad_data[Cfg_key[14] - 2];
    G.SaveData.Pad_conv[15] = Cfg_pad_data[Cfg_key[15] - 2];

    if (G.System_flg & SYS_IN_GAME)
    {
        Main.Bg_chg_flg = 1;
        Bg_image_set(0x140, 0xF0, 0);
    }
    Task_signal(0);
    Task_exit();
}

VOID Config_padd_opt(VOID)
{
    switch (pCfg_scr_work->Step_no)
    {
    case 0:    // set up
        pCfg_scr_work->Step_no++;
        pCfg_scr_work->Cur_type = 1;
        pCfg_scr_work->pCur_pos = Cfg_top_pos;
        pCfg_scr_work->Cursor = 0;
        break;
    case 1:    // choose
        if (G.Padd1_trg & PAD_LEFT)
        {
            pCfg_scr_work->Cursor--;
        }
        if (G.Padd1_trg & PAD_RIGHT)
        {
            pCfg_scr_work->Cursor++;
        }
        if (pCfg_scr_work->Cursor > 2)
        {
            pCfg_scr_work->Cursor = 0;
        }
        else if (pCfg_scr_work->Cursor < 0)
        {
            pCfg_scr_work->Cursor = 2;
        }
        if (G.Padd1_trg & (PAD_CIRCLE | PAD_SQUARE))
        {
            pCfg_scr_work->Step_no++;
        }
        break;
    case 2:    // go to the menu chosen, or leave the screen
        if (pCfg_scr_work->Cursor == 2)
        {
            pCfg_scr_work->Rtn_no++;
            pCfg_scr_work->Menu_no = pCfg_scr_work->Step_no = 0;
        }
        else
        {
            pCfg_scr_work->Menu_no = pCfg_scr_work->Cursor + 1;
            pCfg_scr_work->Step_no = 0;
        }
        break;
    }
    Config_cursor_trans();
}

VOID Config_padd_con(VOID)
{
    Config_con_head_trans();
    Cfg_step_tbl[pCfg_scr_work->Step_no]();
}

VOID Config_con_type(VOID)
{
    ULONG i;                        // entry of Cfg_key

    switch (pCfg_scr_work->Sub_no)
    {
    case 0:    // entry from the top menu: cursor on the first preset
        pCfg_scr_work->Sub_no++;
        pCfg_scr_work->Cursor = 0;
        break;
    case 1:    // set up; the key list returns to here, with Cursor on the free assignment
        pCfg_scr_work->Sub_no++;
        pCfg_scr_work->Cur_type = 2;
        pCfg_scr_work->pCur_pos = Cfg_type_pos;
        break;
    case 2:    // choose
        if (G.Padd1_trg & PAD_X)
        {
            pCfg_scr_work->Menu_no = pCfg_scr_work->Step_no = pCfg_scr_work->Sub_no = 0;
        }
        else if (G.Padd1_trg & (PAD_CIRCLE | PAD_SQUARE))
        {
            switch (pCfg_scr_work->Cursor)
            {
            case 0:
            case 1:
            case 2:
                G.SaveData.Key_idx = pCfg_scr_work->Cursor;
                for (i = 0; i < 16; i++)
                {
                    Cfg_key[i] = Cfg_type_tbl[pCfg_scr_work->Cursor][i];
                }
                break;
            case 3:
                G.SaveData.Key_idx = 3;
                pCfg_scr_work->Step_no++;
                pCfg_scr_work->Sub_no = 0;
                break;
            case 4:
                pCfg_scr_work->Menu_no = 0;
                pCfg_scr_work->Step_no = pCfg_scr_work->Sub_no = 0;
                break;
            }
        }
        else if (G.Padd1_trg & PAD_LEFT)
        {
            pCfg_scr_work->Cursor--;
        }
        else if (G.Padd1_trg & PAD_RIGHT)
        {
            pCfg_scr_work->Cursor++;
        }
        if (pCfg_scr_work->Cursor > 4)
        {
            pCfg_scr_work->Cursor = 0;
        }
        if (pCfg_scr_work->Cursor < 0)
        {
            pCfg_scr_work->Cursor = 4;
        }
        break;
    }
    Config_cursor_trans();
}

VOID Config_con_key(VOID)
{
    switch (pCfg_scr_work->Sub_no)
    {
    case 0:    // set up
        pCfg_scr_work->Sub_no++;
        pCfg_scr_work->Cur_type = 3;
        pCfg_scr_work->pCur_pos = Cfg_key_pos;
        pCfg_scr_work->Cursor = 0;
        Config_key_cursor_trans();
        break;
    case 1:    // move over the key list
        Config_key_cursor_trans();
        if (G.Padd1_trg & (PAD_CIRCLE | PAD_SQUARE))
        {
            // on to step 2, the action list, or for entries 12 and up to step 3, the button list
            pCfg_scr_work->Sub_no++;
            pCfg_scr_work->Sel = 0;
            if (pCfg_scr_work->Cursor >= 12)
            {
                pCfg_scr_work->Sub_no++;
            }
        }
        else if (G.Padd1_trg & PAD_X)
        {
            pCfg_scr_work->Step_no = 0;
            pCfg_scr_work->Sub_no = 1;
            pCfg_scr_work->Cursor = 3;
        }
        // the cursor's moves follow Cfg_key_pos. In each group of six, two entries (3 and 4, 9
        // and 10) share a row. Up and down go through a column of one group and the two keys
        // below it, and wrap
        else if (G.Padd1_trg & PAD_UP)
        {
            switch (pCfg_scr_work->Cursor)
            {
            case 0:
                pCfg_scr_work->Cursor = 13;
                break;
            case 6:
                pCfg_scr_work->Cursor = 15;
                break;
            case 12:
                pCfg_scr_work->Cursor = 5;
                break;
            case 14:
                pCfg_scr_work->Cursor = 11;
                break;
            case 4:
            case 5:
            case 10:
            case 11:
                pCfg_scr_work->Cursor -= 2;
                break;
            default:
                pCfg_scr_work->Cursor--;
                break;
            }
        }
        else if (G.Padd1_trg & PAD_DOWN)
        {
            switch (pCfg_scr_work->Cursor)
            {
            case 5:
                pCfg_scr_work->Cursor = 12;
                break;
            case 11:
                pCfg_scr_work->Cursor = 14;
                break;
            case 15:
                pCfg_scr_work->Cursor = 6;
                break;
            case 13:
                pCfg_scr_work->Cursor = 0;
                break;
            case 3:
            case 9:
                pCfg_scr_work->Cursor += 2;
                break;
            default:
                pCfg_scr_work->Cursor++;
                break;
            }
        }
        // left and right go between the two sides; on the shared row the order is 3, 4, 9, 10,
        // wrapping
        else if (G.Padd1_trg & PAD_LEFT)
        {
            switch (pCfg_scr_work->Cursor)
            {
            case 3:
                pCfg_scr_work->Cursor = 10;
                break;
            case 4:
            case 10:
                pCfg_scr_work->Cursor--;
                break;
            case 9:
                pCfg_scr_work->Cursor = 4;
                break;
            case 0:
            case 1:
            case 2:
            case 5:
                pCfg_scr_work->Cursor += 6;
                break;
            case 12:
            case 13:
                pCfg_scr_work->Cursor += 2;
                break;
            case 14:
            case 15:
                pCfg_scr_work->Cursor -= 2;
                break;
            default:
                pCfg_scr_work->Cursor -= 6;
                break;
            }
        }
        else if (G.Padd1_trg & PAD_RIGHT)
        {
            switch (pCfg_scr_work->Cursor)
            {
            case 0:
            case 1:
            case 2:
            case 5:
                pCfg_scr_work->Cursor += 6;
                break;
            case 4:
                pCfg_scr_work->Cursor = 9;
                break;
            case 3:
            case 9:
                pCfg_scr_work->Cursor++;
                break;
            case 10:
                pCfg_scr_work->Cursor = 3;
                break;
            case 12:
            case 13:
                pCfg_scr_work->Cursor += 2;
                break;
            case 14:
            case 15:
                pCfg_scr_work->Cursor -= 2;
                break;
            default:
                pCfg_scr_work->Cursor -= 6;
                break;
            }
        }
        break;
    case 2:    // the action list
        Config_key_cursor_trans();
        Config_act_list();
        if (G.Padd1_trg & (PAD_CIRCLE | PAD_SQUARE))
        {
            pCfg_scr_work->Sub_no--;
            Config_act_set();
        }
        if (G.Padd1_trg & PAD_X)
        {
            pCfg_scr_work->Sub_no--;
        }
        break;
    case 3:    // the button list
        Config_key_cursor_trans();
        Config_sub_list();
        if (G.Padd1_trg & (PAD_CIRCLE | PAD_SQUARE))
        {
            pCfg_scr_work->Sub_no -= 2;
            Config_sub_set();
        }
        if (G.Padd1_trg & PAD_X)
        {
            pCfg_scr_work->Sub_no -= 2;
        }
        break;
    }
    Config_cursor_trans();
}

VOID Config_padd_snd(VOID)
{
    SPRT* p;                        // next free sprite

    // two copies of one sprite, behind the two choices
    p = pCfg_scr_work->pSprt;
    p->w = 88;
    p->h = 18;
    p->x0 = 116;
    p->y0 = 51;
    p->u0 = 0;
    p->v0 = 0xE8;
    addPrim(&G.Ot0[G.Cbuf_id][6], p);
    p++;
    p->w = 88;
    p->h = 18;
    p->x0 = 116;
    p->y0 = 70;
    p->u0 = 0;
    p->v0 = 0xE8;
    addPrim(&G.Ot0[G.Cbuf_id][6], p);
    p++;

    switch (pCfg_scr_work->Step_no)
    {
    case 0:    // set up
        pCfg_scr_work->Step_no++;
        pCfg_scr_work->Sound = G.SaveData.Sound_mode;
        pCfg_scr_work->Cur_type = 4;
        break;
    case 1:    // choose
        if (G.Padd1_trg & PAD_X)
        {
            pCfg_scr_work->Step_no++;
        }
        else if (G.Padd1_trg & (PAD_CIRCLE | PAD_SQUARE))
        {
            pCfg_scr_work->Step_no++;
            G.SaveData.Sound_mode = pCfg_scr_work->Sound;
            Snd_sys_stereo(pCfg_scr_work->Sound);
        }
        else if (G.Padd1_trg & (PAD_UP | PAD_DOWN))
        {
            pCfg_scr_work->Sound ^= 1;
        }
        break;
    case 2:    // back to the top menu's choosing step, the cursor on sound
        pCfg_scr_work->Menu_no = 0;
        pCfg_scr_work->Step_no = 1;
        pCfg_scr_work->Cur_type = 1;
        pCfg_scr_work->pCur_pos = Cfg_top_pos;
        pCfg_scr_work->Cursor = 1;
        break;
    }
    Config_cursor_trans();

    // message 12 is "STEREO" and 13 "MONO"; the current one is printed in colour 3 (attribute
    // bits 4-5), both at priority 4
    if (pCfg_scr_work->Sound)
    {
        Mess_print(119, 53, &mess_C00_data[mess_C00_ofs[12]], 0x34);
        Mess_print(131, 71, &mess_C00_data[mess_C00_ofs[13]], 4);
    }
    else
    {
        Mess_print(119, 53, &mess_C00_data[mess_C00_ofs[12]], 4);
        Mess_print(131, 71, &mess_C00_data[mess_C00_ofs[13]], 0x34);
    }
    pCfg_scr_work->pSprt = p;
}

VOID Config_cursor_trans(VOID)
{
    TILE* pTile;                    // this buffer's cursor bar
    CFG_POS* pPos;                  // position of the cursor stop

    pTile = &pCfg_scr_work->Cur[G.Cbuf_id][0];
    pPos = &pCfg_scr_work->pCur_pos[pCfg_scr_work->Cursor];
    switch (pCfg_scr_work->Cur_type)
    {
    case 3:
    case 4:    // key list and sound menu: a fixed bar at the second place of the top line
        pTile->w = 48;
        pTile->h = 16;
        pTile->x0 = Cfg_top_pos[1].x;
        pTile->y0 = Cfg_top_pos[1].y;
        break;
    case 2:    // preset menu: the three presets get a narrow bar
        if (pCfg_scr_work->Cursor < 3)
        {
            pTile->w = 16;
            pTile->h = 16;
            pTile->x0 = pPos->x;
            pTile->y0 = pPos->y;
            break;
        }
        // falls through
    default:
        pTile->w = 48;
        pTile->h = 16;
        pTile->x0 = pPos->x;
        pTile->y0 = pPos->y;
        break;
    }
    addPrim(&G.Ot0[G.Cbuf_id][5], pTile);
}

VOID Config_key_cursor_trans(VOID)
{
    TILE* pTile;                    // this buffer's second cursor bar
    CFG_POS* pPos;                  // position of the cursor stop

    pTile = &pCfg_scr_work->Cur[G.Cbuf_id][1];
    pPos = &pCfg_scr_work->pCur_pos[pCfg_scr_work->Cursor];
    if (pCfg_scr_work->Cur_type == 3 && pCfg_scr_work->Cursor >= 12)
    {
        pTile->w = 16;
        pTile->h = 16;
    }
    else
    {
        pTile->w = 72;
        pTile->h = 16;
    }
    pTile->x0 = pPos->x;
    pTile->y0 = pPos->y;
    addPrim(&G.Ot0[G.Cbuf_id][5], pTile);
}

VOID Config_con_head_trans(VOID)
{
    SPRT* p;                        // next free sprite

    p = pCfg_scr_work->pSprt;
    p->w = 50;
    p->x0 = 147;
    p->h = 24;
    p->y0 = 16;
    p->u0 = 0;
    p->v0 = 0xC0;
    addPrim(&G.Ot0[G.Cbuf_id][6], p);
    p++;
    p->w = 48;
    p->x0 = 198;
    p->h = 16;
    p->y0 = 24;
    p->u0 = 0;
    p->v0 = 0xD8;
    addPrim(&G.Ot0[G.Cbuf_id][6], p);
    p++;
    pCfg_scr_work->pSprt = p;
}

VOID Config_act_set(VOID)
{
    UCHAR Key;                      // the chosen action
    INT i;                          // button number

    Key = pCfg_scr_work->Sel;
    if (Key == 7)
    {
        Cfg_key[pCfg_scr_work->Cursor] = 7;
    }
    else
    {
        i = 11;
        do
        {
            if (Key == Cfg_key[i])
            {
                Cfg_key[i] = Cfg_key[pCfg_scr_work->Cursor];
            }
        } while ((ULONG)i-- > 0);
        Cfg_key[pCfg_scr_work->Cursor] = Key;
    }
}

VOID Config_sub_set(VOID)
{
    UCHAR Key;                      // the chosen button, as a number from 14
    ULONG i;                        // entry of Cfg_key

    Key = pCfg_scr_work->Sel + 14;
    for (i = 12; i < 16; i++)
    {
        if (Key == Cfg_key[i])
        {
            Cfg_key[i] = Cfg_key[pCfg_scr_work->Cursor];
            break;
        }
    }
    Cfg_key[pCfg_scr_work->Cursor] = Key;
}

VOID Config_act_list(VOID)
{
    SPRT* p;                        // next free sprite
    TILE* pTile;                    // this buffer's cursor bars
    INT X;                          // left edge of the list
    ULONG i;                        // line of the list

    // buttons 0-5 are on the left of the screen and 6-11 on the right
    X = 187;
    if (pCfg_scr_work->Cursor >= 6)
    {
        X = 37;
    }
    p = pCfg_scr_work->pSprt;
    p->w = 96;
    p->h = 48;
    p->x0 = X;
    p->y0 = 35;
    p->u0 = 0;
    p->v0 = 0x30;
    addPrim(&G.Ot0[G.Cbuf_id][3], p);
    p++;
    p->w = 96;
    p->h = 112;
    p->x0 = X;
    p->y0 = 83;
    p->u0 = 0;
    p->v0 = 0x50;
    addPrim(&G.Ot0[G.Cbuf_id][3], p);
    p++;
    pCfg_scr_work->pSprt = p;

    for (i = 0; i < 8; i++)
    {
        Mess_print(X + Cfg_list_x[i], Cfg_list_y[i], &mess_C00_data[mess_C00_ofs[i]], 1);
    }

    if (G.Padd1_trg & PAD_UP)
    {
        pCfg_scr_work->Sel--;
    }
    if (G.Padd1_trg & PAD_DOWN)
    {
        pCfg_scr_work->Sel++;
    }
    if (pCfg_scr_work->Sel > 7)
    {
        pCfg_scr_work->Sel = 0;
    }
    if (pCfg_scr_work->Sel < 0)
    {
        pCfg_scr_work->Sel = 7;
    }

    pTile = &pCfg_scr_work->Cur[G.Cbuf_id][0];
    pTile[2].w = 72;
    pTile[2].h = 16;
    pTile[2].x0 = X + 12;
    pTile[2].y0 = pCfg_scr_work->Sel * 16 + 54;
    addPrim(&G.Ot0[G.Cbuf_id][1], &pTile[2]);
}

VOID Config_sub_list(VOID)
{
    SPRT* p;                        // next free sprite
    TILE* pTile;                    // this buffer's list cursor
    INT X;                          // left edge of the list
    INT Col_x;                      // x of the second column's strings
    ULONG i;                        // line of the list

    X = 187;
    p = pCfg_scr_work->pSprt;
    p->w = 32;
    p->h = 128;
    p->x0 = X;
    p->y0 = 35;
    p->u0 = 0x60;
    p->v0 = 0;
    addPrim(&G.Ot0[G.Cbuf_id][3], p);
    p++;
    p->w = 24;
    p->h = 128;
    p->x0 = 219;
    p->y0 = 35;
    p->u0 = 0x60;
    p->v0 = 0x80;
    addPrim(&G.Ot0[G.Cbuf_id][3], p);
    p++;
    pCfg_scr_work->pSprt = p;

    // the first column is actions 14-19: messages 14-17 name the four directions, and the
    // strings of actions 18 and 19 follow. The second column is actions 20-25
    Mess_print(200, 55, &mess_C00_data[mess_C00_ofs[14]], 1);
    Mess_print(200, 71, &mess_C00_data[mess_C00_ofs[15]], 1);
    Mess_print(200, 87, &mess_C00_data[mess_C00_ofs[16]], 1);
    Mess_print(200, 103, &mess_C00_data[mess_C00_ofs[17]], 1);
    Print8(0x7700C8, 0x81, Cfg_str_tbl[0], 0);
    Print8(0x8700C8, 0x81, Cfg_str_tbl[1], 0);
    for (i = 0, Col_x = 216; i < 6; i++)
    {
        Print8((Cfg_list_y[i] << 16) | Col_x, 0x81, Cfg_str_tbl[i + 2], 0);
    }

    // Sel 0-5 is the first column and 6-11 the second
    if (G.Padd1_trg & PAD_UP)
    {
        if (pCfg_scr_work->Sel == 0 || pCfg_scr_work->Sel == 6)
        {
            pCfg_scr_work->Sel += 5;
        }
        else
        {
            pCfg_scr_work->Sel--;
        }
    }
    else if (G.Padd1_trg & PAD_DOWN)
    {
        if (pCfg_scr_work->Sel == 5 || pCfg_scr_work->Sel == 11)
        {
            pCfg_scr_work->Sel -= 5;
        }
        else
        {
            pCfg_scr_work->Sel++;
        }
    }
    else if (G.Padd1_trg & (PAD_RIGHT | PAD_LEFT))
    {
        if (pCfg_scr_work->Sel < 6)
        {
            if (pCfg_scr_work->Sel < 0)
            {
                goto sub;
            }
            pCfg_scr_work->Sel += 6;
        }
        else
        {
sub:
            pCfg_scr_work->Sel -= 6;
        }
    }

    pTile = &pCfg_scr_work->Cur[G.Cbuf_id][2];
    pTile->w = 16;
    pTile->h = 16;
    if (pCfg_scr_work->Sel >= 6)
    {
        pTile->x0 = X + 28;
        pTile->y0 = pCfg_scr_work->Sel * 16 - 42;
    }
    else
    {
        pTile->x0 = X + 12;
        pTile->y0 = pCfg_scr_work->Sel * 16 + 54;
    }
    addPrim(&G.Ot0[G.Cbuf_id][1], pTile);
}

VOID Config_key_trans(VOID)
{
    ULONG i;                        // entry of Cfg_key
    ULONG Key;                      // the action it holds
    ULONG Color;                    // text colour, 3 for action 7 (nothing), else 0
    UCHAR* pKey;                    // read position in Cfg_key

    pKey = Cfg_key;
    for (i = 0; i < 16; i++)
    {
        Key = *pKey;
        Color = (Key == 7) ? 3 : 0;
        if (Key < 18)
        {
            pKey++;
            Mess_print(Cfg_key_pos[i].x + Cfg_name_ofs[Key], Cfg_key_pos[i].y + 1,
                         &mess_C00_data[mess_C00_ofs[Key]], (Color << 4) | 4);
        }
        else
        {
            pKey++;
            Print8(((Cfg_key_pos[i].y + 1) << 16) | Cfg_key_pos[i].x, 0x84, Cfg_str_tbl[Key - 18], 0);
        }
    }
    Mess_print(46, 183, &mess_C00_data[mess_C00_ofs[8]], 4);
    Mess_print(46, 201, &mess_C00_data[mess_C00_ofs[9]], 4);
    Mess_print(190, 183, &mess_C00_data[mess_C00_ofs[10]], 4);
    Mess_print(190, 201, &mess_C00_data[mess_C00_ofs[11]], 4);
}

VOID Config_back_trans(VOID)
{
    TILE* p;                        // this buffer's next rectangle

    p = pCfg_scr_work->Back[G.Cbuf_id];
    switch (pCfg_scr_work->Cur_type)
    {
    case 1:
    case 2:    // everything below the top line
        p->w = 320;
        p->h = 192;
        p->x0 = 0;
        p->y0 = 48;
        addPrim(&G.Ot0[G.Cbuf_id][3], p);
        break;
    case 4:    // all but the place of the two sound choices: three rectangles, and case 3's
        p->w = 116;
        p->h = 192;
        p->x0 = 0;
        p->y0 = 48;
        addPrim(&G.Ot0[G.Cbuf_id][3], p);
        p++;
        p->w = 88;
        p->h = 152;
        p->x0 = 116;
        p->y0 = 88;
        addPrim(&G.Ot0[G.Cbuf_id][3], p);
        p++;
        p->w = 116;
        p->h = 192;
        p->x0 = 204;
        p->y0 = 48;
        addPrim(&G.Ot0[G.Cbuf_id][3], p);
        p++;
        // falls through
    case 3:    // the top line
        p->w = 320;
        p->h = 48;
        p->x0 = 0;
        p->y0 = 0;
        addPrim(&G.Ot0[G.Cbuf_id][3], p);
        break;
    default:
        p = 0;    // no effect
        return;
    }
    p = 0;    // no effect
}

VOID Config_key_default(VOID)
{
    G.SaveData.Key_idx = 0;
    G.Key = 0;
    // the pad bits of game keys 0-15
    G.SaveData.Pad_conv[0] = 0x1000;
    G.SaveData.Pad_conv[1] = 0x2000;
    G.SaveData.Pad_conv[2] = 0x4000;
    G.SaveData.Pad_conv[3] = 0x8000;
    G.SaveData.Pad_conv[4] = 0x1000;
    G.SaveData.Pad_conv[5] = 0x4000;
    G.SaveData.Pad_conv[6] = 0x80;
    G.SaveData.Pad_conv[7] = 0x80;
    G.SaveData.Pad_conv[8] = 8;
    G.SaveData.Pad_conv[9] = 0x20;
    G.SaveData.Pad_conv[10] = 8;
    G.SaveData.Pad_conv[11] = 4;
    G.SaveData.Pad_conv[12] = 0x8000;
    G.SaveData.Pad_conv[13] = 0x2000;
    G.SaveData.Pad_conv[14] = 0x40;
    G.SaveData.Pad_conv[15] = 0x80;
}
