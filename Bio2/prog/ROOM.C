/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ROOM.C
 */

#include "DEF\TYPES.H"
#include <LIBGS.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "ROOM.H"
#include "SCE0.H"
#include "CD.H"
#include "CUT.H"
#include "ESP.H"
#include "EM_SET.H"
#include "MD_SUB.H"
#include "MONITOR.H"
#include "VIEW.H"
#include "DEBUG.H"
#include "SCA.H"
#include "SCE2.H"
#include "SND.H"
#include "PSP.H"
#include "PLAYER.H"
#include "DEF\SCENARIO.H"
#include "DEF\FILECODE.H"

// The Rdt_tbl tables are indexed by room number. Many entries repeat ROOM1030_RDT, whatever the
// room's number

// stage 1: file number of each room
USHORT Rdt_tbl1[40] =
{
    ROOM1030_RDT, // 0 //
    ROOM1030_RDT, // 1 //
    ROOM1020_RDT, // 2 //
    ROOM1030_RDT, // 3 //
    ROOM1040_RDT, // 4 //
    ROOM1030_RDT, // 5 //
    ROOM1030_RDT, // 6 //
    ROOM1070_RDT, // 7 //
    ROOM1030_RDT, // 8 //
    ROOM1090_RDT, // 9 //
    ROOM1030_RDT, // 10 //
    ROOM10B0_RDT, // 11 //
    ROOM1030_RDT, // 12 //
    ROOM1030_RDT, // 13 //
    ROOM1030_RDT, // 14 //
    ROOM1030_RDT, // 15 //
    ROOM1030_RDT, // 16 //
    ROOM1030_RDT, // 17 //
    ROOM1030_RDT, // 18 //
    ROOM1030_RDT, // 19 //
    ROOM1030_RDT, // 20 //
    ROOM1150_RDT, // 21 //
    ROOM1160_RDT, // 22 //
    ROOM1170_RDT, // 23 //
    ROOM1030_RDT, // 24 //
    ROOM1190_RDT, // 25 //
    ROOM11A0_RDT, // 26 //
    ROOM11B0_RDT, // 27 //
    ROOM11C0_RDT, // 28 //
    ROOM1030_RDT, // 29 //
    ROOM11E0_RDT, // 30 //
    ROOM1030_RDT, // 31 //
    ROOM1200_RDT, // 32 //
    ROOM1210_RDT, // 33 //
    ROOM1030_RDT, // 34 //
    ROOM1030_RDT, // 35 //
    ROOM1030_RDT, // 36 //
    ROOM1030_RDT, // 37 //
    ROOM1030_RDT, // 38 //
    ROOM1030_RDT  // 39 //
};

// stage 2: file number of each room
USHORT Rdt_tbl2[16] =
{
    ROOM2000_RDT, // 0 //
    ROOM1030_RDT, // 1 //
    ROOM1030_RDT, // 2 //
    ROOM1030_RDT, // 3 //
    ROOM1030_RDT, // 4 //
    ROOM1030_RDT, // 5 //
    ROOM1030_RDT, // 6 //
    ROOM1030_RDT, // 7 //
    ROOM1030_RDT, // 8 //
    ROOM1030_RDT, // 9 //
    ROOM1030_RDT, // 10 //
    ROOM20B0_RDT, // 11 //
    ROOM1030_RDT, // 12 //
    ROOM1030_RDT, // 13 //
    ROOM1030_RDT, // 14 //
    ROOM1030_RDT  // 15 //
};

// stage 3: file number of each room
USHORT Rdt_tbl3[16] =
{
    ROOM3000_RDT, // 0 //
    ROOM3010_RDT, // 1 //
    ROOM1030_RDT, // 2 //
    ROOM3030_RDT, // 3 //
    ROOM3040_RDT, // 4 //
    ROOM1030_RDT, // 5 //
    ROOM3060_RDT, // 6 //
    ROOM3070_RDT, // 7 //
    ROOM3080_RDT, // 8 //
    ROOM3090_RDT, // 9 //
    ROOM1030_RDT, // 10 //
    ROOM1030_RDT, // 11 //
    ROOM1030_RDT, // 12 //
    ROOM1030_RDT, // 13 //
    ROOM30E0_RDT, // 14 //
    ROOM1030_RDT  // 15 //
};

