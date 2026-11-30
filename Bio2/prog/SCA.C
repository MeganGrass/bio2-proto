/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCA.C
 */

#define SCA_C
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <ABS.H>
#include "MAIN.H"
#include "OM.H"
#include "ROOM.H"
#include "EM_SUB2.H"
#include "SCA.H"
#include "DEF\SCENARIO.H"

// globals without an initialiser
SCA_RTN_FN Sca_shape_rtn_tbl[10];   // by SCA_DATA.Shape; Sca_init fills 1-9
OBJ_MODEL_WORK* ScaOm_ptr;          // room object being pushed out of a box entry
VECTOR Sca_ck_vec;                  // position copied by Sca_ck_hit

static SCA_DATA* pTmp_sca;      // the koban handlers write a circle through it; bug: never set

VOID Sca_nop0(VOID)
{
}

VOID Sca_nop1(VOID)
{
}

VOID Sca_init(VOID)
{
    ULONG* p;                       // header word being read and turned into a pointer
    SCA_DATA* pTop;                 // first collision entry, right after the header
    ULONG Num;                      // entries before the current area, then up to its end
    ULONG Next;                     // entry count of the next area
    ULONG i;                        // area number

    p = (ULONG*)G.pRoom->pSca;
    pTop = (SCA_DATA*)((UCHAR*)p + 0x18);
    p++;
    Num = *p;
    *p = (ULONG)pTop;
    p++;
    for (i = 0; i < 4; i++)
    {
        Next = *p;
        *p = (ULONG)(pTop + Num);
        p++;
        Num += Next;
    }

    Sca_shape_rtn_tbl[1] = Sca_hit_box;
    Sca_shape_rtn_tbl[2] = Sca_hit_hishi;
    Sca_shape_rtn_tbl[3] = Sca_hit_circle;
    Sca_shape_rtn_tbl[4] = Sca_hit_naname_a;
    Sca_shape_rtn_tbl[5] = Sca_hit_naname_b;
    Sca_shape_rtn_tbl[6] = Sca_hit_naname_c;
    Sca_shape_rtn_tbl[7] = Sca_hit_naname_d;
    Sca_shape_rtn_tbl[8] = Sca_hit_koban_x;
    Sca_shape_rtn_tbl[9] = Sca_hit_koban_z;
}

INT Sca_get_id(SVECTOR* pPos, SCA_DATA* pSca, USHORT R)
{
    if (pPos->vx - (pSca->X - R) > (ULONG)(pSca->W + R * 2) ||
        pPos->vz - (pSca->Z - R) > (ULONG)(pSca->D + R * 2))
    {
        return pSca->Shape;
    }
    return -1;
}

INT Sca_get_type(SVECTOR* pPos, SCA_DATA* pSca, USHORT R)
{
    if ((ULONG)(Sca_ck_vec.vx - (pSca->X - R)) < pSca->W + R * 2 &&
        (ULONG)(Sca_ck_vec.vz - (pSca->Z - R)) < pSca->D + R * 2)
    {
        return (SHORT)(pSca->Type & 0xFF00);
    }
    return -1;
}

ULONG Sca_get_area(VECTOR* pPos, SVECTOR* pOfs, LONG Cx, LONG Cz)
{
    return ((((pOfs->vz + pPos->vz) - Cz) & 0x80000000) | ((((pOfs->vx + pPos->vx) - Cx) & 0x80000000) >> 1)) >> 30;
}

UCHAR Sca_ck_hit(VECTOR* pPos, USHORT R, UCHAR Attr)
{
    SVECTOR Ofs = {0, 0, 0, 0};     // the work's hit offset
    SCA_DATA** ppSca;               // pArea[Area] and the word after it, the area's first and end entry
    SCA_DATA* pSca;                 // entry being tested
    SCA_DATA** ppEnd;               // address of the area's end pointer
    AT_POS* pAt_pos;                // the work's turned hit offset
    SHORT Area;                     // quadrant of the work in the room
    SHORT Ang;                      // angle of the entry's centre seen from the work, relative to its direction, folded to a quarter
    USHORT A;                       // pAt_size->D radius, or the larger one
    USHORT B;                       // pAt_size->W radius, or the smaller one
    UCHAR Hit;                      // return value: 1 once an entry pushed the work

    G.pEm->Be_flg &= ~0x30;
    Hit = 0;
    if (G.pEm->Be_flg & 8)
    {
        return 0;
    }
    pAt_pos = G.pEm->pAt_pos;
    Ofs.vx = pAt_pos->x;
    Ofs.vz = pAt_pos->z;
    Ofs.vy = pAt_pos->y;
    Area = Sca_get_area(pPos, &Ofs, G.pRoom->pSca->Cx, G.pRoom->pSca->Cz);
    {
        INT Off = Area * 4;         // byte offset of pArea[Area] in the header
        Off += 4;
        ppSca = (SCA_DATA**)(Off + (INT)G.pRoom->pSca);
    }
    Sca_ck_vec = *pPos;
    G.pEm->Sca_info &= 0xF0;
    G.pEm->pSca_hit_data = 0;
    G.pEm->pSca_hit_data->Type = 0;     // bug: writes through the pointer that was just cleared

    ppEnd = ppSca + 1;
    for (pSca = ppSca[0]; pSca < *ppEnd; pSca++)
    {
        if (G.pEm->nFloor != (SHORT)pSca->Type >> 12)
        {
            continue;
        }
        if ((Attr & (*(SHORT*)&pSca->Shape >> 8)) == 0)
        {
            if (pSca->Type & 0x80)
            {
                if ((ULONG)(pAt_pos->x + pPos->vx - (pSca->X - R)) < pSca->W + R * 2 &&
                    (ULONG)(pAt_pos->z + pPos->vz - (pSca->Z - R)) < pSca->D + R * 2)
                {
                    G.pEm->Be_flg |= 0x20;
                }
            }
        }
        else
        {
            if (G.pEm->pAt_size->W != G.pEm->pAt_size->D)
            {
                // the two radii of the work are blended by its angle to the entry's centre
                Ang = ratan2(pSca->Z + (pSca->D >> 1) - (pAt_pos->z + pPos->vz),
                             pSca->X + (pSca->W >> 1) - (pAt_pos->x + pPos->vx)) - G.pEm->Cdir_y;
                Ang &= 0xFFF;
                if ((Ang & 0xC00) == 0xC00)
                {
                    Ang = 0x1000 - Ang;
                }
                else if (Ang & 0x800)
                {
                    Ang -= 0x800;
                }
                else if (Ang & 0x400)
                {
                    Ang = 0x800 - Ang;
                }
                A = G.pEm->pAt_size->D;
                B = G.pEm->pAt_size->W;
                R = B + (((A - B) * rsin(Ang)) >> 12);
                if (A < B)
                {
                    A = G.pEm->pAt_size->W;
                    B = G.pEm->pAt_size->D;
                    R = B + (((A - B) * rcos(Ang)) >> 12);
                }
            }
            if ((ULONG)(pAt_pos->x + pPos->vx - (pSca->X - R)) < pSca->W + R * 2 &&
                (ULONG)(pAt_pos->z + pPos->vz - (pSca->Z - R)) < pSca->D + R * 2)
            {
                Sca_shape_rtn_tbl[pSca->Shape](pSca, (VECTOR*)&G.pEm->Pos_x, (SVECTOR*)&G.pEm->Old_x, R);
                G.pEm->Sca_info = (Sca_get_side_dir(pPos, &Ofs, pSca) >> 4) + 8 + (pSca->Type & 3);
                G.pEm->pSca_hit_data = pSca;
                Hit |= 1;
                G.pEm->Be_flg |= 0x10;
            }
        }
    }
    return Hit;
}

