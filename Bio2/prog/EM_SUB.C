/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\EM_SUB.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
// selects the parameter lists in EM_SUB.H
#define EM_SUB_C
#include "EM_SUB.H"
#include "CUT.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "PL_WEP.H"
#include "ROOM.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"
#include "VIEW.H"

INT Direction_ck(SHORT Hontai_x, SHORT Hontai_z, SHORT Target_x, SHORT Target_z)
{
    LONG XX;                        // x difference
    LONG ZZ;                        // z difference
    SHORT Kakudo;                   // the direction

    XX = Target_x - Hontai_x;
    ZZ = Target_z - Hontai_z;

    // headings turn from +x toward -z. This is the result when the x difference is 0
    Kakudo = (0 < ZZ) ? 0xC00 : 0x400;

    if (XX)
    {
        // catan takes the tangent with 4096 = 1.0 and covers only half a turn, so the sign
        // of the x difference selects the half; the angle is negated because +z is 0xC00
        Kakudo = catan((ZZ << 12) / XX);
        return (((XX < 0) ? 0x800 : 0x1000) - Kakudo) & 0xFFF;
    }

    return Kakudo;
}

INT Cdir_ck(ENEMY_WORK* pT)
{
    // adding a quarter turn moves the range [-0x400, 0x400) to [0, 0x800), so that one
    // unsigned comparison tests both ends; the functions below use the same form
    return (((pT->Cdir_y - G.pEm->Cdir_y) + 0x400) & 0xFFF) < 0x800;
}

INT Cdir_ck2(ENEMY_WORK* pEm, SHORT x, SHORT z)
{
    SHORT Dir;                      // direction from x/z to pEm

    Dir = Direction_ck(x, z, (SHORT)pEm->Pos_x, (SHORT)pEm->Pos_z);
    return (((Dir - pEm->Cdir_y) + 0x400) & 0xFFF) < 0x800;
}

LONG Goto00_len_ck(SHORT Len, INT Add_dir, VECTOR* pPos)
{
    LONG Dist;                      // distance, bit 31 the result flag
    LONG Dz;                        // z difference

    Dist = pPos->vx - G.pEm->Pos_x;
    Dz = pPos->vz - G.pEm->Pos_z;
    Dist = SquareRoot0(Dist * Dist + Dz * Dz);
    if (Len < Dist)
    {
        return Dist;
    }
    if (((Add_dir + (Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, pPos->vx, pPos->vz)
                     - (USHORT)G.pEm->Cdir_y)) & 0xFFF) < (SHORT)Add_dir * 2)
    {
        Dist |= 0x80000000;
    }
    return Dist;
}

VOID Goto00(VECTOR* pPos, SHORT Add_dir)
{
    UCHAR Unused[8];                // unused
    SHORT Dir;                      // direction to pPos
    USHORT Sa;                      // remaining angle plus Add_dir
    LONG Step;                      // Direction_ck result, then Add_dir as a long
    ULONG Sh;                       // Add_dir in the upper halfword, for its sign

    Step = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, pPos->vx, pPos->vz);
    Dir = Step;
    Sh = (ULONG)Add_dir << 16;
    Step = (LONG)Sh >> 16;
    if ((LONG)Sh < 0)
    {
        Add_dir = -Step;
        Dir = (Dir + 0x800) & 0xFFF;
    }

    // within Add_dir of the target: take its direction. Otherwise Sa modulo one turn is the
    // remaining angle plus Add_dir; up to half a turn the net change is +Add_dir, above it
    // -Add_dir
    Sa = Add_dir + (Dir - G.pEm->Cdir_y);
    if ((Sa & 0xFFF) < Add_dir * 2)
    {
        G.pEm->Cdir_y = Dir;
    }
    else
    {
        G.pEm->Cdir_y -= Add_dir;
        if ((Sa & 0xFFF) < 0x801)
        {
            G.pEm->Cdir_y += (Add_dir + Add_dir);
        }
    }
}

