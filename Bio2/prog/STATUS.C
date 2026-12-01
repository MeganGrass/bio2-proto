/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\STATUS.C
 */

#define _STATUS_C_
#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "ROOM.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "ST_SUB01.H"
#include "ST_SUB04.H"
#include "CD.H"
#include "MONITOR.H"
#include "PAD.H"
#include "VIEW.H"
#include "CUT.H"
#include "PL_WEP.H"
#include "SND.H"
#include "OM.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

// globals without an initialiser
ST_WORK St;                 // the status screen work

// the sprite groups { Clut, Num, pData, pPrim }: 0-11 the item screen, 12-18 the map screen,
// 19-24 the unused map hint screen (no code selects it). The group number selects what
// St_disp_sprt does with it:
//     frame 0, 12, 19; item list 1, 13, 20; menu cursor 5, 15, 21
//     command menu 6, 16, 22 (item, map, unused map hint screen)
//     item cursor 8, 17, 23; second item cursor 9, 18, 24
//     item screen only: 2 condition, 3 face panel, 4 wall, 7 item command window, 10 life gauge
//     panel, 11 the four pieces at the screen edges, shown with the map
//     map screen only: 14 map cursor
ST_SPRT_TBL St_sprt_tbl[25] =
{
    { 0, 26, St_sprt_frame,       ST_ITEM_GRP_SPRT(0) }, // 0 //
    { 2, 15, St_sprt_item_list,   ST_ITEM_GRP_SPRT(1) }, // 1 //
    { 2,  2, St_sprt_life,        ST_ITEM_GRP_SPRT(2) }, // 2 //
    { 2,  9, St_sprt_face,        ST_ITEM_GRP_SPRT(3) }, // 3 //
    { 2,  1, St_sprt_wall,        ST_ITEM_GRP_SPRT(4) }, // 4 //
    { 6,  2, St_sprt_menu_cursor, ST_ITEM_GRP_SPRT(5) }, // 5 //
    { 7, 13, St_cursor_pos,       ST_ITEM_GRP_SPRT(6) }, // 6 //
    { 7, 13, St_sprt_item_cmd,    ST_ITEM_GRP_SPRT(7) }, // 7 //
    { 6,  8, St_cursor_ofs0,      ST_ITEM_GRP_SPRT(8) }, // 8 //
    { 6,  2, St_cursor_ofs1,      ST_ITEM_GRP_SPRT(9) }, // 9 //
    { 2,  1, St_sprt_life_panel,  ST_ITEM_GRP_SPRT(10) }, // 10 //
    { 4,  4, St_sprt_group11,     ST_ITEM_GRP_SPRT(11) }, // 11 //
    { 0, 26, St_sprt_frame,       ST_MAP_GRP_SPRT(0) }, // 12 //
    { 2, 15, St_sprt_item_list,   ST_MAP_GRP_SPRT(1) }, // 13 //
    { 6,  1, St_sprt_map_cursor,  ST_MAP_GRP_SPRT(2) }, // 14 //
    { 6,  2, St_sprt_menu_cursor, ST_MAP_GRP_SPRT(3) }, // 15 //
    { 2, 11, St_sprt_map_menu,    ST_MAP_GRP_SPRT(4) }, // 16 //
    { 6,  8, St_cursor_ofs0,      ST_MAP_GRP_SPRT(5) }, // 17 //
    { 6,  2, St_cursor_ofs1,      ST_MAP_GRP_SPRT(6) }, // 18 //
    { 0, 26, St_sprt_frame,       ST_HINT_GRP_SPRT(0) }, // 19 //
    { 2, 15, St_sprt_item_list,   ST_HINT_GRP_SPRT(1) }, // 20 //
    { 6,  2, St_sprt_menu_cursor, ST_HINT_GRP_SPRT(2) }, // 21 //
    { 2, 13, St_sprt_hint_menu,   ST_HINT_GRP_SPRT(3) }, // 22 //
    { 6,  8, St_cursor_ofs0,      ST_HINT_GRP_SPRT(4) }, // 23 //
    { 6,  2, St_cursor_ofs1,      ST_HINT_GRP_SPRT(7) } // 24 //
};

// item ids of the first six slots, player Id < 4; the last four are not read
UCHAR St_init_item0[10] =
{
    0x03,   // 0 //
    0x08,   // 1 //
    0x07,   // 2 //
    0x22,   // 3 //
    0x22,   // 4 //
    0x15,   // 5 //
    0x00,   // 6 //
    0x00,   // 7 //
    0x00,   // 8 //
    0x00    // 9 //
};

// item ids of the first six slots, other players; the last four are not read
UCHAR St_init_item1[10] =
{
    0x04,   // 0 //
    0x08,   // 1 //
    0x07,   // 2 //
    0x22,   // 3 //
    0x22,   // 4 //
    0x15,   // 5 //
    0x00,   // 6 //
    0x00,   // 7 //
    0x00,   // 8 //
    0x00    // 9 //
};

// item counts of the first six slots; the last four are not read
UCHAR St_init_num[10] =
{
    0x0F,   // 0 //
    0x07,   // 1 //
    0x00,   // 2 //
    0x01,   // 3 //
    0x01,   // 4 //
    0x1E,   // 5 //
    0x01,   // 6 //
    0x01,   // 7 //
    0x00,   // 8 //
    0x00    // 9 //
};

// status task routines, by St.rtn[0]
VOID (*St_proc_tbl[3])(VOID) =
{
    Status, // 0 //
    St_main, // 1 //
    St_exit // 2 //
};

// screen set-up, by St.rtn[1]: 0 item screen, 1 map screen, 2 unused map hint screen. The two
// tables below share this index
VOID (*St_init_tbl[3])(VOID) =
{
    St_init_item_screen, // 0 //
    St_init_map_screen, // 1 //
    Map_screen_init // 2 //
};

// screen main routine, by St.rtn[1]
VOID (*St_main_tbl[3])(VOID) =
{
    St_item_screen, // 0 //
    St_map_screen, // 1 //
    Map_screen_wait // 2 //
};

// the screen's drawing routine, run by St_exit while it fades out, by St.rtn[1]
VOID (*St_exit_tbl[3])(VOID) =
{
    St_disp_item_screen, // 0 //
    St_disp_map_screen, // 1 //
    Map_screen_draw // 2 //
};