INT Sca_ck_hit_om(OBJ_MODEL_WORK* pOm, UCHAR Attr)
{
    SVECTOR Ofs = {0, 0, 0, 0};     // the object's hit offset
    SCA_DATA** ppSca;               // the area's first entry pointer
    SCA_DATA** ppEnd;               // address of the area's end pointer
    SCA_DATA* pSca;                 // entry being tested
    AT_SIZE* pAt;                   // the object's hit size
    SHORT Area;                     // quadrant of the object in the room
    USHORT R;                       // radius used for this entry
    ULONG Zone_x;                   // side bits of the object against the entry's two x edges
    ULONG Zone_z;                   // side bits against its two z edges
    UCHAR Hit;                      // return value: 1 once an entry held the object

    pAt = pOm->pAt_size;
    Ofs.vx = pAt->Ofs_x;
    Ofs.vz = pAt->Ofs_z;
    Ofs.vy = pAt->Ofs_y;
    Hit = 0;
    Area = Sca_get_area(OM_POS(pOm), &Ofs, G.pRoom->pSca->Cx, G.pRoom->pSca->Cz);
    {
        INT Off = Area * 4;         // byte offset of pArea[Area] in the header
        Off += 4;
        ppSca = (SCA_DATA**)(Off + (INT)G.pRoom->pSca);
    }
    ppEnd = ppSca + 1;
    for (pSca = ppSca[0]; pSca < *ppEnd; pSca++)
    {
        if (pOm->nFloor != (SHORT)pSca->Type >> 12)
        {
            continue;
        }
        if (Attr & (*(SHORT*)&pSca->Shape >> 8))
        {
            if ((pOm->Be_flg & OM_NO_HIT_TEST) == 0)
            {
                AT_SIZE* pSize = pOm->pAt_size;  // the object's hit size, for its radii

                R = pSize->W;
                if (pSize->W != pSize->D)
                {
                    Zone_x = (pAt->Ofs_x + pOm->M.t[0] - (pSca->X + pSca->W)) & 0x80000000;
                    Zone_x |= ((pAt->Ofs_x + pOm->M.t[0] - pSca->X) & 0x80000000) >> 1;
                    Zone_z = (pAt->Ofs_z + pOm->M.t[2] - (pSca->Z + pSca->D)) & 0x80000000;
                    Zone_z |= ((pAt->Ofs_z + pOm->M.t[2] - pSca->Z) & 0x80000000) >> 1;
                    if (Zone_x >> 30 == 2)
                    {
                        switch (Zone_z >> 30)
                        {
                        case 2:
                            break;
                        case 0:
                        case 3:
                            R = pSize->D;
                            break;
                        }
                    }
                }
                if ((ULONG)(pAt->Ofs_x + pOm->M.t[0] - (pSca->X - R)) < pSca->W + R * 2 &&
                    (ULONG)(pAt->Ofs_z + pOm->M.t[2] - (pSca->Z - R)) < pSca->D + R * 2)
                {
                    Sca_hit_box_om(pSca, pOm, R);
                    Hit |= 1;
                }
            }
        }
    }
    return Hit;
}

INT Sca_get_floor_type(VECTOR* pPos, SHORT R, UCHAR Floor)
{
    SVECTOR Ofs = {0, 0, 0, 0};     // zero offset for Sca_get_area
    SCA_DATA** ppSca;               // the area's first and end entry pointers
    SCA_DATA* pSca;                 // entry being tested
    SHORT Area;                     // quadrant of the position

    Area = Sca_get_area(pPos, &Ofs, G.pRoom->pSca->Cx, G.pRoom->pSca->Cz);
    {
        INT Off = Area * 4;         // byte offset of pArea[Area] in the header
        Off += 4;
        ppSca = (SCA_DATA**)(Off + (INT)G.pRoom->pSca);
    }
    for (pSca = ppSca[0]; pSca < ppSca[1]; pSca++)
    {
        if (Floor == (SHORT)pSca->Type >> 12)
        {
            if ((ULONG)(pPos->vx - (pSca->X - R)) < pSca->W + R * 2 &&
                (ULONG)(pPos->vz - (pSca->Z - R)) < pSca->D + R * 2)
            {
                return pSca->Type;
            }
        }
    }
    return 0;
}

