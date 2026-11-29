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

// globals without an initialiser
ST_WORK St;                 // the status screen work

// the sprite groups { Clut, Num, pData, pPrim }: 0-11 the item screen, 12-18 the map screen,
// 19-24 the map hint screen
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

// screen set-up, by St.rtn[1]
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

// drawn while fading out, by St.rtn[1]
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
    for (; i < 10; i++)
    {
        G.SaveData.Item_work[i].Id = 0;
        G.SaveData.Item_work[i].Num = 0;
        G.SaveData.Item_work[i].Size = 0;
        Pix_clear(i);
    }
    St.equip_no_old = 0x80;
    St.equip_no = 0;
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
    Pad_rep_set(0xF000, 0xF, 4);
    Main.Vloop = 0;
    DrawSync(0);
    InitGeom();
    SetGeomOffset(160, 120);
    SetGeomScreen(G.pRoom->pRcut[G.SaveData.Cut_no].ViewR >> 7);
    Set_view(&G.pRoom->pRcut[G.SaveData.Cut_no]);
    St.clut[0] = GetClut(0x100, 0x1E8);
    St.clut[1] = GetClut(0x100, 0x1E9);
    St.clut[2] = GetClut(0x100, 0x1EA);
    St.clut[3] = GetClut(0x100, 0x1EB);
    St.clut[4] = GetClut(0x100, 0x1EC);
    St.clut[5] = GetClut(0x100, 0x1ED);
    St.clut[6] = GetClut(0x100, 0x1EE);
    St.clut[7] = GetClut(0x100, 0x1EF);
    SetDrawMode(&St.dmode[0][0], 0, 0, getTPage(1, 0, 640, 256), 0);
    SetDrawMode(&St.dmode[0][1], 0, 0, getTPage(1, 0, 640, 256), 0);
    SetDrawMode(&St.dmode[1][0], 0, 0, getTPage(0, 0, 704, 256), 0);
    SetDrawMode(&St.dmode[1][1], 0, 0, getTPage(0, 0, 704, 256), 0);
    SetDrawMode(&St.dmode[2][0], 0, 0, getTPage(0, 0, 448, 256), 0);
    SetDrawMode(&St.dmode[2][1], 0, 0, getTPage(0, 0, 448, 256), 0);
    St.list_x = 13;
    St.list_y = 82;
    St.menu_x = 126;
    St.wall_x = 14;
    St.menu_y = 26;
    St.wall_x2 = 215;
    St.wall_y = 26;
    St.cursor = 0;
    St.icursor = 0;
    St.icursor2 = 0;
    St.cursor_sub = 0;
    St.icursor_bak = 0;
    St.wall_y2 = 164;
    St.equip_id_old = G.SaveData.Item_work[St.equip_no].Id;
    St.ecg_cnt2 = 32;
    St.ecg_cnt = 32;
    St.cursor_on = 0;
    St.scan_y = 106;
    St.bright = 0;
    St.bright_cnt = 0;
    St.ecg_mode = 0;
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

    Fade_set(0x200, 0x1800, 7, 0);
    Fade_adjust(0, 0x200, 0x404040, 0);
    while (Fade_status(0) == 0)
    {
        St_exit_tbl[St.rtn[1]]();
        if (St.rtn[1] == 1)
        {
            Om_move();
            Om_trans();
        }
        Task_sleep(1);
    }
    if (St.equip_id_old != G.SaveData.Item_work[St.equip_no].Id)
    {
        Fade_set(0x200, 0, 7, 0);
        Fade_adjust(0, 0x7FFF, 0xFFFFFF, 0);
        Task_sleep(2);
        if (St.equip_no == 0x80)
        {
            G.Player.Sc_id = 1;
        }
        else
        {
            G.Player.Sc_id = G.SaveData.Item_work[St.equip_no].Id;
        }
        G.Player.Be_flg &= ~0x4000;
        G.Player.pSin_parts_ptr[15].Be_flg = 1;
        Pl_weapon_ch();
        Snd_sys_arms_set(G.Player.Sc_id, (ULONG*)TIMFile);
    }
    if (St.rtn[1] == 1)
    {
        Cut_change(G.SaveData.Cut_no_old);
    }
    else
    {
        Main.Bg_chg_flg = 2;
        Bg_set_mode(0, 0);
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
    *pStatus &= ~0x200;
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

    n = (St.rtn[1] == 0) ? 33 : 30;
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

    clut = GetClut(0, 0x1E4);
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
    d = St_map_floor_tbl[St.map_floor].pData;
    n = St_map_floor_tbl[St.map_floor].Num;
    St.map_x = (G.Player.Pos_x + 25000) / St_map_pos_tbl[St.map_no].Scale_x + St_map_pos_tbl[St.map_no].X;
    St.map_y = -(G.Player.Pos_z + 25000) / St_map_pos_tbl[St.map_no].Scale_z + St_map_pos_tbl[St.map_no].Y;
    p = St_map_ft4;
    sp = St_map_sprt;
    for (i = 0; i < 2; i++)
    {
        setPolyFT4(p);
        setSemiTrans(p, 1);
        setRGB0(p, 128, 128, 128);
        p->clut = St.clut[6];
        p->tpage = 0x1B;
        p->x0 = St.map_x - 4;
        p->y0 = St.map_y - 4;
        p->x1 = St.map_x + 4;
        p->y1 = St.map_y - 4;
        p->x2 = St.map_x - 4;
        p->y2 = St.map_y + 4;
        p->x3 = St.map_x + 4;
        p->y3 = St.map_y + 4;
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
    n = St_map_floor_tbl[St.map_floor].Num;
    x = (G.Player.Pos_x + 32000) * 10;
    x *= St_map_pos_tbl[St.map_no].Scale_x;
    x >>= 20;
    x += 5;
    x /= 10;
    x += St_map_pos_tbl[St.map_no].X;
    St.map_y = -((((G.Player.Pos_z + 32000) * 10 * St_map_pos_tbl[St.map_no].Scale_z) >> 20) + 5) / 10
               + St_map_pos_tbl[St.map_no].Y;
    p = St_map_ft4;
    if (G.Cbuf_id == 0)
    {
        p = St_map_ft4 + 1;
    }
    p->r0 = St.bright;
    p->g0 = St.bright;
    p->b0 = St.bright;
    p->x0 = x - 4;
    p->y0 = St.map_y - 4;
    p->x1 = x + 4;
    p->y1 = St.map_y - 4;
    p->x2 = x - 4;
    p->y2 = St.map_y + 4;
    p->x3 = x + 4;
    p->y3 = St.map_y + 4;
    AddPrim(&G.Ot1[G.Cbuf_id][0], p);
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
    INT row;                        // rows already given to the extra sprites of the item list

    ofs = 0;
    row = 0;
    d = St_sprt_tbl[no].pData;
    p = St_sprt_tbl[no].pPrim;
    if (G.Cbuf_id == 0)
    {
        p++;
    }
    if (no == 8 || no == 17)
    {
        if (G.SaveData.Item_work[St.icursor].Size == 1)
        {
            ofs = 8;
        }
        if (G.SaveData.Item_work[St.icursor].Size == 2)
        {
            ofs = 16;
        }
    }
    if (no == 9 || no == 18)
    {
        if (G.SaveData.Item_work[St.icursor2].Size == 1)
        {
            ofs = 2;
        }
        if (G.SaveData.Item_work[St.icursor2].Size == 2)
        {
            ofs = 4;
        }
    }
    for (i = 0; i < St_sprt_tbl[no].Num; i++)
    {
        switch (no)
        {
        case 0:
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 1:
            if (St_item_num_max() == 10 && i >= 7)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + row * 8;
                row++;
            }
            else if (St_item_num_max() == 8 && i >= 10)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + row * 8;
                row++;
            }
            else
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y;
            }
            num = St_item_num_max();
            if (num == 8 && i == 1)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + 32;
                p->u0 = d->U;
                p->v0 = d->V + 16;
            }
            else if (num == 10 && i == 1)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + 56;
                p->u0 = d->U;
                p->v0 = d->V + 32;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 2:
            if (i != 0)
            {
                p->clut = St.clut[6];
                p->x0 = d->X + St.list_x;
                p->y0 = d->Y + St.list_y;
                p->r0 = St.bright;
                p->g0 = St.bright;
                p->b0 = St.bright;
            }
            else
            {
                p->u0 = d->U;
                p->v0 = d->V + Life_status_ck() * 16;
                p->clut = St.clut[St_sprt_tbl[no].Clut + Life_status_ck()];
                p->x0 = d->X + St.list_x;
                p->y0 = d->Y + St.list_y;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 3:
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
        case 4:
            p->x0 = d->X + St.wall_x;
            p->y0 = d->Y + St.wall_y;
            break;
        case 5:
            if (i == 0)
            {
                p->x0 = St_cursor_pos[St.cursor].X + St.sel_x;
                p->y0 = St_cursor_pos[St.cursor].Y + St.sel_y;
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
                p->x0 = St_cursor_pos[St.cursor_sub].X + St.sub_x;
                p->y0 = St_cursor_pos[St.cursor_sub].Y + St.sub_y;
                p->clut = St.clut[6];
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 6:
            if (St_cursor_on() == 1)
            {
                if (i == St.cursor)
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
            p->x0 = d->X + St.sel_x;
            p->y0 = d->Y + St.sel_y;
            if ((i == 9 && St.cursor == 1) || (i == 10 && St.cursor == 3))
            {
                break;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 7:
            if (i == 0 && St.rtn[3] != 5 && St.rtn[3] != 6)
            {
                if (G.SaveData.Item_work[St.icursor].Id < 0x15)
                {
                    p->u0 = 16;
                    p->v0 = 144;
                }
                else
                {
                    p->u0 = 104;
                    p->v0 = 192;
                }
                if (St.icursor == St.equip_no)
                {
                    p->u0 = 16;
                    p->v0 = 160;
                }
            }
            p->x0 = d->X + St.sub_x;
            p->y0 = d->Y + St.sub_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 8:
            p->x0 = St_item_pos[St.icursor][0] + St_cursor_ofs0[ofs].X + St.items_x;
            p->y0 = St_item_pos[St.icursor][1] + St_cursor_ofs0[ofs].Y + St.items_y;
            if (St_cursor_on() == 1)
            {
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 9:
            if (i != 0)
            {
                p->x0 = St_item_pos[St.icursor2][0] + St.ofs_x1 + St_cursor_ofs1[ofs].X + St.items_x;
                p->y0 = St_item_pos[St.icursor2][1] + St.ofs_y1 + St_cursor_ofs1[ofs].Y + St.items_y;
            }
            else
            {
                p->x0 = St_item_pos[St.icursor2][0] + St.ofs_x0 + St_cursor_ofs1[ofs].X + St.items_x;
                p->y0 = St_item_pos[St.icursor2][1] + St.ofs_y0 + St_cursor_ofs1[ofs].Y + St.items_y;
            }
            if (St_cursor_on() == 1)
            {
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 10:
            p->x0 = d->X + St.list_x;
            p->y0 = d->Y + St.list_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 11:
            if (St.rtn[1] == 0 && St.rtn[2] == 1 && St.rtn[3] == 1)
            {
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 12:
            p->x0 = d->X;
            p->y0 = d->Y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 13:
            if (St_item_num_max() == 10 && i >= 7)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + row * 8;
                row++;
            }
            else if (St_item_num_max() == 8 && i >= 10)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + row * 8;
                row++;
            }
            else
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y;
            }
            num = St_item_num_max();
            if (num == 8 && i == 1)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + 32;
                p->u0 = d->U;
                p->v0 = d->V + 16;
            }
            else if (num == 10 && i == 1)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + 56;
                p->u0 = d->U;
                p->v0 = d->V + 32;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 14:
            if (St_cursor_on() == 1)
            {
                p->x0 = d->X + St.map_cx;
                p->y0 = d->Y + St.map_cy;
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                break;
            }
            break;
        case 15:
            p->x0 = St_cursor_pos[St.cursor].X + St.sel_x;
            p->y0 = St_cursor_pos[St.cursor].Y + St.sel_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 16:
            p->x0 = d->X + St.sel_x;
            p->y0 = d->Y + St.sel_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 17:
            p->x0 = St_item_pos[St.icursor][0] + St_cursor_ofs0[ofs].X + St.items_x;
            p->y0 = St_item_pos[St.icursor][1] + St_cursor_ofs0[ofs].Y + St.items_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 19:
            p->x0 = d->X;
            p->y0 = d->Y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 20:
            if (St_item_num_max() == 10 && i >= 7)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + row * 8;
                row++;
            }
            else if (St_item_num_max() == 8 && i >= 10)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + row * 8;
                row++;
            }
            else
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y;
            }
            num = St_item_num_max();
            if (num == 8 && i == 1)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + 32;
                p->u0 = d->U;
                p->v0 = d->V + 16;
            }
            else if (num == 10 && i == 1)
            {
                p->x0 = d->X + St.items_x;
                p->y0 = d->Y + St.items_y + 56;
                p->u0 = d->U;
                p->v0 = d->V + 32;
            }
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 21:
            p->x0 = St_cursor_pos[St.cursor].X + St.sel_x;
            p->y0 = St_cursor_pos[St.cursor].Y + St.sel_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 22:
            p->x0 = d->X + St.sel_x;
            p->y0 = d->Y + St.sel_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 23:
            p->x0 = St_item_pos[St.icursor][0] + St_cursor_ofs0[ofs].X + St.items_x;
            p->y0 = St_item_pos[St.icursor][1] + St_cursor_ofs0[ofs].Y + St.items_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            break;
        case 18:
        case 24:
            p->x0 = St_item_pos[St.icursor2][0] + St_cursor_ofs1[ofs].X + St.items_x;
            p->y0 = St_item_pos[St.icursor2][1] + St_cursor_ofs1[ofs].Y + St.items_y;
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
        p->x0 = St_item_pos[no][0] + St.items_x;
        p->y0 = St_item_pos[no][1] + St.items_y;
        AddPrim(&G.Ot1[G.Cbuf_id][0], p);
    }
    return p + 2;
}