INT Goto00_ck(VECTOR* pPos, INT Turn)
{
    SHORT Dir;                      // direction to pPos
    ULONG Ang_err;                  // remaining angle plus Turn
    INT Add_dir;                    // Turn as a short

    Dir = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, pPos->vx, pPos->vz);
    Ang_err = (USHORT)(Turn + (Dir - G.pEm->Cdir_y)) & 0xFFF;
    Add_dir = (SHORT)Turn;
    if ((LONG)Ang_err >= Add_dir * 2)
    {
        if (Ang_err > 0x800)
        {
            return (SHORT)-Add_dir;
        }
        else
        {
            return Add_dir;
        }
    }
    return 0;
}

INT Goto01_ck(INT Dir, INT Turn)
{
    ULONG Rot;                      // remaining angle plus Turn
    INT Add_dir;                    // Turn as a short

    Rot = (Turn + (Dir - (USHORT)G.pEm->Cdir_y)) & 0xFFF;
    Add_dir = (SHORT)Turn;
    if ((LONG)Rot >= Add_dir * 2)
    {
        if (Rot > 0x800)
        {
            return (SHORT)-Add_dir;
        }
        else
        {
            return Add_dir;
        }
    }
    return 0;
}

VOID Goto00_xz(SHORT x, SHORT z, SHORT Add_dir)
{
    UCHAR Unused[8];                // unused
    SHORT Dir;                      // direction to x/z
    USHORT Sa;                      // remaining angle plus Add_dir
    LONG Step;                      // Direction_ck result, then Add_dir as a long
    ULONG Sh;                       // Add_dir in the upper halfword, for its sign

    Step = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, x, z);
    Dir = Step;
    Sh = (ULONG)Add_dir << 16;
    Step = (LONG)Sh >> 16;
    if ((LONG)Sh < 0)
    {
        Add_dir = -Step;
        Dir = (Dir + 0x800) & 0xFFF;
    }

    // the same steering as in Goto00
    Sa = Add_dir + (Dir - G.pEm->Cdir_y);
    if ((Sa & 0xFFF) < Add_dir * 2)
    {
        G.pEm->Cdir_y = Dir;
    }
    else
    {
        G.pEm->Cdir_y -= Add_dir;
        if ((Sa & 0xFFF) < 0x801)
        {
            G.pEm->Cdir_y += (Add_dir + Add_dir);
        }
    }
}

INT Goto00_xz_ck(SHORT x, SHORT z, SHORT Add_dir)
{
    SHORT Dir;                      // direction to x/z
    ULONG Ang_err;                  // remaining angle plus Add_dir

    Dir = Direction_ck(G.pEm->Pos_x, G.pEm->Pos_z, x, z);
    Ang_err = (USHORT)(Add_dir + (Dir - G.pEm->Cdir_y)) & 0xFFF;
    if ((LONG)Ang_err >= Add_dir * 2)
    {
        if (Ang_err > 0x800)
        {
            return (SHORT)-Add_dir;
        }
        else
        {
            return Add_dir;
        }
    }
    return 0;
}

VOID Set_base_pos(ENEMY_WORK* pEm)
{
    MATRIX m;                       // rotation by the heading
    SVECTOR sv;                     // null point of the frame
    SVECTOR* pSv;                   // sv's address
    MATRIX* pM;                     // m's address

    pSv = &sv;
    pM = &m;
    get_null_pos(G.pEm, (UCHAR*)G.pEm->pKan_t_ptr, G.pEm->pSeq_t_ptr, pSv);
    m = GsIDMATRIX;
    RotMatrixY(G.pEm->Cdir_y, pM);
    ApplyMatrixSV(pM, pSv, pSv);
    // position = base + turned null point (Null_pos_set), solved for the base
    G.pEm->Base_pos_x = (USHORT)G.pEm->Pos_x - sv.vx;
    G.pEm->Base_pos_z = (USHORT)G.pEm->Pos_z - sv.vz;
    pEm->Base_pos_x = G.pEm->Base_pos_x;
    pEm->Base_pos_z = G.pEm->Base_pos_z;
}

VOID Null_pos_set(ENEMY_WORK* pEm, UCHAR* Kan, ULONG* Seq)
{
    MATRIX m;                       // rotation by the heading
    SVECTOR sv;                     // null point of the frame
    SVECTOR* pSv;                   // sv's address
    MATRIX* pM;                     // m's address

    pSv = &sv;
    pM = &m;
    get_null_pos(pEm, Kan, Seq, pSv);
    m = GsIDMATRIX;
    RotMatrixY(pEm->Cdir_y, pM);
    ApplyMatrixSV(pM, pSv, pSv);
    pEm->Pos_x = pEm->Base_pos_x + sv.vx;
    pEm->Pos_z = pEm->Base_pos_z + sv.vz;
}

