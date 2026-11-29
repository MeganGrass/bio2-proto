/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\CUT.C
 */

#include "DEF\TYPES.H"
#include "CUT.H"
#include "MAIN.H"
#include "ROOM.H"

VOID Cut_check(VOID)
{
    VCUT* cp = G.Cccut_next + 1;    // switch region being tested

    while (cp->Fcut == G.Next_cut_no)
    {
        if ((cp->nFloor == 0xFF || cp->nFloor == G.Player.nFloor)
            && Hit_ck_point4(&G.Player.Pos_x, cp) != 0)
        {
            Cut_change(cp->Tcut);
            return;
        }

        cp++;
    }
}

INT Cut_change(ULONG cut)
{
    G.Next_cut_no = cut;
    G.Cccut_next = Ccut_serach(cut);
}

VCUT* Ccut_serach(ULONG cut)
{
    VCUT* cp = G.pRoom->pVcut;      // record being looked at

    while (cp->Fcut != cut)
    {
        cp++;
    }

    return cp;
}

INT Hit_ck_point4(LONG* pos, VCUT* cp)
{
    INT x;                          // point relative to the corner
    INT y;                          // point z relative to the corner
    INT ax;                         // first edge x
    INT ay;                         // first edge z
    INT bx;                         // second edge x
    INT by;                         // second edge z
    INT ox;                         // first corner x
    INT oy;                         // first corner z

    ox = cp->Xz[0][0];
    oy = cp->Xz[0][1];
    x = pos[0] - ox;
    y = pos[2] - oy;
    ax = cp->Xz[1][0] - ox;
    ay = cp->Xz[1][1] - oy;
    bx = cp->Xz[3][0] - ox;
    by = cp->Xz[3][1] - oy;

    if (ax * y > ay * x || bx * y < by * x)
    {
        return 0;
    }

    x -= cp->Xz[2][0] - ox;
    y -= cp->Xz[2][1] - oy;
    ax -= cp->Xz[2][0] - ox;
    ay -= cp->Xz[2][1] - oy;
    bx -= cp->Xz[2][0] - ox;
    by -= cp->Xz[2][1] - oy;

    if (ax * y < ay * x || bx * y > by * x)
    {
        return 0;
    }

    return 1;
}
