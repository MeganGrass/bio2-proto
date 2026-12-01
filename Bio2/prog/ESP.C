/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ESP.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include "ESP.H"
#include "CD.H"
#include "ESP_R.H"
#include "MAIN.H"
#include "ROOM.H"
#include "DEF\FLAG.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
ESP_WORK Espwk[ESP_MAX];    // effect slot pool
USHORT EspInitReg0;         // set by Esp_init_C, otherwise unused
USHORT EspInitReg1;         // set by Esp_init_C, otherwise unused
USHORT EspInitReg2;         // set by Esp_init_C, otherwise unused
USHORT EspInitReg3;         // set by Esp_init_C, otherwise unused
ULONG* Esp_dt[32];          // data block per effect id
ULONG* Esp_mv[32];          // move table per effect id
ESP_WORK* pEf_work;         // slot being run
UCHAR Eff_id_buf[16];       // loaded effect ids: 0-7 core, 8-15 room, 0xFF unused
UCHAR Esp_unk_aa[8];        // unknown; no code names it
UCHAR Esp_unk_ao[0x10];     // unknown; no code names it
UCHAR Esp_unk_at[0x88];     // unknown; no code names it
UCHAR Esp_unk_tz9[4];       // unknown; no code names it

// effect routines (ESP_R.C), indexed by the routine numbers of an effect's move sequence
VOID (*Esp_tblj[48])() =
{
    Esp_00,    // 0 //
    Esp_01,    // 1 //
    Esp_02,    // 2 //
    Esp_03,    // 3 //
    Esp_04,    // 4 //
    Esp_05,    // 5 //
    Esp_06,    // 6 //
    Esp_07,    // 7 //
    Esp_08,    // 8 //
    Esp_09,    // 9 //
    Esp_0a,    // 10 //
    Esp_0b,    // 11 //
    Esp_0c,    // 12 //
    Esp_0d,    // 13 //
    Esp_0e,    // 14 //
    Esp_0f,    // 15 //
    Esp_10,    // 16 //
    Esp_11,    // 17 //
    Esp_12,    // 18 //
    Esp_13,    // 19 //
    Esp_14,    // 20 //
    Esp_15,    // 21 //
    Esp_16,    // 22 //
    Esp_17,    // 23 //
    Esp_18,    // 24 //
    Esp_19,    // 25 //
    Esp_1a,    // 26 //
    Esp_1b,    // 27 //
    Esp_1c,    // 28 //
    Esp_1d,    // 29 //
    Esp_1e,    // 30 //
    Esp_1f,    // 31 //
    Esp_20,    // 32 //
    Esp_21,    // 33 //
    Esp_22,    // 34 //
    Esp_23,    // 35 //
    Esp_24,    // 36 //
    Esp_25,    // 37 //
    Esp_26,    // 38 //
    Esp_27,    // 39 //
    Esp_28,    // 40 //
    Esp_29,    // 41 //
    Esp_2a,    // 42 //
    Esp_2b,    // 43 //
    Esp_2c,    // 44 //
    Esp_2d,    // 45 //
    Esp_2e,    // 46 //
    Esp_2f     // 47 //
};

VOID Esp_init_C(VOID)
{
    ULONG i;                        // slot, id or table entry
    ULONG size;                     // bytes read
    ULONG* pEnd;                    // address after the file data
    ULONG unused[10];               // unused

    i = ESP_MAX;
    while (i)
    {
        i--;
        Espwk[i].Be_flg = 0;
    }

    EspInitReg0 = 0xE;
    EspInitReg2 = 0x11;
    EspInitReg1 = 0;
    EspInitReg3 = 0x1E0;

    for (i = 0; i < 16; i++)
    {
        Eff_id_buf[i] = 0xFF;
    }

    for (i = 0; i < 32; i++)
    {
        Esp_dt[i] = (ULONG*)-1;
        Esp_mv[i] = (ULONG*)-1;
    }

    size = Cd_read(CORE00_ESP, (ULONG*)ESP_CORE_BUF, 1, "CORE00.ESP");

    // the file begins with the effect ids and ends with their offset table, the first effect's
    // offset in the last word: find the end, the size rounded up to words
    pEnd = (ULONG*)ESP_CORE_BUF;
    pEnd += size >> 2;
    if (size & 3)
    {
        pEnd++;
    }

    Esp_data_set0((UCHAR*)ESP_CORE_BUF, pEnd - 1, ESP_CORE_BUF, 0);
}