VOID get_null_pos(ENEMY_WORK* pEm, UCHAR* Kan, ULONG* Seq, SVECTOR* pSv)
{
    ULONG* pSeq_ptr;                // frame word
    UCHAR* Bone_adr;                // frame record
    ULONG Ws;                       // frame record size in bytes
    ULONG Mask;                     // upper halfword mask
    UCHAR Unused[8];                // unused

    pEm = G.pEm;
    Mask = 0xFFFF0000;
    // the motion data layout is described at KAN_HEAD (JOINT.H). The high half of the skeleton
    // header's first word is Data_ofs, the frame records; that of a sequence entry is the
    // offset of the motion's frame words
    Bone_adr = Kan + ((*(ULONG*)Kan & Mask) >> 16);
    pSeq_ptr = Seq + pEm->Move_no;
    pSeq_ptr = (ULONG*)((UCHAR*)Seq + ((*pSeq_ptr & Mask) >> 16)) + pEm->Move_cnt;
    Ws = ((ULONG*)Kan)[1] >> 16;    // frame record size in bytes
    // a frame record starts with the first part's position and then the null point, 3 SHORTs
    // each, so the null point's x and z are SHORTs 3 and 5
    if (!(*pSeq_ptr & 0x8000))
    {
        Bone_adr += (Ws >> 2) * (*pSeq_ptr & 0xFFF) * 4;
        pSv->vx = (((ULONG*)Bone_adr)[1] & Mask) >> 16;
        pSv->vz = (((ULONG*)Bone_adr)[2] & Mask) >> 16;
    }
    else
    {
        while (*pSeq_ptr & 0x8000)
        {
            pSeq_ptr++;
        }
        Bone_adr += (Ws >> 2) * (*pSeq_ptr & 0xFFF) * 4;
        pSv->vx = ((USHORT*)Bone_adr)[3];
        pSv->vz = ((USHORT*)Bone_adr)[5];
    }
}

INT Rnd(VOID)
{
    WORK_LH Work;                   // the random state as two bytes
    USHORT c;                       // bits 7-14 of the state
    ULONG* p = &G.Random;           // the random state

    Work.l = *p;
    // bits 7-14 of the old state are added to its low byte and become its high byte
    Work.hi.low += (c = (Work.l >> 7) & 0xFF);
    Work.hi.h = c;
    *p = Work.l;

    return Work.hi.low;
}

VOID Kage_work_set(SHORT Off_x, SHORT Off_z, SHORT Half_x, SHORT Half_z, KAGE_WORK* pK, ULONG Color)
{
    *(ULONG*)&pK->Prim[0].r0 = Color;
    SetPolyFT4(&pK->Prim[0]);
    SetSemiTrans(&pK->Prim[0], 1);
    // an 8-bit texture page, blend rate 2: background - quad
    pK->Prim[0].tpage = GetTPage(1, 2, (G.Player.Tpage - 0xF) * 0x40, 0x100);
    pK->Prim[0].clut = GetClut(0, G.Player.Clut + 0x1E1);
    pK->Prim[0].u0 = 0x2C;
    pK->Prim[0].v0 = 0xE1;
    pK->Prim[0].u1 = 0x45;
    pK->Prim[0].v1 = 0xE1;
    pK->Prim[0].u2 = 0x2C;
    pK->Prim[0].v2 = 0xFE;
    pK->Prim[0].u3 = 0x45;
    pK->Prim[0].v3 = 0xFE;
    pK->Off_x = Off_x;
    pK->Off_z = Off_z;
    pK->Half_x = Half_x;
    pK->Half_z = Half_z;
    Memcpy(&pK->Prim[1], &pK->Prim[0], 0x28);
}

