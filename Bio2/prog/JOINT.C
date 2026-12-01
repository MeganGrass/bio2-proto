/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\JOINT.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include "DEF\GTE.H"
#include "JOINT.H"
#include "CUT.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "PLAYER.H"
#include "VIEW.H"

// the unit matrix, under LIBGS's name (LIBGS.H declares it)
MATRIX GsIDMATRIX =
{
    { { 4096, 0, 0 }, { 0, 4096, 0 }, { 0, 0, 4096 } },
    { 0, 0, 0 }
};

// unused
LONG Joint_data_unk = 0;

ULONG PartsWork_set(ENEMY_WORK* pEm, ULONG Work_top)
{
    pEm->Parts_num = pEm->pTmd[-1] >> 1;
    pEm->pSin_parts_ptr = (PARTS_W*)Work_top;
    return Work_top + pEm->Parts_num * 0xAC;
}

ULONG* PartsWork_link(ENEMY_WORK* pEm, ULONG* pPacket)
{
    PARTS_W* pTop;                    // first part
    PARTS_W* pParts;                  // part being set up
    PARTS_HEAD Head;                // initial values of PARTS_W's members Model to pSuper
    KAN_HEAD* pKan;                 // skeleton data header
    ULONG* pTree;                   // next child table entry
    UCHAR* pTmd;                    // TMD object entries of the part
    UCHAR* pChild;                  // next child number
    SHORT Link_num;                 // parts with a child entry left
    ULONG Num;                      // parts left
    ULONG Child_num;                // children left
    MATRIX* pSuper;                 // the parent matrix kept over the copy
    PARTS_W* pOya;                    // the parent kept over the copy
    LONG No;                        // part number
    UCHAR* pTree_top;               // start of the child table
    SVECTOR3* pPos;                 // next part position

    No = 0;
    Num = pEm->Parts_num;
    pParts = pEm->pSin_parts_ptr;
    pKan = pEm->pKan_t_ptr;
    pTmd = (UCHAR*)pEm->pTmd;
    pPos = (SVECTOR3*)(pKan + 1);
    Link_num = pKan->Parts_cnt;
    pTree_top = (UCHAR*)((pKan->Link_ofs & 0xFFFC) + (ULONG)pKan);
    pTree = (ULONG*)pTree_top;

    // the values every part starts with
    Head.Workm = GsIDMATRIX;
    Head.M = GsIDMATRIX;
    Head.Model.Attribute = 0;
    Head.Poly_rgb = 0x808080;
    Head.pSuper = 0;
    Head.Cdir.vx = 0;
    Head.Cdir.vy = 0;
    Head.Cdir.vz = 0;

    // the first part hangs on the work itself
    pParts->pSuper = (MATRIX*)pEm->M;
    pParts->pOya_parts = (PARTS_W*)pEm;
    pTop = pParts;

    while (Num-- != 0)
    {
        // keep the parent links, which an earlier part's child list may already have set
        pSuper = pParts->pSuper;
        pOya = pParts->pOya_parts;
        *(PARTS_HEAD*)&pParts->Model = Head;
        pParts->pSuper = pSuper;
        pParts->pOya_parts = pOya;
        pParts->Be_flg = 1;
        *(SHORT*)&pParts->Workm.t[0] = 0;
        pParts->Parts_no = No;
        // TMD object entries are 0x1C bytes; a part has two: its triangles, then its quadrangles
        pParts->Model.pTmd = (TMD_HEAD*)pTmd;
        pParts->Model.pTmd2 = (TMD_HEAD*)(pTmd + 0x1C);
        pPacket = PresetObjectGT3_neo(&pParts->Model, pPacket);
        pPacket = PresetObjectGT4_neo(&pParts->Model, pPacket);
        pParts->Spd_x = pParts->M.t[0] = pPos->x;
        pParts->Spd_y = pParts->M.t[1] = pPos->y;
        pParts->Spd_z = pParts->M.t[2] = pPos->z;
        pPos++;

        // a part of the skeleton: become the parent of every child its table entry lists
        if (Link_num != 0)
        {
            pChild = pTree_top + (*pTree >> 16);
            Child_num = *pTree & 0xFFFF;

            while (Child_num-- != 0)
            {
                pTop[*pChild].pSuper = &pParts->Workm;
                pTop[*pChild].pOya_parts = pParts;
                pChild++;
            }

            pTree++;
            Link_num--;
        }
        else
        {
            // a part beyond the skeleton is attached to nothing
            pParts->pSuper = &GsIDMATRIX;
            pParts->pOya_parts = 0;
        }

        pParts++;
        pTmd += 0x38;
        No++;
    }

    return pPacket;
}

