/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE_AT.C
 */

#define SCE_AT_C    // selects Add_speedXZ of MD_SUB.H without a parameter list
#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "MAIN.H"
#include "OM.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ROOM.H"
#include "SCE_AT.H"
#include "SCE0.H"
#include "SCE1.H"
#include "CUT.H"
#include "SUB.H"
#include "MOJIDISP.H"
#include "MD_SUB.H"
#include "GAME.H"
#include "STATUS.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"

// globals without an initialiser
ULONG Bg_tim_wd;            // width given to Bg_image_set; not read
ULONG Bg_tim_ht;            // height given to Bg_image_set; not read
ULONG Bg_tim_on;            // 1: the buffer holds a .tim, whose header is skipped
SCE_AOT* pCAot;             // area being handled
ULONG Old_Fatari[1];        // G.SaveData.F_atari before the hit test
ULONG Old_Uatari[1];        // G.SaveData.U_atari before the hit test

// area handlers, by SCE_AOT.Id
ULONG (*Sce_at_jump_tbl[14])() =
{
    (ULONG (*)())Nothing,            // 0 //
    (ULONG (*)())Sce_Message,        // 1 //
    (ULONG (*)())Sce_Door,           // 2 //
    (ULONG (*)())Sce_Event,          // 3 //
    (ULONG (*)())Sce_Flg_chg,        // 4 //
    (ULONG (*)())Sce_Normal,         // 5 //
    (ULONG (*)())Sce_Map_screen,     // 6 //
    (ULONG (*)())Sce_Step_height,    // 7 //
    (ULONG (*)())Sce_Water,          // 8 //
    (ULONG (*)())Sce_Item,           // 9 //
    (ULONG (*)())Sce_Damage,         // 10 //
    (ULONG (*)())Sce_Move,           // 11 //
    (ULONG (*)())Sce_Stairs_x,       // 12 //
    (ULONG (*)())Sce_Stairs_z        // 13 //
};

USHORT Hit_ck_box(VECTOR* pPos, HIT_BOX* pBox)
{
    // one unsigned comparison per axis tests 0 <= offset <= size, both edges included
    if ((ULONG)(pPos->vx - pBox->X) > pBox->W || (ULONG)(pPos->vz - pBox->Z) > pBox->D)
    {
        return 0;
    }
    return 1;
}