static inline UCHAR St_item_num_max(VOID)
{
    return G.SaveData.Max_item_num;
}

static inline UCHAR St_cursor_on(VOID)
{
    return St.cursor_on;
}

VOID Status_init(VOID)
{
    UCHAR i;                        // item slot
    INT val;                        // item id, then count, of a starting item

    // ITEMALL.PIX holds one 40 by 30 picture of 8-bit pixels (0x4B0 bytes) per item id, in id order
    Cd_read(ITEMALL_PIX, (ULONG*)RDTFile, 0);
    if (G.Player.Id < 4)
    {
        for (i = 0; i < 6; i++)
        {
            Pix_trans(i, 0, (ULONG*)(RDTFile + St_init_item0[i] * 0x4B0));
            val = St_init_item0[i];
            G.SaveData.Item_work[i].Id = val;
            val = St_init_num[i];
            G.SaveData.Item_work[i].Size = 0;
            G.SaveData.Item_work[i].Num = val;
        }
    }
    else
    {
        for (i = 0; i < 6; i++)
        {
            Pix_trans(i, 0, (ULONG*)(RDTFile + St_init_item1[i] * 0x4B0));
            val = St_init_item1[i];
            G.SaveData.Item_work[i].Id = val;
            val = St_init_num[i];
            G.SaveData.Item_work[i].Size = 0;
            G.SaveData.Item_work[i].Num = val;
        }
    }
    for (; i < 10; i++)         // empty the other four slots
    {
        G.SaveData.Item_work[i].Id = 0;
        G.SaveData.Item_work[i].Num = 0;
        G.SaveData.Item_work[i].Size = 0;
        Pix_clear(i);
    }
    St.equip_no_old = 0x80;
    St.Equip_item_no = 0;
    St.rtn[0] = 0;
    St.rtn[1] = 0;
    St.rtn[2] = 0;
    St.rtn[3] = 0;
    St.rtn[4] = 0;
    G.SaveData.Max_item_num = 10;
}

VOID Status_task(VOID)
{
    St.rtn[0] = 0;
    St.rtn[2] = 0;
    St.rtn[3] = 0;
    St.rtn[4] = 0;
    while (1)
    {
        St_proc_tbl[St.rtn[0]]();
        Task_sleep(1);
    }
}

VOID Status(VOID)
{
    Task_suspend(0);
    Pad_rep_set(0xF000, 0xF, 4);    // the four directions auto-repeat
    Main.Vloop = 0;                 // VSync argument while the screen is up; St_exit puts back 2
    DrawSync(0);
    // the GTE for the current cut, with the screen centre as the origin
    InitGeom();
    SetGeomOffset(160, 120);
    SetGeomScreen(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR >> 7);
    Set_view(&G.pRoom->pRcut[G.SaveData.Cut_no]);
    // eight CLUTs on VRAM lines 488 to 495, from x 256
    St.clut[0] = GetClut(0x100, 0x1E8);
    St.clut[1] = GetClut(0x100, 0x1E9);
    St.clut[2] = GetClut(0x100, 0x1EA);
    St.clut[3] = GetClut(0x100, 0x1EB);
    St.clut[4] = GetClut(0x100, 0x1EC);
    St.clut[5] = GetClut(0x100, 0x1ED);
    St.clut[6] = GetClut(0x100, 0x1EE);
    St.clut[7] = GetClut(0x100, 0x1EF);
    // the texture pages, a draw mode per display buffer: [0] the sprites of St_init_item_sprt
    // (item pictures, panel pieces and background; 8-bit), [1] the sprite groups and digits
    // (4-bit), [2] the map sprites (4-bit)
    SetDrawMode(&St.Dmode[0][0], 0, 0, getTPage(1, 0, 640, 256), 0);
    SetDrawMode(&St.Dmode[0][1], 0, 0, getTPage(1, 0, 640, 256), 0);
    SetDrawMode(&St.Dmode[1][0], 0, 0, getTPage(0, 0, 704, 256), 0);
    SetDrawMode(&St.Dmode[1][1], 0, 0, getTPage(0, 0, 704, 256), 0);
    SetDrawMode(&St.Dmode[2][0], 0, 0, getTPage(0, 0, 448, 256), 0);
    SetDrawMode(&St.Dmode[2][1], 0, 0, getTPage(0, 0, 448, 256), 0);
    St.Status_pos_x = 13;
    St.Status_pos_y = 82;
    St.menu_x = 126;
    St.wall_x = 14;
    St.menu_y = 26;
    St.wall_x2 = 215;
    St.wall_y = 26;
    St.Mcursol0 = 0;
    St.Icursol_main = 0;
    St.Icursol_sub = 0;
    St.Mcursol1 = 0;
    St.icursor_bak = 0;
    St.wall_y2 = 164;
    // with nothing equipped (0x80) the index is past the item slots; St_exit reads it the same way
    St.Equip_item_id_old = G.SaveData.Item_work[St.Equip_item_no].Id;
    St.Ecg_x = 32;
    St.Heal_x = 32;
    St.cursor_on = 0;
    St.Cure_y = 106;
    St.bright = 0;
    St.bright_cnt = 0;
    St.Recover_type = 0;
    St.Mixed_id = 0;
    St.ofs_x0 = 0;
    St.ofs_y0 = 0;
    St.ofs_x1 = 0;
    St.ofs_y1 = 0;
    St.dbg_rtn = 0;
    St.dbg_id = 0;
    Sort_item();
    St_init_tbl[St.rtn[1]]();
    St.rtn[0]++;
}

VOID St_main(VOID)
{
    St_main_tbl[St.rtn[1]]();
}

