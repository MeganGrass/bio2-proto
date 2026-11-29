/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MD_SUB.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
#include "DEF\GTE.H"
#include "MD_SUB.H"
#include "CD.H"
#include "EM_SUB.H"
#include "MAIN.H"
#include "MONITOR.H"
#include "OM.H"
#include "SLD.H"
#include "SUB.H"
#include "VIEW.H"
#include "DEF\FILECODE.H"

// the vertex a packed primitive word names in its high half
#define VERT(sp, w) ((SVECTOR*)((UCHAR*)(sp) + (((w) & 0xFFFF0000) >> 13)))

// message end routines, by *Moji.Mess_end (MOJIDISP)
CODE_PTR Mess_func_tbl[1] =
{
    (CODE_PTR)Item_aot_off    // 0 //
};

// enemy model files of the first character, by enemy Id - 0x10: {offset sector, size}
ULONG Emd_pos_tbl0[64][2] =
{
    { 0x0000, 0x000345E0 },    // 0 //
    { 0x0069, 0x00034500 },    // 1 //
    { 0x00D2, 0x00034960 },    // 2 //
    { 0x013C, 0x00037248 },    // 3 //
    { 0x0000, 0x00000000 },    // 4 //
    { 0x0000, 0x00000000 },    // 5 //
    { 0x01AB, 0x00034250 },    // 6 //
    { 0x0000, 0x00000000 },    // 7 //
    { 0x0214, 0x000345C0 },    // 8 //
    { 0x0000, 0x00000000 },    // 9 //
    { 0x027D, 0x00012EC0 },    // 10 //
    { 0x0000, 0x00000000 },    // 11 //
    { 0x0000, 0x00000000 },    // 12 //
    { 0x0000, 0x00000000 },    // 13 //
    { 0x0000, 0x00000000 },    // 14 //
    { 0x0000, 0x00000000 },    // 15 //
    { 0x02A3, 0x0002AFB8 },    // 16 //
    { 0x02F9, 0x00011138 },    // 17 //
    { 0x0000, 0x00000000 },    // 18 //
    { 0x0000, 0x00000000 },    // 19 //
    { 0x031C, 0x0000883C },    // 20 //
    { 0x032E, 0x0001F4A0 },    // 21 //
    { 0x036D, 0x0000832C },    // 22 //
    { 0x037E, 0x00032BD0 },    // 23 //
    { 0x0000, 0x00000000 },    // 24 //
    { 0x03E4, 0x000364D8 },    // 25 //
    { 0x0000, 0x00000000 },    // 26 //
    { 0x0451, 0x00040270 },    // 27 //
    { 0x0000, 0x00000000 },    // 28 //
    { 0x04D2, 0x0000E798 },    // 29 //
    { 0x0000, 0x00000000 },    // 30 //
    { 0x0000, 0x00000000 },    // 31 //
    { 0x04EF, 0x00037464 },    // 32 //
    { 0x0000, 0x00000000 },    // 33 //
    { 0x0000, 0x00000000 },    // 34 //
    { 0x0000, 0x00000000 },    // 35 //
    { 0x0000, 0x00000000 },    // 36 //
    { 0x0000, 0x00000000 },    // 37 //
    { 0x055E, 0x0001F658 },    // 38 //
    { 0x0000, 0x00000000 },    // 39 //
    { 0x0000, 0x00000000 },    // 40 //
    { 0x0000, 0x00000000 },    // 41 //
    { 0x0000, 0x00000000 },    // 42 //
    { 0x0000, 0x00000000 },    // 43 //
    { 0x0000, 0x00000000 },    // 44 //
    { 0x0000, 0x00000000 },    // 45 //
    { 0x0000, 0x00000000 },    // 46 //
    { 0x0000, 0x00000000 },    // 47 //
    { 0x059D, 0x00029E78 },    // 48 //
    { 0x0000, 0x00000000 },    // 49 //
    { 0x05F1, 0x00020F9C },    // 50 //
    { 0x0000, 0x00000000 },    // 51 //
    { 0x0000, 0x00000000 },    // 52 //
    { 0x0633, 0x00029E78 },    // 53 //
    { 0x0000, 0x00000000 },    // 54 //
    { 0x0687, 0x00029E78 },    // 55 //
    { 0x0000, 0x00000000 },    // 56 //
    { 0x06DB, 0x00022574 },    // 57 //
    { 0x0000, 0x00000000 },    // 58 //
    { 0x0720, 0x00022000 },    // 59 //
    { 0x0000, 0x00000000 },    // 60 //
    { 0x0764, 0x0002A19C },    // 61 //
    { 0x0000, 0x00000000 },    // 62 //
    { 0x0000, 0x00000000 }     // 63 //
};

// check bytes of those files
UCHAR Emd_sum_tbl0[64] =
{
    0xB9,    // 0 //
    0xF1,    // 1 //
    0x67,    // 2 //
    0x8C,    // 3 //
    0x00,    // 4 //
    0x00,    // 5 //
    0x67,    // 6 //
    0x00,    // 7 //
    0x71,    // 8 //
    0x00,    // 9 //
    0xC6,    // 10 //
    0x00,    // 11 //
    0x00,    // 12 //
    0x00,    // 13 //
    0x00,    // 14 //
    0x00,    // 15 //
    0xC2,    // 16 //
    0xD8,    // 17 //
    0x00,    // 18 //
    0x00,    // 19 //
    0x15,    // 20 //
    0x1E,    // 21 //
    0x09,    // 22 //
    0xBC,    // 23 //
    0x00,    // 24 //
    0x5E,    // 25 //
    0x00,    // 26 //
    0x97,    // 27 //
    0x00,    // 28 //
    0xA0,    // 29 //
    0x00,    // 30 //
    0x00,    // 31 //
    0xC0,    // 32 //
    0x00,    // 33 //
    0x00,    // 34 //
    0x00,    // 35 //
    0x00,    // 36 //
    0x00,    // 37 //
    0x66,    // 38 //
    0x00,    // 39 //
    0x00,    // 40 //
    0x00,    // 41 //
    0x00,    // 42 //
    0x00,    // 43 //
    0x00,    // 44 //
    0x00,    // 45 //
    0x00,    // 46 //
    0x00,    // 47 //
    0x32,    // 48 //
    0x00,    // 49 //
    0xB1,    // 50 //
    0x00,    // 51 //
    0x00,    // 52 //
    0x32,    // 53 //
    0x00,    // 54 //
    0x32,    // 55 //
    0x00,    // 56 //
    0x0D,    // 57 //
    0x00,    // 58 //
    0xF4,    // 59 //
    0x00,    // 60 //
    0xD5,    // 61 //
    0x00,    // 62 //
    0x00     // 63 //
};

// enemy model files of the other character, by enemy Id - 0x10: {offset sector, size}
ULONG Emd_pos_tbl1[64][2] =
{
    { 0x0000, 0x00034720 },    // 0 //
    { 0x0069, 0x00034640 },    // 1 //
    { 0x00D2, 0x00034AA0 },    // 2 //
    { 0x013C, 0x0003777C },    // 3 //
    { 0x0000, 0x00000000 },    // 4 //
    { 0x0000, 0x00000000 },    // 5 //
    { 0x01AB, 0x00034390 },    // 6 //
    { 0x0000, 0x00000000 },    // 7 //
    { 0x0214, 0x00034700 },    // 8 //
    { 0x0000, 0x00000000 },    // 9 //
    { 0x027D, 0x00012EC0 },    // 10 //
    { 0x0000, 0x00000000 },    // 11 //
    { 0x0000, 0x00000000 },    // 12 //
    { 0x0000, 0x00000000 },    // 13 //
    { 0x0000, 0x00000000 },    // 14 //
    { 0x0000, 0x00000000 },    // 15 //
    { 0x02A3, 0x0002AFB8 },    // 16 //
    { 0x02F9, 0x000112DC },    // 17 //
    { 0x0000, 0x00000000 },    // 18 //
    { 0x0000, 0x00000000 },    // 19 //
    { 0x031C, 0x0000883C },    // 20 //
    { 0x032E, 0x0001F4A0 },    // 21 //
    { 0x036D, 0x0000832C },    // 22 //
    { 0x037E, 0x00032984 },    // 23 //
    { 0x0000, 0x00000000 },    // 24 //
    { 0x03E4, 0x00036284 },    // 25 //
    { 0x0000, 0x00000000 },    // 26 //
    { 0x0451, 0x00041824 },    // 27 //
    { 0x0000, 0x00000000 },    // 28 //
    { 0x04D5, 0x0000E798 },    // 29 //
    { 0x0000, 0x00000000 },    // 30 //
    { 0x0000, 0x00000000 },    // 31 //
    { 0x04F2, 0x00037464 },    // 32 //
    { 0x0000, 0x00000000 },    // 33 //
    { 0x0000, 0x00000000 },    // 34 //
    { 0x0000, 0x00000000 },    // 35 //
    { 0x0000, 0x00000000 },    // 36 //
    { 0x0000, 0x00000000 },    // 37 //
    { 0x0561, 0x0001F658 },    // 38 //
    { 0x0000, 0x00000000 },    // 39 //
    { 0x0000, 0x00000000 },    // 40 //
    { 0x0000, 0x00000000 },    // 41 //
    { 0x0000, 0x00000000 },    // 42 //
    { 0x0000, 0x00000000 },    // 43 //
    { 0x0000, 0x00000000 },    // 44 //
    { 0x0000, 0x00000000 },    // 45 //
    { 0x0000, 0x00000000 },    // 46 //
    { 0x0000, 0x00000000 },    // 47 //
    { 0x05A0, 0x00029E78 },    // 48 //
    { 0x0000, 0x00000000 },    // 49 //
    { 0x05F4, 0x00020F9C },    // 50 //
    { 0x0000, 0x00000000 },    // 51 //
    { 0x0000, 0x00000000 },    // 52 //
    { 0x0636, 0x00029E78 },    // 53 //
    { 0x0000, 0x00000000 },    // 54 //
    { 0x068A, 0x00029E78 },    // 55 //
    { 0x0000, 0x00000000 },    // 56 //
    { 0x06DE, 0x00022574 },    // 57 //
    { 0x0000, 0x00000000 },    // 58 //
    { 0x0723, 0x00022000 },    // 59 //
    { 0x0000, 0x00000000 },    // 60 //
    { 0x0767, 0x0002A19C },    // 61 //
    { 0x0000, 0x00000000 },    // 62 //
    { 0x0000, 0x00000000 }     // 63 //
};