// stage 4: file number of each room
USHORT Rdt_tbl4[16] =
{
    ROOM4000_RDT, // 0 //
    ROOM4010_RDT, // 1 //
    ROOM1030_RDT, // 2 //
    ROOM4030_RDT, // 3 //
    ROOM1030_RDT, // 4 //
    ROOM1030_RDT, // 5 //
    ROOM1030_RDT, // 6 //
    ROOM1030_RDT, // 7 //
    ROOM1030_RDT, // 8 //
    ROOM4090_RDT, // 9 //
    ROOM40A0_RDT, // 10 //
    ROOM1030_RDT, // 11 //
    ROOM1030_RDT, // 12 //
    ROOM1030_RDT, // 13 //
    ROOM1030_RDT, // 14 //
    ROOM1030_RDT  // 15 //
};

// stage 5: file number of each room
USHORT Rdt_tbl5[24] =
{
    ROOM1030_RDT, // 0 //
    ROOM5010_RDT, // 1 //
    ROOM1030_RDT, // 2 //
    ROOM5030_RDT, // 3 //
    ROOM5040_RDT, // 4 //
    ROOM1030_RDT, // 5 //
    ROOM5060_RDT, // 6 //
    ROOM1030_RDT, // 7 //
    ROOM1030_RDT, // 8 //
    ROOM1030_RDT, // 9 //
    ROOM50A0_RDT, // 10 //
    ROOM1030_RDT, // 11 //
    ROOM50C0_RDT, // 12 //
    ROOM1030_RDT, // 13 //
    ROOM1030_RDT, // 14 //
    ROOM1030_RDT, // 15 //
    ROOM5100_RDT, // 16 //
    ROOM5110_RDT, // 17 //
    ROOM5120_RDT, // 18 //
    ROOM1030_RDT, // 19 //
    ROOM5140_RDT, // 20 //
    ROOM1030_RDT, // 21 //
    ROOM1030_RDT, // 22 //
    ROOM1030_RDT  // 23 //
};

// stage 6: file number of each room
USHORT Rdt_tbl6[8] =
{
    ROOM1030_RDT, // 0 //
    ROOM1030_RDT, // 1 //
    ROOM1030_RDT, // 2 //
    ROOM6030_RDT, // 3 //
    ROOM6040_RDT, // 4 //
    ROOM1030_RDT, // 5 //
    ROOM1030_RDT, // 6 //
    ROOM1030_RDT  // 7 //
};

// per stage: file number of each room
USHORT* Rdt_tbl[6] =
{
    Rdt_tbl1,    // 0 //
    Rdt_tbl2,    // 1 //
    Rdt_tbl3,    // 2 //
    Rdt_tbl4,    // 3 //
    Rdt_tbl5,    // 4 //
    Rdt_tbl6     // 5 //
};

static ULONG* pShitai_tmd;      // body ("SHITAI") model file, loaded into free work