VOID St_exit(VOID)
{
    RECT rect;                      // unused
    ULONG* pStatus;                 // &G.Status_flg

    // keep drawing the screen while fade 0 darkens it
    Fade_set(0x200, 0x1800, 7, 0);
    Fade_adjust(0, 0x200, 0x404040, 0);
    while (Fade_status(0) == 0)
    {
        St_exit_tbl[St.rtn[1]]();
        if (St.rtn[1] == 1)     // the map screen also runs the object models
        {
            Om_move();
            Om_trans();
        }
        Task_sleep(1);
    }
    if (St.Equip_item_id_old != G.SaveData.Item_work[St.Equip_item_no].Id)
    {
        // hold the screen black while the new weapon loads
        Fade_set(0x200, 0, 7, 0);
        Fade_adjust(0, 0x7FFF, 0xFFFFFF, 0);
        Task_sleep(2);
        // the weapon number is the item id; 1 with nothing equipped
        if (St.Equip_item_no == 0x80)
        {
            G.Player.Type = 1;
        }
        else
        {
            G.Player.Type = G.SaveData.Item_work[St.Equip_item_no].Id;
        }
        G.Player.Be_flg &= ~0x4000;     // clear: pl_mv05_w0 has not put the weapon into the hand
        G.Player.pSin_parts_ptr[15].Be_flg = 1;     // part 15, which pl_mv05_w0 hides, is on again
        Pl_weapon_ch();
        Snd_sys_arms_set(G.Player.Type, (ULONG*)TIMFile);
    }
    if (St.rtn[1] == 1)
    {
        Cut_change(G.SaveData.Cut_no_old);
    }
    else
    {
        Main.Bg_chg_flg = 2;
        Bg_set_mode(BG_MODE_PICTURE, 0);
    }
    pStatus = &G.Status_flg;
    Main.Vloop = 2;
    G.Player.Routine_0 = 1;
    G.Player.Routine_1 = 0;
    G.Player.Routine_2 = 0;
    G.Player.Routine_3 = 0;
    St.rtn[0] = 0;
    St.rtn[1] = 0;
    St.rtn[2] = 0;
    St.rtn[3] = 0;
    St.rtn[4] = 0;
    *pStatus &= ~STAT_STATUS_EXIT;
    Task_signal(0);
    Task_exit();
}

SPRT* St_init_sprt(UCHAR no)
{
    ST_SPRT_DATA* d;                // sprite record
    SPRT* p;                        // sprite being set up
    USHORT n;                       // sprites in the group
    USHORT i;                       // sprite number

    d = St_sprt_tbl[no].pData;
    n = St_sprt_tbl[no].Num;
    p = St_sprt_tbl[no].pPrim;
    // two identical sprites per record, one for each display buffer
    for (i = 0; i < n; i++)
    {
        setSprt(p);
        setRGB0(p, 128, 128, 128);
        setSemiTrans(p, 0);
        p->w = d->W;
        p->h = d->H;
        p->u0 = d->U;
        p->v0 = d->V;
        p->x0 = d->X;
        p->y0 = d->Y;
        p->clut = St.clut[St_sprt_tbl[no].Clut];
        p++;
        setSprt(p);
        setRGB0(p, 128, 128, 128);
        setSemiTrans(p, 0);
        p->w = d->W;
        p->h = d->H;
        p->u0 = d->U;
        p->v0 = d->V;
        p->x0 = d->X;
        p->y0 = d->Y;
        p->clut = St.clut[St_sprt_tbl[no].Clut];
        p++;
        d++;
    }
    return p;
}

SPRT* St_init_num_sprt(SPRT* p)
{
    USHORT n;                       // number of digit sprites
    USHORT i;                       // sprite number

    // three digits for each of the ten slots, and on the item screen three for the equipped weapon
    n = (St.rtn[1] == 0) ? 33 : 30;
    // u0 and v0 point at digit 0 of a row of 8 by 8 digits; St_disp_num sets the digit
    for (i = 0; i < n; i++)
    {
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->x0 = 0;
        p->y0 = 0;
        p->u0 = 0;
        p->v0 = 240;
        p->w = 8;
        p->h = 8;
        p->clut = St.clut[2];
        p++;
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->x0 = 0;
        p->y0 = 0;
        p->u0 = 0;
        p->v0 = 240;
        p->w = 8;
        p->h = 8;
        p->clut = St.clut[2];
        p++;
    }
    return p;
}

