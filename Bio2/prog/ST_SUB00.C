/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ST_SUB00.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "SCE0.H"
#include "SCE1.H"
#include "STATUS.H"
#include "ST_SUB00.H"
#include "ST_SUB01.H"
#include "ST_SUB04.H"
#include "MONITOR.H"
#include "CD.H"
#include "CUT.H"
#include "MOJIDISP.H"
#include "OM.H"
#include "ESP.H"
#include "TRANS.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
INT Map_Uatari;             // G.SaveData.U_atari before a map area hit, restored by Aot_hint_exit

// map number and floor routines, one per stage
VOID (*St_map_tbl[6])(VOID) =
{
    St_map_stage0, // 0 //
    St_map_stage1, // 1 //
    St_map_stage2, // 2 //
    St_map_stage3, // 3 //
    St_map_stage4, // 4 //
    St_map_stage5 // 5 //
};

// item command routines, by St.rtn[3]
VOID (*St_cmd_tbl[1])(VOID) = { St_cmd_move };

// sub routines that use or equip an item, by St.rtn[4]
VOID (*St_combine_tbl[7])(VOID) =
{
    St_combine_check, // 0 //
    St_equip_in, // 1 //
    St_equip_out, // 2 //
    St_use_item, // 3 //
    St_nothing, // 4 //
    St_equip_change, // 5 //
    St_cant_use // 6 //
};

// sub routines that combine two items, by St.rtn[4]
VOID (*St_mix_tbl[2])(VOID) =
{
    St_mix_select, // 0 //
    St_mix_anime // 1 //
};

// map picture file number of each floor
USHORT St_map_file[14] =
{
    MAP01_PIX, // 0 //
    MAP02_PIX, // 1 //
    MAP03_PIX, // 2 //
    MAP04_PIX, // 3 //
    MAP05_PIX, // 4 //
    MAP06_PIX, // 5 //
    MAP07_PIX, // 6 //
    MAP08_PIX, // 7 //
    MAP09_PIX, // 8 //
    MAP0A_PIX, // 9 //
    MAP0B_PIX, // 10 //
    MAP0C_PIX, // 11 //
    MAP0D_PIX, // 12 //
    0          // 13 //
};

// map area handlers, by MAP_AOT.Type
INT (*Map_aot_func_tbl[5])() =
{
    Aot_hint_exit, // 0 //
    Aot_hint_nop0, // 1 //
    Aot_hint_nop1, // 2 //
    Aot_hint_event, // 3 //
    Aot_hint_key // 4 //
};

// map screen routines, by St.rtn[2]
VOID (*St_map_screen_tbl[3])(VOID) =
{
    St_map_menu, // 0 //
    St_map_cursor, // 1 //
    Map_cursor_move // 2 //
};

VOID St_init_item_screen(VOID)
{
    USHORT i;                       // sprite group number

    i = 0;
    St_init_line(St_prim_f);
    St_init_map_sprt();
    do
    {
        St_init_sprt(i);
        i++;
    } while (i < 12);
    St_init_num_sprt(St_num_sprt);
    St_init_item_sprt(St_item_sprt);
    Bg_set_mode(BG_MODE_CLEAR, 0);
    St.items_x = 215;
    St.items_y = 26;
    St.sel_x = 126;
    St.sel_y = 166;
    St.sub_x = 142;
    St.sub_y = 264;
    St.map_cx = 0;
    St.map_cy = 0;
    if (St.equip_no == 0x80)
    {
        St.face_col = 0x80;
        St.face_y = -55;
    }
    else
    {
        St.face_col = 0x3E;
        St.face_y = 0;
    }
    if (G.SaveData.Item_work[St.equip_no].Size == 0)
    {
        St.equip_x = 150;
        St.equip_y = 58;
    }
    if (G.SaveData.Item_work[St.equip_no].Size == 1)
    {
        St.equip_x = 130;
        St.equip_y = 58;
    }
    if (G.SaveData.Item_work[St.equip_no].Size == 2)
    {
        St.equip_x = 170;
        St.equip_y = 58;
    }
    Fade_set(0x200, -0x1800, 7, 0);
    Fade_adjust(0, 0x2200, 0x404040, 0);
    while (Fade_status(0) == 0)
    {
        St_disp_item_screen();
        Task_sleep(1);
    }
    St_disp_item_screen();
}

VOID St_item_screen(VOID)
{
    UCHAR id;                       // id of the equipped item

    id = G.SaveData.Item_work[St.equip_no].Id;
    if (G.Padd2_trg & PAD_TRIANGLE)
    {
        G.SaveData.Item_work[St.equip_no].Num = Item_data_tbl[id].Item_max;
    }
    switch (St.rtn[2])
    {
    case 0:
        if (G.Padd1_trg & PAD_L1)
        {
            St.cursor = 1;
            St.rtn[2] = 1;
            St_map_tbl[G.SaveData.Stage_no]();
            Task_execute(2, St_map_read_task);
        }
        else if (G.Padd1_trg & PAD_R1)
        {
            St.cursor = 3;
            St.rtn[2] = 2;
        }
        else if (G.Padd1_trg & PAD_RIGHT)
        {
            St.cursor = 3;
        }
        else if (G.Padd1_trg & PAD_LEFT)
        {
            St.cursor = 1;
        }
        else if (G.Padd1_trg & PAD_DOWN)
        {
            St.cursor = 2;
        }
        else if (G.Padd1_trg & PAD_UP)
        {
            St.cursor = 0;
        }
        else if ((G.Key_trg & KEY_CONFIRM) && St.cursor != 4)
        {
            if (St.cursor != 0)
            {
                St.cursor_on = 0;
            }
            else
            {
                St.cursor_on = 1;
            }
            St.icursor = 0;
            St.icursor2 = 0;
            St.rtn[3] = 0;
            St.rtn[4] = 0;
            switch (St.cursor)
            {
            case 0:
                St.rtn[2] = 3;
                break;
            case 1:
                St.rtn[2] = 1;
                St_map_tbl[G.SaveData.Stage_no]();
                Task_execute(2, St_map_read_task);
                break;
            case 2:
                St.rtn[0]++;
                St.cursor_on = 0;
                break;
            case 3:
                St.rtn[2] = 2;
                break;
            }
        }
        else if ((G.Padd1_trg & PAD_START) || (G.Key_trg & KEY_CANCEL))
        {
            St.rtn[0]++;
        }
        break;
    case 1:
        St_map();
        break;
    case 2:
        St_file();
        break;
    case 3:
        St_item_cmd();
        break;
    }
    St_disp_item_screen();
}