INT Sca_ck_type(VECTOR* pPos, SHORT R, UCHAR Floor, USHORT Id)
{
    SVECTOR Ofs = {0, 0, 0, 0};     // zero offset for Sca_get_area
    SCA_DATA** ppSca;               // the area's first entry pointer
    SCA_DATA* pSca;                 // entry being tested
    SCA_DATA** ppEnd;               // address of the area's end pointer
    SHORT Area;                     // quadrant of the position

    Area = Sca_get_area(pPos, &Ofs, G.pRoom->pSca->Cx, G.pRoom->pSca->Cz);
    {
        INT Off = Area * 4;         // byte offset of pArea[Area] in the header
        Off += 4;
        ppSca = (SCA_DATA**)(Off + (INT)G.pRoom->pSca);
    }
    ppEnd = ppSca + 1;
    for (pSca = ppSca[0]; pSca < *ppEnd; pSca++)
    {
        if (Floor == (SHORT)pSca->Type >> 12 && (pSca->Type & 0xFF) == Id)
        {
            if ((ULONG)(pPos->vx - (pSca->X - R)) < pSca->W + R * 2 &&
                (ULONG)(pPos->vz - (pSca->Z - R)) < pSca->D + R * 2)
            {
                G.pEm->Sca_info = (Sca_get_side_dir(pPos, &Ofs, pSca) >> 4) + 8 + (pSca->Type & 3);
                G.pEm->pSca_hit_data = pSca;
                return 1;
            }
        }
    }
    return 0;
}

INT Sca_get_floor_shape(VECTOR* pPos, SHORT R, UCHAR Floor)
{
    SVECTOR Ofs = {0, 0, 0, 0};     // zero offset for Sca_get_area
    SCA_DATA** ppSca;               // the area's first and end entry pointers
    SCA_DATA* pSca;                 // entry being tested
    SHORT Area;                     // quadrant of the position

    Area = Sca_get_area(pPos, &Ofs, G.pRoom->pSca->Cx, G.pRoom->pSca->Cz);
    {
        INT Off = Area * 4;         // byte offset of pArea[Area] in the header
        Off += 4;
        ppSca = (SCA_DATA**)(Off + (INT)G.pRoom->pSca);
    }
    for (pSca = ppSca[0]; pSca < ppSca[1]; pSca++)
    {
        if (Floor == (SHORT)pSca->Type >> 12)
        {
            if ((ULONG)(pPos->vx - (pSca->X - R)) < pSca->W + R * 2 &&
                (ULONG)(pPos->vz - (pSca->Z - R)) < pSca->D + R * 2)
            {
                return *(USHORT*)&pSca->Shape;
            }
        }
    }
    return 0;
}

INT Sca_ck_floor(UCHAR Floor)
{
    SCA_HEAD* pHead;                // the room's collision header
    SCA_DATA** ppSca;               // area i's first and end entry pointers
    SCA_DATA* pSca;                 // entry being tested
    UCHAR i;                        // area number, counted down

    pHead = G.pRoom->pSca;
    i = 3;
    do
    {
        {
            INT Ofs = i * 4;        // byte offset of pArea[i] in the header
            Ofs += 4;
            ppSca = (SCA_DATA**)(Ofs + (INT)pHead);
        }
        for (pSca = ppSca[0]; pSca < ppSca[1]; pSca++)
        {
            if (Floor == (SHORT)pSca->Type >> 12)
            {
                return 1;
            }
        }
    } while (i-- != 0);
    return 0;
}

ULONG Sca_hit_box(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    LONG X;                         // push along x to the nearer side
    LONG Xn;                        // push along x to the low side
    LONG Z;                         // push along z to the nearer side
    LONG Zn;                        // push along z to the low side

    X = pSca->W + pSca->X + R - (EM_OFS->x + pPos->vx) + 0x12;
    Xn = pSca->X - R - (EM_OFS->x + pPos->vx) - 0x12;
    if (-Xn < X)
    {
        X = Xn;
    }
    Z = pSca->D + pSca->Z + R - (EM_OFS->z + pPos->vz) + 0x12;
    Zn = pSca->Z - R - (EM_OFS->z + pPos->vz) - 0x12;
    if (-Zn < Z)
    {
        Z = Zn;
    }

    switch ((INT)((((X ^ (pPos->vx - pOld->vx)) & 0x80000000) >> 31) |
                  (((Z ^ (pPos->vz - pOld->vz)) & 0x80000000) >> 30)))
    {
    case 1:
        if ((USHORT)(ABS(X) + 400) <= 800)
        {
            pPos->vx += X;
            return 1;
        }
        goto smaller;
    case 2:
        if ((USHORT)(ABS(Z) + 400) <= 800)
        {
            pPos->vz += Z;
            return 1;
        }
    case 3:
    smaller:
        if (ABS(X) < ABS(Z))
        {
            pPos->vx += X;
        }
        else
        {
            pPos->vz += Z;
        }
        return 1;
    default:
        if (pPos->vx == pOld->vx && pPos->vz == pOld->vz)
        {
            if (ABS(X) < ABS(Z))
            {
                pPos->vx += X;
            }
            else
            {
                pPos->vz += Z;
            }
            return 1;
        }
        pPos->vx = pOld->vx;
        pPos->vz = pOld->vz;
        return 0;
    }
}

