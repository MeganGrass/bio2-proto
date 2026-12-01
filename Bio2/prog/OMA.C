/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\OMA.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <ABS.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "OBA.H"
#include "OM.H"
#include "OMA.H"
#include "ROOM.H"
#include "SCA.H"
#include "SUB.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"

INT Oma_ck_oba(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm, INT Mode)
{
    INT Hit;                        // 1 when the object was moved sideways
    AT_SIZE* pAt;                   // the object's hit size
    AT_SIZE* pEm_at;                // the work's hit size
    AT_POS* pPos;                   // the work's turned hit offset
    LONG Dx;                        // x distance between the centres
    LONG Dy;                        // y distance between the centres
    LONG Dz;                        // z distance between the centres
    LONG W;                         // sum of the x radii
    LONG D;                         // the object's z radius plus the work's W
    LONG H;                         // sum of the half heights
    LONG Px;                        // y distance of the last frame, then Dx scaled by D
    LONG Pz;                        // Dz scaled by W
    ULONG In_y;                     // the two overlap in y now
    ULONG Old_in;                   // the two overlapped in y last frame
    LONG Y;                         // y at which the two just touch

    Hit = 0;
    if (pEm->Be_flg & 0x40)
    {
        return 0;
    }
    if (pOm->Be_flg & OM_NO_COLLISION)
    {
        return 0;
    }
    pAt = pOm->pAt_size;
    pPos = pEm->pAt_pos;
    pEm_at = pEm->pAt_size;
    // the distances between the centres: the object's offset is used as it is, the work's
    // turned by its facing. (ULONG)(d + r) > r * 2 tests |d| > r with one comparison
    Dx = (pAt->Ofs_x + pOm->M.t[0]) - (pPos->Atw_x + pEm->M.t[0]);
    Dz = (pAt->Ofs_z + pOm->M.t[2]) - (pPos->Atw_z + pEm->M.t[2]);
    W = pAt->W + pEm_at->W;
    D = pAt->D + pEm_at->W;
    if ((ULONG)(Dx + W) > W * 2)
    {
        return 0;
    }
    if ((ULONG)(Dz + D) > D * 2)
    {
        return 0;
    }
    if (Mode == 2)
    {
        return 1;
    }
    Dy = (pAt->Ofs_y + pOm->M.t[1]) - (pEm_at->Ofs_y + pEm->M.t[1]);
    H = pEm_at->At_h + pAt->At_h;
    In_y = (ULONG)(Dy + H) <= H * 2;
    if (!In_y)
    {
        return 0;
    }
    pEm->At_obj_no = pOm - Ob_model;
    if (pEm == OM_PL)
    {
        pOm->At_obj_no = 0x80;
    }
    else
    {
        pOm->At_obj_no = (ENEMY_WORK*)pEm - G.Enemy;
    }
    Px = (pOm->Old_y + pAt->Ofs_y) - (pEm->Old_y + pEm_at->Ofs_y);
    Old_in = (ULONG)(Px + H) <= H * 2;
    // 1 when the overlap in y is new this frame: separate in y, putting one a unit clear above
    // or below the other
    Px = (Old_in ^ In_y) & In_y;
    if (Px)
    {
        if (Mode)
        {
            Y = pEm_at->Ofs_y + pEm->M.t[1] - pAt->Ofs_y;
            if (Dy < 0)
            {
                pOm->M.t[1] = --Y - H;
            }
            else
            {
                pOm->M.t[1] = ++Y + H;
            }
        }
        else
        {
            Y = pAt->Ofs_y + pOm->M.t[1] - pEm_at->Ofs_y;
            if (Dy < 0)
            {
                pEm->M.t[1] = ++Y + H;
            }
            else
            {
                pEm->M.t[1] = --Y - H;
            }
        }
    }
    else
    {
        // |Dz| * W < |Dx| * D means |Dx| / W > |Dz| / D: for the size of the box, the centres are
        // further apart in x, so separate along x
        Px = Dx * D;
        Pz = Dz * W;
        if (abs(Pz) < abs(Px))
        {
            if (Mode)
            {
                pOm->M.t[0] = pEm_at->Ofs_x + pEm->M.t[0] - pAt->Ofs_x + (Dx < 0 ? -W : W);
                Hit++;
            }
            else
            {
                pEm->M.t[0] = pAt->Ofs_x + pOm->M.t[0] - pEm_at->Ofs_x + (Dx < 0 ? W : -W);
            }
        }
        else
        {
            if (Mode)
            {
                pOm->M.t[2] = pEm_at->Ofs_z + pEm->M.t[2] - pAt->Ofs_z + (Dz < 0 ? -D : D);
                Hit++;
            }
            else
            {
                pEm->M.t[2] = pAt->Ofs_z + pOm->M.t[2] - pEm_at->Ofs_z + (Dz < 0 ? D : -D);
            }
        }
    }
    return Hit;
}

