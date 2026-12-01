/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\TRANS.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBPRESS.H>
#include "MAIN.H"
#include "TRANS.H"
#include "ROOM.H"
#include "ESP.H"
#include "VIEW.H"
#include "CUT.H"
#include "SUB.H"
#include "MOJIDISP.H"
#include "DEF\GTE.H"

// globals without an initialiser
TRANS_WORK Trans;           // the packet buffers

ULONG Sprt_max = 0;         // largest number of text sprites queued in a frame
ULONG Sprt_8_max = 0;       // largest number of 8x8 sprites queued in a frame
ULONG Sprt_16_max = 0;      // largest number of 16x16 sprites queued in a frame
ULONG Poly_ft4_max = 0;     // largest number of textured quads queued in a frame

VOID Prim_trans(VOID)
{
    ULONG end;                      // write pointer
    ULONG top;                      // start of the current buffer
    ULONG size;                     // bytes per packet
    ULONG n;                        // packets queued

    // Trans.Id still holds the last text pass's buffer: the effects are built only after a buffer swap
    if (Trans.Id != G.Cbuf_id)
    {
        SetSpadStack();
        Eff_sprt_trans();
        ResetSpadStack();
        end = (ULONG)Trans.pSprt_16;
        top = (ULONG)Trans.Sprt_16[G.Cbuf_id];
        size = sizeof(SPRT_16);
        n = (end - top) / size;
        if (Sprt_16_max < n)
        {
            Sprt_16_max = n;
        }
        end = (ULONG)Trans.pPoly_ft4_keep;
        top = (ULONG)Trans.Prim_poly_ft4[G.Cbuf_id];
        size = sizeof(POLY_FT4);
        n = (end - top) / size;
        if (Poly_ft4_max < n)
        {
            Poly_ft4_max = n;
        }
    }
    Trans.pSprt_16 = (G.Cbuf_id == 0) ? Trans.Sprt_16[1] : Trans.Sprt_16[0];
    Trans.pPoly_ft4_keep = (G.Cbuf_id == 0) ? Trans.Prim_poly_ft4[1] : Trans.Prim_poly_ft4[0];
}

VOID Prim_trans_moji(VOID)
{
    ULONG end;                      // write pointer
    ULONG top;                      // start of the current buffer
    ULONG size;                     // bytes per packet
    ULONG n;                        // packets queued

    if (Trans.Id != G.Cbuf_id)
    {
        Trans.Id = G.Cbuf_id;
        SetSpadStack();
        Moji_trans_main();
        ResetSpadStack();
        end = (ULONG)Trans.pSprt_keep;
        top = (ULONG)Trans.Prim_sprt[G.Cbuf_id];
        size = sizeof(SPRT);
        n = (end - top) / size;
        if (Sprt_max < n)
        {
            Sprt_max = n;
        }
        end = (ULONG)Trans.pSprt_8_keep;
        top = (ULONG)Trans.Prim_sprt_8[G.Cbuf_id];
        size = sizeof(SPRT_8);
        n = (end - top) / size;
        if (Sprt_8_max < n)
        {
            Sprt_8_max = n;
        }
        Trans.pSprt_keep = (G.Cbuf_id == 0) ? Trans.Prim_sprt[1] : Trans.Prim_sprt[0];
        Trans.pSprt_8_keep = (G.Cbuf_id == 0) ? Trans.Prim_sprt_8[1] : Trans.Prim_sprt_8[0];
    }
}

