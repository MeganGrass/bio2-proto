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

// routines that set St.map_room_no and St.Map_no, one per stage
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

// map picture file number of each floor, by St.Map_no. Floor 13's entry is 0, which is not a map
// picture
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
    Bg_set_mode(BG_MODE_CLEAR, 0);    // clear to black
    St.Itemlist_pos_x = 215;
    St.Itemlist_pos_y = 26;
    St.Menu0_pos_x = 126;
    St.Menu0_pos_y = 166;
    St.Menu1_pos_x = 142;
    St.Menu1_pos_y = 264;
    St.map_cx = 0;
    St.map_cy = 0;
    // with nothing equipped, the lower part of the face panel is raised 55 lines, which puts its
    // sprite, at full brightness, about where the equipped item's picture goes. With an item
    // equipped it is lowered and the sprite dimmed
    if (St.Equip_item_no == 0x80)
    {
        St.face_col = 0x80;
        St.face_y = -55;
    }
    else
    {
        St.face_col = 0x3E;
        St.face_y = 0;
    }
    // place the equipped item's picture. equip_x is where the half that the equipped slot holds
    // goes: a single width picture is at 150, the halves of a double width one at 130 and 170.
    // With nothing equipped (0x80), these tests read past the end of Item_work
    if (G.SaveData.Item_work[St.Equip_item_no].Size == 0)
    {
        St.equip_x = 150;
        St.equip_y = 58;
    }
    if (G.SaveData.Item_work[St.Equip_item_no].Size == 1)
    {
        St.equip_x = 130;
        St.equip_y = 58;
    }
    if (G.SaveData.Item_work[St.Equip_item_no].Size == 2)
    {
        St.equip_x = 170;
        St.equip_y = 58;
    }
    // fade in from black on fade 0. As its step is not 0, Fade_adjust only sets the starting
    // level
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

    id = G.SaveData.Item_work[St.Equip_item_no].Id;
    if (G.Padd2_trg & PAD_TRIANGLE)
    {
        G.SaveData.Item_work[St.Equip_item_no].Num = Item_data_tbl[id].Item_max;
    }
    switch (St.rtn[2])
    {
    case 0:     // the menu. L1 and R1 open the map and the file screen at once
        // Mcursol0 is the place in the cross-shaped menu: 0 top (item command), 1 left (map),
        // 2 bottom (leave), 3 right (file)
        if (G.Padd1_trg & PAD_L1)
        {
            St.Mcursol0 = 1;
            St.rtn[2] = 1;
            St_map_tbl[G.SaveData.Stage_no]();
            Task_execute(2, St_map_read_task);
        }
        else if (G.Padd1_trg & PAD_R1)
        {
            St.Mcursol0 = 3;
            St.rtn[2] = 2;
        }
        else if (G.Padd1_trg & PAD_RIGHT)
        {
            St.Mcursol0 = 3;
        }
        else if (G.Padd1_trg & PAD_LEFT)
        {
            St.Mcursol0 = 1;
        }
        else if (G.Padd1_trg & PAD_DOWN)
        {
            St.Mcursol0 = 2;
        }
        else if (G.Padd1_trg & PAD_UP)
        {
            St.Mcursol0 = 0;
        }
        else if ((G.Key_trg & KEY_CONFIRM) && St.Mcursol0 != 4)
        {
            if (St.Mcursol0 != 0)
            {
                St.cursor_on = 0;
            }
            else
            {
                St.cursor_on = 1;
            }
            St.Icursol_main = 0;
            St.Icursol_sub = 0;
            St.rtn[3] = 0;
            St.rtn[4] = 0;
            switch (St.Mcursol0)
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
    case 1:     // the map
        St_map();
        break;
    case 2:     // the file screen
        St_file();
        break;
    case 3:     // the item command
        St_item_cmd();
        break;
    }
    St_disp_item_screen();
}