UCHAR Esp_init_R(VOID)
{
    ULONG i;                        // slot or Eff_id_buf entry
    ULONG id;                       // effect id
    ULONG* ptr;                     // room effect header
    ULONG unused[10];               // unused

    i = ESP_MAX;
    while (i)
    {
        i--;
        Espwk[i].Be_flg = 0;
    }

    // unregister the last room's effects: entries 8 on, up to the first 0xFF
    i = 8;
    do
    {
        id = Eff_id_buf[i];
        if (id == 0xFF)
        {
            i = 16;
        }
        else
        {
            Esp_dt[id] = (ULONG*)-1;
            Esp_mv[id] = (ULONG*)-1;
            Eff_id_buf[i] = 0xFF;
            i++;
        }
    } while (i < 16);

    ptr = G.pRoom->pEsp_hed;
    if (ptr != 0 && *ptr != 0xFFFFFFFF)
    {
        Esp_data_set0((UCHAR*)ptr, G.pRoom->pEsp_end, (ULONG)ptr, 8);
        Esp_data_set1(G.pRoom->pEsp_tim_end, (UCHAR*)G.pRoom->pEsp_tim);
    }
}

UCHAR Esp_data_set0(UCHAR* ptr8, ULONG* ptr32, ULONG addr, UCHAR type)
{
    ULONG cnt;                      // effects registered
    ULONG id;                       // effect id
    ULONG adr;                      // address of the data block, then of the move table
    ULONG d0;                       // low half of the block head: animation steps
    ULONG d1;                       // high half: sprite group entries

    for (cnt = 0; cnt < 8; )
    {
        id = Eff_id_buf[cnt + type] = ptr8[cnt];
        if (id == 0xFF)
        {
            break;
        }
        adr = *(ptr32 - cnt);
        adr += addr;
        cnt++;
        Esp_dt[id] = (ULONG*)adr;
        d0 = *(ULONG*)adr;
        d1 = d0 >> 16;
        d0 &= 0xFFFF;
        // the move tables follow the data: skip the 8-byte head, d0 animation steps of 8 bytes
        // and d1 sprite group entries of 4
        adr += (d0 * 2 + d1 + 2) * 4;
        Esp_mv[id] = (ULONG*)adr;
    }

    return cnt;
}

VOID Esp_data_set1(ULONG* plong, UCHAR* ptr)
{
    TIM_IMAGE Tim;                  // TIM header
    TIM_IMAGE* pTim;                // result of ReadTIM
    ULONG* pTimadr[8];              // the eight TIM addresses
    ULONG i;                        // effect
    ULONG j;                        // sprite group entry
    ULONG id;                       // effect id
    USHORT col;                     // texture column, 64 VRAM pixels wide each, going left
    USHORT vramy;                   // next free y in the column
    USHORT cluty;                   // next CLUT line
    ESP_DATA_HDR* pData;            // data block head of the effect
    UCHAR* pV;                      // v byte of a sprite group entry

    i = 0;
    do
    {
        plong--;
        pTimadr[i] = (ULONG*)(ptr + *plong);
        i++;
    } while (i < 8);

    // the textures are stacked in columns from x = 960 leftward, each column 256 lines high; the
    // CLUTs go one below another at x = 288 from line 480
    col = 15;
    vramy = 0;
    cluty = 0x1E0;

    for (i = 0; i < 8; i++)
    {
        id = Eff_id_buf[i + 8];
        if (id == 0xFF)
        {
            break;
        }

        OpenTIM(pTimadr[i]);
        pTim = ReadTIM(&Tim);

        if (vramy + pTim->prect->h > 0x100)
        {
            col--;
            vramy = 0;
        }

        pTim->prect->x = col * 64;
        pTim->prect->y = vramy;
        LoadImage(pTim->prect, pTim->paddr);
        DrawSync(0);

        if (pTim->caddr)
        {
            pTim->crect->x = 288;
            pTim->crect->y = cluty;
            LoadImage(pTim->crect, pTim->caddr);
            DrawSync(0);
        }

        pData = (ESP_DATA_HDR*)Esp_dt[id];
        pData->Clut = GetClut(288, cluty);
        *(UCHAR*)&pData->Tpage = GetTPage(0, 0, pTim->prect->x, pTim->prect->y);

        // pV: the V byte of the first sprite group entry, past the head and the animation steps
        j = 0;
        pV = (UCHAR*)(pData->Ndat * 8 + (ULONG)pData) + 9;
        do
        {
            *pV += vramy;
            j++;
            pV += 4;
        } while (j < pData->Nsprg);

        vramy += pTim->prect->h;
        cluty += pTim->crect->h;
    }
}

