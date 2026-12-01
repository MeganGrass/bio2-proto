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
    UCHAR i;                        // slot moved down; ends one past the last slot
    INT n;                          // i as an int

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
            if (St.Equip_item_no == n)
            {
                St.Equip_item_no--;
            }
        }
        // empty the last slot
        Pix_clear((UCHAR)i - 1);
        G.SaveData.Item_work[(UCHAR)i - 1].Id = 0;
        G.SaveData.Item_work[(UCHAR)i - 1].Num = 0;
        G.SaveData.Item_work[(UCHAR)i - 1].Size = 0;
    }
}

VOID Set_item(UCHAR id, UCHAR num, ULONG* adr)
{
    UCHAR no;                       // free slot

    Count_item_space();             // the result is not used
    if ((UCHAR)(id - 0xE) < 6)      // double width: ids 0x0E to 0x13
    {
        // free slots 0 and 1 by moving slots 0 to 7 up by two, from the top down so that each is
        // copied before it is overwritten
        St.Equip_item_no += 2;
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
        // both halves hold the id and the count; Size says which half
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
    USHORT n;                       // case 6: slot number being swapped, then a count

    // m and s are the slots under the first and second cursor; types 1, 5 and 6 also look at which
    // of the two comes earlier in the list
    id_m = G.SaveData.Item_work[St.Icursol_main].Id;
    id_s = G.SaveData.Item_work[St.Icursol_sub].Id;
    m = (G.SaveData.Item_work[St.Icursol_main].Size == 2) ? St.Icursol_main - 1 : St.Icursol_main;
    s = (G.SaveData.Item_work[St.Icursol_sub].Size == 2) ? St.Icursol_sub - 1 : St.Icursol_sub;
    total = Item_num_sum(G.SaveData.Item_work[m].Num, G.SaveData.Item_work[s].Num);

    // MIXITEM.PIX holds the result pictures, 0x4B0 bytes each, numbered from 1
    if (St.Mixed_pix_no != 0 && type != 0)
    {
        Cd_read(MIXITEM_PIX, St_load_buf, 0);
    }

    switch (type)
    {
    case 0:
        return type;
    case 1:     // add the counts into the earlier slot, which becomes the result
        if (m < s)
        {
            G.SaveData.Item_work[m].Num += G.SaveData.Item_work[s].Num;
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.Mixed_pix_no - 1) * 0x4B0));
            G.SaveData.Item_work[s].Id = 0;
            G.SaveData.Item_work[s].Num = 0;
            G.SaveData.Item_work[s].Size = 0;
            Pix_clear(s);
        }
        else
        {
            G.SaveData.Item_work[s].Num += G.SaveData.Item_work[m].Num;
            G.SaveData.Item_work[s].Id = St.Mixed_id;
            Pix_trans(s, 0, (ULONG*)(St_load_buf + (St.Mixed_pix_no - 1) * 0x4B0));
            G.SaveData.Item_work[m].Id = 0;
            G.SaveData.Item_work[m].Num = 0;
            G.SaveData.Item_work[m].Size = 0;
            Pix_clear(m);
        }
        return type;
    case 2:     // fill the first slot from the second (Item_data_tbl: a weapon, then its ammunition)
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
    case 3:     // fill the second slot from the first (ammunition, then its weapon)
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
    case 4:     // the result goes to the second slot; the second slot's item to the first
        tmp.Id = G.SaveData.Item_work[s].Id;
        tmp.Num = G.SaveData.Item_work[s].Num;
        tmp.Size = G.SaveData.Item_work[s].Size;
        G.SaveData.Item_work[s].Id = St.Mixed_id;
        G.SaveData.Item_work[s].Num = G.SaveData.Item_work[m].Num;
        G.SaveData.Item_work[s].Size = G.SaveData.Item_work[m].Size;
        Pix_trans(s, 0, (ULONG*)(St_load_buf + (St.Mixed_pix_no - 1) * 0x4B0));
        G.SaveData.Item_work[m].Id = tmp.Id;
        G.SaveData.Item_work[m].Num = tmp.Num;
        G.SaveData.Item_work[m].Size = tmp.Size;
        return type;
    case 5:     // stack into the earlier slot (two slots of one item)
        if (m < s)
        {
            goto stack_first;
        }
        goto stack_second;
    case 6:     // pair the counts one for one: the result gets the smaller one, the rest is left over
        if (m > s)              // make m the earlier slot
        {
            n = m;
            m = s;
            s = n;
        }
        if (G.SaveData.Item_work[m].Num == G.SaveData.Item_work[s].Num)
        {
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.Mixed_pix_no - 1) * 0x4B0));
            G.SaveData.Item_work[s].Id = 0;
            G.SaveData.Item_work[s].Num = 0;
            G.SaveData.Item_work[s].Size = 0;
            Pix_clear(s);
        }
        else if (G.SaveData.Item_work[s].Num < G.SaveData.Item_work[m].Num)
        {
            // what is left of the earlier slot's item moves, with its picture, to the later slot
            n = G.SaveData.Item_work[s].Num;
            G.SaveData.Item_work[s].Id = G.SaveData.Item_work[m].Id;
            G.SaveData.Item_work[s].Num = G.SaveData.Item_work[m].Num - G.SaveData.Item_work[s].Num;
            Pix_move(m, s);
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            G.SaveData.Item_work[m].Num = n;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.Mixed_pix_no - 1) * 0x4B0));
        }
        else if (G.SaveData.Item_work[m].Num < G.SaveData.Item_work[s].Num)
        {
            G.SaveData.Item_work[m].Id = St.Mixed_id;
            G.SaveData.Item_work[m].Size = 0;
            Pix_trans(m, 0, (ULONG*)(St_load_buf + (St.Mixed_pix_no - 1) * 0x4B0));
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

    // a double width item is taken by its left half
    m = (G.SaveData.Item_work[St.Icursol_main].Size == 2) ? St.Icursol_main - 1 : St.Icursol_main;
    s = (G.SaveData.Item_work[St.Icursol_sub].Size == 2) ? St.Icursol_sub - 1 : St.Icursol_sub;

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
                        St.Mixed_pix_no = pMix->Mixed_pix_no;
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

    // Size is read before the test for nothing equipped (0x80), past the end of Item_work
    no = (G.SaveData.Item_work[St.Equip_item_no].Size == 2) ? St.Equip_item_no - 1 : St.Equip_item_no;
    return (no != 0x80) ? G.SaveData.Item_work[no].Num != 0 : 0;
}