VOID St_disp_item_screen(VOID)
{
    SPRT* p;                        // sprite being placed and queued
    USHORT i;                       // sprite group or item slot

    // all of this goes into one ordering table entry, where AddPrim puts each primitive in front
    // of the list: what is queued later is drawn earlier, and so lies underneath. For the same
    // reason each draw mode is queued after the primitives that use its texture page
    St_disp_sprt(0);
    St_disp_ecg(Life_status_ck(), St_prim_f);
    for (i = 1; i < 12; i++)
    {
        St_disp_sprt(i);
    }
    // item counts: the ten slots, then the equipped one. Primitives come in pairs, one per display
    // buffer, and buffer 0 uses the second of each
    p = St_num_sprt;
    if (G.Cbuf_id == 0)
    {
        p = St_num_sprt + 1;
    }
    for (i = 0; i < 10; i++)
    {
        p = St_disp_num(p, i, Item_data_tbl[G.SaveData.Item_work[i].Id].Item_num_col, 0);
    }
    St_disp_num(p, St.Equip_item_no, Item_data_tbl[G.SaveData.Item_work[St.Equip_item_no].Id].Item_num_col, 1);
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.Dmode[1][G.Cbuf_id]);
    // the map, once it has slid into view
    if (St.rtn[1] == 0 && St.rtn[2] == 1 && St.rtn[3] == 1)
    {
        St_disp_map_marker();
        AddPrim(&G.Ot1[G.Cbuf_id][0], &St.Dmode[2][G.Cbuf_id]);
    }
    // the rest are the sprites of St_init_item_sprt, taken in the order they were set up: the ten
    // slots, the face panel's sprite, two for the equipped item's picture, two panel sprites and
    // 48 background pieces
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
    // the equipped item's picture. A double width one is the pictures of its two slots side by
    // side; Size tells which half the equipped slot is. The two sprite pairs (4 primitives) are
    // passed in every case
    if (St.Equip_item_no != 0x80)
    {
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 0)
        {
            p->u0 = St_item_uv[St.Equip_item_no][0];
            p->v0 = St_item_uv[St.Equip_item_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 4;
        }
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 1)
        {
            p->u0 = St_item_uv[St.Equip_item_no][0];
            p->v0 = St_item_uv[St.Equip_item_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
            p->u0 = St_item_uv[St.Equip_item_no + 1][0];
            p->v0 = St_item_uv[St.Equip_item_no + 1][1];
            p->x0 = St.equip_x + 40;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
        }
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 2)
        {
            p->u0 = St_item_uv[St.Equip_item_no - 1][0];
            p->v0 = St_item_uv[St.Equip_item_no - 1][1];
            p->x0 = St.equip_x - 40;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
            p += 2;
            p->u0 = St_item_uv[St.Equip_item_no][0];
            p->v0 = St_item_uv[St.Equip_item_no][1];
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
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.Dmode[0][G.Cbuf_id]);
}