VOID Joint_trans2(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;                  // part
    VECTOR v;                       // scale of the whole work
    UCHAR i;                        // parts left

    pParts = pEm->pSin_parts_ptr;
    // the work's M and Pos_x to Pos_z form the MATRIX that the first part hangs on
    RotMatrix((SVECTOR*)&G.pEm->Cdir_x, (MATRIX*)G.pEm->M);

    if (pEm->Be_flg & 0x800)
    {
        v.vx = G.pEm->Size;
        v.vy = G.pEm->Size;
        v.vz = G.pEm->Size;
        ScaleMatrix((MATRIX*)G.pEm->M, &v);
    }

    Set_light(&G.pEm->Pos_x);
    SetColorMatrix(&Shitai_color_mat);
    i = pEm->Parts_num;

    if (Hit_ck_point4(&G.pEm->Pos_x, G.Cccut))
    {
        while (i-- != 0)
        {
            ko_joint_trans2(pParts);
            pParts++;
        }
    }
    else
    {
        while (i-- != 0)
        {
            ko_joint_trans3(pParts);
            pParts++;
        }
    }
}

VOID ko_joint_trans2(PARTS_W* pParts)
{
    MATRIX lm;                      // light matrix, then the screen matrix
    VECTOR sv;                      // scale
    MATRIX* pSuper = pParts->pSuper;  // parent matrix
    MATRIX* wm = &pParts->Workm;    // world matrix of the part

    if (!(pParts->Be_flg & 0x40))
    {
        CompM(pSuper, &pParts->M, wm);
    }

    // recompose with the position relative to the parent scaled by the parent's Size
    if (pParts->Be_flg & 0x800)
    {
        lm = pParts->M;
        lm.t[0] = (pParts->pOya_parts->Size_x * pParts->M.t[0]) >> 12;
        lm.t[1] = (pParts->pOya_parts->Size_y * pParts->M.t[1]) >> 12;
        lm.t[2] = (pParts->pOya_parts->Size_z * pParts->M.t[2]) >> 12;

        if (!(pParts->Be_flg & 0x40))
        {
            CompM(pSuper, &lm, wm);
        }
    }

    if (pParts->Be_flg & 0x20)
    {
        Parts_down(pParts, wm);
    }

    // turn the light directions into the part's own space, where its normals are
    MulMatrix0(&Shitai_light_mat, wm, &lm);
    SetLightMatrix(&lm);

    // light directions from the part's own position; the colour matrix in the GTE is not
    // loaded again, so it stays that of the work. Then the work's lights are set back
    if (pParts->Be_flg & 0x1000)
    {
        Set_light(pParts->Workm.t);
        MulMatrix0(&Shitai_light_mat, wm, &lm);
        SetLightMatrix(&lm);
        Set_light(&G.pEm->Pos_x);
    }

    // from here lm is the part's local-to-screen transform
    CompM(&GsWSMATRIX, wm, &lm);

    if (pParts->Be_flg & 0x400)
    {
        sv.vx = pParts->Size_x;
        sv.vy = pParts->Size_y;
        sv.vz = pParts->Size_z;
        ScaleMatrix(&lm, &sv);
    }

    // scale applied after the part's rotation, so along the world axes: world rotation
    // becomes S * R, the world position is kept, and the view is composed again
    if (pParts->Be_flg & 0x2000)
    {
        sv.vx = pParts->Size_x;
        sv.vy = pParts->Size_y;
        sv.vz = pParts->Size_z;
        lm = GsIDMATRIX;
        ScaleMatrix(&lm, &sv);
        MulMatrix0(&lm, wm, &lm);
        *(VECTOR*)lm.t = *(VECTOR*)wm->t;
        CompM(&GsWSMATRIX, &lm, &lm);
    }

    SetRotMatrix(&lm);
    SetTransMatrix(&lm);

    if (pParts->Be_flg & 1)
    {
        if (!(pParts->Be_flg & 0x18))
        {
            SortGT3_neo(pParts->Model.pTmd, pParts->Model.pPacket + G.Cbuf_id, (CVECTOR*)&pParts->Poly_rgb, 0);
            SortGT4_neo(pParts->Model.pTmd2, pParts->Model.pPacket2 + G.Cbuf_id, (CVECTOR*)&pParts->Poly_rgb, 0);

            if (pParts->Be_flg & 0x80)
            {
                Model_color_plus(&pParts->Model, pParts->Free.Color.Color1, pParts->Free.Color.Color2);
            }
        }
        else if (pParts->Be_flg & 8)
        {
            Bomb_Parts_SortGT3(pParts->Model.pTmd, pParts->Model.pPacket + G.Cbuf_id, pParts);
            Bomb_Parts_SortGT4(pParts->Model.pTmd2, pParts->Model.pPacket2 + G.Cbuf_id, pParts);
            Parts_bomb(pParts);
        }
        else if (pParts->Be_flg & 0x10)
        {
            Ryu_Parts_SortGT3(pParts->Model.pTmd, pParts->Model.pPacket + G.Cbuf_id, (CVECTOR*)&pParts->Poly_rgb, pParts);
            Ryu_Parts_SortGT4(pParts->Model.pTmd2, pParts->Model.pPacket2 + G.Cbuf_id, (CVECTOR*)&pParts->Poly_rgb, pParts);
            Parts_ryu(pParts);
        }
    }
}

