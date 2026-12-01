/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\OBA.C
 */

#define OBA_C
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "OBA.H"

// unused; the values read as a hit size: 900 up, radius 900, half height 900
AT_SIZE Oba_unused_at_size = { 0, -900, 0, 900, 900, 900 };

UCHAR Oba_ck_hit(ENEMY_WORK* pEm1, ENEMY_WORK* pEm2)
{
    UCHAR hit;                      // 1 when the two overlapped
    AT_SIZE* pAt1;                  // pEm1's hit size
    AT_SIZE* pAt2;                  // pEm2's hit size
    AT_POS* pPos1;                  // pEm1's turned hit offset
    AT_POS* pPos2;                  // pEm2's turned hit offset
    USHORT radius1;                 // pEm1's radius toward pEm2
    USHORT radius2;                 // pEm2's radius toward pEm1
    USHORT w;                       // the smaller of the two axis radii
    USHORT d;                       // the larger of the two axis radii
    LONG a;                         // ratan2 angle to the other cylinder less Cdir_y
    SHORT ang;                      // a folded into 0-0x400
    LONG x;                         // x distance between the cylinder centres
    LONG y;                         // y distance between the centres
    LONG z;                         // z distance between the centres
    LONG r;                         // sum of the radii, then the overlap
    LONG h;                         // sum of the half heights
    LONG dist;                      // horizontal distance between the centres (+1 before dividing)
    LONG hosei_x;                   // x push applied to pEm2
    LONG hosei_z;                   // z push applied to pEm2

    hit = 0;
    if ((pEm1->Be_flg | pEm2->Be_flg) & 2)
    {
        return 0;
    }
    if (pEm1->Be_flg & pEm2->Be_flg & 0x1000)
    {
        return 0;
    }
    if (pEm2->Be_flg & 4)
    {
        return 0;
    }

    pAt1 = pEm1->pAt_size;
    pAt2 = pEm2->pAt_size;
    radius1 = pAt1->W;
    radius2 = pAt2->W;
    pPos1 = pEm1->pAt_pos;
    pPos2 = pEm2->pAt_pos;
    // a radius that depends on the direction, for a cylinder whose two radii differ. a is the
    // ratan2 angle to the other centre less Cdir_y, and ang is a folded into the first quarter
    // turn: 0 is meant to be the work's x axis and 0x400 its z axis. ratan2(z, x) turns from +x
    // toward +z, but headings turn from +x toward -z, so ang is the true angle only when the work
    // faces along x or z. The radius goes from W at 0 to D at 0x400 (rsin and rcos give 4096
    // for 1.0): the first formula serves when W is the smaller, the second when D is
    if (pAt1->W != pAt1->D)
    {
        a = ratan2((pPos2->Atw_z + pEm2->Pos_z) - (pPos1->Atw_z + pEm1->Pos_z),
                   (pPos2->Atw_x + pEm2->Pos_x) - (pPos1->Atw_x + pEm1->Pos_x))
            - (USHORT)pEm1->Cdir_y;
        ang = a & 0xFFF;
        if ((a & 0xC00) == 0xC00)
        {
            ang = 0x1000 - ang;
        }
        else if (a & 0x800)
        {
            ang -= 0x800;
        }
        else if (a & 0x400)
        {
            ang = 0x800 - ang;
        }
        d = pAt1->D;
        w = pAt1->W;
        radius1 = w + (((d - w) * rsin(ang)) >> 12);
        if (d < w)
        {
            d = pAt1->W;
            w = pAt1->D;
            radius1 = w + (((d - w) * rcos(ang)) >> 12);
        }
    }
    if (pAt2->W != pAt2->D)
    {
        a = ratan2((pPos1->Atw_z + pEm1->Pos_z) - (pPos2->Atw_z + pEm2->Pos_z),
                   (pPos1->Atw_x + pEm1->Pos_x) - (pPos2->Atw_x + pEm2->Pos_x))
            - (USHORT)pEm2->Cdir_y;
        ang = a & 0xFFF;
        if ((a & 0xC00) == 0xC00)
        {
            ang = 0x1000 - ang;
        }
        else if (a & 0x800)
        {
            ang -= 0x800;
        }
        else if (a & 0x400)
        {
            ang = 0x800 - ang;
        }
        d = pAt2->D;
        w = pAt2->W;
        radius2 = w + (((d - w) * rsin(ang)) >> 12);
        if (d < w)
        {
            d = pAt2->W;
            w = pAt2->D;
            radius2 = w + (((d - w) * rcos(ang)) >> 12);
        }
    }

    // overlap test: first each axis alone ((ULONG)(x + r) <= r * 2 is |x| <= r with one
    // comparison), then the horizontal distance, then the heights
    r = radius1 + radius2;
    x = (pPos2->Atw_x + pEm2->Pos_x) - (pPos1->Atw_x + pEm1->Pos_x);
    if ((ULONG)(x + r) <= (ULONG)(r * 2))
    {
        z = (pPos2->Atw_z + pEm2->Pos_z) - (pPos1->Atw_z + pEm1->Pos_z);
        if ((ULONG)(z + r) <= (ULONG)(r * 2))
        {
            dist = SquareRoot0(x * x + z * z);
            r -= dist;
            if (r > 0)
            {
                y = (pPos2->y + pEm2->Pos_y) - (pPos1->y + pEm1->Pos_y);
                h = pAt2->At_h + pAt1->At_h;
                if (-h < y && y < h)
                {
                    // the push is the overlap r along the line from pEm1's centre to pEm2's; the 1
                    // added to dist keeps the division safe when the centres coincide
                    dist++;
                    hosei_x = x * r / dist;
                    y = (pEm2->Old_y + pPos2->y) - (pPos1->y + pEm1->Pos_y);
                    hosei_z = z * r / dist;

                    // no vertical overlap with pEm2 at its height of the last frame: push back the
                    // way it came. On an axis pEm2 has crossed, the normal push p is replaced by
                    // one in the opposite direction, of size 2 * radius1 less the size of p
                    if (y <= -h || h <= y)
                    {
                        SHORT old_x = pEm2->Old_x;  // pEm2's x of the last frame
                        SHORT x1 = pEm1->Pos_x;  // pEm1's x
                        SHORT z1 = pEm1->Pos_z;  // pEm1's z
                        SHORT x2 = pEm2->Pos_x;  // pEm2's x
                        SHORT z2 = pEm2->Pos_z;  // pEm2's z
                        SHORT old_z = pEm2->Old_z;  // pEm2's z of the last frame

                        if ((old_x < x1 && x1 < x2) || (x1 < old_x && x2 < x1))
                        {
                            hosei_x = -(x * r) / dist;
                            if (hosei_x > 0)
                            {
                                hosei_x = radius1 * 2 - hosei_x;
                            }
                            else
                            {
                                hosei_x = -(radius1 * 2) - hosei_x;
                            }
                        }
                        if ((old_z < z1 && z1 < z2) || (z1 < old_z && z2 < z1))
                        {
                            hosei_z = -(z * r) / dist;
                            if (hosei_z > 0)
                            {
                                hosei_z = radius1 * 2 - hosei_z;
                            }
                            else
                            {
                                hosei_z = -(radius1 * 2) - hosei_z;
                            }
                        }
                    }

                    hit = 1;
                    pEm2->Pos_x += hosei_x;
                    pEm2->Pos_z += hosei_z;
                    if (pEm1 == (ENEMY_WORK*)&G.Player)
                    {
                        pEm2->At_hit_flg |= AT_HIT_FLG_PL;
                    }
                    else
                    {
                        pEm2->pAt_hit_em = pEm1;
                        pEm2->At_hit_flg |= AT_HIT_FLG_EM;
                    }
                }
            }
        }
    }
    return hit;
}