ULONG Sca_hit_naname_a(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    LONG Diag_z;                    // z of the slanted edge at the position's x; then the distance past it
    LONG X0;                        // first end of the wall, x, in units of 18
    LONG X1;                        // second end, x
    LONG Y0;                        // first end, z
    LONG Y1;                        // second end, z
    LONG Tmp;                       // side of the wall the old position was on (sign of a cross product)
    LONG Px;                        // push along x
    LONG Pz;                        // push along z
    LONG Tx;                        // x extent of the right triangle used for the push

    Diag_z = (-R - pSca->D) * (EM_OFS->x + pPos->vx - (pSca->X - R));
    Diag_z /= pSca->W + R;

    if (Diag_z < EM_OFS->z + pPos->vz - (pSca->D + pSca->Z))
    {
        X0 = (SHORT)(pSca->X / 18);
        Y0 = (pSca->D + pSca->Z) / 18;
        X1 = (pSca->W + pSca->X) / 18;
        Y1 = (SHORT)(pSca->Z / 18);

        Tmp = (Y1 - Y0) * ((pOld->vx + EM_OFS->x) / 18) - (X1 - X0) * ((pOld->vz + EM_OFS->z) / 18) - X0 * Y1 + X1 * Y0;

        if (Tmp < 0)
        {
            if ((ULONG)(EM_OFS->x + pPos->vx - pSca->X) < pSca->W + R &&
                (ULONG)(EM_OFS->z + pPos->vz - pSca->Z) < pSca->D + R)
            {
                LONG X;             // box push along x
                LONG Z;             // box push along z

                X = pSca->W + pSca->X + R - (EM_OFS->x + pPos->vx) + 0x12;
                Z = pSca->D + pSca->Z + R - (EM_OFS->z + pPos->vz) + 0x12;

                switch ((INT)((((X ^ (pPos->vx - pOld->vx)) & 0x80000000) >> 31) |
                              (((Z ^ (pPos->vz - pOld->vz)) & 0x80000000) >> 30)))
                {
                case 1:
                    if ((USHORT)(ABS(X) + 400) <= 800)
                    {
                        pPos->vx += X;
                        return 1;
                    }
                    goto smaller;
                case 2:
                    if ((USHORT)(ABS(Z) + 400) <= 800)
                    {
                        pPos->vz += Z;
                        return 1;
                    }
                case 3:
                smaller:
                    if (ABS(X) < ABS(Z))
                    {
                        pPos->vx += X;
                    }
                    else
                    {
                        pPos->vz += Z;
                    }
                    return 1;
                default:
                    pPos->vx = pOld->vx;
                    pPos->vz = pOld->vz;
                    return 0;
                }
            }
        }
        else
        {
            Diag_z = EM_OFS->z + pPos->vz - (pSca->D + pSca->Z) - Diag_z;
            Tx = (pSca->W + R) * Diag_z / (pSca->D + R);

            Px = (Tx * Diag_z * Diag_z) / (Tx * Tx + Diag_z * Diag_z);
            Pz = (Tx * Tx * Diag_z) / (Tx * Tx + Diag_z * Diag_z);

            pPos->vx -= Px;
            pPos->vz -= Pz;
            return 1;
        }
    }
    return 0;
}

ULONG Sca_hit_naname_d(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    LONG Diag_z;                    // z of the slanted edge at the position's x; then the distance past it
    LONG X0;                        // first end of the wall, x, in units of 18
    LONG X1;                        // second end, x
    LONG Y0;                        // first end, z
    LONG Y1;                        // second end, z
    LONG Tmp;                       // side of the wall the old position was on (sign of a cross product)
    LONG Px;                        // push along x
    LONG Pz;                        // push along z
    LONG Tx;                        // x extent of the right triangle used for the push
    SHORT Wx;                       // high x of the entry
    SHORT Dz;                       // high z of the entry

    Wx = pSca->W + pSca->X;
    Dz = pSca->D + pSca->Z;
    Diag_z = (pSca->Z - (Dz + R)) * (EM_OFS->x + pPos->vx - pSca->X);
    Diag_z /= Wx + R - pSca->X;

    if (EM_OFS->z + pPos->vz - (Dz + R) < Diag_z)
    {
        X0 = (SHORT)(pSca->X / 18);
        Y0 = (SHORT)(Dz / 18);
        X1 = (SHORT)(Wx / 18);
        Y1 = (SHORT)(pSca->Z / 18);

        Tmp = (Y1 - Y0) * ((pOld->vx + EM_OFS->x) / 18) - (X1 - X0) * ((pOld->vz + EM_OFS->z) / 18) - X0 * Y1 + X1 * Y0;

        if (Tmp > 0)
        {
            if ((ULONG)(EM_OFS->x + pPos->vx - (pSca->X - R)) < pSca->W + R &&
                (ULONG)(EM_OFS->z + pPos->vz - (pSca->Z - R)) < pSca->D + R)
            {
                LONG X;             // box push along x
                LONG Z;             // box push along z

                X = pSca->X - R - (EM_OFS->x + pPos->vx) - 0x12;
                Z = pSca->Z - R - (EM_OFS->z + pPos->vz) - 0x12;

                switch ((INT)((((X ^ (pPos->vx - pOld->vx)) & 0x80000000) >> 31) |
                              (((Z ^ (pPos->vz - pOld->vz)) & 0x80000000) >> 30)))
                {
                case 1:
                    if ((USHORT)(ABS(X) + 400) <= 800)
                    {
                        pPos->vx += X;
                        return 1;
                    }
                    goto smaller;
                case 2:
                    if ((USHORT)(ABS(Z) + 400) <= 800)
                    {
                        pPos->vz += Z;
                        return 1;
                    }
                case 3:
                smaller:
                    if (ABS(X) < ABS(Z))
                    {
                        pPos->vx += X;
                    }
                    else
                    {
                        pPos->vz += Z;
                    }
                    return 1;
                default:
                    pPos->vx = pOld->vx;
                    pPos->vz = pOld->vz;
                    return 0;
                }
            }
        }
        else
        {
            Diag_z = EM_OFS->z + pPos->vz - (Dz + R) - Diag_z;
            Tx = (Wx + R - pSca->X) * Diag_z / (Dz + R - pSca->Z);

            Px = (Tx * Diag_z * Diag_z) / (Tx * Tx + Diag_z * Diag_z);
            Pz = (Tx * Tx * Diag_z) / (Tx * Tx + Diag_z * Diag_z);

            pPos->vx -= Px;
            pPos->vz -= Pz;
            return 1;
        }
    }
    return 0;
}