INT Equip_item_decrease(VOID)
{
    UCHAR no;                       // equipped slot

    no = (G.SaveData.Item_work[St.Equip_item_no].Size == 2) ? St.Equip_item_no - 1 : St.Equip_item_no;
    if (G.SaveData.Item_work[no].Num != 0)
    {
        G.SaveData.Item_work[no].Num--;
        return 1;
    }
    return 0;
}

INT Tama_reload_ck(VOID)
{
    return Search_item_id(Item_data_tbl[G.SaveData.Item_work[St.Equip_item_no].Id].Item_mix_data->Object_item_id) > 0;
}

VOID Tama_reload(VOID)
{
    SCHAR no;                       // slot holding the ammunition
    UCHAR max;                      // the weapon's capacity

    no = Search_item_id(Item_data_tbl[G.SaveData.Item_work[St.Equip_item_no].Id].Item_mix_data->Object_item_id);
    max = Item_data_tbl[G.SaveData.Item_work[St.Equip_item_no].Id].Item_max;
    if (max < G.SaveData.Item_work[no].Num)
    {
        G.SaveData.Item_work[St.Equip_item_no].Num += max;
        G.SaveData.Item_work[no].Num -= max;
    }
    else
    {
        G.SaveData.Item_work[St.Equip_item_no].Num += G.SaveData.Item_work[no].Num;
        Pix_clear(no);
        G.SaveData.Item_work[no].Id = 0;
        G.SaveData.Item_work[no].Num = 0;
        G.SaveData.Item_work[no].Size = 0;
    }
}

UCHAR Life_status_ck(VOID)
{
    UCHAR Life_lv[2] = { 80, 20 };  // least life of conditions 0 and 1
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
