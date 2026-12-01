/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ROOT_CK.C
 */

#define ROOT_CK_C    // selects the parameter lists in ROOT_CK.H
#include "DEF\TYPES.H"
#include "MAIN.H"
#include "ROOM.H"
#include "EM_SUB.H"
#include "ROOT_CK.H"

// globals without an initialiser
UCHAR Em_cur_area_id;       // area of the current work
UCHAR Em_dst_area_id;       // area it is routed to

INT Root_ck(VECTOR* pDest, UCHAR Dest_area, UCHAR Mode)
{
    SHORT X;                        // destination x
    SHORT Z;                        // destination z
    VECTOR Unused;                  // unused

    // bits 0-6 are reloaded with 7 when 0 and counted down; bit 7, which turns the search off,
    // is not changed by this
    if ((G.pEm->Root_ck_cnt & 0x7F) == 0)
    {
        G.pEm->Root_ck_cnt |= 7;
    }
    G.pEm->Root_ck_cnt--;
    if ((G.pEm->Root_ck_cnt & 0x80) || G.pEm->Routine_0 == 4)
    {
        return 2;
    }
    Em_cur_area_id = Guide_check(G.pEm->Pos_x, G.pEm->Pos_z);
    {
        INT Tx = (SHORT)pDest->vx;  // pDest->vx as a signed halfword
        INT Tz = (SHORT)pDest->vz;  // pDest->vz as a signed halfword
        X = Tx;
        Z = Tz;
        Em_dst_area_id = Guide_check(Tx, Tz);
    }
    if (Mode != 0)
    {
        Em_dst_area_id = Dest_area;
        X = (ULONG)(BLOCK[Em_dst_area_id].X0 + BLOCK[Em_dst_area_id].X1) >> 1;
        Z = (ULONG)(BLOCK[Em_dst_area_id].Z0 + BLOCK[Em_dst_area_id].Z1) >> 1;
    }
    G.Root_area_no = Em_dst_area_id;
    if (Em_cur_area_id == Em_dst_area_id)
    {
        G.pEm->Dest_x = X;
        G.pEm->Dest_z = Z;
        G.Root_dest_x = X;
        G.Root_dest_z = Z;
        return 1;
    }
    if (G.pEm->Root_ck_cnt != 0)
    {
        return 2;
    }
    kara_rootck(Em_cur_area_id, Em_dst_area_id, X, Z);
    G.pEm->Dest_x = G.Root_dest_x;
    G.pEm->Dest_z = G.Root_dest_z;
    return 1;
}

INT Rnd_area(VOID)
{
    INT Num;                        // number of areas in the room

    Num = BLOCK[0].Num;
    if (Num == 0)
    {
        return 0xFF;
    }
    return (UCHAR)(Rnd() % Num);
}

INT Guide_check(SHORT X, SHORT Z)
{
    USHORT No;                      // area number being tested, counted down
    USHORT* pArea;                  // x0, z0, x1, z1 of one record

    No = BLOCK[0].Num;
    // &BLOCK[No].X0 (halfword 2 of a record of 6); one past the last area to start with
    pArea = (USHORT*)G.pRoom->pBlock + No * 6 + 2;
    do
    {
        USHORT Size;                // width, then depth, of the area
        pArea -= 6;
        No--;
        // one unsigned halfword comparison per axis tests low <= coordinate < high
        Size = pArea[2] - pArea[0];
        if ((USHORT)(X - pArea[0]) < Size)
        {
            Size = pArea[3] - pArea[1];
            if ((USHORT)(Z - pArea[1]) < Size)
            {
                return (UCHAR)No;
            }
        }
    } while (No != 0);
    return 0xFF;
}