VOID Joint_pos_trans(ENEMY_WORK* pEm)
{
    PARTS_W* pParts;                  // part
    VECTOR v;                       // scale of the whole work
    UCHAR i;                        // parts left

    pParts = pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&G.pEm->Cdir_x, (MATRIX*)G.pEm->M);

    if (pEm->Be_flg & 0x800)
    {
        v.vx = G.pEm->Size;
        v.vy = G.pEm->Size;
        v.vz = G.pEm->Size;
        ScaleMatrix((MATRIX*)G.pEm->M, &v);
    }

    i = pEm->Parts_num;

    while (i-- != 0)
    {
        pParts->Be_flg = 1;
        pParts->Poly_rgb = 0x808080;
        ko_joint_pos(pParts);
        pParts++;
    }
}

VOID ko_joint_trans3(PARTS_W* pParts)
{
    MATRIX unused;                  // unused
    MATRIX* pSuper = pParts->pSuper;  // parent matrix
    MATRIX* wm = &pParts->Workm;    // world matrix of the part

    if (!(pParts->Be_flg & 0x40))
    {
        CompM(pSuper, &pParts->M, wm);
    }

    if (pParts->Be_flg & 0x20)
    {
        Parts_down(pParts, wm);
    }

    if (pParts->Be_flg & 1)
    {
        if (!(pParts->Be_flg & 0x18))
        {
            if (pParts->Be_flg & 0x80)
            {
                Model_color_plus(&pParts->Model, pParts->Free.Color.Color1, pParts->Free.Color.Color2);
            }
        }
        else if (pParts->Be_flg & 8)
        {
            Parts_bomb(pParts);
        }
        else if (pParts->Be_flg & 0x10)
        {
            Parts_ryu(pParts);
        }
    }
}

VOID Parts_down(PARTS_W* pParts, MATRIX* wm)
{
    wm->t[0] += pParts->Spd_x;
    pParts->Spd_y += pParts->Timer1;
    wm->t[1] += pParts->Spd_y;
    wm->t[2] += pParts->Spd_z;

    // y points down: below the ground, put the part on it and bounce with 1/8 of the speed
    if (G.pEm->Ground < wm->t[1])
    {
        wm->t[1] = G.pEm->Ground;
        pParts->Spd_y = (SHORT)(pParts->Spd_y * -1) >> 3;

        if (pParts->Be_flg & 0x10)
        {
            // flatten it: no height, and about 2.4 times as wide in x and 2 times in z
            pParts->Be_flg |= 0x2000;
            pParts->Size_x = 10000;
            pParts->Size_z = 8000;
            pParts->Size_y = 0;
            pParts->Be_flg &= ~0x10;
        }
    }

    // tests for height 0, not for G.pEm->Ground
    if (pParts->Spd_y == 0 && wm->t[1] == 0)
    {
        *(SHORT*)&pParts->Workm.t[0] = 1;
        pParts->Be_flg &= ~1;
    }

    // spin: wm * Rz(unk82), a turn about the part's own z axis
    if (pParts->unk82)
    {
        MATRIX m = GsIDMATRIX;      // z rotation

        pParts->unk82 += pParts->unk76;
        RotMatrixZ(pParts->unk82, &m);
        MulMatrix0(wm, &m, wm);
    }
}