VOID St_disp_item_screen(VOID)
{
    SPRT* p;                        // sprite being placed and queued
    USHORT i;                       // sprite group or item slot

    St_disp_sprt(0);
    St_disp_ecg(Life_status_ck(), St_prim_f);
    for (i = 1; i < 12; i++)
    {
        St_disp_sprt(i);
    }
    p = St_num_sprt;
    if (G.Cbuf_id == 0)
    {
        p = St_num_sprt + 1;
    }
    for (i = 0; i < 10; i++)
    {
        p = St_disp_num(p, i, Item_data_tbl[G.SaveData.Item_work[i].Id].Color, 0);
    }
    St_disp_num(p, St.equip_no, Item_data_tbl[G.SaveData.Item_work[St.equip_no].Id].Color, 1);
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.dmode[1][G.Cbuf_id]);
    if (St.rtn[1] == 0 && St.rtn[2] == 1 && St.rtn[3] == 1)
    {
        St_disp_map_marker();
        AddPrim(&G.Ot1[G.Cbuf_id][0], &St.dmode[2][G.Cbuf_id]);
    }
    p = St_item_sprt;
    if (G.Cbuf_id == 0)
    {
        p = St_item_sprt + 1;
    }
    for (i = 0; i < 10; i++)
    {
        p = St_disp_slot(i, p);
    }
    p->r0 = St.face_col;
    p->g0 = St.face_col;
    p->b0 = St.face_col;
    p->x0 = St.menu_x + 24;
    p->y0 = St.menu_y + St.face_y + 88;
    AddPrim(&G.Ot1[G.Cbuf_id][0], p);
    p += 2;
    if (St.equip_no != 0x80)
    {
        if (G.SaveData.Item_work[St.equip_no].Size == 0)
        {
            p->u0 = St_item_uv[St.equip_no][0];
            p->v0 = St_item_uv[St.equip_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 4;
        }
        if (G.SaveData.Item_work[St.equip_no].Size == 1)
        {
            p->u0 = St_item_uv[St.equip_no][0];
            p->v0 = St_item_uv[St.equip_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
            p->u0 = St_item_uv[St.equip_no + 1][0];
            p->v0 = St_item_uv[St.equip_no + 1][1];
            p->x0 = St.equip_x + 40;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
        }
        if (G.SaveData.Item_work[St.equip_no].Size == 2)
        {
            p->u0 = St_item_uv[St.equip_no - 1][0];
            p->v0 = St_item_uv[St.equip_no - 1][1];
            p->x0 = St.equip_x - 40;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
            p->u0 = St_item_uv[St.equip_no][0];
            p->v0 = St_item_uv[St.equip_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
        }
    }
    else
    {
        p += 4;
    }
    p->x0 = St.menu_x + 5;
    p->y0 = St.menu_y + 32;
    AddPrim(&G.Ot1[G.Cbuf_id][0], p);
    p += 2;
    p->x0 = St.wall_x;
    p->y0 = St.wall_y;
    AddPrim(&G.Ot1[G.Cbuf_id][0], p);
    p += 2;
    for (i = 0; i < 48; i++)
    {
        AddPrim(&G.Ot1[G.Cbuf_id][0], p);
        p += 2;
    }
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.dmode[0][G.Cbuf_id]);
}

VOID St_item_cmd(VOID)
{
    UCHAR id;                       // id of the equipped item
    UCHAR old;                      // item cursor before it moves to the equipped weapon

    id = G.SaveData.Item_work[St.equip_no].Id;
    if (G.Padd2_trg & PAD_TRIANGLE)
    {
        G.SaveData.Item_work[St.equip_no].Num = Item_data_tbl[id].Item_max;
    }
    if (G.Padd1_trg & PAD_SELECT)
    {
        St.dbg_id = 0;
        St.dbg_rtn = 1;
    }
    switch (St.dbg_rtn)
    {
    case 0:
        break;
    case 1:
        Cd_read(ITEMALL_PIX, (ULONG*)St_load_buf, 0);
    case 2:
        Pix_trans(St.icursor, 0, (ULONG*)(St_load_buf + St.dbg_id * 0x4B0));
        G.SaveData.Item_work[St.icursor].Id = St.dbg_id;
        G.SaveData.Item_work[St.icursor].Num = 10;
        G.SaveData.Item_work[St.icursor].Size = 0;
        St.dbg_rtn = 3;
        break;
    case 3:
        if (G.Padd1_trg & PAD_R1)
        {
            St.dbg_rtn = 2;
            St.dbg_id++;
        }
        else if (G.Padd1_trg & PAD_L1)
        {
            St.dbg_rtn = 2;
            St.dbg_id--;
        }
        else if (G.Padd1_trg & PAD_R2)
        {
            St.dbg_rtn = 2;
            St.dbg_id += 10;
        }
        else if (G.Padd1_trg & PAD_L2)
        {
            St.dbg_rtn = 2;
            St.dbg_id -= 10;
        }
        else if (G.Padd1_trg & PAD_CIRCLE)
        {
            St.dbg_rtn = 0;
        }
        else if (G.Padd1_trg & PAD_TRIANGLE)
        {
            G.SaveData.Item_work[St.icursor].Num++;
        }
        if (St.dbg_id >= 72)
        {
            St.dbg_id = 71;
        }
        Print8(0xD200DC, 0, "ITEM ID %d", St.dbg_id);
        break;
    }

    switch (St.rtn[3])
    {
    case 0:
        if (St.sel_y < 251)
        {
            St.sel_y += 14;
        }
        else
        {
            St.rtn[3]++;
        }
        break;
    case 1:
        if ((LONG)G.System_flg < 0)
        {
            if (G.Padd1 & PAD_RIGHT)
            {
                if (St.icursor == 10)
                {
                    St.icursor = St.icursor_bak;
                }
                else if (!(St.icursor % 2))
                {
                    St.icursor++;
                }
            }
            else if (G.Padd1 & PAD_LEFT)
            {
                if (St.icursor == 10)
                {
                    St.icursor = St.icursor_bak;
                }
                else if (St.icursor % 2)
                {
                    St.icursor--;
                }
                else if (St.equip_no != 0x80)
                {
                    old = St.icursor;
                    St.icursor = 10;
                    St.icursor_bak = old;
                }
            }
            else if (G.Padd1 & PAD_DOWN)
            {
                if (St.icursor == 10)
                {
                    St.icursor = St.icursor_bak;
                }
                else if (G.SaveData.Max_item_num - 2 != St.icursor && G.SaveData.Max_item_num - 1 != St.icursor)
                {
                    St.icursor += 2;
                }
            }
            else if (G.Padd1 & PAD_UP)
            {
                if (St.icursor >= 2)
                {
                    if (St.icursor == 10)
                    {
                        St.icursor = St.icursor_bak;
                    }
                    else
                    {
                        St.icursor -= 2;
                    }
                }
            }
        }
        if (G.Key_trg & KEY_CONFIRM)
        {
            if (St.icursor != 10)
            {
                if (G.SaveData.Item_work[St.icursor].Id != 0)
                {
                    St.cursor_sub = 0;
                    St.rtn[3] = 3;
                }
            }
            else if (St.equip_no != 0x80)
            {
                St.rtn[3] = 5;
                St.rtn[4] = 2;
                St.step = 0;
                St.face_col = 0x3E;
                St.icursor = St.icursor_bak;
                St.icursor2 = St.icursor_bak;
                break;
            }
        }
        else if (G.Key_trg & KEY_CANCEL)
        {
            St.rtn[3] = 2;
        }
        else if (G.Padd1_trg & PAD_START)
        {
            St.rtn[0]++;
        }
        if (St.icursor != 10)
        {
            Name_disp(0x18, 0xA8, 1, G.SaveData.Item_work[St.icursor].Id);
        }
        else
        {
            Name_disp(0x18, 0xA8, 1, 1);
        }
        St.icursor2 = St.icursor;
        break;
    case 2:
        if (St.sel_y < 167)
        {
            St.cursor_on = 0;
            St.rtn[2] = 0;
            St.rtn[3] = 0;
            St.rtn[4] = 0;
        }
        else
        {
            St.sel_y -= 14;
        }
        break;
    case 3:
        if (St.sub_y >= 167)
        {
            St.sub_y -= 14;
        }
        else
        {
            St.rtn[3]++;
        }
        break;
    case 4:
        if (G.Padd1_trg & PAD_RIGHT)
        {
            St.cursor_sub = 3;
        }
        else if (G.Padd1_trg & PAD_LEFT)
        {
            St.cursor_sub = 1;
        }
        else if (G.Padd1_trg & PAD_DOWN)
        {
            St.cursor_sub = 2;
        }
        else if (G.Padd1_trg & PAD_UP)
        {
            St.cursor_sub = 0;
        }
        else if ((G.Key_trg & KEY_CONFIRM) && St.cursor_sub != 4)
        {
            if (G.SaveData.Item_work[St.icursor].Id != 0)
            {
                if (St.icursor != 10)
                {
                    if (St.cursor_sub == 0)
                    {
                        St.rtn[3] = 5;
                    }
                    if (St.cursor_sub == 2)
                    {
                        St.rtn[3] = 8;
                    }
                    if (St.cursor_sub == 3)
                    {
                        St.rtn[3] = 7;
                    }
                }
                else if (St.equip_no != 0x80)
                {
                    St.rtn[3] = 5;
                    St.rtn[4] = 2;
                    St.step = 0;
                    St.face_col = 0x3E;
                }
            }
            else
            {
                St.rtn[3] = 6;
            }
        }
        else if (G.Key_trg & KEY_CANCEL)
        {
            St.rtn[3] = 6;
        }
        break;
    case 5:
        St_combine();
        break;
    case 6:
        if (St.sub_y < 251)
        {
            St.sub_y += 14;
        }
        else
        {
            St.rtn[3] = 1;
        }
        break;
    case 7:
        St_mix();
        break;
    case 8:
        if (St.sub_y < 251)
        {
            St.sub_y += 14;
        }
        else
        {
            St.rtn[3] = 2;
        }
        break;
    }
}

VOID St_cmd(VOID)
{
    St_cmd_tbl[St.rtn[3]]();
}

VOID St_cmd_move(VOID)
{
    St_move_cursor();
    if (G.Key_trg & KEY_CANCEL)
    {
        St.rtn[2] = 0;
        St.cursor_on = 0;
    }
}

VOID St_combine(VOID)
{
    St_combine_tbl[St.rtn[4]]();
}

VOID St_combine_check(VOID)
{
    UCHAR id;                       // id of the selected item

    id = G.SaveData.Item_work[St.icursor].Id;
    if (id < 0x15)
    {
        St.step = 0;
        if (G.SaveData.Item_work[St.equip_no].Id == G.SaveData.Item_work[St.icursor].Id)
        {
            St.rtn[4] = 2;
            St.face_col = 0x3E;
        }
        else if (St.equip_no == 0x80)
        {
            St.face_col = 0x80;
            St.rtn[4] = 1;
        }
        else
        {
            St.face_col = 0x3E;
            St.rtn[4] = 5;
        }
    }
    else if (id >= 0x22 && id <= 0x2F && id != 0x25)
    {
        St.rtn[4] = 3;
    }
    else
    {
        St.rtn[4] = 6;
        St.step = 0;
    }
}

VOID St_equip_in(VOID)
{
    switch (St.step)
    {
    case 5:
        St.equip_no_old = St.equip_no;
        St.equip_no = St.icursor;
        if (G.SaveData.Item_work[St.equip_no].Size == 0)
        {
            St.equip_x = 150;
            St.equip_y = 53;
        }
        if (G.SaveData.Item_work[St.equip_no].Size == 1)
        {
            St.equip_x = 130;
            St.equip_y = 47;
        }
        if (G.SaveData.Item_work[St.equip_no].Size == 2)
        {
            St.equip_x = 170;
            St.equip_y = 47;
        }
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (St.equip_no_old == 0x80)
        {
            St.face_col -= 6;
        }
        St.face_y += 5;
        St.equip_y += 1;
        St.step++;
        break;
    case 11:
        St.rtn[3] = 6;
        St.rtn[4] = 0;
        St.step = 0;
        break;
    }
}

VOID St_equip_out(VOID)
{
    switch (St.step)
    {
    case 5:
        St.equip_no = 0x80;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        St.face_col += 6;
        St.face_y += -5;
        St.step++;
        St.equip_y += -1;
        break;
    case 11:
        St.rtn[3] = 6;
        St.rtn[4] = 0;
        St.step = 0;
        break;
    }
}

VOID St_use_item(VOID)
{
    UCHAR heal;                     // the full life value healed from
    INT id;                         // selected item id - 0x22

    heal = 100;
    id = G.SaveData.Item_work[St.icursor].Id - 0x22;
    switch (St.step)
    {
    case 0:
        switch ((UCHAR)id)
        {
        case 1:
        case 4:
            St.ecg_mode = 2;
            break;
        case 0:
        case 2:
        case 3:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
            St.ecg_mode = 1;
            break;
        case 12:
            break;
        default:
            G.Player.Life = 0x4D;
            break;
        }
        St.step++;
        break;
    case 1:
        if (St.ecg_mode == 0)
        {
            St.step = 2;
        }
        break;
    case 2:
        G.SaveData.Item_work[St.icursor].Id = 0;
        G.SaveData.Item_work[St.icursor].Num = 0;
        G.SaveData.Item_work[St.icursor].Size = 0;
        Sort_item();
        switch ((UCHAR)id)
        {
        case 1:
            *(USHORT*)&G.Player.Life += heal / 4;
            G.Player.Status_flg &= ~PL_STAT_POISON;
            break;
        case 2:
            *(USHORT*)&G.Player.Life += heal / 4;
            break;
        case 4:
            G.Player.Status_flg &= ~PL_STAT_POISON;
            break;
        case 5:
        case 6:
            *(USHORT*)&G.Player.Life += heal / 2;
            break;
        case 7:
            *(USHORT*)&G.Player.Life += heal / 4;
            G.Player.Status_flg &= ~PL_STAT_POISON;
            break;
        case 9:
            *(USHORT*)&G.Player.Life = *(USHORT*)&G.Player.Life + heal / 2 + heal / 4;
            break;
        case 0:
        case 8:
        case 11:
            G.Player.Life = heal;
            break;
        case 10:
        case 12:
            *(USHORT*)&G.Player.Life += heal / 2;
            G.Player.Status_flg &= ~PL_STAT_POISON;
            break;
        case 3:
            break;
        default:
            G.Player.Life = 0x4D;
            break;
        }
        St.ecg_cnt2 = 32;
        St.rtn[4] = 0;
        St.step = 0;
        St.rtn[3] = 6;
        break;
    }
}

VOID St_nothing(VOID)
{
}

VOID St_equip_change(VOID)
{
    UCHAR old;                      // slot equipped before

    switch (St.step)
    {
    case 0:
        old = St.equip_no;
        St.equip_no = St.icursor;
        St.equip_no_old = old;
        if (G.SaveData.Item_work[St.equip_no].Size == 0)
        {
            St.equip_x = 172;
            St.equip_y = 58;
        }
        if (G.SaveData.Item_work[St.equip_no].Size == 1)
        {
            St.equip_x = 130;
            St.equip_y = 47;
        }
        if (G.SaveData.Item_work[St.equip_no].Size == 2)
        {
            St.equip_x = 170;
            St.equip_y = 47;
        }
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        if (G.SaveData.Item_work[St.equip_no].Size == 0)
        {
            St.equip_x -= 2;
        }
        else
        {
            St.equip_y++;
        }
        if (St.equip_no_old == 0x80)
        {
            St.face_col -= 6;
        }
        St.step++;
        break;
    case 11:
        St.rtn[3] = 6;
        St.rtn[4] = 0;
        St.step = 0;
        break;
    }
}

VOID St_cant_use(VOID)
{
    switch (St.step)
    {
    case 0:
        if (St.sub_y < 251)
        {
            St.sub_y += 14;
        }
        else
        {
            St.step = 1;
        }
        break;
    case 1:
        Mess_set(0xA80018, 0x8400, 0, 0);
        St.step = 2;
        break;
    case 2:
        if (!(Moji.Mess_flg & MESS_FLG_ACTIVE))
        {
            St.rtn[3] = 1;
            St.rtn[4] = 0;
            St.step = 0;
        }
        break;
    }
}

VOID St_mix(VOID)
{
    St_mix_tbl[St.rtn[4]]();
}

VOID St_mix_select(VOID)
{
    St_move_cursor2();
    if (G.Key_trg & KEY_CANCEL)
    {
        St.rtn[3] = 6;
    }
    else if (G.Key_trg & KEY_CONFIRM)
    {
        if (Mix_item(Check_item_mix()))
        {
            Sort_item();
            St.step = 0;
            St.rtn[4] = 1;
        }
        else
        {
            St.rtn[3] = 6;
        }
    }
}

VOID St_mix_anime(VOID)
{
    switch (St.step)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        St.ofs_x0++;
        St.ofs_y0++;
        St.ofs_x1--;
        St.ofs_y1--;
        St.step++;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        St.icursor2 = St.icursor;
        St.ofs_x0--;
        St.ofs_y0--;
        St.ofs_x1++;
        St.ofs_y1++;
        St.step++;
        break;
    case 16:
        St.rtn[3] = 6;
        St.step = 0;
        St.rtn[4] = 0;
        St.ofs_x0 = 0;
        St.ofs_y0 = 0;
        St.ofs_x1 = 0;
        St.ofs_y1 = 0;
        break;
    }
}