SPRT* St_init_item_sprt(SPRT* p)
{
    USHORT clut;                    // CLUT of the sprites
    USHORT i;                       // item slot, then background column
    USHORT j;                       // background row

    // every primitive below is a pair, one per display buffer; St_disp_item_screen walks them in
    // this order
    clut = GetClut(0, 0x1E4);
    // the pictures of the item slots, each showing its own cell of the picture page
    for (i = 0; i < 10; i++)
    {
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->u0 = St_item_uv[i][0];
        p->v0 = St_item_uv[i][1];
        p->x0 = St_item_pos[i][0];
        p->y0 = St_item_pos[i][1];
        p->w = 40;
        p->h = 30;
        p->clut = clut;
        p++;
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->x0 = St_item_pos[i][0];
        p->y0 = St_item_pos[i][1];
        p->u0 = St_item_uv[i][0];
        p->v0 = St_item_uv[i][1];
        p->w = 40;
        p->h = 30;
        p->clut = clut;
        p++;
    }
    // item screen: the face panel's sprite (cell 10)
    if (St.rtn[1] == 0)
    {
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->u0 = St_item_uv[10][0];
        p->v0 = St_item_uv[10][1];
        p->x0 = 126;
        p->y0 = 26;
        p->w = 40;
        p->h = 30;
        p->clut = clut;
        p++;
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->u0 = St_item_uv[10][0];
        p->v0 = St_item_uv[10][1];
        p->x0 = 126;
        p->y0 = 26;
        p->w = 40;
        p->h = 30;
        p->clut = clut;
        p++;
    }
    // two pairs for the large item picture, one for each cell of a double width item; their u0, v0
    // and position are set when the picture is drawn
    setSprt(p);
    setSemiTrans(p, 1);
    setRGB0(p, 128, 128, 128);
    p->u0 = St_item_uv[10][0];
    p->v0 = St_item_uv[10][1];
    p->x0 = 126;
    p->y0 = 26;
    p->w = 40;
    p->h = 30;
    p->clut = clut;
    p++;
    setSprt(p);
    setSemiTrans(p, 1);
    setRGB0(p, 128, 128, 128);
    p->u0 = St_item_uv[10][0];
    p->v0 = St_item_uv[10][1];
    p->x0 = 126;
    p->y0 = 26;
    p->w = 40;
    p->h = 30;
    p->clut = clut;
    p++;
    setSprt(p);
    setSemiTrans(p, 1);
    setRGB0(p, 128, 128, 128);
    p->u0 = St_item_uv[10][0];
    p->v0 = St_item_uv[10][1];
    p->x0 = 126;
    p->y0 = 26;
    p->w = 40;
    p->h = 30;
    p->clut = clut;
    p++;
    setSprt(p);
    setSemiTrans(p, 1);
    setRGB0(p, 128, 128, 128);
    p->u0 = St_item_uv[10][0];
    p->v0 = St_item_uv[10][1];
    p->x0 = 126;
    p->y0 = 26;
    p->w = 40;
    p->h = 30;
    p->clut = clut;
    p++;
    if (St.rtn[1] == 0)
    {
        // an 80 by 30 sprite that St_disp_item_screen places on the face panel
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->u0 = 0;
        p->v0 = 120;
        p->x0 = 0;
        p->y0 = 150;
        p->w = 80;
        p->h = 30;
        p->clut = clut;
        p++;
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->u0 = 0;
        p->v0 = 120;
        p->x0 = 0;
        p->y0 = 150;
        p->w = 80;
        p->h = 30;
        p->clut = clut;
        p++;
        // the 128 by 63 panel drawn at St.wall_x/y; it and the background use the next CLUT line
        clut = GetClut(0, 0x1E5);
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->u0 = 0;
        p->v0 = 150;
        p->x0 = 0;
        p->y0 = 8;
        p->w = 128;
        p->h = 63;
        p->clut = clut;
        p++;
        setSprt(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->u0 = 0;
        p->v0 = 150;
        p->x0 = 0;
        p->y0 = 8;
        p->w = 128;
        p->h = 63;
        p->clut = clut;
        p++;
        // the background: one 40 by 40 texture tiled in 8 columns and 6 rows
        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 6; j++)
            {
                setSprt(p);
                setSemiTrans(p, 1);
                setRGB0(p, 128, 128, 128);
                p->u0 = 0;
                p->v0 = 213;
                p->x0 = i * 40;
                p->y0 = j * 40 + 12;
                p->w = 40;
                p->h = 40;
                p->clut = clut;
                p++;
                setSprt(p);
                setSemiTrans(p, 1);
                setRGB0(p, 128, 128, 128);
                p->u0 = 0;
                p->v0 = 213;
                p->x0 = i * 40;
                p->y0 = j * 40 + 12;
                p->w = 40;
                p->h = 40;
                p->clut = clut;
                p++;
            }
        }
    }
    return p;
}

