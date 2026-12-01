/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM_SUB2.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGS.H>
// selects the parameter lists in this unit's headers and in SCA.H and OMA.H
#define EM_SUB2_C
#include "EM_SUB2.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "OM.H"
#include "OMA.H"
#include "ROOM.H"
#include "SCA.H"
#include "SUB.H"
#include "DEF\FLAG.H"

INT Sight_ck_dir(INT Hani, VECTOR* pPos)
{
    VECTOR Vec;                     // vector from G.pEm to pPos
    INT ret;                        // result

    if (((Hani + (Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, pPos->vx, pPos->vz)
                  - (USHORT)G.pEm->Cdir_y)) & 0xFFF) <= (SHORT)Hani * 2)
    {
        Vec.vx = pPos->vx - G.pEm->Pos_x;
        Vec.vz = pPos->vz - G.pEm->Pos_z;
        Vec.vy = 0;
        ret = (UCHAR)Sca_ck_line(&Vec, G.pEm->Sight_ck_cnt, 0xF00, 0x300);
    }
    else
    {
        ret = 1;
    }
    return ret;
}

UCHAR Line_ck_pos_area(VECTOR* pPos)
{
    VECTOR Vec;                     // vector from G.pEm to pPos
    SVECTOR Ofs;                    // zero offset
    UCHAR Area;                     // collision area of pPos

    Ofs.vz = 0;
    Ofs.vy = 0;
    Ofs.vx = 0;
    Area = Sca_get_area(pPos, &Ofs, G.pRoom->pSca->Cx, G.pRoom->pSca->Cz);
    Vec.vx = pPos->vx - G.pEm->Pos_x;
    Vec.vy = pPos->vy - G.pEm->Pos_y;
    Vec.vz = pPos->vz - G.pEm->Pos_z;
    return Sca_ck_line(&Vec, Area, 0xF00, 0x300);
}

INT Line_ck_pos(VECTOR* pPos)
{
    VECTOR Vec;                     // vector from G.pEm to pPos
    UCHAR i;                        // collision area
    UCHAR Hit;                      // result

    G.pEm->pSca_hit_data = 0;
    Vec.vx = pPos->vx - G.pEm->Pos_x;
    Vec.vy = pPos->vy - G.pEm->Pos_y;
    Vec.vz = pPos->vz - G.pEm->Pos_z;
    // mask 0xF00, value 0x300: entries of kind 3
    Hit = 0;
    i = 3;
    do
    {
        Hit |= Sca_ck_line(&Vec, i, 0xF00, 0x300);
    } while (i-- != 0);
    return Hit;
}

UCHAR Line_ck_from_to(VECTOR* pTo, VECTOR* pFrom, UCHAR Mode)
{
    VECTOR Vec;                     // vector from pFrom to pTo
    UCHAR i;                        // collision area
    UCHAR Hit;                      // result

    Vec.vx = pTo->vx - pFrom->vx;
    Vec.vy = pTo->vy - pFrom->vy;
    Vec.vz = pTo->vz - pFrom->vz;
    Hit = 0;
    i = 3;
    do
    {
        Hit |= Sca_ck_line(&Vec, i, pFrom, Mode);
    } while (i-- != 0);
    return Hit;
}

INT Line_ck_ahead(VECTOR* pPos)
{
    VECTOR Vec;                     // vector checked
    SVECTOR Sv = { 5000, 0, 0 };    // 5000 ahead of the work
    UCHAR i;                        // collision area
    UCHAR Hit;                      // result

    G.pEm->pSca_hit_data = 0;
    Rot_vector(G.pEm->Cdir_y, &Sv, &Sv);
    Vec.vx = Sv.vx + pPos->vx;
    Vec.vy = Sv.vy + pPos->vy;
    Vec.vz = Sv.vz + pPos->vz;
    Vec.vx -= G.pEm->Pos_x;
    Vec.vy -= G.pEm->Pos_y;
    Vec.vz -= G.pEm->Pos_z;
    Hit = 0;
    i = 3;
    do
    {
        Hit |= Sca_ck_line(&Vec, i, 0x400, 0x400);
    } while (i-- != 0);
    return Hit;
}