VOID MulKage(KAGE_WORK* pK, INT Ground)
{
    MATRIX Rot_m;                   // shadow rotation and position
    MATRIX Mat;                     // screen matrix
    SVECTOR Sv0;                    // shadow offset, then the first corner
    SVECTOR Sv1;                    // rotated offset, then the second corner
    SVECTOR Sv2;                    // third corner
    SVECTOR Sv3;                    // fourth corner
    LONG Dp;                        // depth cue value, not used
    ULONG Otz;                      // ordering table depth
    SHORT Hx;                       // half width

    Rot_m = GsIDMATRIX;
    RotMatrixY(G.pEm->Cdir_y, &Rot_m);

    setVector(&Sv0, pK->Off_x, 0, pK->Off_z);
    ApplyMatrixSV(&Rot_m, &Sv0, &Sv1);

    Rot_m.t[0] = Sv1.vx + G.pEm->Pos_x;
    Rot_m.t[1] = (SHORT)Ground;
    Rot_m.t[2] = Sv1.vz + G.pEm->Pos_z;
    CompM(&GsWSMATRIX, &Rot_m, &Mat);
    SetRotMatrix(&Mat);
    SetTransMatrix(&Mat);

    // the corners (-x, +z), (+x, +z), (-x, -z), (+x, -z). The negative edges are at
    // -(half size + 2), because ~v is -v - 1
    Hx = pK->Half_x;
    setVector(&Sv0, ~Hx - 1, 0, pK->Half_z);
    Sv1 = Sv0;
    Sv1.vx = Hx;
    Sv2 = Sv0;
    Sv2.vz = ~pK->Half_z - 1;
    Sv3 = Sv2;
    Sv3.vx = Hx;

    if (Hit_ck_point4(&G.pEm->Pos_x, G.Cccut))
    {
        Otz = RotAverage4(&Sv0, &Sv1, &Sv2, &Sv3,
                          (LONG*)&pK->Prim[G.Cbuf_id].x0, (LONG*)&pK->Prim[G.Cbuf_id].x1,
                          (LONG*)&pK->Prim[G.Cbuf_id].x2, (LONG*)&pK->Prim[G.Cbuf_id].x3,
                          &Dp, &Dp);
        addPrim(&G.Ot1[G.Cbuf_id][Otz >> 4], &pK->Prim[G.Cbuf_id]);
    }
}

VOID Em_seq_sound(VOID)
{
    USHORT Bits;                    // sound flags left
    INT i;                          // sound number

    i = 0;
    for (Bits = *G.pEm->pNow_seq >> 22; Bits; Bits >>= 1)
    {
        if (Bits & 1)
        {
            Snd_se_enem((UCHAR)i);
        }
        i++;
    }
}

VOID Rbj_set(VOID)
{
    ULONG* pRbj;                    // room motion data
    ULONG* pRbj_rec;                // one record
    LONG* pKan_ofs;                 // next skeleton data offset
    LONG* pSeq_ofs;                 // next sequence data offset
    ULONG Flg_bits;                 // works the record is for
    UCHAR Em_no;                    // enemy slot
    UCHAR Rec_cnt;                  // records left

    pRbj = G.pRoom->pRbj;
    Em_no = 0;
    if (pRbj != 0)
    {
        // the data starts with the offset of a table and the number of records. The table
        // has two offsets per record, all from the start of the data: one to a mask word
        // followed by skeleton data, and one to the sequence data
        Rec_cnt = (UCHAR)pRbj[1];
        pKan_ofs = (LONG*)((UCHAR*)pRbj + pRbj[0]);
        pSeq_ofs = pKan_ofs + 1;
        do
        {
            pRbj_rec = (ULONG*)((UCHAR*)pRbj + *pKan_ofs);
            Flg_bits = *pRbj_rec;
            if (Flg_bits & 1)
            {
                G.Player.pRoom_kan_t_ptr = (KAN_HEAD*)(pRbj_rec + 1);
                G.Player.pRoom_seq_t_ptr = (ULONG*)((UCHAR*)pRbj + *pSeq_ofs);
            }
            Flg_bits >>= 1;
            while (Flg_bits)
            {
                if (Flg_bits & 1)
                {
                    G.Enemy[Em_no].pRoom_kan_t_ptr = (KAN_HEAD*)(pRbj_rec + 1);
                    G.Enemy[Em_no].pRoom_seq_t_ptr = (ULONG*)((UCHAR*)pRbj + *pSeq_ofs);
                }
                Flg_bits >>= 1;
                Em_no++;
            }
            pSeq_ofs += 2;
            pKan_ofs += 2;
        } while (--Rec_cnt);
    }
}