VOID Eff_sprt_trans(VOID)
{
    ESP_WORK* pEff;                 // effect slot, from the last back
    POLY_FT4* pP;                   // next free POLY_FT4
    POLY_FT4* pEnd;                 // end of the current buffer's packets
    ESP_ANM* pAnm;                  // animation step of the effect
    ULONG* pOt;                     // ordering table
    LONG Proj;                      // projection distance of the cut (ViewR >> 7, as in Bg_draw)
    ULONG nSpr;                     // sprites in the step - 1
    VECTOR v;                       // effect position
    UCHAR id;                       // display buffer
    MATRIX* pMat;                   // the camera matrix
    ESP_WORK* pTop;                 // first effect slot

    id = G.Cbuf_id;
    pP = Trans.pPoly_ft4_keep;
    pEnd = Trans.Prim_poly_ft4[id + 1];     // one past the last packet of buffer id
    Proj = G.pRoom->Cut[G.SaveData.Cut_no].ViewR >> 7;
    pOt = G.Ot1[id];
    pTop = Espwk;
    pEff = pTop + ESP_MAX;
    pMat = &GsWSMATRIX;
    SetRotMatrix(pMat);
    SetTransMatrix(pMat);

    do
    {
        pEff--;
        if (pEff->Be_flg & 1)
        {
            if (pEff->Be_flg & 2)
            {
                v.vx = pEff->Pos_x;
                v.vy = pEff->Pos_y;
                v.vz = pEff->Pos_z;
                // G.Cccut is the cut's first VCUT record: its region bounds what the cut draws
                if (Hit_ck_point4((LONG*)&v, G.Cccut))
                {
                    pAnm = pEff->pAnmseq + pEff->Anm_cnt;
                    nSpr = pAnm->nSpr - 1;
                    if (pP >= pEnd - nSpr)      // no room for all nSpr + 1 packets
                    {
                        goto kill;
                    }
                    pP = Esp_trans_main(pP, pEff, pAnm, nSpr, Proj, pOt);
                    if (pEff->Be_flg & 8)
                    {
                        // bit 3: the same sprites again, if they fit. The second call gets the
                        // same camera matrix and arguments, so the copy lies on the first
                        if (pP >= pEnd - nSpr)
                        {
                        kill:
                            do
                            {
                                do
                                {
                                    pEff->Be_flg = 0;
                                } while (0);
                            } while (0);
                        }
                        else
                        {
                            gte_SetRotMatrix(&GsWSMATRIX);
                            gte_SetTransMatrix(&GsWSMATRIX);
                            pP = Esp_trans_main(pP, pEff, pAnm, nSpr, Proj, pOt);
                            gte_SetRotMatrix(pMat);
                            do
                            {
                                gte_SetTransMatrix(pMat);
                            } while (0);
                        }
                    }
                }
            }
        }
    } while (pTop != pEff);

    Trans.pPoly_ft4_keep = pP;
}