VOID St_map_stage0(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_no = G.SaveData.Room_no;
    case 1:
        St.map_no = G.SaveData.Room_no;
    case 2:
        St.map_no = G.SaveData.Room_no;
    case 3:
        St.map_no = G.SaveData.Room_no;
    case 4:
        St.map_no = G.SaveData.Room_no;
    case 5:
        St.map_no = G.SaveData.Room_no;
    case 6:
        St.map_no = G.SaveData.Room_no;
    case 7:
        St.map_no = G.SaveData.Room_no;
    case 8:
        St.map_no = G.SaveData.Room_no;
    case 9:
        St.map_no = G.SaveData.Room_no;
    case 10:
        St.map_no = G.SaveData.Room_no;
    case 11:
        St.map_no = G.SaveData.Room_no;
        St.map_floor = 2;
        break;
    case 12:
        St.map_no = G.SaveData.Room_no;
    case 13:
        St.map_no = G.SaveData.Room_no;
    case 14:
        St.map_no = G.SaveData.Room_no;
    case 15:
        St.map_no = G.SaveData.Room_no;
    case 16:
        St.map_no = G.SaveData.Room_no;
    case 17:
        St.map_no = G.SaveData.Room_no;
        St.map_floor = 3;
        break;
    case 18:
        St.map_no = G.SaveData.Room_no;
    case 19:
        St.map_no = G.SaveData.Room_no;
    case 20:
        St.map_no = G.SaveData.Room_no;
    case 21:
        St.map_no = G.SaveData.Room_no;
    case 22:
        St.map_no = G.SaveData.Room_no;
        St.map_floor = 4;
        break;
    case 23:
        St.map_no = G.SaveData.Room_no;
        St.map_floor = 5;
        break;
    case 24:
        St.map_no = G.SaveData.Room_no;
    case 25:
        St.map_no = G.SaveData.Room_no;
    case 26:
        St.map_no = G.SaveData.Room_no;
    case 27:
        St.map_no = G.SaveData.Room_no;
    case 28:
        St.map_no = G.SaveData.Room_no;
    case 29:
        St.map_no = G.SaveData.Room_no;
        St.map_floor = 0;
        break;
    case 30:
        St.map_no = G.SaveData.Room_no;
    case 31:
        St.map_no = G.SaveData.Room_no;
    case 32:
        St.map_no = G.SaveData.Room_no;
    case 33:
        St.map_no = G.SaveData.Room_no;
    case 34:
        St.map_no = G.SaveData.Room_no;
    case 35:
        St.map_no = G.SaveData.Room_no;
    case 36:
        St.map_no = G.SaveData.Room_no;
    case 37:
        St.map_no = G.SaveData.Room_no;
        St.map_floor = 1;
        break;
    }
}

