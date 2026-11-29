/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ST_SUB01.C
 */

#define ST_SUB01_C  // full parameter lists in ST_SUB01.H and STATUS.H
#define _ST_SUB01_C_
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "STATUS.H"
#include "ST_SUB01.H"
#include "ST_SUB04.H"
#include "CD.H"
#include "DEF\FILECODE.H"

static inline INT Item_num_sum(UCHAR a, UCHAR b)
{
    return b + a;
}

VOID Sort_item(VOID)
{
    SCHAR no;                       // first empty slot
    UCHAR i;                        // slot moved down
    INT n;                          // the same as an int

    no = Search_item();
    if (no >= 0)
    {
        for (i = no + 1; (UCHAR)i < G.SaveData.Max_item_num; i++)
        {
            n = i;
            Pix_move(n, i - 1);
            G.SaveData.Item_work[n - 1].Id = G.SaveData.Item_work[n].Id;
            G.SaveData.Item_work[n - 1].Num = G.SaveData.Item_work[n].Num;
            G.SaveData.Item_work[n - 1].Size = G.SaveData.Item_work[n].Size;
            if (St.equip_no == n)
            {
                St.equip_no--;
            }
        }
        Pix_clear((UCHAR)i - 1);
        G.SaveData.Item_work[(UCHAR)i - 1].Id = 0;
        G.SaveData.Item_work[(UCHAR)i - 1].Num = 0;
        G.SaveData.Item_work[(UCHAR)i - 1].Size = 0;
    }
}

VOID Set_item(UCHAR id, UCHAR num, ULONG* adr)
{
    UCHAR no;                       // free slot

    Count_item_space();
    if ((UCHAR)(id - 0xE) < 6)
    {
        St.equip_no += 2;
        Pix_move(6, 8);
        G.SaveData.Item_work[8].Id = G.SaveData.Item_work[6].Id;
        G.SaveData.Item_work[8].Num = G.SaveData.Item_work[6].Num;
        G.SaveData.Item_work[8].Size = G.SaveData.Item_work[6].Size;
        Pix_move(7, 9);
        G.SaveData.Item_work[9].Id = G.SaveData.Item_work[7].Id;
        G.SaveData.Item_work[9].Num = G.SaveData.Item_work[7].Num;
        G.SaveData.Item_work[9].Size = G.SaveData.Item_work[7].Size;
        Pix_move(4, 6);
        G.SaveData.Item_work[6].Id = G.SaveData.Item_work[4].Id;
        G.SaveData.Item_work[6].Num = G.SaveData.Item_work[4].Num;
        G.SaveData.Item_work[6].Size = G.SaveData.Item_work[4].Size;
        Pix_move(5, 7);
        G.SaveData.Item_work[7].Id = G.SaveData.Item_work[5].Id;
        G.SaveData.Item_work[7].Num = G.SaveData.Item_work[5].Num;
        G.SaveData.Item_work[7].Size = G.SaveData.Item_work[5].Size;
        Pix_move(2, 4);
        G.SaveData.Item_work[4].Id = G.SaveData.Item_work[2].Id;
        G.SaveData.Item_work[4].Num = G.SaveData.Item_work[2].Num;
        G.SaveData.Item_work[4].Size = G.SaveData.Item_work[2].Size;
        Pix_move(3, 5);
        G.SaveData.Item_work[5].Id = G.SaveData.Item_work[3].Id;
        G.SaveData.Item_work[5].Num = G.SaveData.Item_work[3].Num;
        G.SaveData.Item_work[5].Size = G.SaveData.Item_work[3].Size;
        Pix_move(0, 2);
        G.SaveData.Item_work[2].Id = G.SaveData.Item_work[0].Id;
        G.SaveData.Item_work[2].Num = G.SaveData.Item_work[0].Num;
        G.SaveData.Item_work[2].Size = G.SaveData.Item_work[0].Size;
        Pix_move(1, 3);
        G.SaveData.Item_work[3].Id = G.SaveData.Item_work[1].Id;
        G.SaveData.Item_work[3].Num = G.SaveData.Item_work[1].Num;
        G.SaveData.Item_work[3].Size = G.SaveData.Item_work[1].Size;
        G.SaveData.Item_work[0].Id = id;
        G.SaveData.Item_work[0].Num = num;
        G.SaveData.Item_work[0].Size = 1;
        G.SaveData.Item_work[1].Id = id;
        G.SaveData.Item_work[1].Num = num;
        G.SaveData.Item_work[1].Size = 2;
        Pix_trans(0, 1, adr);
    }
    else
    {
        no = Search_item();
        G.SaveData.Item_work[no].Id = id;
        G.SaveData.Item_work[no].Num = num;
        G.SaveData.Item_work[no].Size = 0;
        Pix_trans(no, 0, adr);
    }
}

SCHAR Search_item(VOID)
{
    UCHAR i;                        // slot number

    for (i = 0; i < G.SaveData.Max_item_num; i++)
    {
        if (G.SaveData.Item_work[i].Id == 0)
        {
            return i;
        }
    }
    return -1;
}