UCHAR Sight_ck_pl(VOID)
{
    // counts 0-3: test collision area 0-3, collecting a 1 (not seen) in bit 5
    if ((G.pEm->Sight_ck_cnt & 0x1F) < 4)
    {
        G.pEm->Sight_ck_cnt |= Sight_ck_dir(0x5E8, (VECTOR*)&G.Player.Pos_x) << 5;
        // the last area: give the result of the cycle and clear bit 5
        if ((G.pEm->Sight_ck_cnt & 0x1F) == 3)
        {
            if (!(G.pEm->Sight_ck_cnt & 0x20))
            {
                G.pEm->Dest_x = G.Player.Pos_x;
                G.pEm->Dest_z = G.Player.Pos_z;
                G.pEm->Sight_ck_cnt++;
                G.pEm->Sight_ck_cnt &= 0xDF;
                return 1;
            }
            else
            {
                G.pEm->Sight_ck_cnt++;
                G.pEm->Sight_ck_cnt &= 0xDF;
                return 0;
            }
        }
        else
        {
            G.pEm->Sight_ck_cnt++;
        }
    }
    // counts 4-15 only count; the cycle then restarts
    else
    {
        if ((++G.pEm->Sight_ck_cnt & 0x1F) >= 0x10)
        {
            G.pEm->Sight_ck_cnt &= 0xC0;
        }
    }
    return 2;
}

VOID Fall_move(SHORT Speed, SHORT Accel)
{
    INT Floor_flg;                  // floor step flags at the work
    UCHAR n;                        // floors to drop, less one

    if (!(G.Status_flg & STAT_ON_OBJ))
    {
        // the negative radius shrinks every entry by the work's radius, so the work must be
        // wholly over the entry found. On an axis where the entry is narrower than twice the
        // radius, the unsigned range test wraps and accepts nearly any position
        Floor_flg = Sca_get_floor_type((VECTOR*)&G.pEm->Pos_x, -G.pEm->pAt_size->W, G.pEm->nFloor);
        if (Floor_flg & 2)
        {
            if (G.pEm->Pos_y == -(G.pEm->nFloor * 1800))
            {
                G.pEm->Down_cnt = 0x8000;
                n = (Floor_flg & 0xC) >> 2;
                G.pEm->Down_cnt |= n << 13;
                do
                {
                    G.pEm->Ground += 1800;
                    G.pEm->nFloor--;
                } while (n-- != 0);
            }
        }
    }
    if (G.pEm->Down_cnt & 0x8000)
    {
        G.pEm->Pos_y += Speed + Accel * (G.pEm->Down_cnt++ & 0x1FFF);
        if (G.pEm->Ground < G.pEm->Pos_y)
        {
            G.pEm->Pos_y = G.pEm->Ground;
            G.pEm->Down_cnt &= 0x7FFF;
        }
    }
}

INT Sca_get_side_dir(VECTOR* pPos, SVECTOR* pOfs, SCA_DATA* pSca)
{
    ULONG Side_z;                   // sign bits of the z comparisons
    ULONG Side_x;                   // sign bits of the x comparisons
    LONG x;                         // x of the position
    LONG z;                         // z of the position
    ULONG Mask;                     // sign bit
    INT Dir;                        // the direction

    // for each axis, bit 31 of Side: the position is below the high edge; bit 30: below the
    // low edge. So Side >> 30 is 3 below the range, 2 inside it and 0 above it
    Mask = 0x80000000;
    z = pOfs->vz + pPos->vz;
    Side_z = (z - (pSca->Z + pSca->D)) & Mask;
    Side_z |= (ULONG)((z - pSca->Z) & Mask) >> 1;
    x = pOfs->vx + pPos->vx;
    Side_x = (x - (pSca->X + pSca->W)) & Mask;
    Side_x |= (ULONG)((x - pSca->X) & Mask) >> 1;

    Dir = 0xF00;
    switch (Side_x >> 30)
    {
    case 3:
        Dir = 0;
        break;
    case 0:
        Dir = 0x800;
        break;
    case 2:
        switch (Side_z >> 30)
        {
        case 3:
            Dir = 0xC00;
            break;
        case 0:
            Dir = 0x400;
            break;
        case 2:
            break;
        }
        break;
    }
    return Dir;
}