ULONG Sca_hit_naname_b(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    LONG Diag_z;                    // z of the slanted edge at the position's x; then the distance past it
    LONG X0;                        // first end of the wall, x, in units of 18
    LONG X1;                        // second end, x
    LONG Y0;                        // first end, z
    LONG Y1;                        // second end, z
    LONG Tmp;                       // side of the wall the old position was on (sign of a cross product)
    LONG Px;                        // push along x
    LONG Pz;                        // push along z
    LONG Tx;                        // x extent of the right triangle used for the push
    SHORT Wx;                       // high x of the entry
    SHORT Dz;                       // high z of the entry

    Wx = pSca->W + pSca->X;
    Dz = pSca->D + pSca->Z;
    Diag_z = (Dz - (pSca->Z - R)) * (EM_OFS->x + pPos->vx - pSca->X);
    Diag_z /= Wx + R - pSca->X;

    if (Diag_z < EM_OFS->z + pPos->vz - (pSca->Z - R))
    {
        X0 = (SHORT)(pSca->X / 18);
        Y0 = (SHORT)(pSca->Z / 18);
        X1 = (SHORT)(Wx / 18);
        Y1 = (SHORT)(Dz / 18);

        Tmp = (Y1 - Y0) * ((pOld->vx + EM_OFS->x) / 18) - (X1 - X0) * ((pOld->vz + EM_OFS->z) / 18) - X0 * Y1 + X1 * Y0;

        if (Tmp < 0)
        {
            if ((ULONG)(EM_OFS->x + pPos->vx - (pSca->X - R)) < pSca->W + R &&
                (ULONG)(EM_OFS->z + pPos->vz - pSca->Z) < pSca->D + R)
            {
                LONG X;             // box push along x
                LONG Z;             // box push along z

                X = pSca->X - R - (EM_OFS->x + pPos->vx) - 0x12;
                Z = Dz + R - (EM_OFS->z + pPos->vz) + 0x12;

                switch ((INT)((((X ^ (pPos->vx - pOld->vx)) & 0x80000000) >> 31) |
                              (((Z ^ (pPos->vz - pOld->vz)) & 0x80000000) >> 30)))
                {
                case 1:
                    if ((USHORT)(ABS(X) + 400) <= 800)
                    {
                        pPos->vx += X;
                        return 1;
                    }
                    goto smaller;
                case 2:
                    if ((USHORT)(ABS(Z) + 400) <= 800)
                    {
                        pPos->vz += Z;
                        return 1;
                    }
                case 3:
                smaller:
                    if (ABS(X) < ABS(Z))
                    {
                        pPos->vx += X;
                    }
                    else
                    {
                        pPos->vz += Z;
                    }
                    return 1;
                default:
                    pPos->vx = pOld->vx;
                    pPos->vz = pOld->vz;
                    return 0;
                }
            }
        }
        else
        {
            Diag_z = EM_OFS->z + pPos->vz - (pSca->Z - R) - Diag_z;
            Tx = (Wx + R - pSca->X) * Diag_z / (Dz - (pSca->Z - R));

            Px = (Tx * Diag_z * Diag_z) / (Tx * Tx + Diag_z * Diag_z);
            Pz = (Tx * Tx * Diag_z) / (Tx * Tx + Diag_z * Diag_z);

            pPos->vx += Px;
            pPos->vz -= Pz;
            return 1;
        }
    }
    return 0;
}

ULONG Sca_hit_naname_c(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    LONG Diag_z;                    // z of the slanted edge at the position's x; then the distance past it
    LONG X0;                        // first end of the wall, x, in units of 18
    LONG X1;                        // second end, x
    LONG Y0;                        // first end, z
    LONG Y1;                        // second end, z
    LONG Tmp;                       // side of the wall the old position was on (sign of a cross product)
    LONG Px;                        // push along x
    LONG Pz;                        // push along z
    LONG Tx;                        // x extent of the right triangle used for the push
    SHORT Wx;                       // high x of the entry
    SHORT Dz;                       // high z of the entry

    Wx = pSca->W + pSca->X;
    Dz = pSca->D + pSca->Z;
    Diag_z = (Dz + R - pSca->Z) * (EM_OFS->x + pPos->vx - (pSca->X - R));
    Diag_z /= Wx - (pSca->X - R);

    if (EM_OFS->z + pPos->vz - pSca->Z < Diag_z)
    {
        X0 = (SHORT)(pSca->X / 18);
        Y0 = (SHORT)(pSca->Z / 18);
        X1 = (SHORT)(Wx / 18);
        Y1 = (SHORT)(Dz / 18);

        Tmp = (Y1 - Y0) * ((pOld->vx + EM_OFS->x) / 18) - (X1 - X0) * ((pOld->vz + EM_OFS->z) / 18) - X0 * Y1 + X1 * Y0;

        if (Tmp > 0)
        {
            if ((ULONG)(EM_OFS->x + pPos->vx - pSca->X) < pSca->W + R &&
                (ULONG)(EM_OFS->z + pPos->vz - (pSca->Z - R)) < pSca->D + R)
            {
                LONG X;             // box push along x
                LONG Z;             // box push along z

                Z = pSca->Z - R - (EM_OFS->z + pPos->vz) - 0x12;
                X = Wx + R - (EM_OFS->x + pPos->vx) + 0x12;

                switch ((INT)((((X ^ (pPos->vx - pOld->vx)) & 0x80000000) >> 31) |
                              (((Z ^ (pPos->vz - pOld->vz)) & 0x80000000) >> 30)))
                {
                case 1:
                    if ((USHORT)(ABS(X) + 400) <= 800)
                    {
                        pPos->vx += X;
                        return 1;
                    }
                    goto smaller;
                case 2:
                    if ((USHORT)(ABS(Z) + 400) <= 800)
                    {
                        pPos->vz += Z;
                        return 1;
                    }
                case 3:
                smaller:
                    if (ABS(X) < ABS(Z))
                    {
                        pPos->vx += X;
                    }
                    else
                    {
                        pPos->vz += Z;
                    }
                    return 1;
                default:
                    pPos->vx = pOld->vx;
                    pPos->vz = pOld->vz;
                    return 0;
                }
            }
        }
        else
        {
            Diag_z = EM_OFS->z + pPos->vz - pSca->Z - Diag_z;
            Tx = (Wx - (pSca->X - R)) * Diag_z / (Dz + R - pSca->Z);

            Px = (Tx * Diag_z * Diag_z) / (Tx * Tx + Diag_z * Diag_z);
            Pz = (Tx * Tx * Diag_z) / (Tx * Tx + Diag_z * Diag_z);

            pPos->vx += Px;
            pPos->vz -= Pz;
            return 1;
        }
    }
    return 0;
}