INT Nari_pos_ck(USHORT From, USHORT To, SHORT* pX, SHORT* pZ)
{
    ROOT_AREA* pA;                  // area From
    ROOT_AREA* pB;                  // area To
    SHORT Min;                      // low end of the shared edge
    SHORT Max;                      // high end of the shared edge, first the test of the z edges

    pA = &BLOCK[From];
    pB = &BLOCK[To];
    // a shared edge along x: From's low z meets To's high z, or its high z To's low z.
    // bug: when the first test is true, Max is read below without having been set; if it
    // happens to be 0, the other z edge is taken
    if (pA->Z0 == pB->Z1 || (Max = pA->Z1 - pB->Z0) == 0)
    {
        *pZ = pA->Z0;
        if (Max == 0)
        {
            *pZ = pA->Z1;
        }
        // the overlap of the two x ranges, and its middle
        Min = pA->X0;
        if (pA->X0 < pB->X0)
        {
            Min = pB->X0;
        }
        Max = pA->X1;
        if (pB->X1 < pA->X1)
        {
            Max = pB->X1;
        }
        *pX = (Min + Max) >> 1;
        return 0;
    }
    // else an edge along z
    *pX = pA->X0;
    if (pA->X1 == pB->X0)
    {
        *pX = pB->X0;
    }
    Min = pA->Z0;
    if (pA->Z0 < pB->Z0)
    {
        Min = pB->Z0;
    }
    Max = pA->Z1;
    if (pB->Z1 < pA->Z1)
    {
        Max = pB->Z1;
    }
    *pZ = (Min + Max) >> 1;
    return 1;
}

INT Nari_pos_ck_em(USHORT From, USHORT To, SHORT* pX, SHORT* pZ)
{
    ROOT_AREA* pA;                  // area From
    ROOT_AREA* pB;                  // area To
    SHORT Min;                      // low end of the shared edge
    SHORT Max;                      // high end of the shared edge, first the test of the z edges

    pA = &BLOCK[From];
    pB = &BLOCK[To];
    // as in Nari_pos_ck, with the same read of an unset Max
    if (pA->Z0 == pB->Z1 || (Max = pA->Z1 - pB->Z0) == 0)
    {
        *pZ = pA->Z0;
        if (Max == 0)
        {
            *pZ = pA->Z1;
        }
        Min = pA->X0;
        if (pA->X0 < pB->X0)
        {
            Min = pB->X0;
        }
        Max = pA->X1;
        if (pB->X1 < pA->X1)
        {
            Max = pB->X1;
        }
        *pX = (Min + Max) >> 1;
        if (Min + G.pEm->pAt_size->W * 2 < G.pEm->Pos_x && G.pEm->Pos_x < Max - G.pEm->pAt_size->W * 2)
        {
            *pX = G.pEm->Pos_x;
        }
        return 0;
    }
    *pX = pA->X0;
    if (pA->X1 == pB->X0)
    {
        *pX = pB->X0;
    }
    Min = pA->Z0;
    if (pA->Z0 < pB->Z0)
    {
        Min = pB->Z0;
    }
    Max = pA->Z1;
    if (pB->Z1 < pA->Z1)
    {
        Max = pB->Z1;
    }
    *pZ = (Min + Max) >> 1;
    if (Min + G.pEm->pAt_size->W * 2 < G.pEm->Pos_z && G.pEm->Pos_z < Max - G.pEm->pAt_size->W * 2)
    {
        *pZ = G.pEm->Pos_z;
    }
    return 1;
}