INT L_box_ckXZM(MATRIX* pMat, VECTOR* pOfs, SHORT Len, VECTOR* pPos)
{
    MATRIX Mat;                     // composed matrix
    MATRIX m;                       // pOfs as a matrix
    USHORT x;                       // offset checked, x then z

    m = GsIDMATRIX;
    m.t[0] = pOfs->vx;
    m.t[1] = pOfs->vy;
    m.t[2] = pOfs->vz;
    CompM(pMat, &m, &Mat);
    // Mat.t is where pMat takes the point pOfs. One unsigned comparison per axis tests that
    // the distance from the low edge, in 16 bits, is 0 to 2 * Len
    x = pPos->vx - (Mat.t[0] - Len);
    if (x <= Len * 2)
    {
        x = pPos->vz - (Mat.t[2] - Len);
        return x <= Len * 2;
    }
    return 0;
}

INT At_size_move(USHORT Size0, USHORT Size1, USHORT Step)
{
    AT_SIZE* p;                     // hit size of G.pEm
    ULONG x;                        // Size0
    SHORT s;                        // Step as a short

    p = G.pEm->pAt_size;
    s = Step;
    x = Size0;
    if (p->W == (USHORT)Size0 && p->D == (USHORT)Size1)
    {
        return 1;
    }
    p->W += Step;
    p->D += Step;
    if ((SHORT)Step > 0)
    {
        if (p->W >= x)
        {
            p->W = Size0;
        }
        if (p->D >= (USHORT)Size1)
        {
            p->D = Size1;
        }
    }
    if (s < 0)
    {
        if (p->W <= (USHORT)Size0)
        {
            p->W = Size0;
        }
        if (p->D <= (USHORT)Size1)
        {
            p->D = Size1;
        }
    }
    return 0;
}

INT Jump_move(SHORT Speed, SHORT Up, INT Accel, INT Ground)
{
    SVECTOR Sv;                     // rotation, then the forward movement
    MATRIX Mat;                     // rotation by the heading

    Sv.vz = 0;
    Sv.vx = 0;
    Sv.vy = G.pEm->Cdir_y;
    RotMatrix(&Sv, &Mat);
    Sv.vx = Speed;
    Sv.vz = 0;
    Sv.vy = 0;
    ApplyMatrixSV(&Mat, &Sv, &Sv);
    G.pEm->Pos_x += Sv.vx;
    G.pEm->Pos_z += Sv.vz;
    // the rise of this call; y points down, so it is subtracted
    Up += Accel * (USHORT)G.pEm->Timer0;
    G.pEm->Pos_y -= Up;
    if ((SHORT)Ground < G.pEm->Pos_y)
    {
        G.pEm->Pos_y = (SHORT)Ground;
    }
    else
    {
        G.pEm->Timer0++;
        return 0;
    }
    return Up;
}

SHORT Floor_high_ck(VECTOR* pPos, SHORT R, UCHAR* pFlg)
{
    UCHAR i;                        // floor
    SHORT Floor_flg;                // floor step flags at pPos

    i = pPos->vy / -1800;
    do
    {
        // the whole Type of the first entry found; its low bits are the step flags
        Floor_flg = Sca_get_floor_type(pPos, (SHORT)R, i);
        *pFlg = 0;
        // no entry here, or one whose Type is 0
        if (!Floor_flg)
        {
            if (Sca_ck_floor(i))
            {
                *pFlg = 0;
                return -(i * 1800);
            }
        }
        else
        {
            if (Floor_flg & 1)
            {
                i++;
                *pFlg = 1;
            }
            else if (Floor_flg & 2)
            {
                i -= ((Floor_flg & 0xC) >> 2) + 1;
                *pFlg = 0;
            }
            else if (Floor_flg & 0x600)
            {
                i = 7;
                *pFlg = 1;
            }
            return -(i * 1800);
        }
    } while (i-- != 0);
    *pFlg = 0;
    return 0;
}