VOID St_map_stage1(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_no = G.SaveData.Room_no;
    case 1:
        St.map_no = G.SaveData.Room_no;
    case 2:
        St.map_no = G.SaveData.Room_no;
    case 3:
        St.map_no = G.SaveData.Room_no;
    case 4:
        St.map_no = G.SaveData.Room_no;
    case 5:
        St.map_no = G.SaveData.Room_no;
    case 6:
        St.map_no = G.SaveData.Room_no;
    case 7:
        St.map_no = G.SaveData.Room_no;
    case 8:
        St.map_no = G.SaveData.Room_no;
    case 9:
        St.map_floor = 6;
        St.map_no = G.SaveData.Room_no + 0x26;
        break;
    case 10:
        St.map_no = G.SaveData.Room_no;
    case 11:
        St.map_floor = 13;
        St.map_no = G.SaveData.Room_no + 0x26;
        break;
    }
}

VOID St_map_stage2(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_no = G.SaveData.Room_no;
    case 1:
        St.map_no = G.SaveData.Room_no;
    case 2:
        St.map_no = G.SaveData.Room_no;
    case 3:
        St.map_no = G.SaveData.Room_no;
    case 4:
        St.map_no = G.SaveData.Room_no;
    case 5:
        St.map_no = G.SaveData.Room_no;
    case 6:
        St.map_no = G.SaveData.Room_no;
    case 7:
        St.map_no = G.SaveData.Room_no;
    case 8:
        St.map_no = G.SaveData.Room_no;
    case 9:
        St.map_no = G.SaveData.Room_no;
    case 10:
        St.map_no = G.SaveData.Room_no;
    case 11:
        St.map_no = G.SaveData.Room_no;
    case 12:
        St.map_no = G.SaveData.Room_no;
    case 13:
        St.map_no = G.SaveData.Room_no;
    case 14:
        St.map_no = G.SaveData.Room_no;
    case 15:
        St.map_no = G.SaveData.Room_no;
    case 16:
        St.map_no = G.SaveData.Room_no;
    case 17:
        St.map_no = G.SaveData.Room_no;
    case 18:
        St.map_no = G.SaveData.Room_no;
    case 19:
        St.map_no = G.SaveData.Room_no;
    case 20:
        St.map_no = G.SaveData.Room_no;
    case 21:
        St.map_no = G.SaveData.Room_no;
    case 22:
        St.map_no = G.SaveData.Room_no;
    case 23:
        St.map_no = G.SaveData.Room_no;
    case 24:
        St.map_no = G.SaveData.Room_no;
    case 25:
        St.map_no = G.SaveData.Room_no;
    case 26:
        St.map_no = G.SaveData.Room_no;
    case 27:
        St.map_no = G.SaveData.Room_no;
    case 28:
        St.map_no = G.SaveData.Room_no;
    case 29:
        St.map_no = G.SaveData.Room_no;
    case 30:
        St.map_no = G.SaveData.Room_no;
    case 31:
        St.map_floor = 7;
        St.map_no = G.SaveData.Room_no + 0x32;
        break;
    }
}