// check bytes of those files
UCHAR Emd_sum_tbl1[64] =
{
    0xE8,    // 0 //
    0x1F,    // 1 //
    0x24,    // 2 //
    0xE1,    // 3 //
    0x00,    // 4 //
    0x00,    // 5 //
    0xE5,    // 6 //
    0x00,    // 7 //
    0xBC,    // 8 //
    0x00,    // 9 //
    0xC6,    // 10 //
    0x00,    // 11 //
    0x00,    // 12 //
    0x00,    // 13 //
    0x00,    // 14 //
    0x00,    // 15 //
    0x75,    // 16 //
    0xD1,    // 17 //
    0x00,    // 18 //
    0x00,    // 19 //
    0x15,    // 20 //
    0xF4,    // 21 //
    0x09,    // 22 //
    0xD8,    // 23 //
    0x00,    // 24 //
    0xA4,    // 25 //
    0x00,    // 26 //
    0x47,    // 27 //
    0x00,    // 28 //
    0xA0,    // 29 //
    0x00,    // 30 //
    0x00,    // 31 //
    0xE5,    // 32 //
    0x00,    // 33 //
    0x00,    // 34 //
    0x00,    // 35 //
    0x00,    // 36 //
    0x00,    // 37 //
    0x66,    // 38 //
    0x00,    // 39 //
    0x00,    // 40 //
    0x00,    // 41 //
    0x00,    // 42 //
    0x00,    // 43 //
    0x00,    // 44 //
    0x00,    // 45 //
    0x00,    // 46 //
    0x00,    // 47 //
    0x32,    // 48 //
    0x00,    // 49 //
    0xB1,    // 50 //
    0x00,    // 51 //
    0x00,    // 52 //
    0x32,    // 53 //
    0x00,    // 54 //
    0x32,    // 55 //
    0x00,    // 56 //
    0x0D,    // 57 //
    0x00,    // 58 //
    0xF4,    // 59 //
    0x00,    // 60 //
    0xD5,    // 61 //
    0x00,    // 62 //
    0x00     // 63 //
};

// unused
UCHAR Md_unused_data0[0x40] = { 0 };

// enemy model path, unused
CHAR Emd_name[40] = "d:/bio2/psx/data/em00.bin";

// the same for a player's enemy model, unused
CHAR Emd_pl_name[40] = "d:/bio2/psx/data/pl00em00.bin";

// unused
UCHAR Md_unused_data1[12] = { 0 };

// scale of a part's polygon offsets for each blast frame
SHORT Bomb_tbl[30] =
{
    0x001E,    // 0 //
    0x003B,    // 1 //
    0x0057,    // 2 //
    0x0072,    // 3 //
    0x008C,    // 4 //
    0x00A5,    // 5 //
    0x00BD,    // 6 //
    0x00D4,    // 7 //
    0x00EA,    // 8 //
    0x00FF,    // 9 //
    0x0113,    // 10 //
    0x0126,    // 11 //
    0x0138,    // 12 //
    0x0149,    // 13 //
    0x0159,    // 14 //
    0x0168,    // 15 //
    0x0176,    // 16 //
    0x0183,    // 17 //
    0x018F,    // 18 //
    0x019A,    // 19 //
    0x01A4,    // 20 //
    0x01AD,    // 21 //
    0x01B5,    // 22 //
    0x01BC,    // 23 //
    0x01C2,    // 24 //
    0x01C7,    // 25 //
    0x01CB,    // 26 //
    0x01CE,    // 27 //
    0x01D0,    // 28 //
    0x01D1     // 29 //
};

VOID Item_aot_off(VOID)
{
    SCE_AOT* pAot;                  // the item's AOT record
    ITEM_AOT_DATA* pData;           // its item data

    pAot = G.pAot_data;
    pAot->Id = 0;

    if (pAot->Type & 0x80)
    {
        pData = (ITEM_AOT_DATA*)((UCHAR*)pAot + 0x14);
    }
    else
    {
        pData = (ITEM_AOT_DATA*)((UCHAR*)pAot + 0xC);
    }

    Ob_model[pData->Om_no].Be_flg = 0;
    Flg_on(G.SaveData.Item_flg, pData->Flg_no);
    G.SaveData.Get_id = pData->Item_id;
}

ULONG Tmd_tex_move(UCHAR Mode, ULONG* pTmd, LONG Du, LONG Dv)
{
    ULONG Id;                       // TMD id word
    ULONG Obj_num;                  // number of objects
    ULONG i;                        // object
    ULONG j;                        // primitive
    ULONG Prim_num;                 // primitives of the object
    ULONG* pPrim;                   // primitive
    ULONG Head;                     // primitive header word
    ULONG Len;                      // header word shifted: the packet length in words is its low byte

    Id = pTmd[0];

    if (pTmd[1] == 0)
    {
        mapModelingData(pTmd + 1);
    }

    Obj_num = pTmd[2];
    pTmd += 3;

    for (i = 0; i < Obj_num; i++, pTmd += 7)
    {
        pPrim = ((TMD_OBJ*)pTmd)->primitive_top;
        Prim_num = ((TMD_OBJ*)pTmd)->n_primitive;

        for (j = 0; j < Prim_num; j++)
        {
            Head = *pPrim;
            Len = Head >> 8;

            if (Head & 0x4000000)
            {
                switch (Mode)
                {
                case 2:
                    pPrim[2] += Du << 16;
                    // fall through
                case 1:
                    pPrim[1] += Dv << 22;
                    break;
                case 0:
                    pPrim[2] += Du << 16;
                    break;
                }
            }

            pPrim += (Len & 0xFF) + 1;
        }
    }

    return Id;
}

ULONG Mapping_tmd(UCHAR Mode, ULONG* pTmd_adr, ULONG Ctp, ULONG Ccl)
{
    ULONG* pPrim;                   // texture record
    ULONG* pPrim2;                  // first object's texture records, the start of the block moved
    TMD_OBJ* pTmd;                  // object entries
    ULONG i;                        // object
    ULONG j;                        // texture record
    ULONG nObj;                     // number of objects
    ULONG nPoly;                    // records of the object
    ULONG Length;                   // words per record, 3 or 4
    ULONG Psize;                    // size of all records in bytes
    ULONG tmd_id;                   // first word of the file
    ULONG* pNp;                     // record count and pointer, 7 words per object (2nd loop)
    ULONG* pNum;                    // the same, for the 1st loop

    tmd_id = pTmd_adr[0];
    if (pTmd_adr[1] == 0)
    {
        mapModelingData(pTmd_adr + 1);
    }
    Psize = 0;
    nObj = pTmd_adr[2];
    pTmd_adr += 3;
    pTmd = (TMD_OBJ*)pTmd_adr;
    pPrim2 = pTmd[0].scale;

    i = 0;
    if (i < nObj)
    {
        pNum = (ULONG*)pTmd + 5;
        for (; i < nObj; i++)
        {
            nPoly = pNum[i * 7];
            Length = (i & 1) + 3;
            pPrim = (ULONG*)pNum[i * 7 + 1];
            Psize += Length * (nPoly << 2);

            for (j = 0; j < nPoly; j++)
            {
                switch (Mode)
                {
                case 2:
                    pPrim[1] += Ctp << 16;
                case 1:
                    pPrim[0] += Ccl << 22;
                    break;
                case 0:
                    pPrim[1] += Ctp << 16;
                    break;
                }
                pPrim += Length;
            }
        }
    }

    pPrim = (ULONG*)(MD_PRIM_TOP - Psize);
    memcpy16(pPrim, pPrim2, Psize);

    for (i = 0; i < nObj; i++)
    {
        pNp = (ULONG*)pTmd + 5;
        nPoly = pNp[i * 7];
        Length = (i & 1) + 3;
        pNp[i * 7 + 1] = (ULONG)pPrim;
        pPrim += Length * nPoly;
    }
    return tmd_id;
}