VOID Oba_set_ofs(ENEMY_WORK* pEm)
{
    SVECTOR ATsvec;                 // the work's facing, then the offset to turn
    VECTOR ATvec;                   // the turned offset
    MATRIX ATmp_m;                  // rotation matrix of the facing
    AT_SIZE* pAt;                   // the work's hit size
    AT_POS* pPos;                   // where the turned offset goes

    pAt = pEm->pAt_size;
    pPos = pEm->pAt_pos;
    ATsvec.vy = pEm->Cdir_y;
    ATsvec.vz = 0;
    ATsvec.vx = 0;
    RotMatrix(&ATsvec, &ATmp_m);
    ATsvec.vx = pAt->Ofs_x;
    ATsvec.vz = pAt->Ofs_z;
    ApplyMatrix(&ATmp_m, &ATsvec, &ATvec);
    pPos->Atw_x = ATvec.vx;
    pPos->y = pAt->Ofs_y;
    pPos->Atw_z = ATvec.vz;
    pEm->At_hit_flg = 0;
}

UCHAR Oba_ck_em(VOID)
{
    VECTOR unused;                  // unused
    ENEMY_WORK* pEm;                // enemy being tested
    UCHAR num;                      // active enemies not yet seen
    UCHAR hit;                      // OR of the hit results

    hit = 0;
    pEm = G.Enemy;
    num = G.Enemy_num;
    while (num)
    {
        if (pEm->Be_flg & 1)
        {
            num--;
            if (G.pEm != pEm)
            {
                hit |= Oba_ck_hit(pEm, G.pEm);
            }
        }
        pEm++;
    }
    return hit;
}