VOID St_map_stage3(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_no = G.SaveData.Room_no;
    case 1:
        St.map_no = G.SaveData.Room_no;
    case 2:
        St.map_no = G.SaveData.Room_no;
    case 3:
        St.map_no = G.SaveData.Room_no;
    case 4:
        St.map_no = G.SaveData.Room_no;
    case 5:
        St.map_no = G.SaveData.Room_no;
    case 6:
        St.map_no = G.SaveData.Room_no;
    case 7:
        St.map_no = G.SaveData.Room_no;
    case 8:
        St.map_no = G.SaveData.Room_no;
    case 9:
        St.map_no = G.SaveData.Room_no;
    case 10:
        St.map_no = G.SaveData.Room_no;
    case 11:
        St.map_floor = 8;
        St.map_no = G.SaveData.Room_no + 0x41;
        break;
    }
}

VOID St_map_stage4(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_no = G.SaveData.Room_no;
    case 1:
        St.map_no = G.SaveData.Room_no;
    case 2:
        St.map_no = G.SaveData.Room_no;
    case 3:
        St.map_no = G.SaveData.Room_no;
    case 4:
        St.map_no = G.SaveData.Room_no;
    case 5:
        St.map_no = G.SaveData.Room_no;
    case 6:
        St.map_no = G.SaveData.Room_no;
    case 7:
        St.map_no = G.SaveData.Room_no;
        goto upper;
    case 12:
        St.map_no = G.SaveData.Room_no;
    case 13:
        St.map_no = G.SaveData.Room_no;
    case 14:
        St.map_floor = 10;
        St.map_no = G.SaveData.Room_no + 0x4D;
        break;
    case 15:
        St.map_no = G.SaveData.Room_no;
    case 16:
        St.map_floor = 11;
        St.map_no = G.SaveData.Room_no + 0x4D;
        break;
    case 8:
    case 17:
    upper:
        St.map_no = G.SaveData.Room_no;
    case 9:
    case 18:
        St.map_no = G.SaveData.Room_no;
    case 10:
    case 19:
        St.map_no = G.SaveData.Room_no;
    case 11:
    case 20:
        St.map_floor = 9;
        St.map_no = G.SaveData.Room_no + 0x4D;
        break;
    }
}