VOID Parts_bomb(PARTS_W* pParts)
{
    pParts->Free.Bomb.V0_y += pParts->Free.Bomb.G;
    pParts->Workm.t[1] += pParts->Free.Bomb.V0_y;

    if (pParts->Free.Bomb.Cnt0 > 0x1C)
    {
        pParts->Be_flg = 0;
    }
}

VOID Parts_ryu(PARTS_W* pParts)
{
    USHORT Count;                   // R_timer before this step

    Count = pParts->Free.Ryu.R_timer;
    pParts->Free.Ryu.R_timer = Count - 1;

    if (Count == 0)
    {
        pParts->Free.Ryu.Gt3_gy = 0;
        pParts->Free.Ryu.Gt4_gy = 0;

        if (pParts->Free.Ryu.Down_flg)
        {
            // start a fall from rest with gravity 20. The XOR toggles flags 0x1000 (own
            // light), 0x40 (keep the world matrix), 0x20 (falling) and 0x2, setting those
            // that were clear
            pParts->Timer1 = 0x14;
            pParts->unk82 = 0;
            pParts->unk76 = 8;
            pParts->Spd_x = 0;
            pParts->Spd_y = 0;
            pParts->Spd_z = 0;
            pParts->Be_flg ^= 0x1062;
        }
    }
}

VOID ko_joint_pos(PARTS_W* pParts)
{
    MATRIX unused;                  // unused
    MATRIX* pSuper = pParts->pSuper;  // parent matrix
    MATRIX* wm = &pParts->Workm;    // world matrix of the part

    if (!(pParts->Be_flg & 0x40))
    {
        CompM(pSuper, &pParts->M, wm);
    }
}

VOID Parts_pos_set(ENEMY_WORK* pEm)
{
    SHORT* pOfs;                    // next position of the skeleton data
    PARTS_W* pP;                   // part
    UCHAR n;                        // parts left

    pOfs = (SHORT*)pEm->pKan_t_ptr;
    n = pEm->Parts_num;
    pP = pEm->pSin_parts_ptr;
    pOfs += 4;
    while (n-- != 0)
    {
        pP->M.t[0] = *pOfs++;
        pP->M.t[1] = *pOfs++;
        pP->M.t[2] = *pOfs++;
        pP++;
    }
}

ULONG Joint_move(KAN_HEAD* pKan, ULONG* pSeq, ULONG rev, SHORT rate)
{
    ENEMY_WORK* pEm;                // the current work
    ULONG Head;                     // sequence entry: frame count and list offset
    ULONG Num;                      // frames of the motion
    ULONG Ret;                      // result of J_seq or J_seq_hokan
    ULONG* pFrame;                  // frame word

    pEm = G.pEm;
    // the motion's sequence entry, then its frame word (layout at KAN_HEAD, JOINT.H)
    pFrame = pSeq + pEm->Move_no;
    Head = *pFrame;
    Num = Head & 0xFFFF;

    if (rev)
    {
        pFrame = (ULONG*)((UCHAR*)pSeq + (*pFrame >> 16) + (Num - pEm->Move_cnt - 1) * 4);
    }
    else
    {
        pFrame = (ULONG*)((UCHAR*)pSeq + (*pFrame >> 16) + pEm->Move_cnt * 4);
    }

    pEm->pNow_seq = pFrame;

    if (!(*pFrame & 0x8000))
    {
        Ret = J_seq(pKan, pSeq, pFrame, Num, rate);
    }
    else
    {
        Ret = J_seq_hokan(pKan, pSeq, rev, rate);
    }

    return Ret;
}