POLY_FT4* Esp_trans_main(POLY_FT4* pP, ESP_WORK* pEff, ESP_ANM* pAnm, ULONG nSpr, LONG Projection, ULONG* pOt)
{
    LONG Sx;                        // screen position, then the scale, the sprite's left x and left u
    LONG Sz;                        // depth, then the sprite's top y and its top v in the second byte
    ULONG* pPrev;                   // ordering table entry, then the last packet linked
    ULONG Old;                      // the entry's previous link
    ULONG H_clarity;                // semi-transparency bit of the packet code
    ESP_SPRG* pSpGp;                // sprite of the group
    ULONG Clut;                     // CLUT word, shifted for the u0 word
    ULONG Tpage;                    // texture page word, shifted for the u1 word
    LONG Hot_x;                     // origin x in the high half
    LONG Hot_y;                     // origin y in the high half
    LONG Def_size;                  // texture size of one sprite
    LONG Def_size_s;                // texture size shifted into the v byte
    LONG Xsize;                     // sprite width on screen
    LONG Ysize;                     // sprite height on screen
    ULONG Mag_x;                    // x scale of the sprite offsets
    ULONG Mag_y;                    // y scale of the sprite offsets
    LONG D2;                        // right x, then the right u
    LONG D3;                        // bottom y, then the bottom v

    H_clarity = (pEff->Be_flg >> 3) & 2;    // Be_flg bit 4 as the code byte's semi-transparency bit
    gte_ldv0((SVECTOR*)&pEff->Pos_x);       // Pos_x, Pos_y and Pos_z as the vector to project
    pSpGp = pEff->pSprg + pAnm->pGp;
    gte_rtps();
    Clut = pEff->Clut << 16;
    Tpage = pEff->Tpage << 16;
    gte_stsxy(&Sx);                         // screen x in the low half, y in the high half
    // from here on screen coordinates and sizes are 16.16 fixed point
    Hot_x = Sx << 16;
    Hot_y = Sx & 0xFFFF0000;
    gte_stsz(&Sz);
    if ((Sz >> 2) != 0)                     // nothing is built at a depth below 4
    {
        Def_size = pAnm->Twh;
        pPrev = pOt + (Sz >> 6);            // ordering table entry: depth / 64
        Old = *pPrev;
        // the perspective scale is Mag * Projection / (16 * depth); with the texture size Twh and
        // times Transx it gives the width in 16.16 pixels. So at a depth equal to Projection,
        // Transx * Mag == 0x100000 draws one screen pixel per texel (Transy the same for height)
        Sx = Def_size * pEff->Mag * Projection / (Sz << 4);
        Xsize = pEff->Mseq.Transx * Sx;
        Ysize = pEff->Mseq.Transy * Sx;
        Mag_x = Xsize / Def_size;           // screen pixels per texel, 16.16
        Mag_y = Ysize / Def_size;
        Def_size_s = Def_size << 8;
        // magnified two times or more, the texture coordinates span one texel less
        if (Mag_x > 0x1FFFF)
        {
            Def_size--;
        }
        if (Mag_y > 0x1FFFF)
        {
            Def_size_s -= 0x100;
        }
        // vertices 0 to 3 are top left, top right, bottom left and bottom right. A position word is
        // x | y << 16; a texture word is u | v << 8, with the CLUT above it in u0's word and the
        // texture page above it in u1's
        do
        {
            pP->code = H_clarity + 0x2C;    // 0x2C: POLY_FT4
            // top left corner: the projected point plus the sprite's offset in scaled texels
            Sx = Hot_x + pSpGp->Ofsx * Mag_x;
            Sz = Hot_y + pSpGp->Ofsy * Mag_y;
            D2 = Sx + Xsize;
            Sx = (ULONG)Sx >> 16;
            D2 = (ULONG)D2 >> 16;
            D3 = Sz + Ysize;
            Sz &= 0xFFFF0000;
            D3 &= 0xFFFF0000;
            *(LONG*)&pP->x0 = Sx | Sz;
            *(LONG*)&pP->x1 = D2 | Sz;
            *(LONG*)&pP->x2 = Sx | D3;
            *(LONG*)&pP->x3 = D2 | D3;
            Sx = pSpGp->U;
            D2 = Def_size + Sx;
            Sz = pSpGp->V << 8;
            D3 = Def_size_s + Sz;
            *(LONG*)&pP->u0 = Sx | Sz | Clut;
            *(LONG*)&pP->u1 = D2 | Sz | Tpage;
            *(LONG*)&pP->u2 = D3 | Sx;
            *(LONG*)&pP->u3 = D2 | D3;
            // setaddr sets only the link and leaves the length byte
            setaddr(pPrev, pP);
            pPrev = (ULONG*)pP++;
            pSpGp++;
        } while (nSpr-- != 0);
        setaddr(pPrev, Old);                // the last packet takes over the entry's old link
        return pP;
    }
    return pP;
}