VOID St_item_cmd(VOID)
{
    UCHAR id;                       // id of the equipped item
    UCHAR old;                      // item cursor before it moves to position 10

    id = G.SaveData.Item_work[St.Equip_item_no].Id;
    if (G.Padd2_trg & PAD_TRIANGLE)
    {
        G.SaveData.Item_work[St.Equip_item_no].Num = Item_data_tbl[id].Item_max;
    }
    if (G.Padd1_trg & PAD_SELECT)
    {
        St.dbg_id = 0;
        St.dbg_rtn = 1;
    }
    // debug item editor
    switch (St.dbg_rtn)
    {
    case 0:     // off
        break;
    case 1:     // read all item pictures, then go on to show the first item
        Cd_read(ITEMALL_PIX, (ULONG*)St_load_buf, 0);
    case 2:     // put item dbg_id into the slot; its picture is 40 x 30 bytes (0x4B0) per id
        Pix_trans(St.Icursol_main, 0, (ULONG*)(St_load_buf + St.dbg_id * 0x4B0));
        G.SaveData.Item_work[St.Icursol_main].Id = St.dbg_id;
        G.SaveData.Item_work[St.Icursol_main].Num = 10;
        G.SaveData.Item_work[St.Icursol_main].Size = 0;
        St.dbg_rtn = 3;
        break;
    case 3:     // R1 and L1 step the id by 1, R2 and L2 by 10; circle ends, triangle adds to the count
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
            G.SaveData.Item_work[St.Icursol_main].Num++;
        }
        // dbg_id is unsigned, so stepping below 0 wraps and is also limited to the last id
        if (St.dbg_id >= 72)
        {
            St.dbg_id = 71;
        }
        Print8(0xD200DC, 0, "ITEM ID %d", St.dbg_id);
        break;
    }

    // first the command menu slides down off the screen (y 166 to 264). The item command window
    // slides up from there to y 166 and down again the same way, 14 lines a frame
    switch (St.rtn[3])
    {
    case 0:     // slide the command menu out
        if (St.Menu0_pos_y < 251)
        {
            St.Menu0_pos_y += 14;
        }
        else
        {
            St.rtn[3]++;
        }
        break;
    case 1:     // choose an item
        // the held direction moves the cursor on frames with SYS_PAD_REPEAT (bit 31) set.
        // Slots form two columns, even numbers on the left. Position 10 is the face panel's
        // sprite, reached by going left from the left column while an item is equipped; any
        // direction goes back to the slot left (for up, 10 passes the >= 2 test around that)
        if ((LONG)G.System_flg < 0)
        {
            if (G.Padd1 & PAD_RIGHT)
            {
                if (St.Icursol_main == 10)
                {
                    St.Icursol_main = St.icursor_bak;
                }
                else if (!(St.Icursol_main % 2))
                {
                    St.Icursol_main++;
                }
            }
            else if (G.Padd1 & PAD_LEFT)
            {
                if (St.Icursol_main == 10)
                {
                    St.Icursol_main = St.icursor_bak;
                }
                else if (St.Icursol_main % 2)
                {
                    St.Icursol_main--;
                }
                else if (St.Equip_item_no != 0x80)
                {
                    old = St.Icursol_main;
                    St.Icursol_main = 10;
                    St.icursor_bak = old;
                }
            }
            else if (G.Padd1 & PAD_DOWN)
            {
                if (St.Icursol_main == 10)
                {
                    St.Icursol_main = St.icursor_bak;
                }
                else if (G.SaveData.Max_item_num - 2 != St.Icursol_main && G.SaveData.Max_item_num - 1 != St.Icursol_main)
                {
                    St.Icursol_main += 2;
                }
            }
            else if (G.Padd1 & PAD_UP)
            {
                if (St.Icursol_main >= 2)
                {
                    if (St.Icursol_main == 10)
                    {
                        St.Icursol_main = St.icursor_bak;
                    }
                    else
                    {
                        St.Icursol_main -= 2;
                    }
                }
            }
        }
        // confirm opens the command window on an item; on position 10 it takes the equipped
        // item off (St_equip_out)
        if (G.Key_trg & KEY_CONFIRM)
        {
            if (St.Icursol_main != 10)
            {
                if (G.SaveData.Item_work[St.Icursol_main].Id != 0)
                {
                    St.Mcursol1 = 0;
                    St.rtn[3] = 3;
                }
            }
            else if (St.Equip_item_no != 0x80)
            {
                St.rtn[3] = 5;
                St.rtn[4] = 2;
                St.step = 0;
                St.face_col = 0x3E;
                St.Icursol_main = St.icursor_bak;
                St.Icursol_sub = St.icursor_bak;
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
        if (St.Icursol_main != 10)
        {
            Name_disp(0x18, 0xA8, 1, G.SaveData.Item_work[St.Icursol_main].Id);
        }
        else
        {
            // position 10 shows the name of item 1, whose weapon type the player gets when
            // nothing is equipped (St_exit)
            Name_disp(0x18, 0xA8, 1, 1);
        }
        St.Icursol_sub = St.Icursol_main;
        break;
    case 2:     // slide the command menu back and return to it
        if (St.Menu0_pos_y < 167)
        {
            St.cursor_on = 0;
            St.rtn[2] = 0;
            St.rtn[3] = 0;
            St.rtn[4] = 0;
        }
        else
        {
            St.Menu0_pos_y -= 14;
        }
        break;
    case 3:     // slide the item command window in
        if (St.Menu1_pos_y >= 167)
        {
            St.Menu1_pos_y -= 14;
        }
        else
        {
            St.rtn[3]++;
        }
        break;
    case 4:     // choose in the window
        // Mcursol1: 0 top (use or equip), 1 left (no action), 2 bottom (leave the item
        // command), 3 right (combine)
        if (G.Padd1_trg & PAD_RIGHT)
        {
            St.Mcursol1 = 3;
        }
        else if (G.Padd1_trg & PAD_LEFT)
        {
            St.Mcursol1 = 1;
        }
        else if (G.Padd1_trg & PAD_DOWN)
        {
            St.Mcursol1 = 2;
        }
        else if (G.Padd1_trg & PAD_UP)
        {
            St.Mcursol1 = 0;
        }
        else if ((G.Key_trg & KEY_CONFIRM) && St.Mcursol1 != 4)
        {
            if (G.SaveData.Item_work[St.Icursol_main].Id != 0)
            {
                if (St.Icursol_main != 10)
                {
                    if (St.Mcursol1 == 0)
                    {
                        St.rtn[3] = 5;
                    }
                    if (St.Mcursol1 == 2)
                    {
                        St.rtn[3] = 8;
                    }
                    if (St.Mcursol1 == 3)
                    {
                        St.rtn[3] = 7;
                    }
                }
                else if (St.Equip_item_no != 0x80)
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
    case 5:     // use or equip
        St_combine();
        break;
    case 6:     // slide the window out and go back to choosing an item
        if (St.Menu1_pos_y < 251)
        {
            St.Menu1_pos_y += 14;
        }
        else
        {
            St.rtn[3] = 1;
        }
        break;
    case 7:     // combine
        St_mix();
        break;
    case 8:     // slide the window out and leave the item command
        if (St.Menu1_pos_y < 251)
        {
            St.Menu1_pos_y += 14;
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

    id = G.SaveData.Item_work[St.Icursol_main].Id;
    // ids below 0x15 are weapons, to equip or take off; 0x22 to 0x2F, except 0x25, are used up
    if (id < 0x15)
    {
        St.step = 0;
        // ids are compared, not slots, and before the test for nothing equipped (0x80), which
        // makes this read past the end of Item_work
        if (G.SaveData.Item_work[St.Equip_item_no].Id == G.SaveData.Item_work[St.Icursol_main].Id)
        {
            St.rtn[4] = 2;
            St.face_col = 0x3E;
        }
        else if (St.Equip_item_no == 0x80)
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
    // each of steps 0 to 10 lowers the face panel's lower part by 5 lines and, while
    // equip_no_old is 0x80, dims its sprite by 6 (0x80 to 0x3E in all); step 11 ends. Until
    // step 5, equip_no_old is left from earlier: St_equip_out does not set it, so after a weapon
    // change (St_equip_change) and then a take-off, steps 0 to 4 do not dim
    switch (St.step)
    {
    case 5:     // equip; the picture is shown from here and moves down with equip_y
        St.equip_no_old = St.Equip_item_no;
        St.Equip_item_no = St.Icursol_main;
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 0)
        {
            St.equip_x = 150;
            St.equip_y = 53;
        }
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 1)
        {
            St.equip_x = 130;
            St.equip_y = 47;
        }
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 2)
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
    // the reverse of St_equip_in: each of steps 0 to 10 raises the face panel's lower part and
    // brightens its sprite
    switch (St.step)
    {
    case 5:     // unequip; the picture is gone from here
        St.Equip_item_no = 0x80;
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
    UCHAR heal;                     // full life; the amounts healed are fractions of it
    INT id;                         // selected item id - 0x22

    heal = 100;
    id = G.SaveData.Item_work[St.Icursol_main].Id - 0x22;
    switch (St.step)
    {
    case 0:     // choose the life gauge sweep: none for ids 0x2E and 0x2F; 0x2F already sets the life
        switch ((UCHAR)id)
        {
        case 1:
        case 4:
            St.Recover_type = 2;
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
            St.Recover_type = 1;
            break;
        case 12:
            break;
        default:
            G.Player.Life = 0x4D;
            break;
        }
        St.step++;
        break;
    case 1:     // wait for it to end (St_disp_ecg clears Recover_type)
        if (St.Recover_type == 0)
        {
            St.step = 2;
        }
        break;
    case 2:     // remove the item and apply its effect. Gains are not limited to full life here
        G.SaveData.Item_work[St.Icursol_main].Id = 0;
        G.SaveData.Item_work[St.Icursol_main].Num = 0;
        G.SaveData.Item_work[St.Icursol_main].Size = 0;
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
        St.Ecg_x = 32;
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

    // the new picture starts away from its place and moves one step on each of steps 0 to 10: a
    // single width one 2 pixels left to x 150, a double width one 1 line down to y 58
    switch (St.step)
    {
    case 0:
        old = St.Equip_item_no;
        St.Equip_item_no = St.Icursol_main;
        St.equip_no_old = old;
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 0)
        {
            St.equip_x = 172;
            St.equip_y = 58;
        }
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 1)
        {
            St.equip_x = 130;
            St.equip_y = 47;
        }
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 2)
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
        if (G.SaveData.Item_work[St.Equip_item_no].Size == 0)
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
    case 0:     // slide the command window out
        if (St.Menu1_pos_y < 251)
        {
            St.Menu1_pos_y += 14;
        }
        else
        {
            St.step = 1;
        }
        break;
    case 1:     // message 0 of message table 1, at x 0x18, y 0xA8
        Mess_set(0xA80018, 0x8400, 0, 0);
        St.step = 2;
        break;
    case 2:     // wait for the message to end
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
    // ofs_x0/y0 move the second item cursor's first piece, ofs_x1/y1 its second one, which
    // goes the opposite way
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
        St.Icursol_sub = St.Icursol_main;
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
    // in this and the other St_map_stage routines, a case falls through to the end of its run,
    // which sets the floor (Map_no) for all of the run's rooms; of the stores to map_room_no on
    // the way, only the last one counts
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_room_no = G.SaveData.Room_no;
    case 1:
        St.map_room_no = G.SaveData.Room_no;
    case 2:
        St.map_room_no = G.SaveData.Room_no;
    case 3:
        St.map_room_no = G.SaveData.Room_no;
    case 4:
        St.map_room_no = G.SaveData.Room_no;
    case 5:
        St.map_room_no = G.SaveData.Room_no;
    case 6:
        St.map_room_no = G.SaveData.Room_no;
    case 7:
        St.map_room_no = G.SaveData.Room_no;
    case 8:
        St.map_room_no = G.SaveData.Room_no;
    case 9:
        St.map_room_no = G.SaveData.Room_no;
    case 10:
        St.map_room_no = G.SaveData.Room_no;
    case 11:
        St.map_room_no = G.SaveData.Room_no;
        St.Map_no = 2;
        break;
    case 12:
        St.map_room_no = G.SaveData.Room_no;
    case 13:
        St.map_room_no = G.SaveData.Room_no;
    case 14:
        St.map_room_no = G.SaveData.Room_no;
    case 15:
        St.map_room_no = G.SaveData.Room_no;
    case 16:
        St.map_room_no = G.SaveData.Room_no;
    case 17:
        St.map_room_no = G.SaveData.Room_no;
        St.Map_no = 3;
        break;
    case 18:
        St.map_room_no = G.SaveData.Room_no;
    case 19:
        St.map_room_no = G.SaveData.Room_no;
    case 20:
        St.map_room_no = G.SaveData.Room_no;
    case 21:
        St.map_room_no = G.SaveData.Room_no;
    case 22:
        St.map_room_no = G.SaveData.Room_no;
        St.Map_no = 4;
        break;
    case 23:
        St.map_room_no = G.SaveData.Room_no;
        St.Map_no = 5;
        break;
    case 24:
        St.map_room_no = G.SaveData.Room_no;
    case 25:
        St.map_room_no = G.SaveData.Room_no;
    case 26:
        St.map_room_no = G.SaveData.Room_no;
    case 27:
        St.map_room_no = G.SaveData.Room_no;
    case 28:
        St.map_room_no = G.SaveData.Room_no;
    case 29:
        St.map_room_no = G.SaveData.Room_no;
        St.Map_no = 0;
        break;
    case 30:
        St.map_room_no = G.SaveData.Room_no;
    case 31:
        St.map_room_no = G.SaveData.Room_no;
    case 32:
        St.map_room_no = G.SaveData.Room_no;
    case 33:
        St.map_room_no = G.SaveData.Room_no;
    case 34:
        St.map_room_no = G.SaveData.Room_no;
    case 35:
        St.map_room_no = G.SaveData.Room_no;
    case 36:
        St.map_room_no = G.SaveData.Room_no;
    case 37:
        St.map_room_no = G.SaveData.Room_no;
        St.Map_no = 1;
        break;
    }
}

VOID St_map_stage1(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_room_no = G.SaveData.Room_no;
    case 1:
        St.map_room_no = G.SaveData.Room_no;
    case 2:
        St.map_room_no = G.SaveData.Room_no;
    case 3:
        St.map_room_no = G.SaveData.Room_no;
    case 4:
        St.map_room_no = G.SaveData.Room_no;
    case 5:
        St.map_room_no = G.SaveData.Room_no;
    case 6:
        St.map_room_no = G.SaveData.Room_no;
    case 7:
        St.map_room_no = G.SaveData.Room_no;
    case 8:
        St.map_room_no = G.SaveData.Room_no;
    case 9:
        St.Map_no = 6;
        St.map_room_no = G.SaveData.Room_no + 0x26;
        break;
    case 10:
        St.map_room_no = G.SaveData.Room_no;
    case 11:
        St.Map_no = 13;
        St.map_room_no = G.SaveData.Room_no + 0x26;
        break;
    }
}

VOID St_map_stage2(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_room_no = G.SaveData.Room_no;
    case 1:
        St.map_room_no = G.SaveData.Room_no;
    case 2:
        St.map_room_no = G.SaveData.Room_no;
    case 3:
        St.map_room_no = G.SaveData.Room_no;
    case 4:
        St.map_room_no = G.SaveData.Room_no;
    case 5:
        St.map_room_no = G.SaveData.Room_no;
    case 6:
        St.map_room_no = G.SaveData.Room_no;
    case 7:
        St.map_room_no = G.SaveData.Room_no;
    case 8:
        St.map_room_no = G.SaveData.Room_no;
    case 9:
        St.map_room_no = G.SaveData.Room_no;
    case 10:
        St.map_room_no = G.SaveData.Room_no;
    case 11:
        St.map_room_no = G.SaveData.Room_no;
    case 12:
        St.map_room_no = G.SaveData.Room_no;
    case 13:
        St.map_room_no = G.SaveData.Room_no;
    case 14:
        St.map_room_no = G.SaveData.Room_no;
    case 15:
        St.map_room_no = G.SaveData.Room_no;
    case 16:
        St.map_room_no = G.SaveData.Room_no;
    case 17:
        St.map_room_no = G.SaveData.Room_no;
    case 18:
        St.map_room_no = G.SaveData.Room_no;
    case 19:
        St.map_room_no = G.SaveData.Room_no;
    case 20:
        St.map_room_no = G.SaveData.Room_no;
    case 21:
        St.map_room_no = G.SaveData.Room_no;
    case 22:
        St.map_room_no = G.SaveData.Room_no;
    case 23:
        St.map_room_no = G.SaveData.Room_no;
    case 24:
        St.map_room_no = G.SaveData.Room_no;
    case 25:
        St.map_room_no = G.SaveData.Room_no;
    case 26:
        St.map_room_no = G.SaveData.Room_no;
    case 27:
        St.map_room_no = G.SaveData.Room_no;
    case 28:
        St.map_room_no = G.SaveData.Room_no;
    case 29:
        St.map_room_no = G.SaveData.Room_no;
    case 30:
        St.map_room_no = G.SaveData.Room_no;
    case 31:
        St.Map_no = 7;
        St.map_room_no = G.SaveData.Room_no + 0x32;
        break;
    }
}

VOID St_map_stage3(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_room_no = G.SaveData.Room_no;
    case 1:
        St.map_room_no = G.SaveData.Room_no;
    case 2:
        St.map_room_no = G.SaveData.Room_no;
    case 3:
        St.map_room_no = G.SaveData.Room_no;
    case 4:
        St.map_room_no = G.SaveData.Room_no;
    case 5:
        St.map_room_no = G.SaveData.Room_no;
    case 6:
        St.map_room_no = G.SaveData.Room_no;
    case 7:
        St.map_room_no = G.SaveData.Room_no;
    case 8:
        St.map_room_no = G.SaveData.Room_no;
    case 9:
        St.map_room_no = G.SaveData.Room_no;
    case 10:
        St.map_room_no = G.SaveData.Room_no;
    case 11:
        St.Map_no = 8;
        St.map_room_no = G.SaveData.Room_no + 0x41;
        break;
    }
}

