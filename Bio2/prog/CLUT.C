/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CLUT.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "CLUT.H"

VOID Clut_move(CLUT_MOVE* pm, SHORT x, SHORT y)
{
    DR_MOVE* p = &pm->Move[G.Cbuf_id];  // move packet of the current display buffer
    INT sx;                         // source x offset in pixels
    INT carry;                      // 1 when the source wraps into the next CLUT line

    SetDrawMove(p);

    sx = pm->Ofs * pm->W;
    carry = 0;

    if (sx >= 0x100)
    {
        sx -= 0x100;
        carry = 1;
    }

    p->sx = (pm->Clut & 0x3F) + sx;
    p->sy = ((pm->Clut & 0x7FC0) >> 6) + carry;
    p->w = pm->W;
    p->h = 1;
    p->x0 = x;
    p->y0 = y;

    AddPrim(G.Ot2[G.Cbuf_id], p);
}

VOID Clut_src_set(CLUT_SRC* s, UCHAR* data)
{
    s->unk00 = data[0];
    s->Num = data[1];
    data += 4;
    s->Adr = (ULONG*)data;
    s->Y = 0;
    s->unk04 = 0;
}

VOID Clut_load(CLUT_SRC* s, SHORT x, SHORT y)
{
    RECT rect;                      // VRAM destination

    rect.x = x;
    rect.y = y;
    rect.w = s->Num * 8;

    if (rect.w < 0x100)
    {
        rect.h = 1;
    }
    else
    {
        rect.h = 2;
    }

    LoadImage(&rect, s->Adr + (s->Y << 3) * s->Num);
    DrawSync(0);
}

VOID Tim_pixel_load(ULONG* tim, RECT* rect)
{
    tim++;

    if (*tim & 8)
    {
        tim++;
        tim += *tim / 4 + 3;
        tim += 3;
    }
    else
    {
        tim += 4;
    }

    LoadImage(rect, tim);
    DrawSync(0);
}