LINE_F2* St_init_line(LINE_F2* p)
{
    USHORT i;                       // line number

    // 64 pairs, one line per display buffer: St_disp_ecg uses 32 for the wave and 32 for the sweep
    for (i = 0; i < 64; i++)
    {
        setLineF2(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p++;
        setLineF2(p);
        setRGB0(p, 128, 128, 128);
        setSemiTrans(p, 1);
        p++;
    }
    return p;
}

SPRT* St_init_map_sprt(VOID)
{
    SPRT* sp;                       // map sprite being set up
    POLY_FT4* p;                    // player marker quad being set up
    ST_SPRT_DATA* d;                // floor map sprite record
    USHORT clut;                    // CLUT of the map sprites
    USHORT n;                       // floor map sprites
    USHORT i;                       // display buffer
    USHORT j;                       // floor map sprite number

    clut = GetClut(0x100, 0x1F5);
    d = St_map_floor_tbl[St.Map_no].pMap_data;
    n = St_map_floor_tbl[St.Map_no].Num;
    // a first marker position; St_disp_map_marker computes it again, with a different formula,
    // before it queues the marker
    St.Map_pos_x = (G.Player.Pos_x + 25000) / St_map_pos_tbl[St.map_room_no].Scale_x + St_map_pos_tbl[St.map_room_no].X;
    St.Map_pos_y = -(G.Player.Pos_z + 25000) / St_map_pos_tbl[St.map_room_no].Scale_z + St_map_pos_tbl[St.map_room_no].Y;
    p = St_map_ft4;
    sp = St_map_sprt;
    // the player marker: an 8 by 8 quad centred on the position, in both display buffers
    for (i = 0; i < 2; i++)
    {
        setPolyFT4(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->clut = St.clut[6];
        p->tpage = 0x1B;        // the 4-bit page at VRAM (704, 256)
        p->x0 = St.Map_pos_x - 4;
        p->y0 = St.Map_pos_y - 4;
        p->x1 = St.Map_pos_x + 4;
        p->y1 = St.Map_pos_y - 4;
        p->x2 = St.Map_pos_x - 4;
        p->y2 = St.Map_pos_y + 4;
        p->x3 = St.Map_pos_x + 4;
        p->y3 = St.Map_pos_y + 4;
        p->u0 = 224;
        p->v0 = 128;
        p->u1 = 232;
        p->v1 = 128;
        p->u2 = 224;
        p->v2 = 136;
        p->u3 = 232;
        p->v3 = 136;
        p++;
    }
    // St_map_sprt: two fixed sprites and then the floor's sprites, a pair of each
    for (i = 0; i < 2; i++)
    {
        setSprt(sp);
        setSemiTrans(sp, 1);
        setRGB0(sp, 128, 128, 128);
        sp->x0 = 30;
        sp->y0 = 30;
        sp->w = 88;
        sp->h = 32;
        sp->u0 = 0;
        sp->v0 = 0;
        sp->clut = clut;
        sp++;
    }
    for (i = 0; i < 2; i++)
    {
        setSprt(sp);
        setSemiTrans(sp, 1);
        setRGB0(sp, 128, 128, 128);
        sp->x0 = 270;
        sp->y0 = 40;
        sp->w = 32;
        sp->h = 48;
        sp->u0 = 96;
        sp->v0 = 0;
        sp->clut = clut;
        sp++;
    }
    for (j = 0; j < n; j++)
    {
        setSprt(sp);
        setRGB0(sp, 128, 128, 128);
        setSemiTrans(sp, 1);
        sp->w = d->W;
        sp->h = d->H;
        sp->u0 = d->U;
        sp->v0 = d->V;
        sp->x0 = d->X;
        sp->y0 = d->Y;
        sp->clut = clut;
        sp++;
        setSprt(sp);
        setRGB0(sp, 128, 128, 128);
        setSemiTrans(sp, 1);
        sp->w = d->W;
        sp->h = d->H;
        sp->u0 = d->U;
        sp->v0 = d->V;
        sp->x0 = d->X;
        sp->y0 = d->Y;
        sp->clut = clut;
        sp++;
        d++;
    }
    return sp;
}

SPRT* St_disp_map_marker(VOID)
{
    SPRT* sp;                       // map sprite being queued
    POLY_FT4* p;                    // player marker quad of the current buffer
    INT x;                          // marker x on the screen
    USHORT n;                       // floor map sprites
    USHORT i;                       // sprite number

    sp = St_map_sprt;
    n = St_map_floor_tbl[St.Map_no].Num;
    // map pixel = (world + 32000) * scale / 2^20, rounded to the nearest pixel (worked in tenths:
    // add 5, divide by 10), then moved to the entry's origin. World z is negated: it grows up the
    // screen
    x = (G.Player.Pos_x + 32000) * 10;
    x *= St_map_pos_tbl[St.map_room_no].Scale_x;
    x >>= 20;
    x += 5;
    x /= 10;
    x += St_map_pos_tbl[St.map_room_no].X;
    St.Map_pos_y = -((((G.Player.Pos_z + 32000) * 10 * St_map_pos_tbl[St.map_room_no].Scale_z) >> 20) + 5) / 10
               + St_map_pos_tbl[St.map_room_no].Y;
    p = St_map_ft4;
    if (G.Cbuf_id == 0)
    {
        p = St_map_ft4 + 1;
    }
    p->r0 = St.bright;      // the marker pulses
    p->g0 = St.bright;
    p->b0 = St.bright;
    p->x0 = x - 4;
    p->y0 = St.Map_pos_y - 4;
    p->x1 = x + 4;
    p->y1 = St.Map_pos_y - 4;
    p->x2 = x - 4;
    p->y2 = St.Map_pos_y + 4;
    p->x3 = x + 4;
    p->y3 = St.Map_pos_y + 4;
    // AddPrim links at the head of the entry, so what is queued first is drawn last, on top
    AddPrim(&G.Ot1[G.Cbuf_id][0], p);
    // the two fixed sprites and the floor's; the first of each pair, whatever the display buffer
    for (i = 0; i < n + 2; i++)
    {
        AddPrim(&G.Ot1[G.Cbuf_id][0], sp);
        sp += 2;
    }
    return sp;
}

SPRT* St_disp_sprt(UCHAR no)
{
    ST_SPRT_DATA* d;                // sprite record
    SPRT* p;                        // sprite of the current buffer
    USHORT i;                       // sprite number in the group
    USHORT ofs;                     // sprite number inside the cursor piece tables
    INT num;                        // number of item slots
    INT row;                        // 8 pixel strips of the item list placed so far

    ofs = 0;
    row = 0;
    d = St_sprt_tbl[no].pData;
    p = St_sprt_tbl[no].pPrim;
    if (G.Cbuf_id == 0)         // the second sprite of each pair
    {
        p++;
    }
    // the cursor piece tables hold a set per kind of slot under the cursor (single, first half,
    // second half): 8 records for the item cursor, 2 for the second one. Only X and Y are read
    // from the chosen set. Groups 23 and 24 always use the first set
    if (no == 8 || no == 17)
    {
        if (G.SaveData.Item_work[St.Icursol_main].Size == 1)
        {
            ofs = 8;
        }
        if (G.SaveData.Item_work[St.Icursol_main].Size == 2)
        {
            ofs = 16;
        }
    }
    if (no == 9 || no == 18)
    {
        if (G.SaveData.Item_work[St.Icursol_sub].Size == 1)
        {
            ofs = 2;
        }
        if (G.SaveData.Item_work[St.Icursol_sub].Size == 2)
        {
            ofs = 4;
        }
    }
    for (i = 0; i < St_sprt_tbl[no].Num; i++)
    {
        switch (no)
        {
        case 0:     // frame: stays where St_init_sprt put it
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 1:     // item list
            // the list grows with the slot count: the records from 7 (10 slots) or 10 (8 slots)
            // on, which have one Y in St_sprt_item_list, go 0, 8, 16, ... pixels below it
            if (St_item_num_max() == 10 && i >= 7)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + row * 8;
                row++;
            }
            else if (St_item_num_max() == 8 && i >= 10)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + row * 8;
                row++;
            }
            else
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y;
            }
            // record 1, the bottom piece, moves down and takes the texture for the slot count
            num = St_item_num_max();
            if (num == 8 && i == 1)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + 32;
                p->u0 = d->U;
                p->v0 = d->V + 16;
            }
            else if (num == 10 && i == 1)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + 56;
                p->u0 = d->U;
                p->v0 = d->V + 32;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 2:     // the player's condition
            if (i != 0)     // the small sprite: pulses
            {
                p->clut = St.clut[6];
                p->x0 = d->X + St.Status_pos_x;
                p->y0 = d->Y + St.Status_pos_y;
                p->r0 = St.bright;
                p->g0 = St.bright;
                p->b0 = St.bright;
            }
            else            // by condition: a texture 16 lines further down and the next CLUT
            {
                p->u0 = d->U;
                p->v0 = d->V + Life_status_ck() * 16;
                p->clut = St.clut[St_sprt_tbl[no].Clut + Life_status_ck()];
                p->x0 = d->X + St.Status_pos_x;
                p->y0 = d->Y + St.Status_pos_y;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 3:     // face panel; records 4 on also move by St.face_y
            if (i >= 4)
            {
                p->x0 = d->X + St.menu_x;
                p->y0 = d->Y + St.menu_y + St.face_y;
            }
            else
            {
                p->x0 = d->X + St.menu_x;
                p->y0 = d->Y + St.menu_y;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 4:     // wall: placed, never queued
            p->x0 = d->X + St.wall_x;
            p->y0 = d->Y + St.wall_y;
            break;
        case 5:     // menu cursor: sprite 0 on the command menu, sprite 1 on the item command window
            if (i == 0)
            {
                p->x0 = St_cursor_pos[St.Mcursol0].X + St.Menu0_pos_x;
                p->y0 = St_cursor_pos[St.Mcursol0].Y + St.Menu0_pos_y;
                if (St_cursor_on() == 1)
                {
                    p->clut = St.clut[5];
                    AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                    break;
                }
                p->clut = St.clut[6];
            }
            else
            {
                p->x0 = St_cursor_pos[St.Mcursol1].X + St.Menu1_pos_x;
                p->y0 = St_cursor_pos[St.Mcursol1].Y + St.Menu1_pos_y;
                p->clut = St.clut[6];
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 6:     // command menu
            // while the item cursor is on, the sprites other than number Mcursol0 are dimmed
            if (St_cursor_on() == 1)
            {
                if (i == St.Mcursol0)
                {
                    p->r0 = 0x80;
                    p->g0 = 0x80;
                    p->b0 = 0x80;
                }
                else
                {
                    p->r0 = 0x40;
                    p->g0 = 0x40;
                    p->b0 = 0x40;
                }
            }
            else
            {
                p->r0 = 0x80;
                p->g0 = 0x80;
                p->b0 = 0x80;
            }
            p->x0 = d->X + St.Menu0_pos_x;
            p->y0 = d->Y + St.Menu0_pos_y;
            // sprite 9 or 10, a piece at one side, is left out while the cursor is on the entry
            // of that side (1 left, 3 right)
            if ((i == 9 && St.Mcursol0 == 1) || (i == 10 && St.Mcursol0 == 3))
            {
                break;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 7:     // item command window
            // the picture of the top command (record 0) follows the selected item: a weapon (ids
            // below 0x15), any other item, or the equipped slot. It is left as it is while an item
            // is used or equipped (rtn[3] 5) and while the window slides out (6)
            if (i == 0 && St.rtn[3] != 5 && St.rtn[3] != 6)
            {
                if (G.SaveData.Item_work[St.Icursol_main].Id < 0x15)
                {
                    p->u0 = 16;
                    p->v0 = 144;
                }
                else
                {
                    p->u0 = 104;
                    p->v0 = 192;
                }
                if (St.Icursol_main == St.Equip_item_no)
                {
                    p->u0 = 16;
                    p->v0 = 160;
                }
            }
            p->x0 = d->X + St.Menu1_pos_x;
            p->y0 = d->Y + St.Menu1_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 8:     // item cursor
            p->x0 = St_item_pos[St.Icursol_main][0] + St_cursor_ofs0[ofs].X + St.Itemlist_pos_x;
            p->y0 = St_item_pos[St.Icursol_main][1] + St_cursor_ofs0[ofs].Y + St.Itemlist_pos_y;
            if (St_cursor_on() == 1)
            {
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 9:     // second item cursor; St_mix_anime moves its two pieces with the St.ofs offsets
            if (i != 0)
            {
                p->x0 = St_item_pos[St.Icursol_sub][0] + St.ofs_x1 + St_cursor_ofs1[ofs].X + St.Itemlist_pos_x;
                p->y0 = St_item_pos[St.Icursol_sub][1] + St.ofs_y1 + St_cursor_ofs1[ofs].Y + St.Itemlist_pos_y;
            }
            else
            {
                p->x0 = St_item_pos[St.Icursol_sub][0] + St.ofs_x0 + St_cursor_ofs1[ofs].X + St.Itemlist_pos_x;
                p->y0 = St_item_pos[St.Icursol_sub][1] + St.ofs_y0 + St_cursor_ofs1[ofs].Y + St.Itemlist_pos_y;
            }
            if (St_cursor_on() == 1)
            {
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 10:    // life gauge panel
            p->x0 = d->X + St.Status_pos_x;
            p->y0 = d->Y + St.Status_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 11:    // only while the map opened from the item screen is shown
            if (St.rtn[1] == 0 && St.rtn[2] == 1 && St.rtn[3] == 1)
            {
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 12:    // map screen: frame
            p->x0 = d->X;
            p->y0 = d->Y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 13:    // item list, laid out as group 1
            if (St_item_num_max() == 10 && i >= 7)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + row * 8;
                row++;
            }
            else if (St_item_num_max() == 8 && i >= 10)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + row * 8;
                row++;
            }
            else
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y;
            }
            num = St_item_num_max();
            if (num == 8 && i == 1)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + 32;
                p->u0 = d->U;
                p->v0 = d->V + 16;
            }
            else if (num == 10 && i == 1)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + 56;
                p->u0 = d->U;
                p->v0 = d->V + 32;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 14:    // map cursor
            if (St_cursor_on() == 1)
            {
                p->x0 = d->X + St.map_cx;
                p->y0 = d->Y + St.map_cy;
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 15:    // menu cursor
            p->x0 = St_cursor_pos[St.Mcursol0].X + St.Menu0_pos_x;
            p->y0 = St_cursor_pos[St.Mcursol0].Y + St.Menu0_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 16:    // command menu
            p->x0 = d->X + St.Menu0_pos_x;
            p->y0 = d->Y + St.Menu0_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 17:    // item cursor, queued whether or not St.cursor_on is set
            p->x0 = St_item_pos[St.Icursol_main][0] + St_cursor_ofs0[ofs].X + St.Itemlist_pos_x;
            p->y0 = St_item_pos[St.Icursol_main][1] + St_cursor_ofs0[ofs].Y + St.Itemlist_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 19:    // unused map hint screen: frame
            p->x0 = d->X;
            p->y0 = d->Y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 20:    // item list, laid out as group 1
            if (St_item_num_max() == 10 && i >= 7)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + row * 8;
                row++;
            }
            else if (St_item_num_max() == 8 && i >= 10)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + row * 8;
                row++;
            }
            else
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y;
            }
            num = St_item_num_max();
            if (num == 8 && i == 1)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + 32;
                p->u0 = d->U;
                p->v0 = d->V + 16;
            }
            else if (num == 10 && i == 1)
            {
                p->x0 = d->X + St.Itemlist_pos_x;
                p->y0 = d->Y + St.Itemlist_pos_y + 56;
                p->u0 = d->U;
                p->v0 = d->V + 32;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 21:    // menu cursor
            p->x0 = St_cursor_pos[St.Mcursol0].X + St.Menu0_pos_x;
            p->y0 = St_cursor_pos[St.Mcursol0].Y + St.Menu0_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 22:    // command menu
            p->x0 = d->X + St.Menu0_pos_x;
            p->y0 = d->Y + St.Menu0_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 23:    // item cursor
            p->x0 = St_item_pos[St.Icursol_main][0] + St_cursor_ofs0[ofs].X + St.Itemlist_pos_x;
            p->y0 = St_item_pos[St.Icursol_main][1] + St_cursor_ofs0[ofs].Y + St.Itemlist_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 18:    // second item cursor of the map screen and the unused map hint screen
        case 24:
            p->x0 = St_item_pos[St.Icursol_sub][0] + St_cursor_ofs1[ofs].X + St.Itemlist_pos_x;
            p->y0 = St_item_pos[St.Icursol_sub][1] + St_cursor_ofs1[ofs].Y + St.Itemlist_pos_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        default:
            break;
        }
        p += 2;
        d++;
        ofs++;
    }
    return p;
}