VOID St_map_stage4(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_room_no = G.SaveData.Room_no;
    case 1:
        St.map_room_no = G.SaveData.Room_no;
    case 2:
        St.map_room_no = G.SaveData.Room_no;
    case 3:
        St.map_room_no = G.SaveData.Room_no;
    case 4:
        St.map_room_no = G.SaveData.Room_no;
    case 5:
        St.map_room_no = G.SaveData.Room_no;
    case 6:
        St.map_room_no = G.SaveData.Room_no;
    case 7:
        St.map_room_no = G.SaveData.Room_no;
        goto upper;    // rooms 0 to 7 share floor 9 with rooms 8 to 11 and 17 to 20
    case 12:
        St.map_room_no = G.SaveData.Room_no;
    case 13:
        St.map_room_no = G.SaveData.Room_no;
    case 14:
        St.Map_no = 10;
        St.map_room_no = G.SaveData.Room_no + 0x4D;
        break;
    case 15:
        St.map_room_no = G.SaveData.Room_no;
    case 16:
        St.Map_no = 11;
        St.map_room_no = G.SaveData.Room_no + 0x4D;
        break;
    case 8:
    case 17:
    upper:
        St.map_room_no = G.SaveData.Room_no;
    case 9:
    case 18:
        St.map_room_no = G.SaveData.Room_no;
    case 10:
    case 19:
        St.map_room_no = G.SaveData.Room_no;
    case 11:
    case 20:
        St.Map_no = 9;
        St.map_room_no = G.SaveData.Room_no + 0x4D;
        break;
    }
}