ULONG Sca_hit_hishi(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    SVECTOR Ofs = {0, 0, 0};        // the current work's hit offset
    AT_POS* pAt;                    // that offset in the work
    SHORT Wx;                       // high x of the entry
    SHORT Dz;                       // high z of the entry
    SHORT Cx;                       // centre x
    SHORT Cz;                       // centre z
    SHORT Area;                     // quadrant of the position about the centre
    LONG ZZ;                        // z of the quadrant's edge at the position's x; then the distance past it
    LONG XX;                        // x extent of the right triangle used for the push

    Wx = pSca->W + pSca->X;
    Dz = pSca->D + pSca->Z;
    Cx = pSca->X + (pSca->W >> 1);
    Cz = pSca->Z + (pSca->D >> 1);

    pAt = EM_OFS;
    Ofs.vx = pAt->x;
    Ofs.vz = pAt->z;
    Ofs.vy = pAt->y;
    Area = Sca_get_area(pPos, &Ofs, Cx, Cz);

    switch (Area)
    {
    case 0:
    {
        LONG Px;                    // push along x
        LONG Pz;                    // push along z

        ZZ = (Cz - (Dz + R)) * (pAt->x + pPos->vx - Cx);
        ZZ /= Wx + R - Cx;

        if (pAt->z + pPos->vz - (Dz + R) < ZZ)
        {
            ZZ = pAt->z + pPos->vz - (Dz + R) - ZZ;
            XX = (Wx + R - Cx) * ZZ / (Dz + R - Cz);

            Px = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
            Pz = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

            pPos->vx -= Px;
            pPos->vz -= Pz;
            return 1;
        }
        break;
    }
    case 1:
    {
        LONG Px;                    // push along x
        LONG Pz;                    // push along z

        ZZ = (Dz + R - Cz) * (pAt->x + pPos->vx - (pSca->X - R));
        ZZ /= Cx - (pSca->X - R);

        if (pAt->z + pPos->vz - Cz < ZZ)
        {
            ZZ = pAt->z + pPos->vz - Cz - ZZ;
            XX = (Cx - (pSca->X - R)) * ZZ / (Dz + R - Cz);

            Px = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
            Pz = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

            pPos->vx += Px;
            pPos->vz -= Pz;
            return 1;
        }
        break;
    }
    case 2:
    {
        LONG Px;                    // push along x
        LONG Pz;                    // push along z

        ZZ = (Cz - (pSca->Z - R)) * (pAt->x + pPos->vx - Cx);
        ZZ /= Wx + R - Cx;

        if (ZZ < pAt->z + pPos->vz - (pSca->Z - R))
        {
            ZZ = pAt->z + pPos->vz - (pSca->Z - R) - ZZ;
            XX = (Wx + R - Cx) * ZZ / (Cz - (pSca->Z - R));

            Px = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
            Pz = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

            pPos->vx += Px;
            pPos->vz -= Pz;
            return 1;
        }
        break;
    }
    case 3:
    {
        LONG Px;                    // push along x
        LONG Pz;                    // push along z

        ZZ = (pSca->Z - R - Cz) * (pAt->x + pPos->vx - (pSca->X - R));
        ZZ /= Cx - (pSca->X - R);

        if (ZZ < pAt->z + pPos->vz - Cz)
        {
            ZZ = pAt->z + pPos->vz - Cz - ZZ;
            XX = (Cx - (pSca->X - R)) * ZZ / (Cz - (pSca->Z - R));

            Px = (XX * ZZ * ZZ) / (XX * XX + ZZ * ZZ);
            Pz = (XX * XX * ZZ) / (XX * XX + ZZ * ZZ);

            pPos->vx -= Px;
            pPos->vz -= Pz;
            return 1;
        }
        break;
    }
    }
    return 0;
}

ULONG Sca_hit_circle(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    LONG Half;                      // radius of the entry
    LONG Dx;                        // x from its centre; then the push along x
    LONG Dz;                        // z from its centre; then the push along z
    LONG Dist;                      // distance from its centre
    LONG Pen;                       // depth of the overlap

    Half = pSca->W >> 1;
    Dx = EM_OFS->x + pPos->vx - (pSca->X + Half);
    Dz = EM_OFS->z + pPos->vz - (pSca->Z + Half);
    Pen = Half + R;
    Dist = SquareRoot0(Dx * Dx + Dz * Dz);
    Pen -= Dist;
    if (Pen > 0)
    {
        Dist++;
        Dx = Dx * Pen / Dist;
        Dz = Dz * Pen / Dist;
        pPos->vx += Dx;
        pPos->vz += Dz;
        return 1;
    }
    else
    {
        return 0;
    }
}