ULONG J_seq(KAN_HEAD* pKan, ULONG* pSeq, ULONG* pFrame, ULONG Num, SHORT rate)
{
    ULONG* pData;                   // frame record
    PARTS_W* pParts;                // parts of G.pEm
    VECTOR v;                       // start position of the first part
    UCHAR cnt;                      // frames of easing left (G.pEm->Hokan_flg)
    UCHAR num;                      // part count passed on; n counts the loops down
    UCHAR n;                        // parts left

    pData = (ULONG*)((UCHAR*)pKan + pKan->Data_ofs);
    // the word at Parts_cnt has Frame_size in its high half: >> 18 gives the record's words
    pData += (*(ULONG*)&pKan->Parts_cnt >> 18) * (*pFrame & 0xFFF);
    cnt = G.pEm->Hokan_flg;
    pParts = G.pEm->pSin_parts_ptr;

    // the first part's position, copied, or while easing blended from the one applied last
    // (kept in Spd_x to Spd_z) with weight rate * cnt on the old one
    if (cnt == 0)
    {
        pParts->Spd_x = pParts->M.t[0] = ((SHORT*)pData)[0];
        pParts->Spd_y = pParts->M.t[1] = ((SHORT*)pData)[1];
        n = num = *(UCHAR*)&pKan->Parts_cnt;
        pParts->Spd_z = pParts->M.t[2] = ((SHORT*)pData)[2];
    }
    else
    {
        pParts->M.t[0] = ((SHORT*)pData)[0];
        pParts->M.t[1] = ((SHORT*)pData)[1];
        n = num = *(UCHAR*)&pKan->Parts_cnt;
        pParts->M.t[2] = ((SHORT*)pData)[2];
        v.vx = pParts->Spd_x;
        v.vy = pParts->Spd_y;
        v.vz = pParts->Spd_z;
        gte_LoadAverage12(pParts->M.t, &v, 0x1000 - rate * cnt, rate * cnt, pParts->M.t);
        pParts->Spd_x = pParts->M.t[0];
        pParts->Spd_y = pParts->M.t[1];
        pParts->Spd_z = pParts->M.t[2];
    }

    // the angles start after the two 3-SHORT vectors (12 bytes)
    J_rot_get(num, pParts, pData + 3);

    // build each part's matrix from the key's angles, or while easing from Cdir moved
    // part of the way from its old angles to them
    if (cnt == 0)
    {
        do
        {
            *(ULONG*)&pParts->Cdir.vx = *(ULONG*)&pParts->Key_rot.vx;
            pParts->Cdir.vz = pParts->Key_rot.vz;
            if (!(pParts->Be_flg & 0x200))
            {
                RotMatrix(&pParts->Key_rot, &pParts->M);
            }
            pParts++;
        } while (--n);
    }
    else
    {
        G.pEm->Hokan_flg--;
        do
        {
            hokan_svec(&pParts->Cdir, &pParts->Key_rot, &pParts->Cdir, 0x1000 - rate * cnt);
            if (!(pParts->Be_flg & 0x200))
            {
                RotMatrix(&pParts->Cdir, &pParts->M);
            }
            pParts++;
        } while (--n);
    }

    if (++G.pEm->Move_cnt >= Num)
    {
        G.pEm->Move_cnt = 0;
        return 1;
    }
    return 0;
}

VOID J_rot_get(LONG Num, PARTS_W* pParts, ULONG* pData)
{
    UCHAR Vz_lo1;                   // low 8 bits of the first vz

    // A rotation is 36 bits, vx, vy, vz of 12 bits each, low bits first, with no gaps, so
    // rotation n starts at bit 36 * n. Eight fill 9 words exactly, and the unpacking
    // repeats every eight parts: eight rotations a pass, the first of them unpacked in the
    // loop condition. vx and vy are stored together as one word, vx in its low half
    while (*(ULONG*)&pParts->Key_rot.vx = (*(USHORT*)pData & 0xFFF) | ((*pData & 0xFFF000) << 4),
           Vz_lo1 = ((UCHAR*)pData++)[3],
           pParts->Key_rot.vz = Vz_lo1 | ((*(USHORT*)pData & 0xF) << 8),
           pParts++, --Num)
    {
        *(ULONG*)&pParts->Key_rot.vx = ((*pData & 0xFFF0) >> 4) | (*pData & 0x0FFF0000);
        {
            ULONG Vz_lo = *pData++ >> 28;  // low 4 bits of vz, from the top of a word

            pParts->Key_rot.vz = Vz_lo | (*(UCHAR*)pData << 4);
        }
        pParts++;
        if (--Num == 0)
        {
            break;
        }

        *(ULONG*)&pParts->Key_rot.vx = ((*pData & 0x000FFF00) >> 8) | ((*pData & 0xFFF00000) >> 4);
        pData++;
        pParts->Key_rot.vz = *(USHORT*)pData & 0xFFF;
        pParts++;
        if (--Num == 0)
        {
            break;
        }

        {
            ULONG Vx = ((*pData & 0x00FFF000) >> 12);  // all of vx
            ULONG Vy_lo = *pData++ & 0xFF000000;  // low 8 bits of vy, still at bits 24-31

            *(ULONG*)&pParts->Key_rot.vx = Vx | ((Vy_lo >> 8) | ((*pData & 0xF) << 24));
        }
        pParts->Key_rot.vz = (*pData & 0xFFF0) >> 4;
        pParts++;
        if (--Num == 0)
        {
            break;
        }

        {
            ULONG Vx = ((LONG)(*pData & 0x0FFF0000) >> 16);  // all of vx
            ULONG Vy_lo = *pData++ & 0xF0000000;  // low 4 bits of vy, still at bits 28-31

            *(ULONG*)&pParts->Key_rot.vx = Vx | ((Vy_lo >> 12) | (*(UCHAR*)pData << 20));
        }
        pParts->Key_rot.vz = (*pData & 0x000FFF00) >> 8;
        pParts++;
        if (--Num == 0)
        {
            break;
        }

        {
            ULONG Vx = *pData++ >> 20;  // all of vx, from the top of a word

            *(ULONG*)&pParts->Key_rot.vx = Vx | ((*pData & 0xFFF) << 16);
        }
        pParts->Key_rot.vz = (*pData & 0x00FFF000) >> 12;
        pParts++;
        if (--Num == 0)
        {
            break;
        }

        {
            ULONG Vx_lo = ((UCHAR*)pData++)[3];  // low 8 bits of vx, the top byte of a word

            *(ULONG*)&pParts->Key_rot.vx = Vx_lo | ((*(USHORT*)pData & 0xF) << 8) | ((*pData & 0xFFF0) << 12);
        }
        pParts->Key_rot.vz = (*pData & 0x0FFF0000) >> 16;
        pParts++;
        if (--Num == 0)
        {
            break;
        }

        {
            ULONG Vx_lo = *pData++ >> 28;  // low 4 bits of vx, from the top of a word

            *(ULONG*)&pParts->Key_rot.vx = Vx_lo | (*(UCHAR*)pData << 4) | ((*pData & 0x000FFF00) << 8);
        }
        pParts->Key_rot.vz = *pData++ >> 20;
        pParts++;
        if (--Num == 0)
        {
            break;
        }
    }
}