VOID St_map_stage5(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_no = G.SaveData.Room_no;
    case 1:
        St.map_no = G.SaveData.Room_no;
    case 2:
        St.map_no = G.SaveData.Room_no;
    case 3:
        St.map_no = G.SaveData.Room_no;
    case 4:
        St.map_no = G.SaveData.Room_no;
    case 5:
        St.map_no = G.SaveData.Room_no;
    case 6:
        St.map_no = G.SaveData.Room_no;
    case 7:
        St.map_floor = 12;
        St.map_no = G.SaveData.Room_no + 0x62;
        break;
    }
}

VOID St_map(VOID)
{
    RECT rect;                      // VRAM area under the map picture

    switch (St.rtn[3])
    {
    case 0:
        if (St.rtn[4] < 25)
        {
            St.items_x += 15;
            St.list_x -= 9;
            St.list_y += 9;
            St.menu_y -= 7;
            St.equip_y -= 7;
            St.sel_y += 7;
            St.wall_x -= 8;
            St.rtn[4]++;
        }
        else
        {
            rect.x = 0x1C0;
            rect.y = 0x100;
            rect.w = 0x40;
            rect.h = 0x100;
            StoreImage(&rect, (ULONG*)St_load_buf);
            DrawSync(0);
            if (Monitor.Task[2].Status != 0)
            {
                break;
            }
            rect.x = 0x1C0;
            rect.y = 0x100;
            rect.w = 0x40;
            rect.h = 0x100;
            LoadImage(&rect, (ULONG*)St_map_img_buf);
            DrawSync(0);
            St_init_map_sprt();
            St.rtn[3]++;
            St.rtn[4] = 0;
        }
        break;
    case 1:
        if ((G.Key_trg & KEY_CANCEL) || (G.Padd1_trg & PAD_L1))
        {
            St.rtn[3]++;
        }
        break;
    case 2:
        if (St.rtn[4] < 25)
        {
            St.items_x -= 15;
            St.list_x += 9;
            St.list_y -= 9;
            St.menu_y += 7;
            St.equip_y += 7;
            St.sel_y -= 7;
            St.wall_x += 8;
            St.rtn[4]++;
        }
        else
        {
            rect.x = 0x1C0;
            rect.y = 0x100;
            rect.w = 0x40;
            rect.h = 0x100;
            LoadImage(&rect, (ULONG*)St_load_buf);
            DrawSync(0);
            St.cursor_on = 0;
            St.rtn[2] = 0;
            St.rtn[3] = 0;
            St.rtn[4] = 0;
        }
        break;
    }
}

VOID St_map_read_task(VOID)
{
    Cd_read(St_map_file[St.map_floor], (ULONG*)St_map_img_buf, 1);
    Task_exit();
}

VOID St_file(VOID)
{
    switch (St.rtn[3])
    {
    case 0:
        if (St.rtn[4] < 25)
        {
            St.items_x -= 15;
            St.list_y -= 9;
            St.menu_x -= 7;
            St.equip_x -= 7;
            St.sel_y += 7;
            St.wall_y -= 8;
            St.rtn[4]++;
        }
        else
        {
            St.rtn[3]++;
            St.rtn[4] = 0;
        }
        break;
    case 1:
        if ((G.Key_trg & KEY_CANCEL) || (G.Padd1_trg & PAD_R1))
        {
            St.rtn[3]++;
        }
        break;
    case 2:
        if (St.rtn[4] < 25)
        {
            St.items_x += 15;
            St.list_y += 9;
            St.menu_x += 7;
            St.equip_x += 7;
            St.sel_y -= 7;
            St.wall_y += 8;
            St.rtn[4]++;
        }
        else
        {
            St.cursor_on = 0;
            St.rtn[2] = 0;
            St.rtn[3] = 0;
            St.rtn[4] = 0;
        }
        break;
    }
}

VOID St_init_map_screen(VOID)
{
    CHAR path0[] = "d:/bio2/psx/data/room115u.scd";  // room script file name, unused
    CHAR path1[] = "d:/bio2/psx/data/room506u.scd";  // room script file name of the fifth stage, unused
    SPRT* p;                        // end of the sprites set up so far
    USHORT i;                       // sprite group, then frames left

    G.SaveData.Cut_no_old = G.SaveData.Cut_no;
    i = 12;
    Cut_change(St.cut_no);
    Task_sleep(2);
    do
    {
        p = St_init_sprt(i);
        i++;
    } while (i < 19);
    p = St_init_num_sprt(p);
    St_init_item_sprt(p);
    if (G.SaveData.Stage_no + 1 == 1)
    {
        Cd_read(ROOM115U_SCD, (ULONG*)TIMFile, 0);
    }
    else if (G.SaveData.Stage_no + 1 == 5)
    {
        Cd_read(ROOM506U_SCD, (ULONG*)TIMFile, 0);
    }
    Sce.Type = 2;
    Sce.pCScd = (UCHAR*)TIMFile;
    G.SaveData.Map_scr_flg = 0;
    Map_aot_ctr = 0;
    Event_exec(10, 0);
    Map_sce_scheduler_main();
    St.items_x = 340;
    St.items_y = 26;
    St.map_cx = 157;
    St.map_cy = 110;
    St.sel_x = 126;
    St.sel_y = 166;
    St.face_y = 0;
    St.file_no = 0x80;
    Fade_set(0x200, -0x1800, 7, 0);
    Fade_adjust(0, 0x2200, 0x404040, 0);
    i = 29;
    do
    {
        St_disp_map_screen();
        Om_move();
        Om_trans();
        Task_sleep(1);
    } while (i-- != 0);
    St_disp_map_screen();
    Om_move();
    Om_trans();
}