ULONG Sca_hit_koban_x(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    SHORT X1;                       // x of the centre of the high end circle
    SHORT X0;                       // x of the centre of the low end circle

    X1 = pSca->W + pSca->X - (pSca->D >> 1);
    X0 = pSca->X + (pSca->D >> 1);

    switch ((((EM_OFS->x + pPos->vx - X1) & 0x80000000) | (((EM_OFS->x + pPos->vx - X0) & 0x80000000) >> 1)) >> 30)
    {
    case 2:
        Sca_hit_box(pSca, pPos, pOld, R);
        break;
    case 3:
        pTmp_sca->W = pSca->D;
        pTmp_sca->X = pSca->X;
        pTmp_sca->D = pSca->D;
        pTmp_sca->Z = pSca->Z;
        Sca_hit_circle(pTmp_sca, pPos, pOld, R);
        break;
    case 0:
        pTmp_sca->W = pSca->D;
        pTmp_sca->X = pSca->W + pSca->X - pSca->D;
        pTmp_sca->D = pSca->D;
        pTmp_sca->Z = pSca->Z;
        Sca_hit_circle(pTmp_sca, pPos, pOld, R);
        break;
    }
}

ULONG Sca_hit_koban_z(SCA_DATA* pSca, VECTOR* pPos, SVECTOR* pOld, USHORT R)
{
    SHORT Z1;                       // z of the centre of the high end circle
    SHORT Z0;                       // z of the centre of the low end circle

    Z1 = pSca->D + pSca->Z - (pSca->W >> 1);
    Z0 = pSca->Z + (pSca->W >> 1);

    switch ((((EM_OFS->z + pPos->vz - Z1) & 0x80000000) | (((EM_OFS->z + pPos->vz - Z0) & 0x80000000) >> 1)) >> 30)
    {
    case 2:
        Sca_hit_box(pSca, pPos, pOld, R);
        break;
    case 3:
        pTmp_sca->D = pSca->W;
        pTmp_sca->Z = pSca->Z;
        pTmp_sca->W = pSca->W;
        pTmp_sca->X = pSca->X;
        Sca_hit_circle(pTmp_sca, pPos, pOld, R);
        break;
    case 0:
        pTmp_sca->D = pSca->W;
        pTmp_sca->Z = pSca->D + pSca->Z - pSca->W;
        pTmp_sca->W = pSca->W;
        pTmp_sca->X = pSca->X;
        Sca_hit_circle(pTmp_sca, pPos, pOld, R);
        break;
    }
}

ULONG Sca_hit_box_om(SCA_DATA* pSca, OBJ_MODEL_WORK* pOm, USHORT R)
{
    LONG X;                         // push along x to the nearer side
    LONG Xn;                        // push along x to the low side
    LONG Z;                         // push along z to the nearer side
    LONG Zn;                        // push along z to the low side

    ScaOm_ptr = pOm;
    X = pSca->W + pSca->X + R - (pOm->pAt_size->Ofs_x + pOm->M.t[0]) + 0x12;
    Xn = pSca->X - R - (pOm->pAt_size->Ofs_x + pOm->M.t[0]) - 0x12;
    if (-Xn < X)
    {
        X = Xn;
    }
    Z = pSca->D + pSca->Z + R - (pOm->pAt_size->Ofs_z + pOm->M.t[2]) + 0x12;
    Zn = pSca->Z - R - (pOm->pAt_size->Ofs_z + pOm->M.t[2]) - 0x12;
    if (-Zn < Z)
    {
        Z = Zn;
    }

    switch ((INT)((((X ^ (pOm->M.t[0] - pOm->Old_x)) & 0x80000000) >> 31) |
                  (((Z ^ (pOm->M.t[2] - pOm->Old_z)) & 0x80000000) >> 30)))
    {
    case 1:
        if ((USHORT)(ABS(X) + 400) <= 800)
        {
            pOm->M.t[0] += X;
            return 1;
        }
        goto smaller;
    case 2:
        if ((USHORT)(ABS(Z) + 400) <= 800)
        {
            pOm->M.t[2] += Z;
            return 1;
        }
    case 3:
    smaller:
        if (ABS(X) < ABS(Z))
        {
            ScaOm_ptr->M.t[0] += X;
        }
        else
        {
            ScaOm_ptr->M.t[2] += Z;
        }
        return 1;
    default:
        if (ScaOm_ptr->M.t[0] == ScaOm_ptr->Old_x && ScaOm_ptr->M.t[2] == ScaOm_ptr->Old_z)
        {
            if (ABS(X) < ABS(Z))
            {
                ScaOm_ptr->M.t[0] += X;
            }
            else
            {
                ScaOm_ptr->M.t[2] += Z;
            }
            return 1;
        }
        ScaOm_ptr->M.t[0] = ScaOm_ptr->Old_x;
        ScaOm_ptr->M.t[2] = ScaOm_ptr->Old_z;
        return 0;
    }
}