SPRT* St_disp_slot(UCHAR no, SPRT* p)
{
    if (no < G.SaveData.Max_item_num)
    {
        p->x0 = St_item_pos[no][0] + St.Itemlist_pos_x;
        p->y0 = St_item_pos[no][1] + St.Itemlist_pos_y;
        AddPrim(&G.Ot1[G.Cbuf_id][0], p);
    }
    return p + 2;
}

VOID St_move_cursor(VOID)
{
    // bit 31 is SYS_PAD_REPEAT. The slots are in two columns, even numbers left and odd right
    if ((LONG)G.System_flg < 0)
    {
        if ((G.Padd1 & PAD_RIGHT) && St.Icursol_main < G.SaveData.Max_item_num - 1)
        {
            if (!(St.Icursol_main % 2))
            {
                St.Icursol_main++;
            }
        }
        else if ((G.Padd1 & PAD_LEFT) && St.Icursol_main != 0)
        {
            if (St.Icursol_main % 2)
            {
                St.Icursol_main--;
            }
        }
        else if (G.Padd1 & PAD_DOWN)
        {
            if (G.SaveData.Max_item_num - 2 != St.Icursol_main && G.SaveData.Max_item_num - 1 != St.Icursol_main)
            {
                St.Icursol_main += 2;
            }
        }
        else if (G.Padd1 & PAD_UP)
        {
            if (St.Icursol_main >= 2)
            {
                St.Icursol_main -= 2;
            }
        }
    }
    St.Icursol_sub = St.Icursol_main;
}