VOID St_disp_map_screen(VOID)
{
    SPRT* p;                        // sprite being placed
    USHORT i;                       // sprite group or item slot

    for (i = 12; i < 19; i++)
    {
        p = St_disp_sprt(i);
    }
    for (i = 0; i < 10; i++)
    {
        p = St_disp_num(p, i, Item_data_tbl[G.SaveData.Item_work[i].Id].Color, 0);
    }
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.dmode[1][G.Cbuf_id]);
    for (i = 0; i < 10; i++)
    {
        p = St_disp_slot(i, p);
    }
    if (St.rtn[2] == 2 && St.rtn[3] == 3)
    {
        if (G.SaveData.Item_work[St.file_no].Size == 0)
        {
            p->u0 = St_item_uv[St.file_no][0];
            p->v0 = St_item_uv[St.file_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 4;
        }
        if (G.SaveData.Item_work[St.file_no].Size == 1)
        {
            p->u0 = St_item_uv[St.file_no][0];
            p->v0 = St_item_uv[St.file_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
            p->u0 = St_item_uv[St.file_no + 1][0];
            p->v0 = St_item_uv[St.file_no + 1][1];
            p->x0 = St.equip_x + 40;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
        }
        if (G.SaveData.Item_work[St.file_no].Size == 2)
        {
            p->u0 = St_item_uv[St.file_no - 1][0];
            p->v0 = St_item_uv[St.file_no - 1][1];
            p->x0 = St.equip_x - 40;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
            p->u0 = St_item_uv[St.equip_no][0];
            p->v0 = St_item_uv[St.equip_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
        }
    }
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.dmode[0][G.Cbuf_id]);
}

VOID St_map_screen(VOID)
{
    if (G.System_flg & SYS_MAP_SCR_HOLD)
    {
        St.cursor_on = 0;
    }
    else
    {
        St_map_screen_tbl[St.rtn[2]]();
    }
    G.SaveData.Map_scr_flg &= 0xFFFF0000;
    Event_exec(10, 1);
    Map_sce_scheduler_main();
    G.SaveData.U_atari = -1;
    Esp_move();
    Prim_trans();
    St_disp_map_screen();
    Om_move();
    Om_trans();
}

VOID St_map_menu(VOID)
{
    if (G.Key_trg & KEY_CONFIRM)
    {
        St.icursor = 0;
        St.icursor2 = 0;
        St.rtn[3] = 0;
        switch (St.cursor)
        {
        case 0:
            break;
        case 1:
            St.rtn[2]++;
            break;
        case 2:
            St.rtn[0]++;
            St.cursor_on = 0;
            break;
        case 3:
            break;
        case 4:
            St.cursor_on = 0;
            St.rtn[2] = 2;
            break;
        }
    }
    else if (G.Key_trg & KEY_CANCEL)
    {
        St.rtn[0]++;
        St.cursor_on = 0;
    }
    if (G.Padd1_trg & PAD_RIGHT)
    {
        if (St.cursor == 1)
        {
            St.cursor = 4;
        }
        else
        {
            St.cursor = 3;
        }
    }
    else if (G.Padd1_trg & PAD_LEFT)
    {
        if (St.cursor == 3)
        {
            St.cursor = 4;
        }
        else
        {
            St.cursor = 1;
        }
    }
    else if (G.Padd1_trg & PAD_DOWN)
    {
        if (St.cursor == 0)
        {
            St.cursor = 4;
        }
        else
        {
            St.cursor = 2;
        }
    }
    else if (G.Padd1_trg & PAD_UP)
    {
        if (St.cursor == 2)
        {
            St.cursor = 4;
        }
        else
        {
            St.cursor = 0;
        }
    }
}

VOID St_map_cursor(VOID)
{
    SHORT speed = 3;                // cursor step

    switch (St.rtn[3])
    {
    case 0:
        if (St.sel_y < 246)
        {
            St.sel_y += 5;
        }
        else
        {
            St.rtn[3]++;
            St.cursor_on = 1;
        }
        break;
    case 1:
        St.cursor_on = 1;
        if (G.Key_trg & KEY_CANCEL)
        {
            St.cursor_on = 0;
            St.rtn[3]++;
        }
        else if (G.Key_trg & KEY_CONFIRM)
        {
            Map_aot_check(St.map_cx + 12, St.map_cy + 12);
        }
        if (!(G.Padd1 & PAD_R1))
        {
            if (G.Padd1 & PAD_UP)
            {
                St.map_cy -= speed;
            }
            else if (G.Padd1 & PAD_DOWN)
            {
                St.map_cy += speed;
            }
            else if (G.Padd1 & PAD_RIGHT)
            {
                St.map_cx += speed;
            }
            else if (G.Padd1 & PAD_LEFT)
            {
                St.map_cx -= speed;
            }
        }
        if (St.map_cy < 21)
        {
            St.map_cy = 21;
        }
        else if (St.map_cy > 195)
        {
            St.map_cy = 195;
        }
        if (St.map_cx > 280)
        {
            St.map_cx = 280;
        }
        else if (St.map_cx < 13)
        {
            St.map_cx = 13;
        }
        break;
    case 2:
        if (St.sel_y > 166)
        {
            St.sel_y -= 5;
        }
        else
        {
            St.rtn[2] = 0;
        }
        break;
    }
}

VOID Map_cursor_move(VOID)
{
    SHORT spd;                      // cursor step

    spd = 3;
    St.cursor_on = 1;
    switch (St.rtn[3])
    {
    case 0:
        if (St.items_x > 0xD2)
        {
            St.items_x -= 6;
        }
        else
        {
            St.rtn[3]++;
        }
        if (St.sel_y < 0xF6)
        {
            St.sel_y += 5;
        }
        St.cursor_on = 0;
        break;
    case 1:
        St_move_cursor();
        if ((G.Key_trg & KEY_CONFIRM) && G.SaveData.Item_work[St.icursor].Id != 0)
        {
            St.equip_x = 30;
            St.equip_y = 30;
            St.file_no = St.icursor;
            St.rtn[3]++;
        }
        else if (G.Key_trg & KEY_CANCEL)
        {
            St.rtn[3] = 4;
        }
        St.cursor_on = 0;
        break;
    case 2:
        St.cursor_on = 0;
        if (St.items_x < 0x154)
        {
            St.items_x += 6;
        }
        else
        {
            St.cursor_on = 1;
            St.rtn[3]++;
        }
        break;
    case 3:
        if (G.Key_trg & KEY_CANCEL)
        {
            St.rtn[3] = 0;
            St.cursor_on = 0;
        }
        else if (G.Key_trg & KEY_CONFIRM)
        {
            Map_aot_check(St.map_cx + 12, St.map_cy + 12);
        }

        if (G.Padd1 & PAD_R1)
        {
            spd += 3;
        }
        else if (G.Padd1 & PAD_UP)
        {
            St.map_cy -= spd;
        }
        else if (G.Padd1 & PAD_DOWN)
        {
            St.map_cy += spd;
        }
        if (G.Padd1 & PAD_RIGHT)
        {
            St.map_cx += spd;
        }
        else if (G.Padd1 & PAD_LEFT)
        {
            St.map_cx -= spd;
        }

        if (St.map_cy < 0x15)
        {
            St.map_cy = 0x15;
        }
        else if (St.map_cy > 0xC3)
        {
            St.map_cy = 0xC3;
        }
        if (St.map_cx > 0x118)
        {
            St.map_cx = 0x118;
        }
        else if (St.map_cx < 0xD)
        {
            St.map_cx = 0xD;
        }
        break;
    case 4:
        St.cursor_on = 0;
        if (St.sel_y > 0xA6)
        {
            St.sel_y -= 5;
        }
        else
        {
            St.file_no = 0x80;
            St.rtn[2] = 0;
        }
        if (St.items_x < 0x154)
        {
            St.items_x += 6;
        }
        break;
    }
}

VOID Map_sce_scheduler_main(VOID)
{
    ULONG i;                        // task number
    SCE_TASK* pSce;                 // task being run
    INT ret;                        // the opcode handler's return value

    for (i = 10; i < 14; i++)
    {
        pSce = &Sce.Sce_task[i];

        if (pSce->Status != 0)
        {
            while (1)
            {
                while ((ret = Sce_jmp_tbl[*pSce->Data](pSce)) == 1)
                {
                }
                if (ret == 2)
                {
                    break;
                }
                if (pSce->Ifel_ctr[pSce->Sub_ctr] < 0)
                {
                    break;
                }
                pSce->Data = *--pSce->pS_SP;
                pSce->Ifel_ctr[pSce->Sub_ctr]--;
            }
        }

        if (*pSce->Data == 1)
        {
            pSce->Status = 0;
        }
    }
}

VOID Map_aot_check(INT x, INT y)
{
    ULONG i;                        // table slot
    ULONG cnt;                      // records seen
    ULONG num;                      // number of records
    MAP_AOT* pAot;                  // record being tested

    num = Map_aot_ctr;
    i = 0;
    for (cnt = 0; cnt < num; i++)
    {
        pAot = Map_aot_ary[i];
        if (pAot != 0)
        {
            Map_Uatari = G.SaveData.U_atari;
            cnt++;
            if ((ULONG)(x - pAot->X) <= pAot->W)
            {
                if ((ULONG)(y - pAot->Y) <= pAot->H)
                {
                    G.SaveData.U_atari = i;
                    Map_aot_func_tbl[pAot->Type](pAot->Data);
                }
            }
        }
    }
}

INT Aot_hint_exit(USHORT* pData)
{
    G.SaveData.U_atari = Map_Uatari;
    return 0;
}

INT Aot_hint_nop0(USHORT* pData)
{
    return 0;
}

INT Aot_hint_nop1(USHORT* pData)
{
    return 0;
}

INT Aot_hint_event(USHORT* pData)
{
    if (St.rtn[2] == 1)
    {
        Event_exec(pData[0], pData[1]);
    }
    return 0;
}

INT Aot_hint_key(USHORT* pData)
{
    if (St.file_no != 0x80)
    {
        if (G.SaveData.Item_work[St.file_no].Id == pData[2])
        {
            Event_exec(pData[0], pData[1]);
        }
    }
    return 0;
}

VOID Map_screen_init(VOID)
{
    RECT Rect;                      // VRAM area saved
    USHORT i;                       // sprite group
    USHORT n;                       // frames left
    SHORT end = 0x19;               // one past the last sprite group

    Rect.x = 0x1C0;
    Rect.y = 0x100;
    Rect.w = 0x40;
    Rect.h = 0x100;
    StoreImage(&Rect, (ULONG*)St_load_buf);
    DrawSync(0);
    for (i = 0x13; i < end; i++)
    {
        St_init_sprt((UCHAR)i);
    }
    St_init_num_sprt(St_num_sprt);
    St_init_item_sprt(St_item_sprt);
    Bg_set_mode(BG_MODE_CLEAR, 0);
    St.items_x = 0xCF;
    St.items_y = 0x1A;
    St.sel_x = 0x7E;
    St.map_cx = 0;
    St.map_cy = 0;
    St.sel_y = 0xA6;
    Fade_set(0x200, -0x400, 7, 3);
    Fade_adjust(0, 0x2200, 0x404040, 0);
    n = 0x1D;
    do
    {
        Map_screen_draw();
        Task_sleep(1);
    } while (n-- != 0);
    Map_screen_draw();
}

VOID Map_screen_wait(VOID)
{
    Map_screen_draw();
    if ((G.Padd1_trg & PAD_START) || (G.Key_trg & KEY_CANCEL))
    {
        St.rtn[0]++;
    }
}

VOID Map_screen_draw(VOID)
{
    USHORT i;                       // sprite group or item slot
    SPRT* p;                        // sprite being placed
    SHORT end = 0x19;               // one past the last sprite group

    for (i = 0x13; i < end; i++)
    {
        St_disp_sprt((UCHAR)i);
    }
    p = (G.Cbuf_id == 0) ? St_num_sprt + 1 : St_num_sprt;
    for (i = 0; i < 10; i++)
    {
        p = St_disp_num(p, (UCHAR)i, Item_data_tbl[G.SaveData.Item_work[i].Id].Color, 0);
    }
    AddPrim(G.Ot1[G.Cbuf_id], &St.dmode[1][G.Cbuf_id]);

    p = (G.Cbuf_id == 0) ? St_item_sprt + 1 : St_item_sprt;
    for (i = 0; i < 10; i++)
    {
        p = St_disp_slot((UCHAR)i, p);
    }
    AddPrim(G.Ot1[G.Cbuf_id], &St.dmode[0][G.Cbuf_id]);
}