VOID St_map_stage5(VOID)
{
    switch (G.SaveData.Room_no)
    {
    case 0:
        St.map_room_no = G.SaveData.Room_no;
    case 1:
        St.map_room_no = G.SaveData.Room_no;
    case 2:
        St.map_room_no = G.SaveData.Room_no;
    case 3:
        St.map_room_no = G.SaveData.Room_no;
    case 4:
        St.map_room_no = G.SaveData.Room_no;
    case 5:
        St.map_room_no = G.SaveData.Room_no;
    case 6:
        St.map_room_no = G.SaveData.Room_no;
    case 7:
        St.Map_no = 12;
        St.map_room_no = G.SaveData.Room_no + 0x62;
        break;
    }
}

VOID St_map(VOID)
{
    RECT rect;                      // VRAM area under the map picture

    switch (St.rtn[3])
    {
    case 0:     // slide the panels off over 25 frames, counted in rtn[4]
        if (St.rtn[4] < 25)
        {
            St.Itemlist_pos_x += 15;
            St.Status_pos_x -= 9;
            St.Status_pos_y += 9;
            St.menu_y -= 7;
            St.equip_y -= 7;
            St.Menu0_pos_y += 7;
            St.wall_x -= 8;
            St.rtn[4]++;
        }
        else
        {
            // save the VRAM area at (448, 256), 64 x 256, and, once the read task in slot 2 has
            // ended, put the map picture there
            rect.x = 0x1C0;
            rect.y = 0x100;
            rect.w = 0x40;
            rect.h = 0x100;
            StoreImage(&rect, (ULONG*)St_load_buf);
            DrawSync(0);
            if (Monitor.Task[2].Tcb_status != 0)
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
    case 1:     // show the map
        if ((G.Key_trg & KEY_CANCEL) || (G.Padd1_trg & PAD_L1))
        {
            St.rtn[3]++;
        }
        break;
    case 2:     // slide the panels back, then restore the VRAM area
        if (St.rtn[4] < 25)
        {
            St.Itemlist_pos_x -= 15;
            St.Status_pos_x += 9;
            St.Status_pos_y -= 9;
            St.menu_y += 7;
            St.equip_y += 7;
            St.Menu0_pos_y -= 7;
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
    Cd_read(St_map_file[St.Map_no], (ULONG*)St_map_img_buf, 1);
    Task_exit();
}

VOID St_file(VOID)
{
    switch (St.rtn[3])
    {
    case 0:     // slide the panels off over 25 frames, counted in rtn[4]
        if (St.rtn[4] < 25)
        {
            St.Itemlist_pos_x -= 15;
            St.Status_pos_y -= 9;
            St.menu_x -= 7;
            St.equip_x -= 7;
            St.Menu0_pos_y += 7;
            St.wall_y -= 8;
            St.rtn[4]++;
        }
        else
        {
            St.rtn[3]++;
            St.rtn[4] = 0;
        }
        break;
    case 1:     // wait; nothing is drawn for the files here
        if ((G.Key_trg & KEY_CANCEL) || (G.Padd1_trg & PAD_R1))
        {
            St.rtn[3]++;
        }
        break;
    case 2:     // slide the panels back
        if (St.rtn[4] < 25)
        {
            St.Itemlist_pos_x += 15;
            St.Status_pos_y += 9;
            St.menu_x += 7;
            St.equip_x += 7;
            St.Menu0_pos_y -= 7;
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
    // groups 12 to 18 are the map screen's. The digit and item sprites are set up right after the
    // last group's, where St_disp_map_screen finds them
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
    // run event 0 of the map screen's script, with its flags and map areas cleared
    Sce.Type = 2;
    Sce.pCScd = (UCHAR*)TIMFile;
    G.SaveData.Map_scr_flg = 0;
    Map_aot_ctr = 0;
    Event_exec(10, 0);
    Map_sce_scheduler_main();
    St.Itemlist_pos_x = 340;
    St.Itemlist_pos_y = 26;
    St.map_cx = 157;
    St.map_cy = 110;
    St.Menu0_pos_x = 126;
    St.Menu0_pos_y = 166;
    St.face_y = 0;
    St.file_no = 0x80;
    // fade in from black, and draw for 30 frames before the one drawn on return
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

    // what St_disp_sprt returns for group 18 is the first digit sprite of the current buffer
    // (see St_init_map_screen); the item slots and the large picture's sprites follow the digits
    for (i = 12; i < 19; i++)
    {
        p = St_disp_sprt(i);
    }
    for (i = 0; i < 10; i++)
    {
        p = St_disp_num(p, i, Item_data_tbl[G.SaveData.Item_work[i].Id].Item_num_col, 0);
    }
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.Dmode[1][G.Cbuf_id]);
    for (i = 0; i < 10; i++)
    {
        p = St_disp_slot(i, p);
    }
    // the picked item's picture, while the cursor is on the map (Map_cursor_move). For a slot
    // with Size 2, the right half takes its picture position from the equipped slot, not from
    // file_no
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
            p->u0 = St_item_uv[St.Equip_item_no][0];
            p->v0 = St_item_uv[St.Equip_item_no][1];
            p->x0 = St.equip_x;
            p->y0 = St.equip_y;
            AddPrim(&G.Ot1[G.Cbuf_id][0], p);
        }
    }
    AddPrim(&G.Ot1[G.Cbuf_id][0], &St.Dmode[0][G.Cbuf_id]);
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
    // flags are numbered from the top bit: this clears numbers 16 to 31
    G.SaveData.Map_scr_flg &= 0xFFFF0000;
    // event 1 of the map screen's script starts over each frame; it can read in U_atari the area
    // that was selected above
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
        St.Icursol_main = 0;
        St.Icursol_sub = 0;
        St.rtn[3] = 0;
        // 0 top and 3 right: no action; 1 left: the map cursor; 2 bottom: leave the screen;
        // 4 centre: pick an item, then use the map cursor
        switch (St.Mcursol0)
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
    // each direction moves to its own side of the cross, or to the centre from the opposite side
    if (G.Padd1_trg & PAD_RIGHT)
    {
        if (St.Mcursol0 == 1)
        {
            St.Mcursol0 = 4;
        }
        else
        {
            St.Mcursol0 = 3;
        }
    }
    else if (G.Padd1_trg & PAD_LEFT)
    {
        if (St.Mcursol0 == 3)
        {
            St.Mcursol0 = 4;
        }
        else
        {
            St.Mcursol0 = 1;
        }
    }
    else if (G.Padd1_trg & PAD_DOWN)
    {
        if (St.Mcursol0 == 0)
        {
            St.Mcursol0 = 4;
        }
        else
        {
            St.Mcursol0 = 2;
        }
    }
    else if (G.Padd1_trg & PAD_UP)
    {
        if (St.Mcursol0 == 2)
        {
            St.Mcursol0 = 4;
        }
        else
        {
            St.Mcursol0 = 0;
        }
    }
}

VOID St_map_cursor(VOID)
{
    SHORT speed = 3;                // cursor step

    switch (St.rtn[3])
    {
    case 0:     // slide the menu out
        if (St.Menu0_pos_y < 246)
        {
            St.Menu0_pos_y += 5;
        }
        else
        {
            St.rtn[3]++;
            St.cursor_on = 1;
        }
        break;
    case 1:     // move the map cursor
        St.cursor_on = 1;
        if (G.Key_trg & KEY_CANCEL)
        {
            St.cursor_on = 0;
            St.rtn[3]++;
        }
        else if (G.Key_trg & KEY_CONFIRM)
        {
            // the point tested is the centre of the 24 x 24 cursor sprite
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
    case 2:     // slide the menu back and return to it
        if (St.Menu0_pos_y > 166)
        {
            St.Menu0_pos_y -= 5;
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
    // cursor_on is left at 1 only on the frame the list finishes leaving and while the cursor is
    // on the map
    switch (St.rtn[3])
    {
    case 0:     // slide the item list in and the menu out
        if (St.Itemlist_pos_x > 0xD2)
        {
            St.Itemlist_pos_x -= 6;
        }
        else
        {
            St.rtn[3]++;
        }
        if (St.Menu0_pos_y < 0xF6)
        {
            St.Menu0_pos_y += 5;
        }
        St.cursor_on = 0;
        break;
    case 1:     // pick an item; equip_x and equip_y become the place of its picture
        St_move_cursor();
        if ((G.Key_trg & KEY_CONFIRM) && G.SaveData.Item_work[St.Icursol_main].Id != 0)
        {
            St.equip_x = 30;
            St.equip_y = 30;
            St.file_no = St.Icursol_main;
            St.rtn[3]++;
        }
        else if (G.Key_trg & KEY_CANCEL)
        {
            St.rtn[3] = 4;
        }
        St.cursor_on = 0;
        break;
    case 2:     // slide the item list out
        St.cursor_on = 0;
        if (St.Itemlist_pos_x < 0x154)
        {
            St.Itemlist_pos_x += 6;
        }
        else
        {
            St.cursor_on = 1;
            St.rtn[3]++;
        }
        break;
    case 3:     // move the cursor over the map with the picked item
        if (G.Key_trg & KEY_CANCEL)
        {
            St.rtn[3] = 0;
            St.cursor_on = 0;
        }
        else if (G.Key_trg & KEY_CONFIRM)
        {
            Map_aot_check(St.map_cx + 12, St.map_cy + 12);
        }

        // R1 doubles the step, but being the first test of the up / down chain it also stops
        // vertical movement: only left and right get faster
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
    case 4:     // slide the menu back and the list out, drop the picked item and return
        // the return comes as soon as the menu is back, which is sooner than the list takes to
        // leave: from here the list stops at x 310
        St.cursor_on = 0;
        if (St.Menu0_pos_y > 0xA6)
        {
            St.Menu0_pos_y -= 5;
        }
        else
        {
            St.file_no = 0x80;
            St.rtn[2] = 0;
        }
        if (St.Itemlist_pos_x < 0x154)
        {
            St.Itemlist_pos_x += 6;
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
                // run records until one returns something other than 1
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
                // false inside an if block: go on at the address that Ifel_ck pushed
                pSce->Data = *--pSce->pS_SP;
                pSce->Ifel_ctr[pSce->Sub_ctr]--;
            }
        }

        // opcode 1 is Evt_end. This test is made for idle tasks too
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
    // scan the slots until num used ones have been seen; nothing else limits i
    for (cnt = 0; cnt < num; i++)
    {
        pAot = Map_aot_ary[i];
        if (pAot != 0)
        {
            Map_Uatari = G.SaveData.U_atari;
            cnt++;
            // as unsigned numbers, these are 0 <= x - X <= W and 0 <= y - Y <= H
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

    // save the VRAM area at (448, 256), 64 x 256; St_exit does not load it back
    Rect.x = 0x1C0;
    Rect.y = 0x100;
    Rect.w = 0x40;
    Rect.h = 0x100;
    StoreImage(&Rect, (ULONG*)St_load_buf);
    DrawSync(0);
    for (i = 0x13; i < end; i++)    // groups 19 to 24 are this screen's
    {
        St_init_sprt((UCHAR)i);
    }
    St_init_num_sprt(St_num_sprt);
    St_init_item_sprt(St_item_sprt);
    Bg_set_mode(BG_MODE_CLEAR, 0);
    St.Itemlist_pos_x = 0xCF;
    St.Itemlist_pos_y = 0x1A;
    St.Menu0_pos_x = 0x7E;
    St.map_cx = 0;
    St.map_cy = 0;
    St.Menu0_pos_y = 0xA6;
    // a slower fade in from black than the other screens', in ordering table slot 3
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

    // queued in the order St_disp_item_screen explains: each draw mode after what it applies to
    for (i = 0x13; i < end; i++)
    {
        St_disp_sprt((UCHAR)i);
    }
    p = (G.Cbuf_id == 0) ? St_num_sprt + 1 : St_num_sprt;
    for (i = 0; i < 10; i++)
    {
        p = St_disp_num(p, (UCHAR)i, Item_data_tbl[G.SaveData.Item_work[i].Id].Item_num_col, 0);
    }
    AddPrim(G.Ot1[G.Cbuf_id], &St.Dmode[1][G.Cbuf_id]);

    p = (G.Cbuf_id == 0) ? St_item_sprt + 1 : St_item_sprt;
    for (i = 0; i < 10; i++)
    {
        p = St_disp_slot((UCHAR)i, p);
    }
    AddPrim(G.Ot1[G.Cbuf_id], &St.Dmode[0][G.Cbuf_id]);
}