ULONG J_seq_hokan(KAN_HEAD* pKan, ULONG* pSeq, ULONG rev, SHORT rate)
{
    ULONG* pData;                   // frame record
    ULONG* pEntry;                  // sequence entry of the motion
    ULONG* pFrame;                  // frame word
    PARTS_W* pParts;                  // parts of G.pEm
    VECTOR v0;                      // first part position of the key frame
    VECTOR v1;                      // position kept in the first part's Spd_x to Spd_z
    LONG unused[2];                 // unused
    UCHAR Num_parts;                // number of parts
    ULONG Num;                      // frames of the motion
    ULONG Size;                     // frame record size in bytes
    LONG late;                      // blend weight of the next key
    SHORT cnt;                      // frame searched
    ULONG Mask;                     // frame list offset field of a sequence entry

    Mask = 0xFFFF0000;
    pData = (ULONG*)((UCHAR*)pKan + pKan->Data_ofs);
    Num_parts = *(UCHAR*)&pKan->Parts_cnt;
    Size = pKan->Frame_size;
    pEntry = pSeq + G.pEm->Move_no;
    Num = *pEntry & 0xFFFF;
    pParts = G.pEm->pSin_parts_ptr;

    // This frame word holds the weight of the following key. Step in playing order,
    // wrapping round, to the next key frame (bit 15 clear). Played backwards, the "next"
    // key is the earlier one, so its weight is the complement
    if (rev)
    {
        pFrame = (ULONG*)((UCHAR*)pSeq + ((*pEntry & Mask) >> 16) + (Num - G.pEm->Move_cnt - 1) * 4);
        late = 0x1000 - (*pFrame & 0xFFF);
        cnt = Num - G.pEm->Move_cnt - 1;
        do
        {
            cnt--;
            if (cnt < 0)
            {
                cnt = Num - 1;
            }
            pFrame = (ULONG*)((UCHAR*)pSeq + ((*pEntry & 0xFFFF0000) >> 16) + cnt * 4);
        } while (*pFrame & 0x8000);
    }
    else
    {
        pFrame = (ULONG*)((UCHAR*)pSeq + ((*pEntry & Mask) >> 16) + G.pEm->Move_cnt * 4);
        late = *pFrame & 0xFFF;
        cnt = G.pEm->Move_cnt;
        do
        {
            cnt++;
            if (cnt >= Num)
            {
                cnt = 0;
            }
            pFrame = (ULONG*)((UCHAR*)pSeq + ((*pEntry & 0xFFFF0000) >> 16) + cnt * 4);
        } while (*pFrame & 0x8000);
    }

    pData += (Size >> 2) * (*pFrame & 0xFFF);
    v0.vx = ((SHORT*)pData)[0];
    v0.vy = ((SHORT*)pData)[1];
    v0.vz = ((SHORT*)pData)[2];
    v1.vx = pParts->Spd_x;
    v1.vy = pParts->Spd_y;
    v1.vz = pParts->Spd_z;
    // M.t = (v1 * (4096 - late) + v0 * late) >> 12, from the kept position toward the key's
    gte_LoadAverage12(&v1, &v0, 0x1000 - late, late, pParts->M.t);
    pData += 3;         // to the key's angles

    if (G.pEm->Hokan_flg == 0)
    {
        J_rot_hokan(Num_parts, pParts, pData, late);
    }
    else
    {
        G.pEm->Hokan_flg--;
        J_rot_hokan2(Num_parts, pParts, pData, late, rate);
    }

    if (++G.pEm->Move_cnt >= Num)
    {
        G.pEm->Move_cnt = 0;
        return 1;
    }
    return 0;
}