INT Sca_ck_line(VECTOR* pVec, UCHAR Area, USHORT Mask, USHORT Id)
{
    VECTOR End;                     // the end of the movement relative to a corner, then a cross product
    VECTOR Pos;                     // the start relative to a corner, then a cross product
    VECTOR Edge;                    // the diagonal being tested
    SCA_DATA** ppEnd;               // address of the area's end pointer
    SCA_DATA* pSca;                 // entry being tested
    LONG Ex;                        // the work's x in units of 18
    LONG Ez;                        // the work's z
    USHORT X1;                      // high x of the entry, in units of 18
    USHORT Z1;                      // high z
    USHORT X0;                      // low x
    USHORT Z0;                      // low z
    LONG Vx;                        // pVec's x in units of 18
    LONG Vz;                        // pVec's z

    Ex = G.pEm->Pos_x / 18;
    Ez = G.pEm->Pos_z / 18;
    Vx = pVec->vx / 18;
    Vz = pVec->vz / 18;
    {
        INT Off = (Area & 0x1F) * 4;  // byte offset of pArea[n + 1] in the header
        Off += 8;
        ppEnd = (SCA_DATA**)(Off + (INT)G.pRoom->pSca);
    }
    for (pSca = ppEnd[-1]; pSca < *ppEnd; pSca++)
    {
        X1 = (pSca->W + pSca->X) / 18;
        Z1 = (pSca->D + pSca->Z) / 18;
        X0 = pSca->X / 18;
        Z0 = pSca->Z / 18;
        if (G.pEm->nFloor != (SHORT)pSca->Type >> 12 || (SHORT)(Mask & pSca->Type) != (SHORT)Id)
        {
            continue;
        }
        Edge.vx = X0 - X1;
        Edge.vz = Z1 - Z0;
        Edge.vy = 0;
        End.vx = Ex + Vx - X1;
        End.vz = Ez + Vz - Z0;
        End.vy = 0;
        Pos.vx = Ex - X1;
        Pos.vz = Ez - Z0;
        Pos.vy = 0;
        OuterProduct0(&Edge, &End, &End);
        OuterProduct0(&Edge, &Pos, &Pos);
        if ((End.vy ^ Pos.vy) & 0x80000000)
        {
            End.vx = X0 - Ex;
            End.vz = Z1 - Ez;
            End.vy = 0;
            OuterProduct0(pVec, &End, &End);
            Pos.vx = X1 - Ex;
            Pos.vz = Z0 - Ez;
            Pos.vy = 0;
            VectorNormal(&Pos, &Pos);
            OuterProduct0(pVec, &Pos, &Pos);
            if ((End.vy ^ Pos.vy) & 0x80000000)
            {
                G.pEm->pSca_hit_data = pSca;
                return 1;
            }
        }
        Edge.vx = X1 - X0;
        Edge.vz = Z1 - Z0;
        Edge.vy = 0;
        End.vx = Ex + Vx - X0;
        End.vz = Ez + Vz - Z0;
        End.vy = 0;
        Pos.vx = Ex - X0;
        Pos.vz = Ez - Z0;
        Pos.vy = 0;
        OuterProduct0(&Edge, &End, &End);
        OuterProduct0(&Edge, &Pos, &Pos);
        if ((End.vy ^ Pos.vy) & 0x80000000)
        {
            End.vx = X1 - Ex;
            End.vz = Z1 - Ez;
            End.vy = 0;
            OuterProduct0(pVec, &End, &End);
            Pos.vx = X0 - Ex;
            Pos.vz = Z0 - Ez;
            Pos.vy = 0;
            OuterProduct0(pVec, &Pos, &Pos);
            if ((End.vy ^ Pos.vy) & 0x80000000)
            {
                G.pEm->pSca_hit_data = pSca;
                return 1;
            }
        }
    }
    return 0;
}

INT Sca_ck_line_pos(VECTOR* pVec, UCHAR Area, VECTOR* pPos, UCHAR Floor)
{
    VECTOR End;                     // the end of the movement relative to a corner, then a cross product
    VECTOR Pos;                     // the start relative to a corner, then a cross product
    VECTOR Edge;                    // the diagonal being tested
    SCA_DATA** ppEnd;               // address of the area's end pointer
    SCA_DATA* pSca;                 // entry being tested
    LONG Ex;                        // pPos's x in units of 18
    LONG Ez;                        // pPos's z
    USHORT X1;                      // high x of the entry, in units of 18
    USHORT Z1;                      // high z
    USHORT X0;                      // low x
    USHORT Z0;                      // low z
    LONG Vx;                        // pVec's x in units of 18
    LONG Vz;                        // pVec's z

    Ex = pPos->vx / 18;
    Ez = pPos->vz / 18;
    Vx = pVec->vx / 18;
    Vz = pVec->vz / 18;
    {
        INT Off = (Area & 0x1F) * 4;  // byte offset of pArea[n + 1] in the header
        Off += 8;
        ppEnd = (SCA_DATA**)(Off + (INT)G.pRoom->pSca);
    }
    for (pSca = ppEnd[-1]; pSca < *ppEnd; pSca++)
    {
        X1 = (pSca->W + pSca->X) / 18;
        Z1 = (pSca->D + pSca->Z) / 18;
        X0 = pSca->X / 18;
        Z0 = pSca->Z / 18;
        if (Floor != (SHORT)pSca->Type >> 12 || (pSca->Type & 0xF00) != 0x300)
        {
            continue;
        }
        Edge.vx = X0 - X1;
        Edge.vz = Z1 - Z0;
        Edge.vy = 0;
        End.vx = Ex + Vx - X1;
        End.vz = Ez + Vz - Z0;
        End.vy = 0;
        Pos.vx = Ex - X1;
        Pos.vz = Ez - Z0;
        Pos.vy = 0;
        OuterProduct0(&Edge, &End, &End);
        OuterProduct0(&Edge, &Pos, &Pos);
        if ((End.vy ^ Pos.vy) & 0x80000000)
        {
            End.vx = X0 - Ex;
            End.vz = Z1 - Ez;
            End.vy = 0;
            OuterProduct0(pVec, &End, &End);
            Pos.vx = X1 - Ex;
            Pos.vz = Z0 - Ez;
            Pos.vy = 0;
            VectorNormal(&Pos, &Pos);
            OuterProduct0(pVec, &Pos, &Pos);
            if ((End.vy ^ Pos.vy) & 0x80000000)
            {
                return 1;
            }
        }
        Edge.vx = X1 - X0;
        Edge.vz = Z1 - Z0;
        Edge.vy = 0;
        End.vx = Ex + Vx - X0;
        End.vz = Ez + Vz - Z0;
        End.vy = 0;
        Pos.vx = Ex - X0;
        Pos.vz = Ez - Z0;
        Pos.vy = 0;
        OuterProduct0(&Edge, &End, &End);
        OuterProduct0(&Edge, &Pos, &Pos);
        if ((End.vy ^ Pos.vy) & 0x80000000)
        {
            End.vx = X1 - Ex;
            End.vz = Z1 - Ez;
            End.vy = 0;
            OuterProduct0(pVec, &End, &End);
            Pos.vx = X0 - Ex;
            Pos.vz = Z0 - Ez;
            Pos.vy = 0;
            OuterProduct0(pVec, &Pos, &Pos);
            if ((End.vy ^ Pos.vy) & 0x80000000)
            {
                return 1;
            }
        }
    }
    return 0;
}