UCHAR Esp_call(ULONG bit, INT dir_y, MATRIX* pmat, VECTOR* svec)
{
    ULONG mag;                      // magnification
    ULONG id;                       // effect id
    ULONG tp;                       // type
    ULONG* pData;                   // data block of the effect
    ULONG* pMove;                   // move table of the type
    ULONG* pGrp;                    // move group being looked at
    ULONG nseq;                     // groups still to spawn
    ULONG sprg_ofs;                 // halfword offset of the sprite groups in the data block
    ULONG n;                        // slot being tried
    ULONG j;                        // groups skipped
    ESP_WORK* p;                    // slot

    id = bit >> 24;
    tp = (UCHAR)(bit >> 16);
    mag = bit & 0xFFFF;
    pData = Esp_dt[id];
    // an effect's move tables start with eight halfwords, one per type & 7: each the offset in
    // words, from there, of a table. A table is a word with the number of move groups in its low
    // half, then the groups: a word with the number of entries in its low half, then that many
    // ESP_MSEQ entries of 10 words each
    pMove = Esp_mv[id];
    pMove += ((USHORT*)pMove)[tp & 7];
    nseq = *(USHORT*)pMove;
    pMove++;
    sprg_ofs = *(USHORT*)pData * 4 + 4;

    // one slot per group. nseq counts down, so the first slot taken gets the last group
    n = 0;
    do
    {
        for (; n < ESP_MAX; n++)
        {
            p = &Espwk[n];
            if (p->Be_flg == 0)
            {
                goto found;
            }
        }
        return 0xFF;
found:
        p->Be_flg = 3;
        p->Id = id;
        p->Type = tp;
        p->Mag = mag;
        p->DirY = dir_y;
        if (svec != 0)
        {
            *(VECTOR*)&p->Hot_x = *svec;
        }
        else
        {
            p->Hot_x = p->Hot_y = p->Hot_z = 0;
        }
        p->pMat = pmat;
        p->m = *pmat;
        p->Mov_x = 0;
        p->Mov_y = 0;
        p->Mov_z = 0;
        p->Pos_x = 0;
        p->Pos_y = 0;
        p->Pos_z = 0;
        // a CLUT id has the VRAM line from bit 6 up
        p->Clut = ((ESP_DATA_HDR*)pData)->Clut + ((tp >> 3) << 6);
        p->Tpage = ((ESP_DATA_HDR*)pData)->Tpage;
        p->pAnmseq = ((ESP_DATA_HDR*)pData)->Anmseq;
        // the slot starts at step 1, held for the Time of step 0
        p->Anm_time = ((ESP_DATA_HDR*)pData)->Anmseq[0].Time;
        p->Anm_cnt = 1;
        p->pSprg = (ESP_SPRG*)((USHORT*)pData + sprg_ofs);

        // skip nseq - 1 groups, then the count word of the one wanted
        pGrp = pMove;
        for (j = 1; j < nseq; j++)
        {
            pGrp += *(USHORT*)pGrp * 10 + 1;
        }
        pGrp++;
        p->Mov_cnt = 0;
        p->pMoveseq = (ESP_MSEQ*)pGrp;
        p->Mseq = *p->pMoveseq;
    } while (--nseq != 0);

    return n;
}

UCHAR Esp_call2(ULONG bit, INT dir_y, MATRIX* pmat, VECTOR* svec)
{
    ULONG mag;                      // magnification
    ULONG id;                       // effect id
    ULONG tp;                       // type
    ULONG* pData;                   // data block of the effect
    ULONG* pMove;                   // move table of the type
    ULONG* pGrp;                    // move group being looked at
    ULONG nseq;                     // groups still to spawn
    ULONG sprg_ofs;                 // halfword offset of the sprite groups in the data block
    ULONG n;                        // slot being tried
    ULONG j;                        // groups skipped
    ESP_WORK* p;                    // slot

    id = bit >> 24;
    tp = (UCHAR)(bit >> 16);
    mag = bit & 0xFFFF;
    pData = Esp_dt[id];
    pMove = Esp_mv[id];
    pMove += ((USHORT*)pMove)[tp & 7];
    nseq = *(USHORT*)pMove;
    pMove++;
    sprg_ofs = *(USHORT*)pData * 4 + 4;

    n = 0;
    do
    {
        for (; n < ESP_MAX; n++)
        {
            p = &Espwk[n];
            if (p->Be_flg == 0)
            {
                goto found;
            }
        }
        return 0xFF;
found:
        p->Be_flg = 0xA;
        p->Id = id;
        p->Type = tp;
        p->Mag = mag;
        p->DirY = dir_y;
        if (svec != 0)
        {
            *(VECTOR*)&p->Hot_x = *svec;
        }
        else
        {
            p->Hot_x = p->Hot_y = p->Hot_z = 0;
        }
        p->pMat = pmat;
        p->m = *pmat;
        p->Mov_x = 0;
        p->Mov_y = 0;
        p->Mov_z = 0;
        p->Pos_x = 0;
        p->Pos_y = 0;
        p->Pos_z = 0;
        p->Clut = ((ESP_DATA_HDR*)pData)->Clut + ((tp >> 3) << 6);
        p->Tpage = ((ESP_DATA_HDR*)pData)->Tpage;
        p->pAnmseq = ((ESP_DATA_HDR*)pData)->Anmseq;
        p->Anm_time = ((ESP_DATA_HDR*)pData)->Anmseq[0].Time;
        p->Anm_cnt = 1;
        p->pSprg = (ESP_SPRG*)((USHORT*)pData + sprg_ofs);

        pGrp = pMove;
        for (j = 1; j < nseq; j++)
        {
            pGrp += *(USHORT*)pGrp * 10 + 1;
        }
        pGrp++;
        p->Mov_cnt = 0;
        p->pMoveseq = (ESP_MSEQ*)pGrp;
        p->Mseq = *p->pMoveseq;
    } while (--nseq != 0);

    return n;
}