ULONG* Emd_load(ULONG Id, ULONG Model_type, ENEMY_WORK* pEm, UCHAR* Mem_top)
{
    LONG* Chg_id;                   // offset table, found through the file's first word
    ULONG* Head;                    // head of the model TMD
    LONG Shift;                     // words the data moves down for Model_type 2
    ULONG End;                      // result of Mapping_tmd
    UCHAR Ctp;                      // texture page
    UCHAR Ccl;                      // CLUT row
    UCHAR no;                       // enemy number, Id - 0x10

    no = pEm->Id - 0x10;
    if ((LONG)G.Status_flg >= 0)
    {
        Cd_rd_ctrl.File_no = CDEMD0_EMS;
        Cd_rd_ctrl.Size = Emd_pos_tbl0[no][1];
        Cd_rd_ctrl.Sector = Emd_pos_tbl0[no][0];
        floc[CDEMD0_EMS].sum = Emd_sum_tbl0[no];
    }
    else
    {
        Cd_rd_ctrl.File_no = CDEMD1_EMS;
        Cd_rd_ctrl.Size = Emd_pos_tbl1[no][1];
        Cd_rd_ctrl.Sector = Emd_pos_tbl1[no][0];
        floc[CDEMD1_EMS].sum = Emd_sum_tbl1[no];
    }
    Cd_rd_ctrl.Sector += (floc[Cd_rd_ctrl.File_no].sec_high << 16) + floc[Cd_rd_ctrl.File_no].sector;
    Cd_read_adr((ULONG*)Mem_top, 1, "EMD");

    Chg_id = (LONG*)(Mem_top + *(LONG*)Mem_top);
    pEm->pSa_dat = (ULONG*)(Mem_top + Chg_id[0]);
    pEm->pSeq_t_ptr = (ULONG*)(Mem_top + Chg_id[1]);
    pEm->pKan_t_ptr = (KAN_HEAD*)(Mem_top + Chg_id[2]);
    pEm->pSub0_seq_t_ptr = (ULONG*)(Mem_top + Chg_id[3]);
    pEm->pSub0_kan_t_ptr = (KAN_HEAD*)(Mem_top + Chg_id[4]);
    pEm->pSub1_seq_t_ptr = (ULONG*)(Mem_top + Chg_id[5]);
    pEm->pSub1_kan_t_ptr = (KAN_HEAD*)(Mem_top + Chg_id[6]);
    pEm->pTmd = (ULONG*)(Mem_top + Chg_id[7]);
    *pEm->pTmd = Chg_id[8] - Chg_id[7];
    pEm->Poly_rgb = 0x808080;

    // Model_type 1: move the model down over the sub0 animation data
    if (pEm->Model_type == 1)
    {
        memcpy16(Mem_top + Chg_id[3], Mem_top + Chg_id[7], *pEm->pTmd);
        pEm->pTmd = (ULONG*)(Mem_top + Chg_id[3]);
    }

    // Model_type 2: drop the base animation and use the player's
    if (pEm->Model_type == 2)
    {
        memcpy16(Mem_top + Chg_id[1], Mem_top + Chg_id[3], Chg_id[8] - Chg_id[3]);
        Shift = Chg_id[3] - Chg_id[1];
        Shift /= 4;
        pEm->pTmd -= Shift;
        pEm->pSub0_seq_t_ptr -= Shift;
        pEm->pSub0_kan_t_ptr = (KAN_HEAD*)((ULONG*)pEm->pSub0_kan_t_ptr - Shift);
        pEm->pSub1_seq_t_ptr -= Shift;
        pEm->pSub1_kan_t_ptr = (KAN_HEAD*)((ULONG*)pEm->pSub1_kan_t_ptr - Shift);
        pEm->pSeq_t_ptr = G.Player.pSeq_t_ptr;
        pEm->pKan_t_ptr = G.Player.pKan_t_ptr;
    }

    pEm->Clut = Ccl = G.Cclut;
    pEm->Tpage = Ctp = G.Ctpage;
    Mapping_tim(Mem_top + Chg_id[8]);
    Task_sleep(1);

    End = Mapping_tmd(2, pEm->pTmd, Ctp, Ccl);
    Head = pEm->pTmd;
    pEm->pTmd = Head + 3;
    pEm->pTmd2 = Head + 10;
    return (ULONG*)((UCHAR*)pEm->pTmd + (((End >> 2) << 2) - 0xC));
}

ULONG* PresetObjectGT3_tmd(MD_WORK* pMw, ULONG* G_packet)
{
    ULONG* p;                       // TMD object entry
    ULONG Poly_num;                 // triangles
    ULONG* pPrim_ptr;               // raw TMD packet
    ULONG Late;                     // semi-transparency bits added to the texture page
    POLY_GT3* gt3;                  // packet being built

    p = (ULONG*)pMw->pTmd;
    pMw->pPacket = (POLY_GT3*)G_packet;
    gt3 = (POLY_GT3*)G_packet;
    Poly_num = p[5];
    G_packet += Poly_num * 20;
    Late = (pMw->Attribute & 0xC) << 19;
    pPrim_ptr = (ULONG*)p[4];
    while (Poly_num-- != 0)
    {
        setPolyGT3(gt3);
        *(ULONG*)&gt3->r0 = 0x34808080;
        *(ULONG*)&gt3->u0 = pPrim_ptr[1];
        *(ULONG*)&gt3->r1 = 0x00808080;
        *(ULONG*)&gt3->u1 = pPrim_ptr[2] | Late;
        *(ULONG*)&gt3->r2 = 0x00808080;
        *(ULONG*)&gt3->u2 = pPrim_ptr[3];
        gt3[1] = gt3[0];
        gt3 += 2;
        pPrim_ptr += 7;
    }
    return G_packet;
}

ULONG* PresetObjectGT4_tmd(MD_WORK* pMw, ULONG* G_packet)
{
    ULONG* p;                       // TMD object entry
    ULONG Poly_num;                 // quadrangles
    ULONG* pPrim_ptr;               // raw TMD packet
    ULONG Late;                     // semi-transparency bits added to the texture page
    POLY_GT4* gt4;                  // packet being built

    p = (ULONG*)pMw->pTmd2;
    pMw->pPacket2 = (POLY_GT4*)G_packet;
    gt4 = (POLY_GT4*)G_packet;
    Poly_num = p[5];
    G_packet += Poly_num * 26;
    Late = (pMw->Attribute & 0xC) << 19;
    pPrim_ptr = (ULONG*)p[4];
    while (Poly_num-- != 0)
    {
        setPolyGT4(gt4);
        *(ULONG*)&gt4->r0 = 0x34808080;
        *(ULONG*)&gt4->u0 = pPrim_ptr[1];
        *(ULONG*)&gt4->r1 = 0x00808080;
        *(ULONG*)&gt4->u1 = pPrim_ptr[2] | Late;
        *(ULONG*)&gt4->r2 = 0x00808080;
        *(ULONG*)&gt4->u2 = pPrim_ptr[3];
        *(ULONG*)&gt4->r3 = 0x00808080;
        *(ULONG*)&gt4->u3 = pPrim_ptr[4];
        gt4[1] = gt4[0];
        gt4 += 2;
        pPrim_ptr += 9;
    }
    return G_packet;
}

VOID mapModelingData(ULONG* pHead)
{
    ULONG nPoly;                    // object headers left
    ULONG* pT_head;                 // object header
    ULONG ad_head;                  // address the offsets are relative to

    if (pHead[0] == 0)
    {
        pHead[0] = 1;
        nPoly = pHead[1];
        pT_head = pHead + 2;
        ad_head = (ULONG)pT_head;
        do
        {
            pT_head[0] += ad_head;
            pT_head[2] += ad_head;
            pT_head[4] += ad_head;
            pT_head[6] += ad_head;
            pT_head += 7;
        } while (--nPoly);
    }
}