ULONG Oba_ck_at(ENEMY_WORK* pEm, VECTOR* pV, USHORT R)
{
    ULONG hit;                      // 1 when the point is inside
    AT_SIZE* pAt;                   // the work's hit size
    AT_POS* pPos;                   // the work's turned hit offset
    USHORT w;                       // the smaller of the two axis radii
    USHORT d;                       // the larger of the two axis radii
    USHORT radius;                  // the work's radius toward the point
    LONG a;                         // ratan2 angle to the point less Cdir_y
    SHORT ang;                      // a folded into 0-0x400
    LONG x;                         // x distance from the cylinder centre to the point
    LONG y;                         // y distance from the centre to the point
    LONG z;                         // z distance from the centre to the point
    LONG r;                         // radius plus R, then the overlap
    LONG h;                         // R plus the half height

    hit = 0;
    pAt = pEm->pAt_size;
    pPos = pEm->pAt_pos;
    radius = pAt->W;
    // the radius toward the point, found as in Oba_ck_hit
    if (pAt->W != pAt->D)
    {
        a = ratan2(pV->vz - (pPos->Atw_z + pEm->Pos_z), pV->vx - (pPos->Atw_x + pEm->Pos_x))
            - (USHORT)pEm->Cdir_y;
        ang = a & 0xFFF;
        if ((a & 0xC00) == 0xC00)
        {
            ang = 0x1000 - ang;
        }
        else if (a & 0x800)
        {
            ang -= 0x800;
        }
        else if (a & 0x400)
        {
            ang = 0x800 - ang;
        }
        d = pAt->D;
        w = pAt->W;
        radius = w + (((d - w) * rsin(ang)) >> 12);
        if (d < w)
        {
            d = pAt->W;
            w = pAt->D;
            radius = w + (((d - w) * rcos(ang)) >> 12);
        }
    }

    r = radius + R;
    x = pV->vx - (pPos->Atw_x + pEm->Pos_x);
    if ((ULONG)(x + r) <= (ULONG)(r * 2))
    {
        z = pV->vz - (pPos->Atw_z + pEm->Pos_z);
        if ((ULONG)(z + r) <= (ULONG)(r * 2))
        {
            r -= SquareRoot0(x * x + z * z);
            if (r > 0)
            {
                h = R + pAt->At_h;
                y = pV->vy - (pPos->y + pEm->Pos_y);
                if (-h < y && y < h)
                {
                    hit = 1;
                }
            }
        }
    }
    return hit;
}

UCHAR Oba_ck_em_at(VECTOR* pV, USHORT R)
{
    VECTOR unused;                  // unused
    ENEMY_WORK* pEm;                // enemy being tested
    UCHAR num;                      // active enemies not yet seen
    UCHAR hit;                      // OR of the hit results

    hit = 0;
    pEm = G.Enemy;
    num = G.Enemy_num;
    while (num)
    {
        if (pEm->Be_flg & 1)
        {
            num--;
            hit |= Oba_ck_at(pEm, pV, R);
        }
        pEm++;
    }
    hit |= Oba_ck_at((ENEMY_WORK*)&G.Player, pV, R);
    return hit;
}