INT Oma_ck_om(OBJ_MODEL_WORK* pOm, OBJ_MODEL_WORK* pOm2)
{
    AT_SIZE* pAt2;                  // hit size of pOm2
    AT_SIZE* pAt;                   // hit size of pOm
    LONG Dx;                        // x distance between the centres
    LONG Dy;                        // y distance between the centres
    LONG Dz;                        // z distance between the centres
    LONG W;                         // sum of the x radii
    LONG D;                         // sum of the z radii
    LONG H;                         // sum of the half heights
    LONG Px;                        // y distance of the last frame, then Dx scaled by D
    LONG Pz;                        // Dz scaled by W
    LONG NewY;                      // coordinate at which the two just touch
    ULONG In_y;                     // the two overlap in y now
    ULONG Old_in;                   // the two overlapped in y last frame

    if ((pOm->Be_flg | pOm2->Be_flg) & OM_SKIP_OM_HIT)
    {
        return 0;
    }
    pAt2 = pOm2->pAt_size;
    pAt = pOm->pAt_size;
    Dx = (pAt2->Ofs_x + pOm2->M.t[0]) - (pAt->Ofs_x + pOm->M.t[0]);
    Dz = (pAt2->Ofs_z + pOm2->M.t[2]) - (pAt->Ofs_z + pOm->M.t[2]);
    W = pAt->W + pAt2->W;
    D = pAt->D + pAt2->D;
    if ((ULONG)(Dx + W) > W * 2)
    {
        return 0;
    }
    if ((ULONG)(Dz + D) > D * 2)
    {
        return 0;
    }
    Dy = (pAt2->Ofs_y + pOm2->M.t[1]) - (pAt->Ofs_y + pOm->M.t[1]);
    H = pAt->At_h + pAt2->At_h;
    In_y = (ULONG)(Dy + H) <= H * 2;
    if (!In_y)
    {
        return 0;
    }
    Px = (pOm2->Old_y + pAt2->Ofs_y) - (pOm->Old_y + pAt->Ofs_y);
    Old_in = (ULONG)(Px + H) <= H * 2;
    if ((Old_in ^ In_y) & In_y)
    {
        NewY = pAt->Ofs_y + pOm->M.t[1] - pAt2->Ofs_y;
        if (Dy < 0)
        {
            pOm2->M.t[1] = --NewY - H;
        }
        else
        {
            pOm2->M.t[1] = ++NewY + H;
        }
    }
    else
    {
        // the axis is chosen as in Oma_ck_oba. Along x and z the offset taken away is pOm's own,
        // not pOm2's (the y case above takes pOm2's), so pOm2's box ends up just clear of pOm's
        // only when the two offsets on that axis are equal
        Px = Dx * D;
        Pz = Dz * W;
        if (abs(Pz) < abs(Px))
        {
            NewY = pAt->Ofs_x + pOm->M.t[0] - pAt->Ofs_x;
            if (Dx < 0)
            {
                pOm2->M.t[0] = --NewY - W;
            }
            else
            {
                pOm2->M.t[0] = ++NewY + W;
            }
        }
        else
        {
            NewY = pAt->Ofs_z + pOm->M.t[2] - pAt->Ofs_z;
            if (Dz < 0)
            {
                pOm2->M.t[2] = --NewY - D;
            }
            else
            {
                pOm2->M.t[2] = ++NewY + D;
            }
        }
    }
    return 1;
}