VOID St_move_cursor2(VOID)
{
    if ((LONG)G.System_flg < 0)     // SYS_PAD_REPEAT; the columns as in St_move_cursor
    {
        if ((G.Padd1 & PAD_RIGHT) && St.Icursol_sub < G.SaveData.Max_item_num - 1)
        {
            if (!(St.Icursol_sub % 2))
            {
                St.Icursol_sub++;
            }
        }
        else if ((G.Padd1 & PAD_LEFT) && St.Icursol_sub != 0)
        {
            if (St.Icursol_sub % 2)
            {
                St.Icursol_sub--;
            }
        }
        else if (G.Padd1 & PAD_DOWN)
        {
            if (G.SaveData.Max_item_num - 2 != St.Icursol_sub && G.SaveData.Max_item_num - 1 != St.Icursol_sub)
            {
                St.Icursol_sub += 2;
            }
        }
        else if (G.Padd1 & PAD_UP)
        {
            if (St.Icursol_sub >= 2)
            {
                St.Icursol_sub -= 2;
            }
        }
    }
}

LINE_F2* St_disp_ecg(UCHAR no, LINE_F2* p)
{
    SHORT* wave;                    // wave of this condition: y and height pairs
    USHORT i;                       // line number, 0 at the leading edge
    INT fade;                       // amount taken from the fading colour channels

    wave = St_ecg_wave_tbl[no];
    if (G.Cbuf_id == 0)
    {
        p++;
    }
    // the wave's leading edge steps from 32 to 128, then starts again
    if (St.Ecg_x < 128)
    {
        St.Ecg_x++;
    }
    else
    {
        St.Ecg_x = 32;
    }
    // bright is a triangle wave of 64 calls: up from 0 to 128 by 4, then down. It is signed, so
    // 128 reads as -128 there, and as 128 once stored in a primitive's colour byte
    if (St.bright_cnt++ < 32)
    {
        St.bright += 4;
    }
    else
    {
        St.bright -= 4;
    }
    if (St.bright_cnt >= 64)
    {
        St.bright_cnt = 0;
    }
    // the wave: 32 vertical lines behind the leading edge, one per column. The channels that bits
    // 0-2 of the colour's fourth byte select (r, g, b) lose 8 per line; one that goes below 0
    // wraps round
    for (i = 0; i < 32; i++)
    {
        fade = i * 8;
        p->r0 = St_ecg_color_tbl[no][0] - (St_ecg_color_tbl[no][3] & 1) * fade;
        p->g0 = St_ecg_color_tbl[no][1] - ((St_ecg_color_tbl[no][3] >> 1) & 1) * fade;
        p->b0 = St_ecg_color_tbl[no][2] - ((St_ecg_color_tbl[no][3] >> 2) & 1) * fade;
        // line i shows wave entry Ecg_x - i; only entries 32 to 108 are drawn
        if ((ULONG)(St.Ecg_x - i - 32) >= 77)
        {
            p += 2;
        }
        else
        {
            p->x0 = St.Ecg_x - (i + 1) - 18 + St.Status_pos_x;
            p->y0 = wave[(St.Ecg_x - i) * 2] + St.Status_pos_y;
            p->x1 = p->x0;
            p->y1 = p->y0 + wave[(St.Ecg_x - i) * 2 + 1];
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
        }
    }
    switch (St.Recover_type)
    {
    case 0:
        p += 32;
        break;
    case 1:     // a band of green vertical lines moves right, 3 per call, brightest in front
        for (i = 0; i < 32; i++)
        {
            p->r0 = 16;
            p->g0 = ~(i * 8);
            p->b0 = 16;
            if ((ULONG)(St.Heal_x - i - 31) >= 78)
            {
                p += 2;
            }
            else
            {
                p->x0 = St.Heal_x - (i + 1) - 18 + St.Status_pos_x;
                p->y0 = St.Status_pos_y + 34;
                p->x1 = p->x0;
                p->y1 = St.Status_pos_y + 70;
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                p += 2;
            }
        }
        if (St.Heal_x < 128)
        {
            St.Heal_x += 3;
        }
        else
        {
            St.Recover_type = 0;
            St.Heal_x = 32;
        }
        break;
    case 2:     // a band of blue horizontal lines moves up, 2 per call, brightest in front
        for (i = 0; i < 32; i++)
        {
            p->r0 = 16;
            p->g0 = 16;
            p->b0 = i * 8;
            if ((ULONG)(St.Cure_y - i - 34) >= 37)
            {
                p += 2;
            }
            else
            {
                p->x0 = St.Status_pos_x + 12;
                p->y0 = St.Status_pos_y + St.Cure_y - i;
                p->x1 = p->x0 + 77;
                p->y1 = St.Status_pos_y + St.Cure_y - i;
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                p += 2;
            }
        }
        if (St.Cure_y > 34)
        {
            St.Cure_y -= 2;
        }
        else
        {
            St.Recover_type = 0;
            St.Cure_y = 106;
        }
        break;
    }
    return p;
}