VOID J_rot_hokan(LONG Num, PARTS_W* pParts, ULONG* pData, LONG late)
{
    SVECTOR rot;                    // rotation unpacked from the next frame

    // the same eight-rotation unpacking as J_rot_get, one part at a time into rot
    while (1)
    {
        *(ULONG*)&rot.vx = (*(USHORT*)pData & 0xFFF) | ((*pData & 0xFFF000) << 4);
        {
            ULONG Vz_lo = ((UCHAR*)pData++)[3];  // low 8 bits of vz, the top byte of a word

            rot.vz = Vz_lo | ((*(USHORT*)pData & 0xF) << 8);
        }
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        *(ULONG*)&rot.vx = ((*pData & 0xFFF0) >> 4) | (*pData & 0x0FFF0000);
        {
            ULONG Vz_lo = *pData++ >> 28;  // low 4 bits of vz, from the top of a word

            rot.vz = Vz_lo | (*(UCHAR*)pData << 4);
        }
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        *(ULONG*)&rot.vx = ((*pData & 0x000FFF00) >> 8) | ((*pData & 0xFFF00000) >> 4);
        pData++;
        rot.vz = *(USHORT*)pData & 0xFFF;
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx = ((*pData & 0x00FFF000) >> 12);  // all of vx
            ULONG Vy_lo = *pData++ & 0xFF000000;  // low 8 bits of vy, still at bits 24-31

            *(ULONG*)&rot.vx = Vx | ((Vy_lo >> 8) | ((*pData & 0xF) << 24));
        }
        rot.vz = (*pData & 0xFFF0) >> 4;
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx = ((LONG)(*pData & 0x0FFF0000) >> 16);  // all of vx
            ULONG Vy_lo = *pData++ & 0xF0000000;  // low 4 bits of vy, still at bits 28-31

            *(ULONG*)&rot.vx = Vx | ((Vy_lo >> 12) | (*(UCHAR*)pData << 20));
        }
        rot.vz = (*pData & 0x000FFF00) >> 8;
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx = *pData++ >> 20;  // all of vx, from the top of a word

            *(ULONG*)&rot.vx = Vx | ((*pData & 0xFFF) << 16);
        }
        rot.vz = (*pData & 0x00FFF000) >> 12;
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx_lo = ((UCHAR*)pData++)[3];  // low 8 bits of vx, the top byte of a word

            *(ULONG*)&rot.vx = Vx_lo | ((*(USHORT*)pData & 0xF) << 8) | ((*pData & 0xFFF0) << 12);
        }
        rot.vz = (*pData & 0x0FFF0000) >> 16;
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx_lo = *pData++ >> 28;  // low 4 bits of vx, from the top of a word

            *(ULONG*)&rot.vx = Vx_lo | (*(UCHAR*)pData << 4) | ((*pData & 0x000FFF00) << 8);
        }
        rot.vz = *pData++ >> 20;
        hokan_svec(&pParts->Key_rot, &rot, &pParts->Cdir, late);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;
    }
}