VOID St_move_cursor(VOID)
{
    if ((LONG)G.System_flg < 0)
    {
        if ((G.Padd1 & PAD_RIGHT) && St.icursor < G.SaveData.Max_item_num - 1)
        {
            if (!(St.icursor % 2))
            {
                St.icursor++;
            }
        }
        else if ((G.Padd1 & PAD_LEFT) && St.icursor != 0)
        {
            if (St.icursor % 2)
            {
                St.icursor--;
            }
        }
        else if (G.Padd1 & PAD_DOWN)
        {
            if (G.SaveData.Max_item_num - 2 != St.icursor && G.SaveData.Max_item_num - 1 != St.icursor)
            {
                St.icursor += 2;
            }
        }
        else if (G.Padd1 & PAD_UP)
        {
            if (St.icursor >= 2)
            {
                St.icursor -= 2;
            }
        }
    }
    St.icursor2 = St.icursor;
}

VOID St_move_cursor2(VOID)
{
    if ((LONG)G.System_flg < 0)
    {
        if ((G.Padd1 & PAD_RIGHT) && St.icursor2 < G.SaveData.Max_item_num - 1)
        {
            if (!(St.icursor2 % 2))
            {
                St.icursor2++;
            }
        }
        else if ((G.Padd1 & PAD_LEFT) && St.icursor2 != 0)
        {
            if (St.icursor2 % 2)
            {
                St.icursor2--;
            }
        }
        else if (G.Padd1 & PAD_DOWN)
        {
            if (G.SaveData.Max_item_num - 2 != St.icursor2 && G.SaveData.Max_item_num - 1 != St.icursor2)
            {
                St.icursor2 += 2;
            }
        }
        else if (G.Padd1 & PAD_UP)
        {
            if (St.icursor2 >= 2)
            {
                St.icursor2 -= 2;
            }
        }
    }
}