VOID SortGT3_tmd(TMD_HEAD* pTmd, POLY_GT3* bp, CVECTOR* pCol, ULONG Toumei)
{
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry
    SVECTOR* s0;                    // first normal
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG D;                         // normal clip result, then depth, then the old link
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    sp = pTmd->pVert;
    np = pTmd->pNorm;
    p_prim = (SHORT*)pTmd->pPrim + 8;
    n = pTmd->n_prim;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x34 | (Toumei << 1);
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0x9000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        s0 = np + p_prim[0];
        gte_nclip();
        p_prim += 14;
        s3 = sp + p_prim[1];
        gte_stopz(&D);
        if (D < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
        }
        else
        {
            gte_ldv3(s0, s1, s2);
            gte_ncct();
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            gte_stsxy3_gt3(bp);
            gte_strgb3_gt3(bp);
            gte_avsz3();
            gte_stotz(&D);
            if ((D >> 6) != 0)
            {
                tmp = ot + (D >> 4);
                D = *tmp;
                *tmp = (ULONG)bp & Mask;
                *(ULONG*)bp = (Mask & D) | Len;
            }
            bp += 2;
        }
    }
}

VOID SortGT4_tmd(TMD_HEAD* pTmd, POLY_GT4* bp, CVECTOR* pCol, ULONG Toumei)
{
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry, or the address of the fourth screen vertex
    SVECTOR* s0;                    // first normal, or the fourth vertex
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG D;                         // normal clip result, then depth, then the old link
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag
    CVECTOR* pRgb3;                 // fourth vertex colour of the packet

    sp = pTmd->pVert;
    np = pTmd->pNorm;
    p_prim = (SHORT*)pTmd->pPrim + 10;
    n = pTmd->n_prim;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x3C | (Toumei << 1);
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0xC000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        s0 = np + p_prim[0];
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        gte_nclip();
        p_prim += 18;
        s3 = sp + p_prim[1];
        gte_stopz(&D);
        if (D < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
        }
        else
        {
            gte_ldv3(s0, s1, s2);
            gte_ncct();
            tmp = (ULONG*)&bp->x3;
            pRgb3 = (CVECTOR*)&bp->r3;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            s0 = sp + p_prim[-11];
            gte_stsxy3_gt4(bp);
            gte_strgb3_gt4(bp);
            gte_ldv0(s0);
            gte_rtps();
            s0 = np + p_prim[-12];
            gte_stsxy((LONG*)tmp);
            gte_avsz4();
            gte_stotz(&D);
            if ((D >> 6) != 0)
            {
                gte_ldv0(s0);
                gte_nccs();
                tmp = ot + (D >> 4);
                D = *tmp;
                *tmp = (ULONG)bp & Mask;
                gte_strgb(pRgb3);
                *(ULONG*)bp = (Mask & D) | Len;
            }
            bp += 2;
        }
    }
}

VOID CompM(MATRIX* m0, MATRIX* m1, MATRIX* m2)
{
    LONG* v;                        // translation vector read, then written

    gte_SetRotMatrix(m0);
    gte_ldclmv(m1);
    gte_rtir();
    gte_stclmv(m2);
    gte_ldclmv((CHAR*)m1 + 2);
    gte_rtir();
    gte_stclmv((CHAR*)m2 + 2);
    gte_ldclmv((CHAR*)m1 + 4);
    gte_rtir();
    v = m1->t;
    gte_stclmv((CHAR*)m2 + 4);
    gte_SetTransMatrix(m0);
    gte_ldlv0(v);
    gte_rt();
    v = m2->t;
    gte_stlvnl(v);
}

VOID SortGT3_lno(TMD_HEAD* pTmd, POLY_GT3* bp, CVECTOR* pCol, ULONG Toumei)
{
    SVECTOR* sp;                    // vertex table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG Opz;                       // normal clip result
    ULONG Otz;                      // depth, then the old link
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    sp = pTmd->pVert;
    p_prim = (SHORT*)pTmd->pPrim;
    n = pTmd->n_prim;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x34 | (Toumei << 1);
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0x9000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        p_prim += 6;
        n--;
        s1 = sp + p_prim[3];
        s2 = sp + p_prim[5];
        gte_stsxy3_gt3(bp);
        gte_nclip();
        s3 = sp + p_prim[1];
        gte_stopz(&Opz);
        if (Opz >= 0)
        {
            gte_avsz3();
            *(ULONG*)&bp->r0 = *(ULONG*)pCol;
            gte_stotz(&Otz);
            if ((Otz >> 6) != 0)
            {
                tmp = ot + (Otz >> 4);
                Otz = *tmp;
                *tmp = (ULONG)bp & Mask;
                *(ULONG*)bp = (Mask & Otz) | Len;
            }
        }
        bp += 2;
    }
}

VOID SortGT4_lno(TMD_HEAD* pTmd, POLY_GT4* bp, CVECTOR* pCol, ULONG Toumei)
{
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry, or the address of the fourth screen vertex
    SVECTOR* s0;                    // first normal, or the fourth vertex
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG Opz;                       // normal clip result
    ULONG Otz;                      // depth, then the old link
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    sp = pTmd->pVert;
    np = pTmd->pNorm;
    p_prim = (SHORT*)pTmd->pPrim;
    n = pTmd->n_prim;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x3C | (Toumei << 1);
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0xC000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        gte_stsxy3_gt4(bp);
        gte_nclip();
        p_prim += 8;
        s3 = sp + p_prim[1];
        gte_stopz(&Opz);
        if (Opz < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
        }
        else
        {
            tmp = (ULONG*)&bp->x3;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            s0 = sp + p_prim[-1];
            *(ULONG*)&bp->r0 = *(ULONG*)pCol;
            gte_ldv0(s0);
            gte_rtps();
            s0 = np + p_prim[-2];    // the value is not used
            gte_stsxy((LONG*)tmp);
            gte_avsz4();
            gte_stotz(&Otz);
            if ((Otz >> 6) != 0)
            {
                tmp = ot + (Otz >> 4);
                Otz = *tmp;
                *tmp = (ULONG)bp & Mask;
                *(ULONG*)bp = (Mask & Otz) | Len;
            }
            bp += 2;
        }
    }
}

VOID Texture_Move(MD_WORK* pW, USHORT Tpage, USHORT U, USHORT V, USHORT Clut)
{
    POLY_GT3* gt3;                  // triangle packet
    POLY_GT4* gt4;                  // quadrangle packet
    ULONG n;                        // packets left

    gt3 = pW->pPacket;
    gt4 = pW->pPacket2;
    n = pW->pTmd->n_prim * 2;
    while (n-- != 0)
    {
        gt3->u0 += U;
        gt3->v0 += V;
        gt3->u1 += U;
        gt3->v1 += V;
        gt3->u2 += U;
        gt3->v2 += V;
        gt3->tpage = (gt3->tpage & 0xFFE0) | (Tpage & 0x1F);
        gt3->clut = ((((gt3->clut & 0x7FC0) >> 6) + Clut) << 6) | (gt3->clut & 0x7FC0);
        gt3++;
    }

    n = pW->pTmd2->n_prim * 2;
    while (n-- != 0)
    {
        gt4->u0 += U;
        gt4->v0 += V;
        gt4->u1 += U;
        gt4->v1 += V;
        gt4->u2 += U;
        gt4->v2 += V;
        gt4->u3 += U;
        gt4->v3 += V;
        gt4->tpage = (gt4->tpage & 0xFFE0) | (Tpage & 0x1F);
        gt4->clut = ((((gt4->clut & 0x7FC0) >> 6) + Clut) << 6) | (gt4->clut & 0x7FC0);
        gt4++;
    }
}