VOID J_rot_hokan2(LONG Num, PARTS_W* pParts, ULONG* pData, LONG late, SHORT rate)
{
    SVECTOR rot;                    // rotation unpacked from the next frame
    SVECTOR dif;                    // blend of Key_rot toward rot
    LONG late2;                     // weight of the easing
    UCHAR cnt;                      // frames of easing left (G.pEm->Hokan_flg)

    cnt = G.pEm->Hokan_flg;

    // unpacks as J_rot_get does. Per part: dif is the pose between the keys, and Cdir moves
    // toward it by late2, which has the same value for every part
    while (1)
    {
        *(ULONG*)&rot.vx = (*(USHORT*)pData & 0xFFF) | ((*pData & 0xFFF000) << 4);
        {
            ULONG Vz_lo = ((UCHAR*)pData++)[3];  // low 8 bits of vz, the top byte of a word

            rot.vz = Vz_lo | ((*(USHORT*)pData & 0xF) << 8);
        }
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        late2 = 0x1000 - cnt * rate;
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        *(ULONG*)&rot.vx = ((*pData & 0xFFF0) >> 4) | (*pData & 0x0FFF0000);
        {
            ULONG Vz_lo = *pData++ >> 28;  // low 4 bits of vz, from the top of a word

            rot.vz = Vz_lo | (*(UCHAR*)pData << 4);
        }
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        *(ULONG*)&rot.vx = ((*pData & 0x000FFF00) >> 8) | ((*pData & 0xFFF00000) >> 4);
        pData++;
        rot.vz = *(USHORT*)pData & 0xFFF;
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx = ((*pData & 0x00FFF000) >> 12);  // all of vx
            ULONG Vy_lo = *pData++ & 0xFF000000;  // low 8 bits of vy, still at bits 24-31

            *(ULONG*)&rot.vx = Vx | ((Vy_lo >> 8) | ((*pData & 0xF) << 24));
        }
        rot.vz = (*pData & 0xFFF0) >> 4;
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx = ((LONG)(*pData & 0x0FFF0000) >> 16);  // all of vx
            ULONG Vy_lo = *pData++ & 0xF0000000;  // low 4 bits of vy, still at bits 28-31

            *(ULONG*)&rot.vx = Vx | ((Vy_lo >> 12) | (*(UCHAR*)pData << 20));
        }
        rot.vz = (*pData & 0x000FFF00) >> 8;
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx = *pData++ >> 20;  // all of vx, from the top of a word

            *(ULONG*)&rot.vx = Vx | ((*pData & 0xFFF) << 16);
        }
        rot.vz = (*pData & 0x00FFF000) >> 12;
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx_lo = ((UCHAR*)pData++)[3];  // low 8 bits of vx, the top byte of a word

            *(ULONG*)&rot.vx = Vx_lo | ((*(USHORT*)pData & 0xF) << 8) | ((*pData & 0xFFF0) << 12);
        }
        rot.vz = (*pData & 0x0FFF0000) >> 16;
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;

        {
            ULONG Vx_lo = *pData++ >> 28;  // low 4 bits of vx, from the top of a word

            *(ULONG*)&rot.vx = Vx_lo | (*(UCHAR*)pData << 4) | ((*pData & 0x000FFF00) << 8);
        }
        rot.vz = *pData++ >> 20;
        hokan_svec(&pParts->Key_rot, &rot, &dif, late);
        hokan_svec(&pParts->Cdir, &dif, &pParts->Cdir, late2);

        if (!(pParts->Be_flg & 0x200))
        {
            RotMatrix(&pParts->Cdir, &pParts->M);
        }

        if (--Num == 0)
        {
            break;
        }

        pParts++;
    }
}

VOID hokan_svec(SVECTOR* sv0, SVECTOR* sv1, SVECTOR* sv2, LONG late)
{
    USHORT ck;                      // angle difference plus half a turn

    // per axis: ck within 0..0x1000 means sv1 is within half a turn of sv0. Otherwise a
    // full turn is added to sv1 (ck negative) or taken from it, so the blend goes the
    // short way
    sv0->vx &= 0xFFF;
    ck = sv1->vx - sv0->vx + 0x800;

    if (ck > 0x1000)
    {
        sv1->vx += (ck & 0x8000) ? 0x1000 : -0x1000;
    }

    sv0->vy &= 0xFFF;
    ck = sv1->vy - sv0->vy + 0x800;

    if (ck > 0x1000)
    {
        sv1->vy += (ck & 0x8000) ? 0x1000 : -0x1000;
    }

    sv0->vz &= 0xFFF;
    ck = sv1->vz - sv0->vz + 0x800;

    if (ck > 0x1000)
    {
        sv1->vz += (ck & 0x8000) ? 0x1000 : -0x1000;
    }

    LoadAverageShort12(sv0, sv1, 0x1000 - late, late, sv2);
}
