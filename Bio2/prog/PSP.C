/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PSP.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "PSP.H"

// globals without an initialiser
PSP* pPsp_wk_ary;           // priority sprite work table of the room, in free work
TSPRT* pPsp_prim[2];        // primitive tables, one per display buffer

VOID Psp_init0(VOID)
{
    // for nSprite_max sprites: the works, then one primitive table for each display buffer
    pPsp_wk_ary = (PSP*)G.pFree_work;
    pPsp_prim[0] = (TSPRT*)(G.pFree_work + G.pRoom->nSprite_max * sizeof(PSP));
    pPsp_prim[1] = pPsp_prim[0] + G.pRoom->nSprite_max;
    G.pFree_work = (UCHAR*)(pPsp_prim[1] + G.pRoom->nSprite_max);
}

VOID Psp_set(VOID)
{
    USHORT* pGroup;                 // read position in the cut's sprite table: first the header word, then 4 halfwords per group
    UCHAR* pRec;                    // read position in the sprite records, which follow the group records
    PSP* pPsp;                      // sprite work being filled
    TSPRT* pPrim0;                  // its primitive of display buffer 0
    TSPRT* pPrim1;                  // its primitive of display buffer 1
    ULONG nGroup;                   // first the table's header word, then its low half, the number of groups
    UCHAR i;                        // counts sprite works down while clearing, then the group number
    UCHAR j;                        // the sprite count, then the sprite number inside the group
    USHORT x;                       // screen x: group origin plus the record's offset
    USHORT y;                       // screen y
    UCHAR u;                        // texture u of the record
    UCHAR v;                        // texture v
    USHORT Size;                    // size halfword of the record; bits 12-15 give a square size in 8-pixel units, 0 = explicit w and h
    USHORT w;                       // sprite width
    USHORT h;                       // sprite height

    // the cut's sprite table:
    //   a word: number of groups in the low half, of sprites in the high half; 0xFFFFFFFF = none
    //   per group, 4 halfwords: its number of sprites, (not read), screen x, screen y
    //   per sprite, in group order: bytes u, v, x, y; halfwords otz and size; then, when bits
    //   12-15 of size are 0, halfwords w and h
    pGroup = (USHORT*)G.pRoom->pRcut[G.SaveData.Cut_no].pSp;
    if (*(ULONG*)pGroup == 0xFFFFFFFF)
    {
        G.pRoom->nSprite = 0;
        return;
    }
    nGroup = *(ULONG*)pGroup;
    j = nGroup >> 16;                       // the sprite count
    G.pRoom->nSprite = j;
    nGroup &= 0xFFFF;
    pGroup += 2;
    pRec = (UCHAR*)(pGroup + nGroup * 4);

    pPsp = pPsp_wk_ary;
    i = G.pRoom->nSprite_max;
    do
    {
        i--;
        pPsp->be_flg = 0;
        pPsp++;
    } while (i != 0);

    pPsp = pPsp_wk_ary;
    pPrim0 = pPsp_prim[0];
    pPrim1 = pPsp_prim[1];
    for (i = 0; i < nGroup; i++)
    {
        for (j = 0; j < pGroup[0];)
        {
            pPsp->be_flg |= 1;
            pPsp->id = i + 1;
            pPsp->otz = *(USHORT*)(pRec + 4);
            x = pGroup[2] + pRec[2];
            y = pGroup[3] + pRec[3];
            Size = *(USHORT*)(pRec + 6);
            u = pRec[0];
            v = pRec[1];
            if ((Size & 0xF000) == 0)
            {
                w = *(USHORT*)(pRec + 8);
                h = *(USHORT*)(pRec + 10);
                pRec += 12;
            }
            else
            {
                w = h = (Size >> 12) << 3;
                pRec += 8;
            }
            // this does not last: SetSprt in Psp_trans rewrites the code byte. Colour 0x80 shows
            // the texture unchanged anyway
            SetShadeTex(&pPrim0->sprt, 1);
            SetShadeTex(&pPrim1->sprt, 1);
            j++;
            pPrim0->sprt.r0 = 0x80;
            pPrim0->sprt.g0 = 0x80;
            pPrim0->sprt.b0 = 0x80;
            pPrim1->sprt.r0 = 0x80;
            pPrim1->sprt.g0 = 0x80;
            pPrim1->sprt.b0 = 0x80;
            pPrim0->sprt.x0 = x;
            pPrim0->sprt.y0 = y;
            pPrim1->sprt.x0 = x;
            pPrim1->sprt.y0 = y;
            pPrim0->sprt.u0 = u;
            pPrim0->sprt.v0 = v;
            pPrim1->sprt.u0 = u;
            pPrim1->sprt.v0 = v;
            pPrim0->sprt.w = w;
            pPrim0->sprt.h = h;
            pPrim1->sprt.w = w;
            pPrim1->sprt.h = h;
            pPrim1->sprt.clut = 0x7800;     // the CLUT at VRAM (0, 480)
            pPrim0->sprt.clut = 0x7800;
            pPsp++;
            pPrim0++;
            pPrim1++;
        }
        pGroup += 4;
    }
}

VOID Psp_trans(VOID)
{
    ULONG i;                        // sprite number
    ULONG nSprite;                  // sprite count of the room
    PSP* pPsp;                      // sprite work
    DR_MODE* pMode;                 // its draw-mode packet of the current display buffer
    SPRT* pSprt;                    // its sprite packet

    nSprite = G.pRoom->nSprite;
    pPsp = pPsp_wk_ary;
    for (i = 0; i < nSprite; i++, pPsp++)
    {
        if (pPsp->be_flg & 1)
        {
            pMode = &pPsp_prim[G.Cbuf_id][i].mode;
            pSprt = &pPsp_prim[G.Cbuf_id][i].sprt;
            SetSprt(pSprt);
            // texture page 0x95: the 8-bit page at VRAM (320, 256); dithering on
            SetDrawMode(pMode, 1, 1, 0x95, 0);
            MargePrim(pMode, pSprt);        // one packet of the two, adjacent in a TSPRT
            AddPrim(&G.Ot1[G.Cbuf_id][pPsp->otz], pMode);
        }
    }
}

INT Psp_ctr(UCHAR Id, UCHAR St)
{
    ULONG i;                        // sprite number
    ULONG nSprite;                  // sprite count of the room
    PSP* pPsp;                      // sprite work
    ULONG Unused[1];                // unused

    nSprite = G.pRoom->nSprite;
    pPsp = pPsp_wk_ary;
    for (i = 0; i < nSprite; i++, pPsp++)
    {
        if (pPsp->id == Id)
        {
            pPsp->be_flg = St;
        }
    }
}