ULONG Sce_at_check(ENEMY_WORK* pEm, ULONG attribute, ULONG auto_flg)
{
    SVECTOR Svec;                   // the reach ahead of the work, then rotated by its direction
    VECTOR Vec;                     // point in front of the work
    SHORT Work[10];                 // [0], [1] the area's attach position; [2] on, its corners or its box
    ULONG Hit_flg;                  // non-zero when the point is in the area
    ULONG i;                        // areas seen
    ULONG j;                        // table slot, one past the area being tested
    ULONG Num;                      // number of areas in use
    SCE_AOT* pAot;                  // area being tested

    // the front point: 620 along x turned by the heading, from the work's position
    Svec.vx = 0x26C;
    Svec.vz = 0;
    Rot_vector(pEm->Cdir_y, &Svec, &Svec);
    Vec.vx = Svec.vx + pEm->Pos_x;
    Vec.vz = Svec.vz + pEm->Pos_z;
    G.pEm = pEm;

    Num = G.nSce_aot;
    i = 0;
    j = 0;
    // the table can have empty slots: only the used ones count toward nSce_aot
    while (i < Num)
    {
        pCAot = pAot = G.Sce_aot[j];
        j++;
        if (pAot == 0)
        {
            continue;
        }
        Old_Fatari[0] = G.SaveData.F_atari;
        Old_Uatari[0] = G.SaveData.U_atari;
        i++;
        if (!(pAot->Type & attribute) || (pAot->Type & SCE_MANUAL) != auto_flg)
        {
            continue;
        }
        if (!(pAot->nFloor & 0x80))
        {
            if (pEm->nFloor != pAot->nFloor)
            {
                continue;
            }
        }
        if (pAot->Super & 0x80)
        {
            if (pAot->Super & 0x40)
            {
                Work[0] = G.Enemy[pAot->Super & 0x3F].Pos_x;
                Work[1] = G.Enemy[pAot->Super & 0x3F].Pos_z;
            }
            else
            {
                Work[0] = Ob_model[pAot->Super & 0x3F].M.t[0];
                Work[1] = Ob_model[pAot->Super & 0x3F].M.t[2];
            }
        }
        else
        {
            *(LONG*)Work = 0;    // Work[0] and Work[1] together
        }
        // build the region with the offset added. Work[2] to Work[9] are the four corners, where
        // Hit_ck_point4 finds them when Work is passed as a VCUT; or Work[2] to Work[5] form a
        // HIT_BOX
        if (pAot->Type & SCE_POINT4)
        {
            Work[2] = Work[0] + ((SCE_AOT2*)pAot)->Xz[0][0];
            Work[3] = Work[1] + ((SCE_AOT2*)pAot)->Xz[0][1];
            Work[4] = Work[0] + ((SCE_AOT2*)pAot)->Xz[1][0];
            Work[5] = Work[1] + ((SCE_AOT2*)pAot)->Xz[1][1];
            Work[6] = Work[0] + ((SCE_AOT2*)pAot)->Xz[2][0];
            Work[7] = Work[1] + ((SCE_AOT2*)pAot)->Xz[2][1];
            Work[8] = Work[0] + ((SCE_AOT2*)pAot)->Xz[3][0];
            Work[9] = Work[1] + ((SCE_AOT2*)pAot)->Xz[3][1];
        }
        else
        {
            Work[2] = Work[0] + pAot->X;
            Work[3] = Work[1] + pAot->Z;
            Work[4] = pAot->W;
            Work[5] = pAot->D;
        }
        if (pAot->Type & SCE_UNDER)
        {
            if (pAot->Type & SCE_POINT4)
            {
                Hit_flg = Hit_ck_point4((LONG*)&pEm->Pos_x, (VCUT*)Work);
            }
            else
            {
                Hit_flg = Hit_ck_box((VECTOR*)&pEm->Pos_x, (HIT_BOX*)&Work[2]);
            }
            if (Hit_flg)
            {
                G.SaveData.U_atari = j - 1;
                goto hit;
            }
        }
        if (!(pAot->Type & SCE_FRONT))
        {
            continue;
        }
        if (pAot->Type & SCE_POINT4)
        {
            Hit_flg = Hit_ck_point4((LONG*)&Vec, (VCUT*)Work);
        }
        else
        {
            Hit_flg = Hit_ck_box(&Vec, (HIT_BOX*)&Work[2]);
        }
        if (!Hit_flg)
        {
            continue;
        }
        G.SaveData.F_atari = j - 1;
hit:
        // the handler's data starts 0x14 bytes into a four-point record and 0xC into a
        // rectangular one
        if (auto_flg)
        {
            if (!pAot->Id)
            {
                continue;
            }
            pEm->At_sce_no = j - 1;
            if (pAot->Type & SCE_POINT4)
            {
                return Sce_at_jump_tbl[pAot->Id]((UCHAR*)pAot + 0x14);
            }
            return Sce_at_jump_tbl[pAot->Id]((UCHAR*)pAot + 0xC);
        }
        pEm->At_sce_no = j - 1;
        if (pAot->Type & SCE_POINT4)
        {
            Sce_at_jump_tbl[pAot->Id]((UCHAR*)pAot + 0x14);
        }
        else
        {
            Sce_at_jump_tbl[pAot->Id]((UCHAR*)pAot + 0xC);
        }
    }
    return 0;
}

ULONG Nothing(VOID* pData)
{
    G.SaveData.F_atari = Old_Fatari[0];
    G.SaveData.U_atari = Old_Uatari[0];
    return 0;
}

ULONG Sce_Message(USHORT* pData)
{
    Mess_set(0, 0x300, pData[0], pData[1] << 16);
    return 0;
}