SHORT Floor_high_ck2(VECTOR* pPos, SHORT R, UCHAR* pFlg)
{
    UCHAR i;                        // floor
    SHORT Floor_flg;                // floor step flags at pPos

    i = pPos->vy / -1800;
    do
    {
        Floor_flg = Sca_get_floor_type(pPos, (SHORT)R, i);
        *pFlg = 0;
        if (!Floor_flg)
        {
            if (Sca_ck_floor(i))
            {
                *pFlg = 0;
                return -(i * 1800);
            }
        }
        else
        {
            if (Floor_flg & 1)
            {
                *pFlg = 1;
            }
            if (Floor_flg & 2)
            {
                i -= ((Floor_flg & 0xC) >> 2) + 1;
                *pFlg = 0;
                return -(i * 1800);
            }
            if (Floor_flg & 0x600)
            {
                *pFlg = 1;
            }
            return -(i * 1800);
        }
    } while (i-- != 0);
    *pFlg = 0;
    return 0;
}

SHORT Step_high_ck(VECTOR* pPos, SHORT R, UCHAR* pFlg)
{
    UCHAR i;                        // floor
    SHORT Floor_flg;                // floor step flags at pPos

    i = pPos->vy / -1800;
    do
    {
        Floor_flg = Sca_get_floor_type(pPos, (SHORT)R, i);
        *pFlg = 0;
        if (Floor_flg != 0)
        {
            if (!(Floor_flg & 2))
            {
                if (Floor_flg & 1)
                {
                    i++;
                    *pFlg = 1;
                    return -(i * 1800);
                }
                if (Floor_flg & 0x600)
                {
                    i++;
                    *pFlg = 1;
                    return -(i * 1800);
                }
            }
        }
    } while (i-- != 0);
    *pFlg = 0;
    return 0;
}

SHORT Floor_drop_high(VECTOR* pPos, SHORT R, UCHAR Floor)
{
    UCHAR i;                        // floor
    SHORT Floor_flg;                // floor step flags at pPos

    i = Floor;
    Floor_flg = Sca_get_floor_type(pPos, (SHORT)R, i);
    if (Floor_flg & 2)
    {
        i = Floor - (((Floor_flg & 0xC) >> 2) + 1);
    }
    return -(i * 1800);
}

SHORT Sca_get_ground(VECTOR* pPos, SHORT R, INT Floor, INT Flags)
{
    SVECTOR Ofs = { 0, 0, 0 };      // zero offset
    SCA_DATA** ppTop;               // first entry pointer of the area
    SCA_DATA** ppEnd;               // pointer to its end
    SCA_DATA* pSca;                 // collision entry
    OBJ_MODEL_WORK* pOm;            // object model
    ULONG Level;                    // floor number << 12
    INT n;                          // object models left

    // the floor number is kept in bits 12 and up, where an entry's Type has it
    Level = Floor;
    Level <<= 12;
    ppTop = &G.pRoom->pSca->pArea[Sca_get_area(pPos, &Ofs, G.pRoom->pSca->Cx, G.pRoom->pSca->Cz)];
    ppEnd = ppTop + 1;
    do
    {
        Level -= 0x1000;
        if (!(Flags & 0x10000))
        {
            // the top of an object is two half heights above its position
            for (n = G.pRoom->nOmodel; n != 0; n--)
            {
                pOm = &Ob_model[n - 1];
                if (pPos != OM_POS(pOm)
                    && Omd_in_check(pPos, pOm, (SHORT)(R / 2), Level >> 12))
                {
                    return (USHORT)pOm->M.t[1] - pOm->pAt_size->At_h * 2;
                }
            }
        }
        for (pSca = *ppTop; pSca < *ppEnd; pSca++)
        {
            // mask 0xF002: this floor, with the drop step flag clear
            if (Level == (*(SHORT*)&pSca->Type & 0xF002)
                && (*(SHORT*)&pSca->Shape & Flags)
                && (ULONG)(pPos->vx - (pSca->X + R)) < pSca->W - R * 2
                && (ULONG)(pPos->vz - (pSca->Z + R)) < pSca->D - R * 2)
            {
                return -(((Level >> 12) + 1) * 1800);
            }
        }
    } while (Level != 0);
    return 0;
}