SPRT* St_disp_num(SPRT* p, UCHAR no, UCHAR color, UCHAR type)
{
    USHORT num[3];                  // the count's digits, units first
    USHORT i;                       // digit, counted down from 3
    SHORT x;                        // x offset of the digit

    i = 3;
    x = 3;
    if (G.SaveData.Item_work[no].Id == 0)
    {
        goto none;
    }
    if (G.SaveData.Item_work[no].Size == 2)
    {
        if (type == 0)
        {
            goto none;
        }
        if (type == 1)
        {
            no--;
        }
    }
    if (no < G.SaveData.Max_item_num)
    {
        num[2] = G.SaveData.Item_work[no].Num / 100;
        num[1] = G.SaveData.Item_work[no].Num % 100 / 10;
        num[0] = G.SaveData.Item_work[no].Num % 100 % 10;
        // hundreds first. Leading zeros take no space, so the count is left aligned; every digit
        // uses up its pair of sprites, drawn or not
        do
        {
            i--;
            if (!(num[2] == 0 && i == 2) && !(num[1] == 0 && num[2] == 0 && i == 1) && G.SaveData.Item_work[no].Id < 0x22)
            {
                if (type == 0)
                {
                    p->x0 = x + (St_item_pos[no][0] + St.Itemlist_pos_x);
                    p->y0 = St_item_pos[no][1] + St.Itemlist_pos_y + 20;
                }
                else
                {
                    if (St.Equip_item_no == 0x80)
                    {
                        goto next;
                    }
                    // equipped by its second half: St.equip_x is that half's picture
                    if (G.SaveData.Item_work[St.Equip_item_no].Size == 2)
                    {
                        p->x0 = x + St.equip_x - 40;
                        p->y0 = St.equip_y + 20;
                    }
                    else
                    {
                        p->x0 = x + St.equip_x;
                        p->y0 = St.equip_y + 20;
                    }
                    p->u0 = num[i] << 3;
                    p->v0 = 240;
                }
                p->u0 = num[i] << 3;
                p->v0 = 240;
                x += 6;
                p->clut = St.clut[color + 2];
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            }
        next:
            p += 2;
        } while (i != 0);
    }
    else
    {
    none:
        p += 6;
    }
    return p;
}

VOID Pix_trans(USHORT set_no, USHORT type, ULONG* addr)
{
    RECT rect[3];                   // VRAM rectangle of the cell
    USHORT col;                     // the cell's u: 0, 40 or 80 pixels
    USHORT row;                     // the cell's row

    // the cells are three to a row in the 8-bit page at VRAM (640, 256). Two pixels share a VRAM
    // halfword: a cell is 20 wide, and x = (col - 128) / 2 + 704, which is 640 + col / 2
    switch (type)
    {
    case 0:
        rect[0].w = 20;
        rect[0].h = 30;
        col = (ULONG)set_no % 3 * 40;
        row = (ULONG)set_no / 3;
        rect[0].x = ((col - 128) >> 1) + 0x2C0;
        rect[0].y = row * 30 + 0x100;
        LoadImage(&rect[0], addr);
        DrawSync(0);
        break;
    case 1:
        rect[0].w = 40;
        rect[0].h = 30;
        col = (ULONG)set_no % 3 * 40;
        row = (ULONG)set_no / 3;
        rect[0].x = ((col - 128) >> 1) + 0x2C0;
        rect[0].y = row * 30 + 0x100;
        LoadImage(&rect[0], addr);
        DrawSync(0);
        break;
    }
}

VOID Pix_move(UCHAR base, USHORT object)
{
    RECT rect[3];                   // VRAM rectangle of the source cell
    USHORT col;                     // source u
    USHORT row;                     // source row
    USHORT dcol;                    // destination u
    USHORT drow;                    // destination row
    USHORT dx;                      // destination x
    USHORT dy;                      // destination y

    // cell positions as in Pix_trans
    rect[0].w = 20;
    rect[0].h = 30;
    dcol = (ULONG)object % 3 * 40;
    drow = (ULONG)object / 3;
    dx = (((dcol - 128) >> 1) + 0x2C0) & 0xFFFC;
    dy = (drow * 30 + 0x100) & 0xFFFE;
    col = (ULONG)base % 3 * 40;
    row = (ULONG)base / 3;
    rect[0].x = ((col - 128) >> 1) + 0x2C0;
    rect[0].y = row * 30 + 0x100;
    MoveImage(&rect[0], dx, dy);
    DrawSync(0);
}

VOID Pix_clear(USHORT set_no)
{
    RECT rect[2];                   // VRAM rectangle of the empty cell
    USHORT col;                     // the cell's u
    USHORT row;                     // the cell's row

    // the source is cell 11, the last of the fourth row
    rect[0].x = 0x2A8;
    rect[0].y = 0x15A;
    rect[0].w = 20;
    rect[0].h = 30;
    col = (ULONG)set_no % 3 * 40;
    row = (ULONG)set_no / 3;
    MoveImage(&rect[0], (((col - 128) >> 1) + 0x2C0) & 0xFFFC, (row * 30 + 0x100) & 0xFFFE);
    DrawSync(0);
}