VOID Trans_work_init(VOID)
{
    INT i;                          // display buffer
    INT j;                          // packet number
    SPRT* p;                        // text sprite
    SPRT_8* p8;                     // 8x8 sprite
    SPRT_16* p16;                   // 16x16 sprite
    POLY_FT4* pF;                   // textured quad

    // colour 0x80 draws a texture at its own brightness
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 128; j++)
        {
            p = &Trans.Prim_sprt[i][j];
            SetSprt(p);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
        }
        for (j = 0; j < 128; j++)
        {
            p8 = &Trans.Prim_sprt_8[i][j];
            SetSprt8(p8);
            p8->r0 = 0x80;
            p8->g0 = 0x80;
            p8->b0 = 0x80;
        }
        for (j = 0; j < 128; j++)
        {
            p16 = &Trans.Sprt_16[i][j];
            SetSprt16(p16);
            p16->r0 = 0x80;
            p16->g0 = 0x80;
            p16->b0 = 0x80;
        }
        for (j = 0; j < 1024; j++)
        {
            pF = &Trans.Prim_poly_ft4[i][j];
            SetPolyFT4(pF);
            pF->r0 = 0x80;
            pF->g0 = 0x80;
            pF->b0 = 0x80;
        }
    }
    Trans.pSprt_keep = Trans.Prim_sprt[G.Cbuf_id];
    Trans.pSprt_8_keep = Trans.Prim_sprt_8[G.Cbuf_id];
    Trans.pSprt_16 = Trans.Sprt_16[G.Cbuf_id];
    Trans.pPoly_ft4_keep = Trans.Prim_poly_ft4[G.Cbuf_id];
    Trans.Id = G.Cbuf_id == 0;      // the other buffer, so that the next text pass runs
}

VOID Mdec_decode(ULONG* bs, ULONG* vlc, ULONG* img, INT w, INT h, INT mode)
{
    ULONG n;                        // pixels

    DecDCTReset(0);
    DecDCTvlc(bs, vlc);
    DecDCTin(vlc, mode);
    n = w * h;
    // DecDCTout counts 32-bit words: 3 bytes per pixel at 24 bits, 2 at 16 bits
    DecDCTout(img, mode ? n * 3 >> 2 : n >> 1);
    DecDCToutSync(0);
}

VOID Mdec_decode_load(RECT* rect, ULONG* bs, ULONG* vlc, ULONG* img, INT mode)
{
    RECT slice;                     // VRAM rectangle of one slice
    INT sw;                         // slice width
    ULONG x;                        // x offset of the slice
    ULONG end;                      // width of the picture in VRAM halfwords

    DecDCTReset(0);
    DecDCToutCallback(0);
    DecDCTvlc(bs, vlc);
    DecDCTin(vlc, mode);
    // a slice is 16 pixels wide; in VRAM halfwords that is 16 at 16 bits and 24 at 24 bits
    sw = mode ? 24 : 16;
    slice.x = rect->x;
    slice.y = rect->y;
    slice.w = sw;
    slice.h = rect->h;
    end = (ULONG)(rect->w * sw) >> 4;
    for (x = 0; x < end; x += sw)
    {
        DecDCTout(img, (ULONG)(sw * (rect->h + rect->h)) >> 2);
        DecDCToutSync(0);
        LoadImage(&slice, img);
        DrawSync(0);
        slice.x += sw;
    }
}

VOID Mdec_slice_load(RECT* rect, ULONG* img, INT mode)
{
    RECT slice;                     // VRAM rectangle of one slice
    INT sw;                         // slice width
    ULONG x;                        // x offset of the slice
    ULONG end;                      // width of the picture in VRAM halfwords
    INT size;                       // words of one slice
    INT h;                          // pixels in one slice, 16 wide
    ULONG* adr;                     // the slice's data

    sw = mode ? 24 : 16;
    slice.x = rect->x;
    slice.y = rect->y;
    slice.w = sw;
    slice.h = rect->h;
    end = (ULONG)(rect->w * sw) >> 4;
    h = rect->h * 16;
    size = mode ? h * 3 / 4 : rect->h * 8;
    adr = img;
    for (x = 0; x < end; x += sw)
    {
        LoadImage(&slice, adr);
        DrawSync(0);
        slice.x += sw;
        adr += size;
    }
}