UCHAR Count_item_space(VOID)
{
    UCHAR i;                        // slot number
    UCHAR n;                        // empty slots

    n = 0;
    for (i = 0; i < G.SaveData.Max_item_num; i++)
    {
        if (G.SaveData.Item_work[i].Id == 0)
        {
            n++;
        }
    }
    return n;
}

SCHAR Search_item_id(UCHAR id)
{
    UCHAR i;                        // slot number

    for (i = 0; i < G.SaveData.Max_item_num; i++)
    {
        if (G.SaveData.Item_work[i].Id == id)
        {
            return i;
        }
    }
    return -1;
}

UCHAR Mix_item(UCHAR type)
{
    ITEM_WORK tmp;                  // copy of the second item's slot
    UCHAR id_m;                     // item id under the first cursor
    UCHAR id_s;                     // item id under the second cursor
    UCHAR m;                        // first slot (the left half of a double width item)
    UCHAR s;                        // second slot
    UINT total;                     // sum of the two counts
    USHORT n;                       // count or slot being swapped

    id_m = G.SaveData.Item_work[St.icursor].Id;
    id_s = G.SaveData.Item_work[St.icursor2].Id;
    m = (G.SaveData.Item_work[St.icursor].Size == 2) ? St.icursor - 1 : St.icursor;
    s = (G.SaveData.Item_work[St.icursor2].Size == 2) ? St.icursor2 - 1 : St.icursor2;
    total = Item_num_sum(G.SaveData.Item_work[m].Num, G.SaveData.Item_work[s].Num);

    if (St.mix_pix_no != 0 && type != 0)
    {
        Cd_read(MIXITEM_PIX, St_load_buf, 0);
    }

    switch (type)
    {
    case 0:
        return type;
    case 1:
        if (m < s)
        {
            G.SaveData.Item_work[m].Num += G.SaveData.Item_work[s].Num;
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.mix_pix_no - 1) * 0x4B0));
            G.SaveData.Item_work[s].Id = 0;
            G.SaveData.Item_work[s].Num = 0;
            G.SaveData.Item_work[s].Size = 0;
            Pix_clear(s);
        }
        else
        {
            G.SaveData.Item_work[s].Num += G.SaveData.Item_work[m].Num;
            G.SaveData.Item_work[s].Id = St.Mixed_id;
            Pix_trans(s, 0, (ULONG*)(St_load_buf + (St.mix_pix_no - 1) * 0x4B0));
            G.SaveData.Item_work[m].Id = 0;
            G.SaveData.Item_work[m].Num = 0;
            G.SaveData.Item_work[m].Size = 0;
            Pix_clear(m);
        }
        return type;
    case 2:
    stack_first:
        if (Item_data_tbl[id_m].Item_max >= total)
        {
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            G.SaveData.Item_work[m].Num += G.SaveData.Item_work[s].Num;
            G.SaveData.Item_work[s].Id = 0;
            G.SaveData.Item_work[s].Num = 0;
            G.SaveData.Item_work[s].Size = 0;
            Pix_clear(s);
        }
        else
        {
            G.SaveData.Item_work[m].Num = Item_data_tbl[id_m].Item_max;
            G.SaveData.Item_work[s].Num = total - Item_data_tbl[id_m].Item_max;
        }
        return type;
    case 3:
    stack_second:
        if (Item_data_tbl[id_s].Item_max >= total)
        {
            G.SaveData.Item_work[s].Id = St.Mixed_id;
            G.SaveData.Item_work[s].Num += G.SaveData.Item_work[m].Num;
            G.SaveData.Item_work[m].Id = 0;
            G.SaveData.Item_work[m].Num = 0;
            G.SaveData.Item_work[m].Size = 0;
            Pix_clear(m);
        }
        else
        {
            G.SaveData.Item_work[s].Num = Item_data_tbl[id_s].Item_max;
            G.SaveData.Item_work[m].Num = total - Item_data_tbl[id_s].Item_max;
        }
        return type;
    case 4:
        tmp.Id = G.SaveData.Item_work[s].Id;
        tmp.Num = G.SaveData.Item_work[s].Num;
        tmp.Size = G.SaveData.Item_work[s].Size;
        G.SaveData.Item_work[s].Id = St.Mixed_id;
        G.SaveData.Item_work[s].Num = G.SaveData.Item_work[m].Num;
        G.SaveData.Item_work[s].Size = G.SaveData.Item_work[m].Size;
        Pix_trans(s, 0, (ULONG*)(St_load_buf + (St.mix_pix_no - 1) * 0x4B0));
        G.SaveData.Item_work[m].Id = tmp.Id;
        G.SaveData.Item_work[m].Num = tmp.Num;
        G.SaveData.Item_work[m].Size = tmp.Size;
        return type;
    case 5:
        if (m < s)
        {
            goto stack_first;
        }
        goto stack_second;
    case 6:
        if (m > s)
        {
            n = m;
            m = s;
            s = n;
        }
        if (G.SaveData.Item_work[m].Num == G.SaveData.Item_work[s].Num)
        {
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.mix_pix_no - 1) * 0x4B0));
            G.SaveData.Item_work[s].Id = 0;
            G.SaveData.Item_work[s].Num = 0;
            G.SaveData.Item_work[s].Size = 0;
            Pix_clear(s);
        }
        else if (G.SaveData.Item_work[s].Num < G.SaveData.Item_work[m].Num)
        {
            n = G.SaveData.Item_work[s].Num;
            G.SaveData.Item_work[s].Id = G.SaveData.Item_work[m].Id;
            G.SaveData.Item_work[s].Num = G.SaveData.Item_work[m].Num - G.SaveData.Item_work[s].Num;
            Pix_move(m, s);
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            G.SaveData.Item_work[m].Num = n;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.mix_pix_no - 1) * 0x4B0));
        }
        else if (G.SaveData.Item_work[m].Num < G.SaveData.Item_work[s].Num)
        {
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            G.SaveData.Item_work[m].Size = 0;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.mix_pix_no - 1) * 0x4B0));
            G.SaveData.Item_work[s].Num -= G.SaveData.Item_work[m].Num;
        }
        return type;
    }
}