INT Esp_kill(UCHAR id, UCHAR tp, MATRIX* pmat)
{
    ULONG i;                        // slot
    ESP_WORK* p;                    // slot

    if (pmat != 0)
    {
        for (i = 0; i < ESP_MAX; i++)
        {
            p = &Espwk[i];
            if (p->Id == id && p->Type == tp && p->pMat == pmat)
            {
                p->Be_flg = 0;
            }
        }
    }
    else
    {
        for (i = 0; i < ESP_MAX; i++)
        {
            p = &Espwk[i];
            if (p->Id == id && p->Type == tp)
            {
                p->Be_flg = 0;
            }
        }
    }
}

INT Esp_ctrl(UCHAR id, UCHAR tp, USHORT rtn, MATRIX* pmat)
{
    ULONG i;                        // slot
    ESP_WORK* p;                    // slot

    if (pmat != 0)
    {
        for (i = 0; i < ESP_MAX; i++)
        {
            p = &Espwk[i];
            if (p->Id == id && p->Type == tp && p->pMat == pmat)
            {
                p->Mseq.Routine0 = rtn;
            }
        }
    }
    else
    {
        for (i = 0; i < ESP_MAX; i++)
        {
            p = &Espwk[i];
            if (p->Id == id && p->Type == tp)
            {
                p->Mseq.Routine0 = rtn;
            }
        }
    }
}

VOID Esp_ctrl2(USHORT no, USHORT rtn)
{
    Espwk[no].Mseq.Routine0 = rtn;
}