VOID Bomb_Parts_SortGT3(TMD_HEAD* pTmd, POLY_GT3* pPacket, PARTS_W* pP)
{
    POLY_GT3* bp;                   // packet of the current display buffer
    SVECTOR* sp;                    // vertex table
    ULONG* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    VECTOR* v;                      // translation of bbm1, written through the GTE
    MATRIX bbm1;                    // matrix whose translation is replaced per polygon
    MATRIX bbm0;                    // the rotation and translation set on entry
    LONG D2[6];                     // depth, then the old link
    ULONG cnt0;                     // polygons left
    ULONG Tb_cnt;                   // blast frame, index into Bomb_tbl
    ULONG rgb;                      // packet colour and code
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    bp = pPacket;
    p_prim = pTmd->pPrim;
    cnt0 = pTmd->n_prim;
    sp = pTmd->pVert;
    ot = G.Ot1[G.Cbuf_id];
    Len = 0x9000000;
    rgb = pP->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x34000000;
    Mask = 0xFFFFFF;

    s3 = sp + (p_prim[0] >> 16);
    s1 = sp + (p_prim[1] >> 16);
    s2 = sp + (p_prim[2] >> 16);

    Tb_cnt = pP->Free.Bomb.Cnt0;
    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;

    while (cnt0 != 0)
    {
        gte_SetTransMatrix(&bbm0);
        v->vx = (s1->vx >> 5) * Bomb_tbl[Tb_cnt];
        v->vy = ((s1->vy + 300) >> 6) * Bomb_tbl[Tb_cnt];
        v->vz = (s1->vz >> 5) * Bomb_tbl[Tb_cnt];
        gte_ldlv0(v);
        gte_rt();
        cnt0--;
        gte_stlvnl(v);
        gte_SetTransMatrix(&bbm1);
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        p_prim += 3;
        s3 = VERT(sp, p_prim[0]);
        s1 = VERT(sp, p_prim[1]);
        s2 = VERT(sp, p_prim[2]);
        gte_stsxy3_gt3(bp);
        *(ULONG*)&bp->r0 = rgb;
        *(ULONG*)&bp->r1 = rgb;
        *(ULONG*)&bp->r2 = rgb;
        gte_avsz3();
        gte_stotz(D2);
        if ((D2[0] >> 6) == 0)
        {
            bp += 2;
            continue;
        }
        tmp = ot + (D2[0] >> 4);
        D2[0] = *tmp;
        *tmp = (ULONG)bp & Mask;
        *(ULONG*)bp = (Mask & D2[0]) | Len;
        bp += 2;
    }
    gte_SetTransMatrix(&bbm0);
}

VOID Bomb_Parts_SortGT4(TMD_HEAD* pTmd, POLY_GT4* pPacket, PARTS_W* pP)
{
    POLY_GT4* bp;                   // packet of the current display buffer
    SVECTOR* sp;                    // vertex table
    ULONG* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry, or the address of the fourth screen vertex
    SVECTOR* s0;                    // first normal, or the fourth vertex
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    VECTOR* v;                      // translation of bbm1, written through the GTE
    MATRIX bbm0;                    // the rotation and translation set on entry
    MATRIX bbm1;                    // matrix whose translation is replaced per polygon
    LONG D2[6];                     // depth, then the old link
    ULONG cnt0;                     // polygons left
    SHORT Tb_cnt;                   // blast frame, index into Bomb_tbl
    ULONG rgb;                      // packet colour and code
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    bp = pPacket;
    p_prim = pTmd->pPrim;
    cnt0 = pTmd->n_prim;
    sp = pTmd->pVert;
    ot = G.Ot1[G.Cbuf_id];
    Len = 0xC000000;
    rgb = pP->Poly_rgb;
    rgb &= 0xFFFFFF;
    rgb |= 0x3C000000;
    Mask = 0xFFFFFF;

    s3 = sp + (p_prim[0] >> 16);
    s1 = sp + (p_prim[1] >> 16);
    s2 = sp + (p_prim[2] >> 16);

    Tb_cnt = pP->Free.Bomb.Cnt0;
    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;

    while (cnt0 != 0)
    {
        gte_SetTransMatrix(&bbm0);
        v->vx = (s1->vx >> 5) * Bomb_tbl[Tb_cnt];
        v->vy = ((s1->vy + 300) >> 6) * Bomb_tbl[Tb_cnt];
        v->vz = (s1->vz >> 5) * Bomb_tbl[Tb_cnt];
        gte_ldlv0(v);
        gte_rt();
        cnt0--;
        gte_stlvnl(v);
        gte_SetTransMatrix(&bbm1);
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        p_prim += 4;
        tmp = (ULONG*)&bp->x3;
        s3 = VERT(sp, p_prim[0]);
        s1 = VERT(sp, p_prim[1]);
        s2 = VERT(sp, p_prim[2]);
        s0 = VERT(sp, p_prim[-1]);
        gte_stsxy3_gt4(bp);
        *(ULONG*)&bp->r0 = rgb;
        *(ULONG*)&bp->r1 = rgb;
        *(ULONG*)&bp->r2 = rgb;
        *(ULONG*)&bp->r3 = rgb;
        gte_ldv0(s0);
        gte_rtps();
        gte_stsxy((LONG*)tmp);
        gte_avsz4();
        gte_stotz(D2);
        if ((D2[0] >> 6) == 0)
        {
            bp += 2;
            continue;
        }
        tmp = ot + (D2[0] >> 4);
        D2[0] = *tmp;
        *tmp = (ULONG)bp & Mask;
        *(ULONG*)bp = (Mask & D2[0]) | Len;
        bp += 2;
    }
    pP->Free.Bomb.Cnt0++;
    gte_SetTransMatrix(&bbm0);
}

VOID Ryu_Parts_SortGT3(TMD_HEAD* pTmd, POLY_GT3* pPacket, CVECTOR* pCol, PARTS_W* pP)
{
    POLY_GT3* bp;                   // packet of the current display buffer
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry
    SVECTOR* s0;                    // first normal
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    VECTOR vv;                      // height offset applied to the vertices
    MATRIX bbm0;                    // the rotation and translation set on entry
    MATRIX bbm1;                    // matrix whose translation is replaced per polygon
    VECTOR* v;                      // translation of bbm1, written through the GTE
    LONG D3;                        // normal clip result
    ULONG D2;                       // depth, then the old link
    ULONG n;                        // polygons left
    SHORT Y;                        // height of the part
    SHORT* pT;                      // height offset of this polygon type
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    bp = pPacket;
    p_prim = (SHORT*)pTmd->pPrim;
    n = pTmd->n_prim;
    sp = pTmd->pVert;
    np = pTmd->pNorm;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x34;
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0x9000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    pT = &pP->Free.Ryu.Gt3_y;
    vv.vx = 0;
    vv.vz = 0;
    *pT += pP->Free.Ryu.Gt3_gy;
    gte_ReadRotMatrix(&bbm0);
    Y = pP->Workm.t[1];
    v = (VECTOR*)bbm1.t;

    while (n != 0)
    {
        n--;
        vv.vy = *pT;
        if (Y + s3->vy + *pT > 0)
        {
            vv.vy = -Y - s3->vy;
        }
        gte_SetRotMatrix(&GsWSMATRIX);
        gte_ldlv0(&vv);
        gte_rtv0();
        s0 = np + p_prim[0];
        gte_stlvnl(v);
        gte_SetRotMatrix(&bbm0);
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        v->vx += bbm0.t[0];
        gte_nclip();
        v->vy += bbm0.t[1];
        p_prim += 6;
        v->vz += bbm0.t[2];
        gte_stsxy3_gt3(bp);
        gte_stopz(&D3);
        gte_SetTransMatrix(&bbm1);
        gte_ldv0(s3);
        gte_rtps();
        s3 = sp + p_prim[1];
        gte_stsxy(&bp->x0);
        gte_SetTransMatrix(&bbm0);
        if (D3 < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
        }
        else
        {
            gte_ldv3(s0, s1, s2);
            gte_ncct();
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            gte_strgb3_gt3(bp);
            gte_avsz3();
            gte_stotz(&D2);
            if ((D2 >> 6) != 0)
            {
                tmp = ot + (D2 >> 4);
                D2 = *tmp;
                *tmp = (ULONG)bp & Mask;
                *(ULONG*)bp = (Mask & D2) | Len;
            }
            bp += 2;
        }
    }
}