VOID Set_room(VOID)
{
    INT Size;                       // never set, but added to G.pFree_work
    ULONG* p;                       // header word being turned from a file offset into a pointer
    ULONG i;                        // record number
    UCHAR* pId;                     // the player's Id byte
    GLOBAL* pG = &G;                // &G
    ULONG Word;                     // the free work head, then each header word

    pG->Shitai_num = 0;
    pG->Status_flg &= 0xFFFF0000;
    // the room file is read at the start of free work
    Word = (ULONG)pG->pFree_work_head;
    pG->pFree_work = (UCHAR*)Word;
    pG->pRoom = (ROOM_WORK*)Word;
    // DbgMenu_wk.Mem[1] to [5] are the sizes the debug memory viewer shows; [2] is the room
    // file's: its start here, then the length kept
    DbgMenu_wk.Mem[2] = (ULONG)Word;
    do
    {
        // Ctpage 5 and Cclut 10, where the room's texture mapping starts
        *(USHORT*)&pG->Ctpage = 0x0A05;
    } while (0);
    // bits 0-3 of the player's Id follow the saved choice
    pId = &G.Player.Id;
    if (((*pId) & 0xF) != G.SaveData.Change_player)
    {
        (*pId) = ((*pId) & 0xF0) | G.SaveData.Change_player;
        Player_set();
    }
    Snd_bgm_ck();

    // bug: Cd_read's result is not kept, and Size, never set, is added to pFree_work below.
    // pFree_work is set again before Set_room uses it. Status_flg bit 31 is STAT_PLAYER
    Cd_read((G.Status_flg >> 31) + Rdt_tbl[G.SaveData.Stage_no][G.SaveData.Room_no], (ULONG*)G.pRoom, 1, "RDT");

    // every word from pEdt0 up to the cut records is a file offset
    p = (ULONG*)&G.pRoom->pEdt0;
    do
    {
        Word = *p;
        if (Word != 0)
        {
            *p = Word + (ULONG)G.pRoom;
        }
        p++;
    } while (p < (ULONG*)&G.pRoom->Cut[0]);
    // so are each cut's sprite table and each object model's files; these are converted even
    // when 0
    for (i = 0; i < G.pRoom->nCut; i++)
    {
        G.pRoom->pRcut[i].pSp = (ULONG*)((ULONG)G.pRoom->pRcut[i].pSp + (ULONG)G.pRoom);
    }
    Sca_init();
    G.pFree_work += Size;

    for (i = 0; i < G.pRoom->nOmodel; i++)
    {
        G.pRoom->pOmodel[i].Tim_adr = (ULONG*)((ULONG)G.pRoom->pOmodel[i].Tim_adr + (ULONG)G.pRoom);
        G.pRoom->pOmodel[i].Tmd_adr = (ULONG*)((ULONG)G.pRoom->pOmodel[i].Tmd_adr + (ULONG)G.pRoom);
    }
    Cut_change(G.SaveData.Cut_no);

    DbgMenu_wk.Mem[2] = (ULONG)G.pRoom->pVb0 - DbgMenu_wk.Mem[2];
    Esp_init_R();
    Snd_sys_room_set();
    Snd_sys_enem_set();
    // the sample data has gone to the sound memory: free work starts again where the first
    // bank's began
    G.pFree_work = (UCHAR*)G.pRoom->pVb0;
    Sce_model_init();
    Shitai_tmd_load();
    Snd_bgm_set();
    // [3]: free work taken by the priority sprites; [4] and [5], for enemy and object model
    // work, start at 0 and the script handlers add to them
    DbgMenu_wk.Mem[3] = (ULONG)G.pFree_work;
    Psp_init0();
    DbgMenu_wk.Mem[4] = 0;
    DbgMenu_wk.Mem[5] = 0;
    DbgMenu_wk.Mem[3] = (ULONG)G.pFree_work - DbgMenu_wk.Mem[3];
    Sce_scheduler_set();
    Rbj_set();
    Em_set();
}

VOID Set_stage(VOID)
{
    INT Size;                       // size of the loaded stage overlay

    Size = Task_lexecute(2, G.SaveData.Stage_no + 1);    // task 0 is the title; Stage_no 0 is stage 1
    // RDTFile is also the overlays' load address
    G.pFree_work_head = (UCHAR*)(Size + RDTFile);
    DbgMenu_wk.Mem[1] = Size;
}