ULONG Sce_Door(VOID* pData)
{
    ULONG* pStop;                   // &G.Stop_flg

    Game.Doordemo_flg = DOORDEMO_FADE_OUT;
    pStop = &G.Stop_flg;
    G.pSce_aot_on = (IN_DOOR_WORK*)pData;
    *pStop |= 0xFF000000;
    return 0;
}

ULONG Sce_Event(UCHAR* pData)
{
    Event_exec(*(USHORT*)pData, pData[3]);
    return 0;
}

ULONG Sce_Flg_chg(USHORT* pData)
{
    ULONG Bit;                      // bit number
    ULONG* pFlg;                    // flag word holding it

    Bit = pData[1];
    pFlg = Flg_addr[pData[0]] + ((UCHAR)Bit >> 5);
    if (pData[2] != 0)
    {
        *pFlg |= 0x80000000U >> (Bit & 0x1F);
    }
    else
    {
        *pFlg &= ~(0x80000000U >> (Bit & 0x1F));
    }
    return 0;
}

ULONG Sce_Normal(VOID* pData)
{
    return 0;
}

ULONG Sce_Map_screen(UCHAR* pData)
{
    G.Status_flg |= STAT_STATUS_SCREEN;
    St.rtn[1] = 1;
    St.cut_no = pData[0];
    return 0;
}

ULONG Sce_Step_height(SHORT* pData)
{
    LONG Dist;                      // distance along the stairs, then the height

    // Dist grows from the edge of the area that the side names toward the opposite edge
    switch ((USHORT)pData[0])
    {
    case 0:
        Dist = G.pEm->Pos_x - pCAot->X;
        break;
    case 1:
        Dist = G.pEm->Pos_z - (pCAot->Z + pCAot->D);
        Dist = -Dist;
        break;
    case 2:
        Dist = G.pEm->Pos_x - (pCAot->X + pCAot->W);
        Dist = -Dist;
        break;
    case 3:
        Dist = G.pEm->Pos_z - pCAot->Z;
        break;
    }
    Dist = (Dist / pData[1] + 1) * pData[2];
    G.pEm->Pos_y = Dist;
    G.pEm->Ground = Dist;
    return 0;
}

ULONG Sce_Water(USHORT* pData)
{
    G.pEm->Water = pData[0];
    return 0;
}

ULONG Sce_Item(UCHAR* pData)
{
    UCHAR No;                       // the item id of the area
    SCE_AOT* pAot;                  // the area being handled

    if (Item_get_step == 0)
    {
        No = pData[0];
        pAot = pCAot;
        Item_get_step = 1;
        Moji.Mess_item = No;
        G.Get_item_id = No;
        G.pAot_data = pAot;
    }
    return 0;
}

ULONG Sce_Damage(UCHAR* pData)
{
    LONG Dir;                       // direction from the area's centre to the work, less the work's heading

    if (G.pEm->Damage_flg & DAMAGE_FLG_BUSY)
    {
        return 1;
    }
    G.pEm->Life -= *(USHORT*)(pData + 2);
    if (G.pEm->Life < 0)
    {
        // Routine_0 3 is death, 2 the reaction to a hit
        if (G.pEm->Routine_0 != 3)
        {
            G.pEm->Routine_0 = 3;
            G.pEm->Routine_1 = 0;
            G.pEm->Routine_2 = 0;
            G.pEm->Routine_3 = 0;
        }
    }
    else
    {
        G.pEm->Routine_0 = 2;
        G.pEm->Routine_1 = pData[0];
        G.pEm->Routine_2 = 0;
        G.pEm->Routine_3 = 0;
        Dir = Direction_ck(pCAot->X + (pCAot->W >> 1), pCAot->Z + (pCAot->D >> 1), G.pEm->Pos_x, G.pEm->Pos_z);
        Dir -= G.pEm->Cdir_y;
        // Add_speedXZ turns Dir by the heading again, so the step points away from the centre
        G.pEm->Spd_x = 200;
        Add_speedXZ(Dir);
    }
    return 1;
}