UCHAR Check_item_mix(VOID)
{
    UCHAR m;                        // first slot
    UCHAR s;                        // second slot
    UCHAR id_m;                     // item id of the first slot
    UCHAR id_s;                     // item id of the second slot
    UCHAR i;                        // mix entry number
    UCHAR num;                      // number of mix entries
    ITEM_MIX_DATA* pMix;            // mix entry

    m = (G.SaveData.Item_work[St.icursor].Size == 2) ? St.icursor - 1 : St.icursor;
    s = (G.SaveData.Item_work[St.icursor2].Size == 2) ? St.icursor2 - 1 : St.icursor2;

    if (s != m)
    {
        id_m = G.SaveData.Item_work[m].Id;
        id_s = G.SaveData.Item_work[s].Id;
        if (id_s != 0)
        {
            num = Item_data_tbl[id_m].Item_mix_num;
            pMix = Item_data_tbl[id_m].Item_mix_data;
            if (num != 0)
            {
                if (pMix->Object_item_id == 0)
                {
                    return 0;
                }
                for (i = 0; i < num; i++, pMix++)
                {
                    if (pMix->Object_item_id == id_s)
                    {
                        St.Mixed_id = pMix->Result_item;
                        St.mix_pix_no = pMix->Mixed_pix_no;
                        return pMix->Mix_type;
                    }
                }
            }
        }
    }
    return 0;
}

INT Equip_item_ck(VOID)
{
    UCHAR no;                       // equipped slot (the left half of a double width item)

    no = (G.SaveData.Item_work[St.equip_no].Size == 2) ? St.equip_no - 1 : St.equip_no;
    return (no != 0x80) ? G.SaveData.Item_work[no].Num != 0 : 0;
}

INT Equip_item_decrease(VOID)
{
    UCHAR no;                       // equipped slot

    no = (G.SaveData.Item_work[St.equip_no].Size == 2) ? St.equip_no - 1 : St.equip_no;
    if (G.SaveData.Item_work[no].Num != 0)
    {
        G.SaveData.Item_work[no].Num--;
        return 1;
    }
    return 0;
}

INT Tama_reload_ck(VOID)
{
    return Search_item_id(Item_data_tbl[G.SaveData.Item_work[St.equip_no].Id].Item_mix_data->Object_item_id) > 0;
}

VOID Tama_reload(VOID)
{
    SCHAR no;                       // slot holding the ammunition
    UCHAR max;                      // the weapon's capacity

    no = Search_item_id(Item_data_tbl[G.SaveData.Item_work[St.equip_no].Id].Item_mix_data->Object_item_id);
    max = Item_data_tbl[G.SaveData.Item_work[St.equip_no].Id].Item_max;
    if (max < G.SaveData.Item_work[no].Num)
    {
        G.SaveData.Item_work[St.equip_no].Num += max;
        G.SaveData.Item_work[no].Num -= max;
    }
    else
    {
        G.SaveData.Item_work[St.equip_no].Num += G.SaveData.Item_work[no].Num;
        Pix_clear(no);
        G.SaveData.Item_work[no].Id = 0;
        G.SaveData.Item_work[no].Num = 0;
        G.SaveData.Item_work[no].Size = 0;
    }
}

UCHAR Life_status_ck(VOID)
{
    UCHAR Life_lv[2] = { 80, 20 };  // life bounds of conditions 0 and 1
    UCHAR Life_lv2[2] = { 64, 16 }; // a second pair, not read here

    if (G.Player.Status_flg & PL_STAT_POISON)
    {
        return 3;
    }
    else if (G.Player.Life >= Life_lv[0])
    {
        return 0;
    }
    else if (G.Player.Life >= Life_lv[1])
    {
        return 1;
    }
    return 2;
}