VOID Shitai_save_set(ENEMY_WORK* pEm)
{
    SHITAI_SAVE* pSave;             // the saved record of the removed enemy

    pSave = &G.SaveData.Shitai[pEm->Em_set_flg];
    pSave->Id = pEm->Id;
    pSave->X = (pEm->Pos_x + 0x80) >> 8;
    pSave->Y = (pEm->Pos_y + 0x80) >> 8;
    pSave->Z = (pEm->Pos_z + 0x80) >> 8;
    pSave->Dir = (pEm->Cdir_y + 8) >> 4;
    pEm->Be_flg = 0;
    G.Enemy_num--;
    G.SaveData.Em_set_num--;
    Sce_em_wait_set(pEm);
}

VOID Shitai_set(INT No)
{
    SHITAI_SAVE* pSave;             // the saved record
    SHITAI_WORK* pBody;             // the next free body work

    pSave = &G.SaveData.Shitai[No];
    pBody = &G.Shitai[G.Shitai_num];
    pBody->Old_x = pBody->Mat.t[0] = pSave->X << 8;
    pBody->Old_y = pBody->Mat.t[1] = pSave->Y << 8;
    pBody->Old_z = pBody->Mat.t[2] = pSave->Z << 8;
    pBody->Rot.vy = pSave->Dir << 4;
    pBody->pSuper = &GsIDMATRIX;
    // the model's first two object entries: they start 0xC into the file and are 0x1C long
    pBody->pTmd = (TMD_HEAD*)((UCHAR*)pShitai_tmd + 0xC);
    pBody->pTmd2 = (TMD_HEAD*)((UCHAR*)pShitai_tmd + 0x28);
    pBody->Poly_rgb = 0x808080;
    G.pFree_work = (UCHAR*)PresetObjectGT3_neo((MD_WORK*)pBody, (ULONG*)G.pFree_work);
    G.pFree_work = (UCHAR*)PresetObjectGT4_neo((MD_WORK*)pBody, (ULONG*)G.pFree_work);
    G.Shitai_num++;
}

VOID Shitai_tmd_load(VOID)
{
    pShitai_tmd = (ULONG*)G.pFree_work;
    if ((INT)Cd_read(SHITAI_TM2, (ULONG*)G.pFree_work, 1, "SHITAI") > 0)
    {
        G.pFree_work += Mapping_tmd(2, pShitai_tmd, 0xF, 8);
    }
}

VOID Shitai_trans(VOID)
{
    ULONG n;                        // bodies left
    SHITAI_WORK* pBody;             // body being drawn
    MATRIX Mat;                     // scratch matrix: the light matrix, then the model-to-screen matrix

    pBody = G.Shitai;
    for (n = G.Shitai_num; n != 0; n--, pBody++)
    {
        RotMatrix(&pBody->Rot, &pBody->Mat);
        CompM(pBody->pSuper, &pBody->Mat, &pBody->Lmat);
        // lighting: the lights of the cut at the body, their directions turned into the
        // model's axes; then the model-to-screen transform
        Set_light((VECTOR*)pBody->Lmat.t);
        SetColorMatrix(&Shitai_color_mat);
        MulMatrix0(&Shitai_light_mat, &pBody->Lmat, &Mat);
        SetLightMatrix(&Mat);
        CompM(&GsWSMATRIX, &pBody->Lmat, &Mat);
        SetRotMatrix(&Mat);
        SetTransMatrix(&Mat);
        if (Hit_ck_point4(pBody->Lmat.t, G.Cccut) != 0)
        {
            if (pBody->Attribute & OM_LIGHT_OFF)
            {
                SortGT3_lno(pBody->pTmd, pBody->pPacket + G.Cbuf_id, (CVECTOR*)&pBody->Poly_rgb, 0);
                SortGT4_lno(pBody->pTmd2, pBody->pPacket2 + G.Cbuf_id, (CVECTOR*)&pBody->Poly_rgb, 0);
            }
            else
            {
                SortGT3_neo(pBody->pTmd, pBody->pPacket + G.Cbuf_id, (CVECTOR*)&pBody->Poly_rgb, 0);
                SortGT4_neo(pBody->pTmd2, pBody->pPacket2 + G.Cbuf_id, (CVECTOR*)&pBody->Poly_rgb, 0);
            }
        }
    }
}
