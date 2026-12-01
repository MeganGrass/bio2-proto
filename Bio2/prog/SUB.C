/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SUB.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "SUB.H"

VOID Vram_clr(USHORT x, USHORT y, USHORT w, USHORT h)
{
    RECT Rect;                      // rectangle cleared

    Rect.x = x;
    Rect.y = y;
    Rect.w = w;
    Rect.h = h;
    ClearImage(&Rect, 0, 0, 0);
}

VOID Memcpy(VOID* p, VOID* q, LONG r)
{
    ULONG end_adr;                  // end of the destination

    end_adr = (ULONG)((INT)p + r);
    do
    {
        *(UCHAR*)p = *(UCHAR*)q;
        p = (VOID*)((INT)p + 1);
        q = (VOID*)((INT)q + 1);
    } while ((ULONG)p < end_adr);
}

VOID Memclr(VOID* p, LONG r)
{
    do
    {
        *(ULONG*)p = 0;
        r--;
        p = (VOID*)((INT)p + 4);
    } while (r > 0);
}

VOID Mapping_tim(ULONG* addr)
{
    TIM_IMAGE tim;                  // TIM header
    TIM_IMAGE* t;                   // the same

    OpenTIM(addr);
    t = ReadTIM(&tim);
    // the TIM's own VRAM position is replaced: texture pages are 64 pixels (16-bit) apart,
    // pages 0-15 along y = 0 and 16-31 along y = 256
    t->prect->x = (G.Ctpage << 6) - ((G.Ctpage >= 16) ? 0x400 : 0);
    t->prect->y = (G.Ctpage >= 16) << 8;
    LoadImage(t->prect, t->paddr);
    // move on past every page the image covers (width rounded up to whole pages)
    G.Ctpage += (t->prect->w + 0x3F) / 64;
    DrawSync(0);
    if (t->caddr)
    {
        // CLUT rows start at VRAM line 480; the CLUT keeps its own x
        t->crect->y = G.Cclut + 0x1E0;
        LoadImage(t->crect, t->caddr);
        G.Cclut += t->crect->h;
        DrawSync(0);
    }
}

VOID Flg_on(ULONG* flg, ULONG no)
{
    flg[no >> 5] |= 0x80000000 >> (no & 0x1F);
}

VOID Flg_off(ULONG* flg, ULONG no)
{
    flg[no >> 5] &= ~(0x80000000 >> (no & 0x1F));
}

ULONG Flg_ck(ULONG* flg, ULONG no)
{
    return flg[no >> 5] & (0x80000000 >> (no & 0x1F));
}

VOID Rot_vector(SHORT dir, SVECTOR* p, SVECTOR* q)
{
    SVECTOR Svec;                   // rotation about y
    VECTOR Vec;                     // rotated vector
    MATRIX Mat;                     // rotation matrix

    Svec.vz = 0;
    Svec.vx = 0;
    Svec.vy = dir;
    RotMatrix(&Svec, &Mat);
    ApplyMatrix(&Mat, p, &Vec);
    q->vx = Vec.vx;
    q->vy = Vec.vy;
    q->vz = Vec.vz;
}

VOID SetSpadStack(VOID)
{
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(SPAD_STACK_TOP) : "$8", "memory");
#endif
}

VOID ResetSpadStack(VOID)
{
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("addiu $29, $29, 4\n\tlw $29, 0($29)");
#endif
}

VOID SetSpadStack2(VOID)
{
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("move $8, %0\n\tsw $29, 0($8)" : : "r"(&G.Sp_bak) : "$8", "memory");
    __asm__ volatile ("move $8, %0\n\tlw $29, 0($8)" : : "r"(SPAD_STACK_TOP) : "$8");
#endif
}

VOID ResetSpadStack2(VOID)
{
#if defined(__mips__) || defined(__psx__) || defined(__R3000__)
    __asm__ volatile ("move $8, %0\n\tlw $29, 0($8)" : : "r"(&G.Sp_bak) : "$8");
#endif
}