VOID Ryu_Parts_SortGT4(TMD_HEAD* pTmd, POLY_GT4* pPacket, CVECTOR* pCol, PARTS_W* pP)
{
    POLY_GT4* bp;                   // packet of the current display buffer
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry, or the address of the fourth screen vertex
    SVECTOR* s0;                    // first normal, or the fourth vertex
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    VECTOR vv;                      // height offset applied to the vertices
    MATRIX bbm0;                    // the rotation and translation set on entry
    MATRIX bbm1;                    // matrix whose translation is replaced per polygon
    VECTOR* v;                      // translation of bbm1, written through the GTE
    LONG D3;                        // normal clip result
    ULONG D2;                       // depth, then the old link
    ULONG n;                        // polygons left
    SHORT Y;                        // height of the part
    SHORT* pT;                      // height offset of this polygon type
    CVECTOR* pRgb3;                 // fourth vertex colour of the packet
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    bp = pPacket;
    p_prim = (SHORT*)pTmd->pPrim;
    n = pTmd->n_prim;
    sp = pTmd->pVert;
    np = pTmd->pNorm;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x3C;
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0xC000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    gte_ReadRotMatrix(&bbm0);
    v = (VECTOR*)bbm1.t;
    vv.vx = 0;
    vv.vz = 0;
    pT = &pP->Free.Ryu.Gt4_y;
    *pT += pP->Free.Ryu.Gt4_gy;
    Y = pP->Workm.t[1];

    while (n != 0)
    {
        gte_SetRotMatrix(&bbm0);
        gte_SetTransMatrix(&bbm0);
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        s0 = np + p_prim[0];
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        gte_nclip();
        p_prim += 8;
        s3 = sp + p_prim[1];
        gte_stopz(&D3);
        if (D3 < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
        }
        else
        {
            gte_ldv3(s0, s1, s2);
            gte_ncct();
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            s0 = sp + p_prim[-1];
            vv.vy = *pT;
            if (Y + s0->vy + *pT > 0)
            {
                vv.vy = -Y - s0->vy;
            }
            gte_stsxy3_gt4(bp);
            gte_strgb3_gt4(bp);
            gte_SetRotMatrix(&GsWSMATRIX);
            gte_ldlv0(&vv);
            gte_rtv0();
            tmp = (ULONG*)&bp->x3;
            pRgb3 = (CVECTOR*)&bp->r3;
            gte_stlvnl(v);
            v->vx += bbm0.t[0];
            v->vy += bbm0.t[1];
            v->vz += bbm0.t[2];
            gte_SetRotMatrix(&bbm0);
            gte_SetTransMatrix(&bbm1);
            gte_ldv0(s0);
            gte_rtps();
            s0 = np + p_prim[-2];    // fourth normal
            gte_stsxy((LONG*)tmp);
            gte_avsz4();
            gte_stotz(&D2);
            if ((D2 >> 6) != 0)
            {
                gte_ldv0(s0);
                gte_nccs();
                tmp = ot + (D2 >> 4);
                D2 = *tmp;
                *tmp = (ULONG)bp & Mask;
                gte_strgb(pRgb3);
                *(ULONG*)bp = (Mask & D2) | Len;
            }
            bp += 2;
        }
    }
}

VOID Late_set(MD_WORK* pMw)
{
    POLY_GT3* gt3;                  // triangle packet
    POLY_GT4* gt4;                  // quadrangle packet
    ULONG i;                        // packets left

    gt3 = (POLY_GT3*)pMw->pPacket;
    i = pMw->pTmd->n_prim * 2;
    while (i-- != 0)
    {
        SetSemiTrans(gt3, 1);
        gt3->tpage |= 0x20;
        gt3++;
    }
    gt4 = (POLY_GT4*)pMw->pPacket2;
    i = pMw->pTmd2->n_prim * 2;
    while (i-- != 0)
    {
        SetSemiTrans(gt4, 1);
        gt4->tpage |= 0x20;
        gt4++;
    }
}

VOID Model_color_plus(MD_WORK* pMw, ULONG Pluscolor_1, ULONG Pluscolor_2)
{
    POLY_GT3* pGt3;                 // triangle packet of this buffer
    POLY_GT4* pGt4;                 // quadrangle packet of this buffer
    ULONG i;                        // polygons left

    i = pMw->pTmd->n_prim;
    pGt3 = (POLY_GT3*)pMw->pPacket + G.Cbuf_id;
    while (i-- != 0)
    {
        UCHAR r1;                   // new red of vertex 1
        UCHAR g1;                   // new green of vertex 1
        UCHAR b1;                   // new blue of vertex 1
        UCHAR r2;                   // new red of vertex 2
        UCHAR g2;                   // new green of vertex 2
        UCHAR b2;                   // new blue of vertex 2
        UCHAR c;                    // red of the colour being mixed in
        c = Pluscolor_1 & 0xFF;
        r1 = (pGt3->r1 + c) >> 1;
        g1 = (pGt3->g1 + ((Pluscolor_1 & 0xFF00) >> 8)) >> 1;
        b1 = (pGt3->b1 + ((Pluscolor_1 & 0xFF0000) >> 16)) >> 1;
        c = Pluscolor_2 & 0xFF;
        r2 = (pGt3->r2 + c) >> 1;
        g2 = (pGt3->g2 + ((Pluscolor_2 & 0xFF00) >> 8)) >> 1;
        pGt3->r1 = r1;
        pGt3->g1 = g1;
        pGt3->b1 = b1;
        pGt3->r2 = r2;
        pGt3->g2 = g2;
        b2 = (pGt3->b2 + ((Pluscolor_2 & 0xFF0000) >> 16)) >> 1;
        pGt3->b2 = b2;
        pGt3 += 2;
    }

    i = pMw->pTmd2->n_prim;
    pGt4 = (POLY_GT4*)pMw->pPacket2 + G.Cbuf_id;
    while (i-- != 0)
    {
        UCHAR r1;                   // new red of vertex 1
        UCHAR g1;                   // new green of vertex 1
        UCHAR b1;                   // new blue of vertex 1
        UCHAR r2;                   // new red of vertex 2
        UCHAR g2;                   // new green of vertex 2
        UCHAR b2;                   // new blue of vertex 2
        UCHAR c;                    // red of the colour being mixed in
        c = Pluscolor_1 & 0xFF;
        r1 = (pGt4->r1 + c) >> 1;
        g1 = (pGt4->g1 + ((Pluscolor_1 & 0xFF00) >> 8)) >> 1;
        b1 = (pGt4->b1 + ((Pluscolor_1 & 0xFF0000) >> 16)) >> 1;
        c = Pluscolor_2 & 0xFF;
        r2 = (pGt4->r2 + c) >> 1;
        g2 = (pGt4->g2 + ((Pluscolor_2 & 0xFF00) >> 8)) >> 1;
        pGt4->r1 = r1;
        pGt4->g1 = g1;
        pGt4->b1 = b1;
        pGt4->r2 = r2;
        pGt4->g2 = g2;
        b2 = (pGt4->b2 + ((Pluscolor_2 & 0xFF0000) >> 16)) >> 1;
        pGt4->b2 = b2;
        pGt4 += 2;
    }
}

VOID Add_speedXZ(SHORT Dir)
{
    SVECTOR Vec;                    // movement
    MATRIX Mat;                     // rotation by the heading plus Dir
    ENEMY_WORK* pEm;                // the current work

    Vec.vx = G.pEm->Spd_x;
    Vec.vz = 0;
    Vec.vy = 0;
    Mat = GsIDMATRIX;
    RotMatrixY(G.pEm->Cdir_y + Dir, &Mat);
    gte_SetRotMatrix(&Mat);
    gte_ldv0(&Vec);
    gte_rtv0();
    pEm = G.pEm;
    gte_stsv(&Vec);
    pEm->Pos_x += Vec.vx;
    pEm->Pos_z += Vec.vz;
}

VOID SortGT3_tmd_semi(TMD_HEAD* pTmd, POLY_GT3* pPk, CVECTOR* pCol)
{
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry
    SVECTOR* s0;                    // first normal
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG Opz;                       // normal clip result, then depth, then the old link
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag
    POLY_GT3* bp;                   // packet of the current display buffer

    bp = pPk;
    sp = pTmd->pVert;
    n = pTmd->n_prim;
    np = pTmd->pNorm;
    p_prim = (SHORT*)pTmd->pPrim + 8;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x34;
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0x9000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        s0 = np + p_prim[0];
        gte_nclip();
        p_prim += 14;
        s3 = sp + p_prim[1];
        gte_stopz(&Opz);
        if (Opz < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            continue;
        }
        gte_ldv3(s0, s1, s2);
        gte_ncct();
        s1 = sp + p_prim[3];
        s2 = sp + p_prim[5];
        gte_stsxy3_gt3(bp);
        gte_strgb3_gt3(bp);
        gte_avsz3();
        gte_stotz(&Opz);
        if ((Opz >> 6) == 0)
        {
            bp += 2;
            continue;
        }
        tmp = ot + (Opz >> 4);
        Opz = *tmp;
        *tmp = (ULONG)bp & Mask;
        *(ULONG*)bp = (Mask & Opz) | Len;
        *(ULONG*)&bp->r0 |= 0x2000000;
        bp->tpage |= 0x20;
        bp += 2;
    }
}