VOID Rot_neck_em(VOID)
{
    SVECTOR Rot;                    // rotation toward the target
    PARTS_W* p;                     // neck part of G.pEm
    SHORT Dy;                       // turn per call, about y and then about z
    INT Dz;                         // turn wanted about Y, relative to the heading
    SHORT Chk;                      // remaining angle plus the step
    SHORT Lim;                      // largest turn

    if (G.pEm->Neck_flg & NECK_FLG_DISABLE)
    {
        return;
    }
    p = &G.pEm->pSin_parts_ptr[G.pEm->Neck_no];
    Neck_Dir_ZY(p->Workm.t, G.Player.pSin_parts_ptr[G.Player.Neck_no].Workm.t, &Rot,
                 G.pEm->Cdir_y);
    if (G.pEm->Neck_flg & NECK_FLG_LOCK_BODY_YAW)
    {
        Rot.vy = G.pEm->Cdir_y + p->Cdir.vy;
        Rot.vz = 0;
    }

    // yaw: limit the wanted heading to within L_rot_y of the work's heading
    Dy = p->Free.Neck.Add_dir_y;
    Lim = p->Free.Neck.L_rot_y;
    Dz = Rot.vy - G.pEm->Cdir_y;
    if (((Dz + Lim) & 0xFFF) > Lim * 2)
    {
        if (Dz & 0x800)
        {
            Rot.vy = G.pEm->Cdir_y - Lim;
        }
        else
        {
            Rot.vy = G.pEm->Cdir_y + Lim;
        }
    }

    // N_rot_y is the turn kept from call to call, added to the motion's angle. Move it one
    // step toward the wanted heading, or set it exactly when that is within a step
    Chk = (Dy + (Rot.vy - (G.pEm->Cdir_y + p->Cdir.vy + p->Free.Neck.N_rot_y))) & 0xFFF;
    p->Free.Neck.N_rot_y -= Dy;
    if (!(Chk & 0x800))
    {
        p->Free.Neck.N_rot_y += (Dy + Dy);
    }
    if (Chk < Dy * 2)
    {
        p->Free.Neck.N_rot_y = Rot.vy - (G.pEm->Cdir_y + p->Cdir.vy);
    }

    // pitch, about z: the same with Add_dir_z, L_rot_z and N_rot_z; the wanted angle is not
    // relative to the heading
    Dy = p->Free.Neck.Add_dir_z;
    p->Cdir.vy += p->Free.Neck.N_rot_y;

    Lim = p->Free.Neck.L_rot_z;
    if (((Rot.vz + Lim) & 0xFFF) > Lim * 2)
    {
        if (Rot.vz & 0x800)
        {
            Rot.vz = -Lim;
        }
        else
        {
            Rot.vz = Lim;
        }
    }

    Chk = (Dy + (Rot.vz - (p->Cdir.vz + p->Free.Neck.N_rot_z))) & 0xFFF;
    p->Free.Neck.N_rot_z -= Dy;
    if (!(Chk & 0x800))
    {
        p->Free.Neck.N_rot_z += (Dy + Dy);
    }
    if (Chk < Dy * 2)
    {
        p->Free.Neck.N_rot_z = Rot.vz - p->Cdir.vz;
    }
    p->Cdir.vz += p->Free.Neck.N_rot_z;

    // the added turns go into the matrix only; Cdir gets the motion's angles back
    RotMatrix(&p->Cdir, &p->M);
    p->Cdir.vy -= p->Free.Neck.N_rot_y;
    p->Cdir.vz -= p->Free.Neck.N_rot_z;
}

UCHAR Em_id_count(UCHAR Id)
{
    UCHAR i;                        // enemy slot
    UCHAR Cnt;                      // enemies found

    Cnt = 0;
    for (i = 0; i < G.Enemy_num; i++)
    {
        if (G.Enemy[i].Id == Id && G.Enemy[i].Life >= 0)
        {
            Cnt++;
        }
    }
    return Cnt;
}

UCHAR Em_first_no(VOID)
{
    UCHAR i;                        // enemy slot

    for (i = 0; i < 20; i++)
    {
        if (G.Enemy[i].Be_flg & 1)
        {
            return i;
        }
    }
}