INT Oma_pull(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm)
{
    AT_POS* pPos;                   // the work's turned hit offset
    LONG Dx;                        // x distance from the work to the object's centre
    LONG Dz;                        // z distance from the work to the object's centre
    LONG W;                         // x radius of the top face the work may use
    LONG D;                         // z radius of the top face the work may use
    ULONG Out;                      // bit 0: outside in x, bit 1: outside in z
    ULONG Old;                      // the same for the last frame, then the edges just crossed

    if (pEm->Be_flg & 0x40)
    {
        return 0;
    }
    if (pOm->Be_flg & OM_NO_COLLISION)
    {
        return 0;
    }
    pPos = pEm->pAt_pos;
    Dx = pOm->M.t[0] - (pPos->Atw_x + pEm->M.t[0]);
    Dz = pOm->M.t[2] - (pPos->Atw_z + pEm->M.t[2]);
    W = pOm->pAt_size->W - (pEm->pAt_size->W >> 1);
    D = pOm->pAt_size->D - (pEm->pAt_size->W >> 1);
    Out = (ULONG)(Dx + W) > W * 2;
    if ((ULONG)(Dz + D) > D * 2)
    {
        Out |= 2;
    }
    if (Out)
    {
        Old = (ULONG)(pOm->M.t[0] - (pEm->Old_x + pPos->Atw_x) + W) > W * 2;
        if ((ULONG)(pOm->M.t[2] - (pEm->Old_z + pPos->Atw_z) + D) > D * 2)
        {
            Old |= 2;
        }
        // keep the axes that are outside now and were inside last frame
        Old = (Old ^ Out) & Out;
        if (Old & 1)
        {
            pEm->M.t[0] = pOm->M.t[0] + (Dx < 0 ? W : -W);
        }
        if (Old & 2)
        {
            pEm->M.t[2] = pOm->M.t[2] + (Dz < 0 ? D : -D);
        }
    }
    return 0;
}

OBJ_MODEL_WORK* Oma_get_in_om(OBJ_MODEL_WORK* pEm, INT R)
{
    OBJ_MODEL_WORK* pOm;            // object being tested
    OBJ_MODEL_WORK* pHit;           // object found
    LONG Top;                       // the work's height when it was found
    INT i;                          // object index

    Top = 0x7FFF;
    pHit = 0;
    i = G.pRoom->nOmodel;
    for (i--; i >= 0; i--)
    {
        pOm = &Ob_model[i];
        if (pOm->Be_flg & OM_ENABLED)
        {
            if (Omd_in_check(OM_POS(pEm), pOm, R, pOm->nFloor))
            {
                if (pEm->M.t[1] < Top)
                {
                    pHit = pOm;
                    Top = pEm->M.t[1];
                }
            }
        }
    }
    return pHit;
}

INT Oma_ck_front(OBJ_MODEL_WORK* pEm, OBJ_MODEL_WORK* pOm, INT Mode)
{
    SVECTOR V;                      // the point in front of the work
    LONG R;                         // half the side of the square
    LONG Dx;                        // x distance from the object's centre to the point
    LONG Dz;                        // z distance from the object's centre to the point

    V.vx = 563;
    V.vz = 0;
    Rot_vector(pEm->Cdir.vy, &V, &V);
    R = 900;
    V.vx += pEm->M.t[0];
    V.vz += pEm->M.t[2];
    Dx = V.vx - (pOm->pAt_size->Ofs_x + pOm->M.t[0]);
    Dz = V.vz - (pOm->pAt_size->Ofs_z + pOm->M.t[2]);
    if (Mode)
    {
        R = 700;
    }
    if ((ULONG)(Dx + R) <= R * 2)
    {
        return (ULONG)(Dz + R) <= R * 2;
    }
    return 0;
}

INT Oma_on_check(VECTOR* pPos)
{
    OBJ_MODEL_WORK* pOm;            // object being tested
    INT i;                          // object index

    if (G.Status_flg & STAT_ON_OBJ)
    {
        return 0;
    }
    i = G.pRoom->nOmodel;
    for (i--; i >= 0; i--)
    {
        pOm = &Ob_model[i];
        if ((pOm->Be_flg & (OM_ENABLED | OM_MV)) && G.Player.nFloor == pOm->nFloor && Oma_ck_front(OM_PL, pOm, 0)
            && Omd_in_check(pPos, pOm, -112, pOm->nFloor))
        {
            G.pGet_on_om = pOm;
            return 1;
        }
    }
    return 0;
}

VOID Om_set_fall_dir(OBJ_MODEL_WORK* pOm)
{
    SHORT Dx;                       // x distance from the player to the object
    SHORT Dz;                       // z distance from the player to the object

    Dx = pOm->M.t[0] - G.Player.Pos_x;
    Dz = pOm->M.t[2] - G.Player.Pos_z;
    if (ABS(Dx) < 900)
    {
        Om_fall_dir_x = 0;
        Om_fall_dir_z = (Dz >> 15) | 1;     // the sign of Dz: -1, or 1 (also for 0)
    }
    else
    {
        Om_fall_dir_z = 0;
        Om_fall_dir_x = (Dx >> 15) | 1;
    }
    Om_fall_old_dir_x = pOm->Cdir.vx;
    Om_fall_old_dir_z = pOm->Cdir.vz;
}