VOID SortGT4_tmd_semi(TMD_HEAD* pTmd, POLY_GT4* pPk, CVECTOR* pCol)
{
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry, or the address of the fourth screen vertex
    SVECTOR* s0;                    // first normal, or the fourth vertex
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG Opz;                       // normal clip result, then depth, then the old link
    CVECTOR* pRgb;                  // fourth vertex colour of the packet
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag
    POLY_GT4* bp;                   // packet of the current display buffer

    bp = pPk;
    sp = pTmd->pVert;
    n = pTmd->n_prim;
    np = pTmd->pNorm;
    p_prim = (SHORT*)pTmd->pPrim + 10;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x3C;
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0xC000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        s0 = np + p_prim[0];
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        gte_nclip();
        p_prim += 18;
        s3 = sp + p_prim[1];
        gte_stopz(&Opz);
        if (Opz < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            continue;
        }
        gte_ldv3(s0, s1, s2);
        gte_ncct();
        tmp = (ULONG*)&bp->x3;
        pRgb = (CVECTOR*)&bp->r3;
        s1 = sp + p_prim[3];
        s2 = sp + p_prim[5];
        s0 = sp + p_prim[-11];
        gte_stsxy3_gt4(bp);
        gte_strgb3_gt4(bp);
        gte_ldv0(s0);
        gte_rtps();
        s0 = np + p_prim[-12];
        gte_stsxy((LONG*)tmp);
        gte_avsz4();
        gte_stotz(&Opz);
        if ((Opz >> 6) == 0)
        {
            bp += 2;
            continue;
        }
        gte_ldv0(s0);
        gte_nccs();
        tmp = ot + (Opz >> 4);
        Opz = *tmp;
        *tmp = (ULONG)bp & Mask;
        gte_strgb(pRgb);
        *(ULONG*)bp = (Mask & Opz) | Len;
        *(ULONG*)&bp->r0 |= 0x2000000;
        bp->tpage |= 0x20;
        bp += 2;
    }
}

VOID Op_PartsSort05(ENEMY_WORK* pEm)
{
    INT Rsv[8];                     // unused
    MATRIX tmp_m[3];                // composed parent matrix; only [0] is used
    PARTS_W* pP_ptr;               // part 0
    PARTS_W* pP_ptr8;              // part 8, which the hair hangs from
    PARTS_W* pKami_parts;          // first hair part, part 17
    SHORT rot_y;                    // heading given to the hair parts

    pKami_parts = (PARTS_W*)pEm->pSin_parts_ptr;
    RotMatrix((SVECTOR*)&pEm->Cdir_x, (MATRIX*)pEm->M);
    pP_ptr = pKami_parts;
    pP_ptr8 = pKami_parts + 8;
    pKami_parts += 17;
    CompM((MATRIX*)pEm->M, &pP_ptr->M, tmp_m);
    CompM(tmp_m, &pP_ptr8->M, &pP_ptr8->Workm);
    rot_y = pEm->Cdir_y + pP_ptr->Cdir.vy + pP_ptr8->Cdir.vy;
    pP_ptr->Cdir.vz &= 0xFFF;
    if ((ULONG)(pP_ptr->Cdir.vz - 0x5DD) < 0x3E7)
    {
        rot_y += 0x800;
    }
    if ((G.Player.Neck_flg & NECK_FLG_DISABLE) == 0)
    {
        rot_y += pP_ptr8->Free.Neck.N_rot_y;
    }
    Kami_rot05(pKami_parts, &pP_ptr8->Workm, 400, 100, 0x28, 2, 0, 400, 100, 0x18, 4, 0, rot_y);
    Kami_rot05(pKami_parts + 1, &pKami_parts->Workm, 0x15E, 0, 0x30, 4, 300, 0x96, 0, 0x18, 6, 0, rot_y);
    Kami_rot05(pKami_parts + 2, &pKami_parts[1].Workm, 300, 0, 0x30, 4, 0, 0x96, 0, 0x18, 6, 0, rot_y);
    Kami_rot05(pKami_parts + 3, &pKami_parts[2].Workm, 0xFA, 0, 0x30, 4, 0, 100, 0, 0x18, 6, 0, rot_y);
}

VOID Kami_rot05(PARTS_W* pP_ptr, MATRIX* opw, SHORT jyu, SHORT mg, SHORT ow, SHORT air_u, SHORT z_under,
                SHORT jyu_x, SHORT mg_x, SHORT ow_x, SHORT air_u_x, SHORT x_under, SHORT now_y)
{
    MATRIX M1;                      // rotation matrix
    SVECTOR Sv;                     // input vector, also written as longs
    VECTOR Pa;                      // first lag point
    VECTOR Pb;                      // second lag point
    VECTOR Vc;                      // offset in the part's frame
    MATRIX* Wm;                     // the part's world matrix
    SHORT Rz;                       // new angle about Z
    SHORT Rx;                       // new angle about X
    LONG restore_y;                 // pull back toward z_under
    LONG rxz;                       // -Vc.vz, held in a long for the call
    LONG restore_x;                 // pull back toward x_under

    ((VECTOR*)&Sv)->vx = (USHORT)(pP_ptr->Cdir.vx + pP_ptr->Free.Neck.N_rot_z);
    Sv.vz = pP_ptr->Cdir.vz + pP_ptr->Free.Neck.N_rot_y;
    RotMatrixYXZ(&Sv, &M1);
    RotMatrixY(pP_ptr->Cdir.vy, &M1);
    Wm = &pP_ptr->Workm;
    ((VECTOR*)&Sv)->vx = (ULONG)(USHORT)jyu << 16;
    Sv.vz = 0;
    gte_SetRotMatrix(&M1);
    gte_ldv0(&Sv);
    gte_rtv0();
    gte_stlvnl(&Pa);

    Sv.vy = jyu_x;
    gte_ldv0(&Sv);
    gte_rtv0();
    Pa.vx += pP_ptr->Workm.t[0];
    Pa.vy += pP_ptr->Workm.t[1] + mg;
    Pa.vz += pP_ptr->Workm.t[2];
    gte_stlvnl(&Pb);
    Pb.vx += pP_ptr->Workm.t[0];
    Pb.vy += pP_ptr->Workm.t[1] + mg_x;
    Pb.vz += pP_ptr->Workm.t[2];

    *(LONG*)&Sv.vx = ((USHORT)pP_ptr->M.t[0] << 4) | ((USHORT)pP_ptr->M.t[1] << 20);
    Sv.vz = pP_ptr->M.t[2] << 4;
    ApplyMatrix(opw, &Sv, &Vc);
    pP_ptr->Workm.t[0] = (Vc.vx >> 4) + opw->t[0];
    pP_ptr->Workm.t[1] = (Vc.vy >> 4) + opw->t[1];
    pP_ptr->Workm.t[2] = (Vc.vz >> 4) + opw->t[2];

    M1 = GsIDMATRIX;
    RotMatrixY(-pP_ptr->Cdir.vy, &M1);
    ((VECTOR*)&Sv)->vx = ((USHORT)(pP_ptr->Workm.t[1] - Pa.vy) << 18) | ((USHORT)(pP_ptr->Workm.t[0] - Pa.vx) << 2);
    Sv.vz = (pP_ptr->Workm.t[2] - Pa.vz) << 2;
    ApplyMatrix(&M1, &Sv, &Vc);
    Rz = W_rot(Vc.vx, Vc.vy);

    ((VECTOR*)&Sv)->vx = ((USHORT)(pP_ptr->Workm.t[1] - Pb.vy) << 18) | ((USHORT)(pP_ptr->Workm.t[0] - Pb.vx) << 2);
    Sv.vz = (pP_ptr->Workm.t[2] - Pb.vz) << 2;
    RotMatrixZ(-(pP_ptr->Cdir.vz + pP_ptr->Free.Neck.N_rot_y), &M1);
    ApplyMatrix(&M1, &Sv, &Vc);
    rxz = -Vc.vz;
    Rx = W_rot_x(rxz, Vc.vy);

    restore_y = (ow * rsin(Rz - z_under)) >> 12;
    pP_ptr->Free.Neck.N_rot_y -= pP_ptr->Free.Neck.N_rot_y / air_u;
    pP_ptr->Free.Neck.N_rot_y = (pP_ptr->Free.Neck.N_rot_y - restore_y) & 0xFFF;
    if (pP_ptr->Free.Neck.N_rot_y & 0x800)
    {
        pP_ptr->Free.Neck.N_rot_y -= 0x1000;
    }

    restore_x = (ow_x * rsin(Rx - x_under)) >> 12;
    pP_ptr->Free.Neck.N_rot_z -= pP_ptr->Free.Neck.N_rot_z / air_u_x;
    pP_ptr->Free.Neck.N_rot_z = (pP_ptr->Free.Neck.N_rot_z - restore_x) & 0xFFF;
    if (pP_ptr->Free.Neck.N_rot_z & 0x800)
    {
        pP_ptr->Free.Neck.N_rot_z -= 0x1000;
    }

    pP_ptr->Cdir.vz = Rz;
    *(LONG*)&pP_ptr->Cdir.vx = (USHORT)Rx;
    RotMatrixYXZ(&pP_ptr->Cdir, Wm);
    pP_ptr->Cdir.vy = now_y;
    RotMatrixY(now_y, Wm);
}