VOID kara_rootck(UCHAR From, UCHAR To, SHORT X, SHORT Z)
{
    USHORT Tnari_st[16];            // per depth: neighbour areas still to try
    USHORT Tuuka_st[16];            // per depth: areas already on the path
    USHORT Ll_st[16];               // per depth: path length so far
    SHORT Poxz_st[32];              // per depth: waypoint x, z
    UCHAR Root[16];                 // per depth: area number
    SHORT D0;                       // waypoint between two areas, x
    SHORT D1;                       // waypoint between two areas, z
    USHORT* pTnari;                 // current depth's entry of Tnari_st
    USHORT* pTuuka;                 // current depth's entry of Tuuka_st
    USHORT* pLl;                    // current depth's entry of Ll_st
    SHORT* pPoxz;                   // current depth's entry of Poxz_st
    ROOT_AREA* pBlock;              // the room's area records
    USHORT Target_bit;              // bit of area To
    UCHAR Area;                     // area at the current depth
    UCHAR Deep;                     // search depth
    INT Min_len;                    // length of the best route found
    INT Len;                        // length of a complete route; in the last branch, the area being left

    if (From == To)
    {
        G.Root_dest_x = X;
        G.Root_dest_z = Z;
        G.Root_area_no = To;
        return;
    }

    Target_bit = 1 << To;
    pTnari = Tnari_st;
    pTuuka = Tuuka_st;
    pLl = Ll_st;
    pPoxz = Poxz_st;
    Area = From;
    Min_len = 0x7FFFFFFF;
    pBlock = BLOCK;
    *pTnari = pBlock[From + 1].Link;
    Deep = 0;
    pPoxz[0] = G.pEm->Pos_x;
    pPoxz[1] = G.pEm->Pos_z;
    *pTuuka = 1 << From;
    *pLl = 0;
    Root[0] = Area;

    // the stacks hold the path from From to the area at depth Deep. Each pass goes back one
    // area when this one has nothing left to try, or measures a route when To is next to it,
    // or steps into another neighbour that is not on the path yet. Lengths are in units of 8:
    // the differences are shifted down before squaring
    while (*Tnari_st != 0 || pTnari != Tnari_st)
    {
        if (*pTnari == 0)
        {
            // dead end or all tried: back one area
            pTuuka--;
            pTnari--;
            pLl--;
            pPoxz -= 2;
            Deep--;
            Area = Root[Deep];
        }
        else if (Target_bit & *pTnari)
        {
            // route complete: the path so far, then to the waypoint into To, then to (X, Z).
            // The waypoint goes in the next depth's slot, so Poxz_st[2] and [3] and Root[1]
            // are the first step of this route at any depth
            *pTnari &= ~Target_bit;
            Nari_pos_ck_em(Area, To, &D0, &D1);
            pPoxz[2] = D0;
            pPoxz[3] = D1;
            Len = *pLl + SquareRoot0(((pPoxz[0] - D0) >> 3) * ((pPoxz[0] - D0) >> 3) +
                                     ((pPoxz[1] - D1) >> 3) * ((pPoxz[1] - D1) >> 3)) +
                  SquareRoot0(((X - D0) >> 3) * ((X - D0) >> 3) +
                              ((Z - D1) >> 3) * ((Z - D1) >> 3));
            Root[Deep + 1] = To;
            if (Len < Min_len)
            {
                Min_len = Len;
                G.Root_area_no = Root[1];
                G.Root_dest_x = Poxz_st[2];
                G.Root_dest_z = Poxz_st[3];
            }
        }
        else
        {
            // step into the lowest numbered neighbour left. Its own list leaves out the
            // areas already on the path
            Len = Area;     // the area being left
            for (Area = 0; !((*pTnari >> Area) & 1); Area++)
            {
            }
            pLl++;
            pPoxz += 2;
            *pTnari &= ~(1 << Area);
            Nari_pos_ck(Len, Area, &D0, &D1);
            *pLl = pLl[-1] + SquareRoot0(((pPoxz[-2] - D0) >> 3) * ((pPoxz[-2] - D0) >> 3) +
                                         ((pPoxz[-1] - D1) >> 3) * ((pPoxz[-1] - D1) >> 3));
            Deep++;
            pTuuka++;
            pTnari++;
            pPoxz[0] = D0;
            pPoxz[1] = D1;
            Root[Deep] = Area;
            *pTuuka = pTuuka[-1] | (1 << Area);
            *pTnari = pBlock[Area + 1].Link & ~*pTuuka;
        }
    }
}