INT Oma_pl_updown_ck(VOID)
{
    SVECTOR V = { 800, 0, 0 };      // step ahead of the player
    VECTOR Pos;                     // the point ahead
    OBJ_MODEL_WORK* pOm;            // object being tested
    INT i;                          // object index
    INT On_om;                      // an object to climb is ahead
    USHORT Hit;                     // result of the collision test at the point

    // the heading rounded to the nearest multiple of 0x400, a quarter turn
    Rot_vector((SHORT)(((USHORT)G.Player.Cdir_y + 0x200) & 0xFC00), &V, &V);
    Pos.vx = V.vx + G.Player.Pos_x;
    Pos.vz = V.vz + G.Player.Pos_z;
    Hit = Sca_get_floor_type(&Pos, 0, G.Player.nFloor);
    On_om = Oma_on_check(&Pos);

    // Hit is the Type of the collision entry there: bit 0, a place to climb up; bit 1, a drop
    if (On_om || (Hit & 1))
    {
        i = G.pRoom->nOmodel;
        for (i--; i >= 0; i--)
        {
            pOm = &Ob_model[i];
            if (pOm->Be_flg & OM_ENABLED)
            {
                if (Omd_in_check(&Pos, pOm, 200, G.Player.nFloor + 1)
                    || Omd_in_check(&Pos, pOm, 200, G.Player.nFloor - 2))
                {
                    return 0;
                }
            }
        }
        G.Player.Routine_1 = 9;
        G.Player.Routine_2 = 1;
        G.Player.Routine_3 = 0;
        if (On_om)
        {
            G.Player.Routine_2 = 0x81;
        }
        return 1;
    }

    i = G.pRoom->nOmodel;
    for (i--; i >= 0; i--)
    {
        pOm = &Ob_model[i];
        if (pOm->Be_flg & OM_ENABLED)
        {
            if (Omd_in_check(&Pos, pOm, 450, G.Player.nFloor - 1))
            {
                return 0;
            }
            if (pOm != G.pOn_om && Omd_in_check(&Pos, pOm, 450, G.Player.nFloor))
            {
                return 0;
            }
        }
    }

    // jump down: off the object stood on, when the point ahead of the player is off it; else
    // where the collision data has a drop
    if ((G.Status_flg & STAT_ON_OBJ) && !Oma_ck_front(OM_PL, G.pOn_om, 1))
    {
        if (Sca_get_ground(&Pos, 1, 8, 0x100) > G.Player.Pos_y)
        {
            G.Player.Routine_2 = 2;
            goto set;
        }
    }
    else if (Hit & 2)
    {
        if (Sca_get_ground(&Pos, 1, G.Player.nFloor, 0x100) > G.Player.Pos_y)
        {
            G.Player.Routine_2 = Hit & 0xE;
set:
            G.Player.Routine_1 = 9;
            G.Player.Routine_3 = 0;
            return 1;
        }
    }
    return 0;
}

INT Oma_Spl_updown_ck(OBJ_MODEL_WORK* pEm)
{
    SVECTOR V = { 800, 0, 0 };      // step ahead of the work
    VECTOR Pos;                     // the point ahead
    OBJ_MODEL_WORK* pOm;            // object being tested
    INT i;                          // object index
    USHORT Sca;                     // result of the collision test at the point

    Rot_vector((SHORT)((pEm->Cdir.vy + 0x200) & 0xFC00), &V, &V);
    Pos.vx = V.vx + pEm->M.t[0];
    Pos.vz = V.vz + pEm->M.t[2];
    Sca = Sca_get_floor_type(&Pos, 0, pEm->nFloor);

    if (Sca & 1)
    {
        i = G.pRoom->nOmodel;
        for (i--; i >= 0; i--)
        {
            pOm = &Ob_model[i];
            if (pOm->Be_flg & OM_ENABLED)
            {
                if (Omd_in_check(&Pos, pOm, pOm->pAt_size->W >> 1, pEm->nFloor + 1)
                    || Omd_in_check(&Pos, pOm, pOm->pAt_size->W >> 1, pEm->nFloor - 2))
                {
                    return 0;
                }
            }
        }
        return 1;
    }

    i = G.pRoom->nOmodel;
    for (i--; i >= 0; i--)
    {
        pOm = &Ob_model[i];
        if (pOm->Be_flg & OM_ENABLED)
        {
            if (Omd_in_check(&Pos, pOm, pEm->pAt_size->W, pEm->nFloor))
            {
                return 0;
            }
            if (Omd_in_check(&Pos, pOm, pEm->pAt_size->W, pEm->nFloor - 1))
            {
                return 0;
            }
        }
    }
    if ((Sca & 2) && Sca_get_ground(&Pos, 1, pEm->nFloor, 0x100) > pEm->M.t[1])
    {
        return 2;
    }
    return 0;
}