SHORT W_rot(SHORT rxz, SHORT ry)
{
    ULONG side;                     // 0 for a negative offset, else 1
    LONG x;                         // sideways offset, 20.12
    LONG y;                         // -ry
    SHORT rot;                      // the angle

    if (rxz & 0x80000000)
    {
        side = 0;
    }
    else
    {
        side = 1;
    }
    rot = side * 0x800 + 0xC00;
    y = -ry;
    if (y != 0)
    {
        x = rxz << 12;
        rot = catan(x / y);
        if (y < 0)
        {
            rot += 0x800;
        }
    }
    return rot;
}

SHORT W_rot_x(SHORT rxz, SHORT ry)
{
    ULONG side;                     // 0 for a negative offset, else 1; then the negated angle
    LONG x;                         // sideways offset, 20.12
    LONG y;                         // -ry
    SHORT rot;                      // the angle

    if (rxz & 0x80000000)
    {
        side = 0;
    }
    else
    {
        side = 1;
    }
    rot = side << 11 | 0x400;
    y = -ry;
    if (y != 0)
    {
        x = rxz << 12;
        rot = catan(x / y);
        if (y < 0)
        {
            side = -rot;
            rot = side;
        }
    }
    return rot;
}

VOID SortGT3_neo(TMD_HEAD* pTmd, POLY_GT3* bp, CVECTOR* pCol, ULONG Toumei)
{
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry
    SVECTOR* s0;                    // first normal
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG Opz;                       // normal clip result, then depth, then the old link
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    sp = pTmd->pVert;
    p_prim = (SHORT*)pTmd->pPrim;
    n = pTmd->n_prim;
    np = pTmd->pNorm;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x34 | (Toumei << 1);
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0x9000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        s0 = np + p_prim[0];
        gte_nclip();
        p_prim += 6;
        s3 = sp + p_prim[1];
        gte_stopz(&Opz);
        if (Opz < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            continue;
        }
        gte_ldv3(s0, s1, s2);
        gte_ncct();
        s1 = sp + p_prim[3];
        s2 = sp + p_prim[5];
        gte_stsxy3_gt3(bp);
        gte_strgb3_gt3(bp);
        gte_avsz3();
        gte_stotz(&Opz);
        if ((Opz >> 6) != 0)
        {
            tmp = ot + (Opz >> 4);
            Opz = *tmp;
            *tmp = (ULONG)bp & Mask;
            *(ULONG*)bp = (Mask & Opz) | Len;
        }
        bp += 2;
    }
}

VOID SortGT4_neo(TMD_HEAD* pTmd, POLY_GT4* bp, CVECTOR* pCol, ULONG Toumei)
{
    SVECTOR* sp;                    // vertex table
    SVECTOR* np;                    // normal table
    SHORT* p_prim;                  // index record of the next polygon
    ULONG* ot;                      // main ordering table of the current buffer
    ULONG* tmp;                     // ordering table entry, or the address of the fourth screen vertex
    SVECTOR* s0;                    // first normal, or the fourth vertex
    SVECTOR* s1;                    // second vertex or normal of the next load
    SVECTOR* s2;                    // third vertex or normal
    SVECTOR* s3;                    // first vertex of the next polygon
    LONG Opz;                       // normal clip result, then depth, then the old link
    CVECTOR* pRgb;                  // fourth vertex colour of the packet
    ULONG n;                        // polygons left
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of the tag

    sp = pTmd->pVert;
    p_prim = (SHORT*)pTmd->pPrim;
    n = pTmd->n_prim;
    np = pTmd->pNorm;
    ot = G.Ot1[G.Cbuf_id];
    pCol->cd = 0x3C | (Toumei << 1);
    gte_ldrgb(pCol);
    Mask = 0xFFFFFF;
    Len = 0xC000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        n--;
        s0 = np + p_prim[0];
        s1 = np + p_prim[2];
        s2 = np + p_prim[4];
        gte_nclip();
        p_prim += 8;
        s3 = sp + p_prim[1];
        gte_stopz(&Opz);
        if (Opz < 0)
        {
            bp += 2;
            s1 = sp + p_prim[3];
            s2 = sp + p_prim[5];
            continue;
        }
        gte_ldv3(s0, s1, s2);
        gte_ncct();
        tmp = (ULONG*)&bp->x3;
        pRgb = (CVECTOR*)&bp->r3;
        s1 = sp + p_prim[3];
        s2 = sp + p_prim[5];
        s0 = sp + p_prim[-1];
        gte_stsxy3_gt4(bp);
        gte_strgb3_gt4(bp);
        gte_ldv0(s0);
        gte_rtps();
        s0 = np + p_prim[-2];
        gte_stsxy((LONG*)tmp);
        gte_avsz4();
        gte_stotz(&Opz);
        if ((Opz >> 6) != 0)
        {
            gte_ldv0(s0);
            gte_nccs();
            tmp = ot + (Opz >> 4);
            Opz = *tmp;
            *tmp = (ULONG)bp & Mask;
            gte_strgb(pRgb);
            *(ULONG*)bp = (Mask & Opz) | Len;
        }
        bp += 2;
    }
}

ULONG* PresetObjectGT3_neo(MD_WORK* pMw, ULONG* G_packet)
{
    ULONG* p;                       // TMD object entry
    ULONG Poly_num;                 // triangles
    ULONG* pPrim_ptr;               // texture record, or the tagged address of already built packets
    ULONG Late;                     // semi-transparency bits added to the texture page
    POLY_GT3* gt3;                  // packet being built

    p = (ULONG*)pMw->pTmd;
    pMw->pPacket = (POLY_GT3*)G_packet;
    gt3 = (POLY_GT3*)G_packet;
    Poly_num = p[5];
    pPrim_ptr = (ULONG*)p[6];
    G_packet += Poly_num * 20;
    if (((ULONG)pPrim_ptr & 0xFF000000) == 0xFF000000)
    {
        memcpy16(gt3, ((ULONG)pPrim_ptr & 0x00FFFFFF) | 0x80000000, Poly_num * 0x50);
        return G_packet;
    }
    p[6] = ((ULONG)gt3 & 0x00FFFFFF) | 0xFF000000;
    Late = (pMw->Attribute & 0xC) << 19;
    while (Poly_num-- != 0)
    {
        setPolyGT3(gt3);
        *(ULONG*)&gt3->r0 = 0x34808080;
        *(ULONG*)&gt3->u0 = pPrim_ptr[0];
        *(ULONG*)&gt3->r1 = 0x00808080;
        *(ULONG*)&gt3->u1 = pPrim_ptr[1] | Late;
        *(ULONG*)&gt3->r2 = 0x00808080;
        *(ULONG*)&gt3->u2 = pPrim_ptr[2];
        gt3[1] = gt3[0];
        gt3 += 2;
        do
        {
            pPrim_ptr += 3;
        } while (0);
    }
    return G_packet;
}

ULONG* PresetObjectGT4_neo(MD_WORK* pMw, ULONG* G_packet)
{
    ULONG* p;                       // TMD object entry
    ULONG Poly_num;                 // quadrangles
    ULONG* pPrim_ptr;               // texture record, or the tagged address of already built packets
    ULONG Late;                     // semi-transparency bits added to the texture page
    POLY_GT4* gt4;                  // packet being built

    p = (ULONG*)pMw->pTmd2;
    pMw->pPacket2 = (POLY_GT4*)G_packet;
    gt4 = (POLY_GT4*)G_packet;
    Poly_num = p[5];
    pPrim_ptr = (ULONG*)p[6];
    G_packet += Poly_num * 26;
    if (((ULONG)pPrim_ptr & 0xFF000000) == 0xFF000000)
    {
        memcpy16(gt4, ((ULONG)pPrim_ptr & 0x00FFFFFF) | 0x80000000, Poly_num * 0x68);
        return G_packet;
    }
    p[6] = ((ULONG)gt4 & 0x00FFFFFF) | 0xFF000000;
    Late = (pMw->Attribute & 0xC) << 19;
    while (Poly_num-- != 0)
    {
        setPolyGT4(gt4);
        *(ULONG*)&gt4->r0 = 0x34808080;
        *(ULONG*)&gt4->u0 = pPrim_ptr[0];
        *(ULONG*)&gt4->r1 = 0x00808080;
        *(ULONG*)&gt4->u1 = pPrim_ptr[1] | Late;
        *(ULONG*)&gt4->r2 = 0x00808080;
        *(ULONG*)&gt4->u2 = pPrim_ptr[2];
        *(ULONG*)&gt4->r3 = 0x00808080;
        *(ULONG*)&gt4->u3 = pPrim_ptr[3];
        gt4[1] = gt4[0];
        gt4 += 2;
        do
        {
            pPrim_ptr += 4;
        } while (0);
    }
    return G_packet;
}