ULONG Sce_Move(USHORT* pData)
{
    ENEMY_WORK* pEm;                // the current work

    pEm = G.pEm;
    pEm->Pos_x += pData[0];
    pEm->Pos_y += pData[1];
    pEm->Pos_z += pData[2];
    return 0;
}

ULONG Sce_Stairs_x(VOID* pData)
{
    SCE_AOT* pAot;                  // the area being handled

    pAot = pCAot;
    // Routine_2: 1 goes up, 2 goes down. Side names the half where the foot of the stairs is
    if (G.pEm->Pos_x - pAot->X < pAot->W >> 1)
    {
        if (pAot->Side == 0)
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 1;
        }
        else
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 2;
        }
    }
    else
    {
        if (pAot->Side == 1)
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 1;
        }
        else
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 2;
        }
    }
    G.Status_flg |= STAT_PL_BUSY;
    G.pEm->unk09E = pAot->No;
    return 1;
}

ULONG Sce_Stairs_z(VOID* pData)
{
    SCE_AOT* pAot;                  // the area being handled

    pAot = pCAot;
    if (G.pEm->Pos_z - pAot->Z < pAot->D >> 1)
    {
        if (pAot->Side == 0)
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 1;
        }
        else
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 2;
        }
    }
    else
    {
        if (pAot->Side == 1)
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 1;
        }
        else
        {
            G.pEm->Routine_1 = 0xB;
            G.pEm->Routine_2 = 2;
        }
    }
    G.Status_flg |= STAT_PL_BUSY;
    // bit 7 tells the stairs routine going up that the stairs run along z
    G.pEm->unk09E = pAot->No | 0x80;
    return 1;
}

INT Sce_at_nop0(VOID)
{
    return 0;
}

VOID Sce_at_nop1(VOID)
{
}

VOID Sce_at(VOID)
{
    ULONG i;                        // enemies done, then object number
    ULONG j;                        // enemy slot

    Sce_at_check((ENEMY_WORK*)&G.Player, SCE_PLAYER, 0);
    // go through the slots until Enemy_num live enemies have been checked
    for (i = 0, j = 0; i < G.Enemy_num; j++)
    {
        if (G.Enemy[j].Be_flg & 1)
        {
            G.Enemy[j].At_sce_no = 0;
            Sce_at_check(&G.Enemy[j], SCE_ENEMY, 0);
            i++;
        }
    }
    for (i = 0; i < G.pRoom->nOmodel; i++)
    {
        Ob_model[i].At_sce_no = 0;
        Sce_at_check((ENEMY_WORK*)&Ob_model[i], SCE_04, 0);
    }
}

LONG Floor_check(SHORT x, SHORT z)
{
    FLOOR_AREA* p;                  // floor record

    // step over the count halfword; the list is walked to a record with X 0, and the count is
    // not read
    p = (FLOOR_AREA*)((UCHAR*)G.pRoom->pFloor + 2);
    do
    {
        if ((ULONG)(x - p->X) < p->W && (ULONG)(z - p->Z) < p->D)
        {
            return p->Type;
        }
        p++;
    } while (p->X != 0);
}

VOID Bg_image_set(ULONG a, ULONG b, ULONG c)
{
    Bg_tim_wd = a;
    Bg_tim_ht = b;
    Bg_tim_on = c;
}

VOID Bg_image_load(SHORT y)
{
    RECT Rect;                      // destination in VRAM
    ULONG* pBuf;                    // source buffer

    pBuf = (ULONG*)TIMFile;
    // 0x14 bytes: the header of a TIM without a CLUT, up to its pixel data
    if (Bg_tim_on == 1)
    {
        pBuf = (ULONG*)(TIMFile + 0x14);
    }
    Rect.x = 0;
    Rect.y = y;
    Rect.w = 0x140;
    Rect.h = 0xF0;
    LoadImage(&Rect, pBuf);
}