INT Omd_in_check(VECTOR* pPos, OBJ_MODEL_WORK* pOm, INT R, UCHAR Floor)
{
    AT_SIZE* pAt;                   // the object's hit size
    LONG Dx;                        // x distance from the rectangle's centre
    LONG Dz;                        // z distance from the rectangle's centre
    LONG W;                         // half width widened by R
    LONG D;                         // half depth widened by R

    if (pOm->nFloor != Floor)
    {
        return 0;
    }
    pAt = pOm->pAt_size;
    Dx = pPos->vx - (pAt->Ofs_x + pOm->M.t[0]);
    Dz = pPos->vz - (pAt->Ofs_z + pOm->M.t[2]);
    W = pAt->W + R;
    D = pAt->D + R;
    if ((ULONG)(Dx + W) <= W * 2)
    {
        return (ULONG)(Dz + D) <= D * 2;
    }
    return 0;
}

VOID Rot_add_matrix(OBJ_MODEL_WORK* pOm, SVECTOR* pAdd)
{
    MATRIX M;                       // the added rotation, then the recovered one
    MATRIX Mt;                      // its transpose
    SVECTOR S;                      // the first column of the object's matrix
    VECTOR V;                       // that column in the recovered frame
    LONG X;                         // element of the third column
    LONG Y;                         // element of the third column
    LONG Z;                         // element of the third column
    LONG Len;                       // squared length of the column, then the sine of the angle about y

    M.t[0] = pOm->M.t[0];
    M.t[1] = pOm->M.t[1];
    M.t[2] = pOm->M.t[2];
    RotMatrix(pAdd, &M);
    MulMatrix2(&M, &pOm->M);

    // find the angles back. RotMatrix builds Rx * Ry * Rz, whose third column is
    // (sin y, -sin x cos y, cos x cos y), with 4096 = 1.0. sin y is read from it divided by
    // the column's squared length, which is about 1.0
    X = pOm->M.m[0][2];
    Y = pOm->M.m[1][2];
    Z = pOm->M.m[2][2];
    Len = X * X;
    Len += Y * Y;
    Len += Z * Z;
    Len = (X << 12) / (Len / 4096);     // from here on Len is the sine of the angle about y
    pOm->Cdir.vx = ratan2(-Y, Z);
    // the cosine is taken as positive, so the angle about y is within a quarter turn of 0
    pOm->Cdir.vy = ratan2(Len, SquareRoot12(0x1000 - Len * Len / 4096));
    pOm->Cdir.vz = 0;

    // z: with x and y known, their rotation is undone (its transpose is its inverse) on the first
    // column of the matrix, which leaves (cos z, sin z, 0)
    M.t[0] = 0;
    M.t[1] = 0;
    M.t[2] = 0;
    RotMatrix(&pOm->Cdir, &M);
    TransposeMatrix(&M, &Mt);
    S.vx = pOm->M.m[0][0];
    S.vy = pOm->M.m[1][0];
    S.vz = pOm->M.m[2][0];
    ApplyMatrix(&Mt, &S, &V);
    pOm->Cdir.vz = ratan2(V.vy, V.vx);
}

INT Oma_pl_step_ck(OBJ_MODEL_WORK* pEm)
{
    SVECTOR V = { 740, 0, 0 };      // step ahead of the work
    VECTOR Pos;                     // the point ahead
    OBJ_MODEL_WORK* pOm;            // object being tested
    INT i;                          // object index

    if (G.Status_flg & STAT_ON_OBJ)
    {
        V.vx -= 450;    // look 290 ahead when standing on an object
    }
    Rot_vector(pEm->Cdir.vy, &V, &V);
    Pos.vx = V.vx + pEm->M.t[0];
    Pos.vz = V.vz + pEm->M.t[2];

    if (G.Status_flg & STAT_ON_OBJ)
    {
        // Flags bit 16: the room objects are left out
        if (pEm->M.t[1] == Sca_get_ground(&Pos, 0, 8, 0x10100))
        {
            pEm->Routine_1 = 0xD;
            pEm->Routine_2 = 0;
        }
    }
    else
    {
        i = G.pRoom->nOmodel;
        for (i--; i >= 0; i--)
        {
            pOm = &Ob_model[i];
            if (pOm->Be_flg & OM_ENABLED)
            {
                if ((pOm->Be_flg & OM_MV) && Omd_in_check(&Pos, pOm, -260, pEm->nFloor - 1))
                {
                    G.pGet_on_om = pOm;
                    pEm->Routine_1 = 0xD;
                    pEm->Routine_2 = 1;
                    return;     // no value
                }
            }
        }
    }
}