VOID Esp_move(VOID)
{
    ESP_ANM* pAnm;                  // next animation step
    ESP_WORK* pTop;                 // first slot
    ESP_WORK* pEnd;                 // end of the pool

    if (G.Stop_flg & STOP_ESP_FX)
    {
        return;
    }

    pTop = Espwk;
    pEnd = &Espwk[ESP_MAX];

    // first pass: Routine0 of the running slots
    pEf_work = pTop;
    do
    {
        if (pEf_work->Be_flg & 1)
        {
            Esp_tblj[pEf_work->Mseq.Routine0]();
        }
    } while (++pEf_work < pEnd);

    // second pass: start the waiting slots, then update the running ones
    pEf_work = pTop;
    do
    {
        if (pEf_work->Be_flg & 8)
        {
            // clears bit 3 and flips bit 0, which Esp_call2 leaves clear
            pEf_work->Be_flg ^= 9;
            Esp_tblj[pEf_work->Mseq.Routine0]();
        }

        if (pEf_work->Be_flg & 1)
        {
            if (pEf_work->Be_flg & 4)
            {
                pEf_work->m = *pEf_work->pMat;
            }

            // the position, where "m * v" is v turned by m plus m's translation, and R(a) is
            // the rotation by the angles a. ApplyMatrix takes an SVECTOR, so Mov and Hot are
            // cut to 16 bits. With bit 7:
            //     Pos = m * (R(Cdir) * Mov + Hot), so the movement turns with m
            // Without it:
            //     Pos = R(Cdir_x, Cdir_y + DirY, Cdir_z) * Mov + m * Hot
            // so m places only the origin, and its rotation does not turn the movement
            if (pEf_work->Be_flg & 0x80)
            {
                *ESP_PM_MATW = GsIDMATRIX;
                RotMatrix((SVECTOR*)&pEf_work->Mseq.Cdir_x, ESP_PM_MATW);
                ESP_PM_TMP->vx = pEf_work->Mov_x;
                ESP_PM_TMP->vy = pEf_work->Mov_y;
                ESP_PM_TMP->vz = pEf_work->Mov_z;
                ApplyMatrix(ESP_PM_MATW, ESP_PM_TMP, ESP_PM_VRES);
                ESP_PM_TMP->vx = ESP_PM_VRES->vx + pEf_work->Hot_x;
                ESP_PM_TMP->vy = ESP_PM_VRES->vy + pEf_work->Hot_y;
                ESP_PM_TMP->vz = ESP_PM_VRES->vz + pEf_work->Hot_z;
                ApplyMatrix(&pEf_work->m, ESP_PM_TMP, ESP_PM_VRES);
                pEf_work->Pos_x = pEf_work->m.t[0] + ESP_PM_VRES->vx;
                pEf_work->Pos_y = pEf_work->m.t[1] + ESP_PM_VRES->vy;
                pEf_work->Pos_z = pEf_work->m.t[2] + ESP_PM_VRES->vz;
            }
            else
            {
                *ESP_PM_MATW = GsIDMATRIX;
                ESP_PM_TMP->vx = pEf_work->Mseq.Cdir_x;
                ESP_PM_TMP->vy = pEf_work->Mseq.Cdir_y + pEf_work->DirY;
                ESP_PM_TMP->vz = pEf_work->Mseq.Cdir_z;
                RotMatrix(ESP_PM_TMP, ESP_PM_MATW);
                ESP_PM_TMP->vx = pEf_work->Mov_x;
                ESP_PM_TMP->vy = pEf_work->Mov_y;
                ESP_PM_TMP->vz = pEf_work->Mov_z;
                ApplyMatrix(ESP_PM_MATW, ESP_PM_TMP, ESP_PM_VRES);
                pEf_work->Pos_x = ESP_PM_VRES->vx;
                pEf_work->Pos_y = ESP_PM_VRES->vy;
                pEf_work->Pos_z = ESP_PM_VRES->vz;
                ESP_PM_TMP->vx = pEf_work->Hot_x;
                ESP_PM_TMP->vy = pEf_work->Hot_y;
                ESP_PM_TMP->vz = pEf_work->Hot_z;
                ApplyMatrix(&pEf_work->m, ESP_PM_TMP, ESP_PM_VRES);
                pEf_work->Pos_x += pEf_work->m.t[0] + ESP_PM_VRES->vx;
                pEf_work->Pos_y += pEf_work->m.t[1] + ESP_PM_VRES->vy;
                pEf_work->Pos_z += pEf_work->m.t[2] + ESP_PM_VRES->vz;
            }

            Esp_tblj[pEf_work->Mseq.Routine1]();

            if (!(pEf_work->Be_flg & 0x20))
            {
                pEf_work->Mseq.Cdir_x += pEf_work->Mseq.Rot_x;
                pEf_work->Mseq.Cdir_y += pEf_work->Mseq.Rot_y;
                pEf_work->Mseq.Cdir_z += pEf_work->Mseq.Rot_z;
                pEf_work->Mov_x += pEf_work->Mseq.Speed_x;
                pEf_work->Mov_y += pEf_work->Mseq.Speed_y;
                pEf_work->Mov_z += pEf_work->Mseq.Speed_z;
                pEf_work->Mseq.Speed_x += pEf_work->Mseq.Add_x;
                pEf_work->Mseq.Speed_y += pEf_work->Mseq.Add_y;
                pEf_work->Mseq.Speed_z += pEf_work->Mseq.Add_z;
            }

            // when the step's time has run out, move on (unless held) and obey an end or jump
            // step
            if (pEf_work->Anm_time == 0)
            {
                if (!(pEf_work->Be_flg & 0x40))
                {
                    pEf_work->Anm_cnt++;
                }
                pAnm = &pEf_work->pAnmseq[pEf_work->Anm_cnt];
                if (pAnm->Time == 0 && pAnm->pGp == 0)
                {
                    pEf_work->Be_flg = 0;
                }
                else if (pAnm->Time == 0xFF)
                {
                    pEf_work->Anm_cnt = pAnm->pGp;
                    pAnm = pEf_work->pAnmseq;
                    pAnm += pEf_work->Anm_cnt;
                }
                pEf_work->Anm_time = pAnm->Time;
            }
            pEf_work->Anm_time--;
        }
    } while (++pEf_work < pEnd);
}