LINE_F2* St_disp_ecg(UCHAR no, LINE_F2* p)
{
    SHORT* wave;                    // wave of this condition: y and height pairs
    USHORT i;                       // line number
    INT fade;                       // amount the colour fades along the wave

    wave = St_ecg_wave_tbl[no];
    if (G.Cbuf_id == 0)
    {
        p++;
    }
    if (St.ecg_cnt2 < 128)
    {
        St.ecg_cnt2++;
    }
    else
    {
        St.ecg_cnt2 = 32;
    }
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
    for (i = 0; i < 32; i++)
    {
        fade = i * 8;
        p->r0 = St_ecg_color_tbl[no][0] - (St_ecg_color_tbl[no][3] & 1) * fade;
        p->g0 = St_ecg_color_tbl[no][1] - ((St_ecg_color_tbl[no][3] >> 1) & 1) * fade;
        p->b0 = St_ecg_color_tbl[no][2] - ((St_ecg_color_tbl[no][3] >> 2) & 1) * fade;
        if ((ULONG)(St.ecg_cnt2 - i - 32) >= 77)
        {
            p += 2;
        }
        else
        {
            p->x0 = St.ecg_cnt2 - (i + 1) - 18 + St.list_x;
            p->y0 = wave[(St.ecg_cnt2 - i) * 2] + St.list_y;
            p->x1 = p->x0;
            p->y1 = p->y0 + wave[(St.ecg_cnt2 - i) * 2 + 1];
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
        }
    }
    switch (St.ecg_mode)
    {
    case 0:
        p += 32;
        break;
    case 1:
        for (i = 0; i < 32; i++)
        {
            p->r0 = 16;
            p->g0 = ~(i * 8);
            p->b0 = 16;
            if ((ULONG)(St.ecg_cnt - i - 31) >= 78)
            {
                p += 2;
            }
            else
            {
                p->x0 = St.ecg_cnt - (i + 1) - 18 + St.list_x;
                p->y0 = St.list_y + 34;
                p->x1 = p->x0;
                p->y1 = St.list_y + 70;
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                p += 2;
            }
        }
        if (St.ecg_cnt < 128)
        {
            St.ecg_cnt += 3;
        }
        else
        {
            St.ecg_mode = 0;
            St.ecg_cnt = 32;
        }
        break;
    case 2:
        for (i = 0; i < 32; i++)
        {
            p->r0 = 16;
            p->g0 = 16;
            p->b0 = i * 8;
            if ((ULONG)(St.scan_y - i - 34) >= 37)
            {
                p += 2;
            }
            else
            {
                p->x0 = St.list_x + 12;
                p->y0 = St.list_y + St.scan_y - i;
                p->x1 = p->x0 + 77;
                p->y1 = St.list_y + St.scan_y - i;
                AddPrim(&G.Ot1[G.Cbuf_id][0], p);
                p += 2;
            }
        }
        if (St.scan_y > 34)
        {
            St.scan_y -= 2;
        }
        else
        {
            St.ecg_mode = 0;
            St.scan_y = 106;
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
        do
        {
            i--;
            if (!(num[2] == 0 && i == 2) && !(num[1] == 0 && num[2] == 0 && i == 1) && G.SaveData.Item_work[no].Id < 0x22)
            {
                if (type == 0)
                {
                    p->x0 = x + (St_item_pos[no][0] + St.items_x);
                    p->y0 = St_item_pos[no][1] + St.items_y + 20;
                }
                else
                {
                    if (St.equip_no == 0x80)
                    {
                        goto next;
                    }
                    if (G.SaveData.Item_work[St.equip_no].Size == 2)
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
    USHORT col;                     // the cell's column offset
    USHORT row;                     // the cell's row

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
    USHORT col;                     // source column offset
    USHORT row;                     // source row
    USHORT dcol;                    // destination column offset
    USHORT drow;                    // destination row
    USHORT dx;                      // destination x
    USHORT dy;                      // destination y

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
    USHORT col;                     // the cell's column offset
    USHORT row;                     // the cell's row

    rect[0].x = 0x2A8;
    rect[0].y = 0x15A;
    rect[0].w = 20;
    rect[0].h = 30;
    col = (ULONG)set_no % 3 * 40;
    row = (ULONG)set_no / 3;
    MoveImage(&rect[0], (((col - 128) >> 1) + 0x2C0) & 0xFFFC, (row * 30 + 0x100) & 0xFFFE);
    DrawSync(0);
}
