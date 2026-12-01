/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE0.C
 */

#include "DEF\TYPES.H"
#include "MAIN.H"
#include "OM.H"
#include "EM_SUB.H"
#include "ROOM.H"
#include "SCE0.H"
#include "MD_SUB.H"
#include "CUT.H"
#include "SUB.H"
#include "EM_SET.H"
#include "SCE1.H"
#include "SCE2.H"
#include "DOOR.H"
#include "DEF\FLAG.H"

// globals without an initialiser
SCENARIO Sce;               // script state

// water grid size per Type: cells per row, rows
UCHAR Mizu_size_tbl[9][2] =
{
    {  4, 18 },    // 0 //
    {  4, 17 },    // 1 //
    {  1,  3 },    // 2 //
    {  5,  9 },    // 3 //
    {  3, 18 },    // 4 //
    {  2, 24 },    // 5 //
    {  9,  7 },    // 6 //
    { 12,  9 },    // 7 //
    { 12,  9 }     // 8 //
};

// first row in Mizu_struct_tbl per Type
UCHAR Mizu_tbl[9] =
{
    0,     // 0 //
    18,    // 1 //
    35,    // 2 //
    38,    // 3 //
    47,    // 4 //
    65,    // 5 //
    89,    // 6 //
    96,    // 7 //
    105    // 8 //
};

// shapes of the water grids: one halfword per row, one bit per cell, bit 15 = first cell. The
// grid of a Type is the Mizu_size_tbl[Type][1] rows from row Mizu_tbl[Type]
USHORT Mizu_struct_tbl[114] =
{
    0x6000,    // 0 //
    0x6000,    // 1 //
    0x6000,    // 2 //
    0x6000,    // 3 //
    0x6000,    // 4 //
    0x6000,    // 5 //
    0x6000,    // 6 //
    0x6000,    // 7 //
    0x6000,    // 8 //
    0x6000,    // 9 //
    0x6000,    // 10 //
    0x6000,    // 11 //
    0x6000,    // 12 //
    0x6000,    // 13 //
    0x6000,    // 14 //
    0x6000,    // 15 //
    0x6000,    // 16 //
    0x6000,    // 17 //
    0x6000,    // 18 //
    0x6000,    // 19 //
    0x6000,    // 20 //
    0x6000,    // 21 //
    0x6000,    // 22 //
    0x6000,    // 23 //
    0x6000,    // 24 //
    0x6000,    // 25 //
    0x6000,    // 26 //
    0x6000,    // 27 //
    0x6000,    // 28 //
    0x6000,    // 29 //
    0x6000,    // 30 //
    0x6000,    // 31 //
    0x6000,    // 32 //
    0x6000,    // 33 //
    0x6000,    // 34 //
    0x8000,    // 35 //
    0x8000,    // 36 //
    0x8000,    // 37 //
    0x3800,    // 38 //
    0x3800,    // 39 //
    0x3800,    // 40 //
    0xF800,    // 41 //
    0xF800,    // 42 //
    0xF800,    // 43 //
    0xF800,    // 44 //
    0xF800,    // 45 //
    0xF800,    // 46 //
    0xC000,    // 47 //
    0xC000,    // 48 //
    0xC000,    // 49 //
    0xC000,    // 50 //
    0xC000,    // 51 //
    0xC000,    // 52 //
    0xC000,    // 53 //
    0xC000,    // 54 //
    0xC000,    // 55 //
    0xC000,    // 56 //
    0xC000,    // 57 //
    0xC000,    // 58 //
    0xC000,    // 59 //
    0xC000,    // 60 //
    0xC000,    // 61 //
    0xC000,    // 62 //
    0xE000,    // 63 //
    0xE000,    // 64 //
    0xC000,    // 65 //
    0xC000,    // 66 //
    0xC000,    // 67 //
    0xC000,    // 68 //
    0xC000,    // 69 //
    0xC000,    // 70 //
    0xC000,    // 71 //
    0xC000,    // 72 //
    0xC000,    // 73 //
    0xC000,    // 74 //
    0xC000,    // 75 //
    0xC000,    // 76 //
    0xC000,    // 77 //
    0xC000,    // 78 //
    0xC000,    // 79 //
    0xC000,    // 80 //
    0xC000,    // 81 //
    0xC000,    // 82 //
    0xC000,    // 83 //
    0xC000,    // 84 //
    0xC000,    // 85 //
    0xC000,    // 86 //
    0xC000,    // 87 //
    0xC000,    // 88 //
    0xFF80,    // 89 //
    0xFF80,    // 90 //
    0xFF80,    // 91 //
    0xFF80,    // 92 //
    0xFF80,    // 93 //
    0xFF80,    // 94 //
    0xFF80,    // 95 //
    0xFFF0,    // 96 //
    0xFFF0,    // 97 //
    0xFFF0,    // 98 //
    0xFFF0,    // 99 //
    0xFFF0,    // 100 //
    0xFFF0,    // 101 //
    0xFFF0,    // 102 //
    0xFFF0,    // 103 //
    0xFFF0,    // 104 //
    0xFFF0,    // 105 //
    0xFFF0,    // 106 //
    0xFFF0,    // 107 //
    0xFFF0,    // 108 //
    0xF0F0,    // 109 //
    0xF0F0,    // 110 //
    0xF9F0,    // 111 //
    0xF9F0,    // 112 //
    0xF9F0     // 113 //
};

// script opcode handlers, by opcode
SCE_JMP_FUNC Sce_jmp_tbl[95] =
{
    (SCE_JMP_FUNC)Nop,                 // 0 //
    (SCE_JMP_FUNC)Evt_end,             // 1 //
    (SCE_JMP_FUNC)Evt_next,            // 2 //
    (SCE_JMP_FUNC)Evt_chain,           // 3 //
    (SCE_JMP_FUNC)Evt_exec,            // 4 //
    (SCE_JMP_FUNC)Evt_kill,            // 5 //
    (SCE_JMP_FUNC)Ifel_ck,             // 6 //
    (SCE_JMP_FUNC)Else_ck,             // 7 //
    (SCE_JMP_FUNC)Endif,               // 8 //
    (SCE_JMP_FUNC)Sleep,               // 9 //
    (SCE_JMP_FUNC)Sleeping,            // 10 //
    (SCE_JMP_FUNC)Wsleep,              // 11 //
    (SCE_JMP_FUNC)Wsleeping,           // 12 //
    (SCE_JMP_FUNC)For,                 // 13 //
    (SCE_JMP_FUNC)Next,                // 14 //
    (SCE_JMP_FUNC)While,               // 15 //
    (SCE_JMP_FUNC)Ewhile,              // 16 //
    (SCE_JMP_FUNC)Do,                  // 17 //
    (SCE_JMP_FUNC)Edwhile,             // 18 //
    (SCE_JMP_FUNC)Switch,              // 19 //
    (SCE_JMP_FUNC)Case,                // 20 //
    (SCE_JMP_FUNC)Default,             // 21 //
    (SCE_JMP_FUNC)Eswitch,             // 22 //
    (SCE_JMP_FUNC)Goto,                // 23 //
    (SCE_JMP_FUNC)Gosub,               // 24 //
    (SCE_JMP_FUNC)Return,              // 25 //
    (SCE_JMP_FUNC)Break,               // 26 //
    (SCE_JMP_FUNC)For2,                // 27 //
    (SCE_JMP_FUNC)Break_point,         // 28 //
    (SCE_JMP_FUNC)Nop,                 // 29 //
    (SCE_JMP_FUNC)Nop,                 // 30 //
    (SCE_JMP_FUNC)Nop,                 // 31 //
    (SCE_JMP_FUNC)Nop,                 // 32 //
    (SCE_JMP_FUNC)Ck,                  // 33 //
    (SCE_JMP_FUNC)Set,                 // 34 //
    (SCE_JMP_FUNC)Cmp,                 // 35 //
    (SCE_JMP_FUNC)Save,                // 36 //
    (SCE_JMP_FUNC)Copy,                // 37 //
    (SCE_JMP_FUNC)Calc,                // 38 //
    (SCE_JMP_FUNC)Calc2,               // 39 //
    (SCE_JMP_FUNC)Sce_rnd,             // 40 //
    (SCE_JMP_FUNC)Cut_chg,             // 41 //
    (SCE_JMP_FUNC)Cut_old,             // 42 //
    (SCE_JMP_FUNC)Message_on,          // 43 //
    (SCE_JMP_FUNC)Aot_set,             // 44 //
    (SCE_JMP_FUNC)Obj_model_set,       // 45 //
    (SCE_JMP_FUNC)Work_set,            // 46 //
    (SCE_JMP_FUNC)Speed_set,           // 47 //
    (SCE_JMP_FUNC)Add_speed,           // 48 //
    (SCE_JMP_FUNC)Add_aspeed,          // 49 //
    (SCE_JMP_FUNC)Pos_set,             // 50 //
    (SCE_JMP_FUNC)Dir_set,             // 51 //
    (SCE_JMP_FUNC)Member_set,          // 52 //
    (SCE_JMP_FUNC)Member_set2,         // 53 //
    (SCE_JMP_FUNC)Se_on,               // 54 //
    (SCE_JMP_FUNC)Sca_id_set,          // 55 //
    (SCE_JMP_FUNC)Sca_xzwd_set,        // 56 //
    (SCE_JMP_FUNC)Sca_type_set,        // 57 //
    (SCE_JMP_FUNC)Sce_espr_on,         // 58 //
    (SCE_JMP_FUNC)Door_aot_set,        // 59 //
    (SCE_JMP_FUNC)Cut_auto,            // 60 //
    (SCE_JMP_FUNC)Member_copy,         // 61 //
    (SCE_JMP_FUNC)Member_cmp,          // 62 //
    (SCE_JMP_FUNC)Plc_motion,          // 63 //
    (SCE_JMP_FUNC)Plc_dest,            // 64 //
    (SCE_JMP_FUNC)Plc_neck,            // 65 //
    (SCE_JMP_FUNC)Plc_ret,             // 66 //
    (SCE_JMP_FUNC)Plc_flg,             // 67 //
    (SCE_JMP_FUNC)Sce_em_set,          // 68 //
    (SCE_JMP_FUNC)Psp_control,         // 69 //
    (SCE_JMP_FUNC)Aot_reset,           // 70 //
    (SCE_JMP_FUNC)Aot_on,              // 71 //
    (SCE_JMP_FUNC)Super_set,           // 72 //
    (SCE_JMP_FUNC)Super_reset,         // 73 //
    (SCE_JMP_FUNC)Plc_gun,             // 74 //
    (SCE_JMP_FUNC)Cut_replace,         // 75 //
    (SCE_JMP_FUNC)Map_aot_set,         // 76 //
    (SCE_JMP_FUNC)Aot_reset2,          // 77 //
    (SCE_JMP_FUNC)Sce_espr_kill,       // 78 //
    (SCE_JMP_FUNC)Door_model_set,      // 79 //
    (SCE_JMP_FUNC)Item_aot_set,        // 80 //
    (SCE_JMP_FUNC)Sce_key_ck,          // 81 //
    (SCE_JMP_FUNC)Sce_trg_ck,          // 82 //
    (SCE_JMP_FUNC)Work_set2,           // 83 //
    (SCE_JMP_FUNC)Sce_bgm_control,     // 84 //
    (SCE_JMP_FUNC)Sce_espr_control,    // 85 //
    (SCE_JMP_FUNC)Sce_fade_set,        // 86 //
    (SCE_JMP_FUNC)Sce_fade_adjust,     // 87 //
    (SCE_JMP_FUNC)Ck2,                 // 88 //
    (SCE_JMP_FUNC)Set2,                // 89 //
    (SCE_JMP_FUNC)Member_calc,         // 90 //
    (SCE_JMP_FUNC)Member_calc2,        // 91 //
    (SCE_JMP_FUNC)Sce_bgmtbl_set,      // 92 //
    (SCE_JMP_FUNC)Plc_rot,             // 93 //
    (SCE_JMP_FUNC)Xa_on                // 94 //
};

// (enemy Id, kind) byte pairs, ended by Id 0xFF
UCHAR Em_kind_tbl[61] =
{
    0x10,    // 0 //
    0x00,    // 1 //
    0x11,    // 2 //
    0x00,    // 3 //
    0x12,    // 4 //
    0x00,    // 5 //
    0x13,    // 6 //
    0x01,    // 7 //
    0x16,    // 8 //
    0x00,    // 9 //
    0x18,    // 10 //
    0x00,    // 11 //
    0x1A,    // 12 //
    0x02,    // 13 //
    0x20,    // 14 //
    0x03,    // 15 //
    0x21,    // 16 //
    0x04,    // 17 //
    0x22,    // 18 //
    0x05,    // 19 //
    0x23,    // 20 //
    0x06,    // 21 //
    0x24,    // 22 //
    0x07,    // 23 //
    0x25,    // 24 //
    0x08,    // 25 //
    0x26,    // 26 //
    0x09,    // 27 //
    0x27,    // 28 //
    0x0A,    // 29 //
    0x28,    // 30 //
    0x0B,    // 31 //
    0x29,    // 32 //
    0x0C,    // 33 //
    0x2A,    // 34 //
    0x0D,    // 35 //
    0x2B,    // 36 //
    0x0E,    // 37 //
    0x2C,    // 38 //
    0x0F,    // 39 //
    0x2D,    // 40 //
    0x10,    // 41 //
    0x2E,    // 42 //
    0x11,    // 43 //
    0x2F,    // 44 //
    0x12,    // 45 //
    0x40,    // 46 //
    0x13,    // 47 //
    0x42,    // 48 //
    0x14,    // 49 //
    0x45,    // 50 //
    0x15,    // 51 //
    0x47,    // 52 //
    0x16,    // 53 //
    0x49,    // 54 //
    0x17,    // 55 //
    0x4B,    // 56 //
    0x18,    // 57 //
    0x4D,    // 58 //
    0x19,    // 59 //
    0xFF     // 60 //
};

VOID Sce_test_init(VOID)
{
    ULONG i;                        // flag word, then task number

    Sce.Random_base = 0x138201C3;
    G.nSce_aot = 0;
    for (i = 0; i < 8; i++)
    {
        G.SaveData.Scenario_flg[i] = 0;
        G.SaveData.Enemy_flg[i] = 0;
        G.SaveData.Enemy_flg2[i] = 0;
        G.SaveData.Item_flg[i] = 0;
    }
    for (i = 0; i < 4; i++)
    {
        G.SaveData.Common_flg[i] = 0;
        G.SaveData.Map_flg[i] = 0;
    }
    for (i = 0; i < 2; i++)
    {
        G.SaveData.unk274[i] = 0;
        G.Use_flg[i] = 0;
    }
    G.SaveData.Room_flg[0] = 0;
    Sce_work_clr();
    Sce_aot_init();
    for (i = 0; i < 14; i++)
    {
        Sce.Sce_task[i].Task_level = i;
        Sce.Sce_task[i].Status = 0;
        Sce.Sce_task[i].Sub_ctr = 0;
        Sce.Sce_task[i].Ifel_ctr[0] = -1;
        Sce.Sce_task[i].Loop_ctr[0] = -1;
    }
}

VOID Mizu_trans(OBJ_MODEL_WORK* pOwork, ULONG toumei)
{
    ULONG i;                        // row number
    ULONG j;                        // cell number in the row
    ULONG dir;                      // quadrant of Cdir_y
    ULONG Dx;                       // cells per row
    ULONG Dz;                       // number of rows
    LONG XX;                        // x step between cells (or rows)
    LONG ZZ;                        // z step between rows (or cells)
    VECTOR Vec;                     // centre of the current cell
    POLY_GT4* pP;                   // packet of the current cell, of the current display buffer
    USHORT* pRow;                   // bit mask of the current row

    SortGT3_lno((TMD_HEAD*)pOwork->pTmd, &((POLY_GT3*)pOwork->pPacket)[G.Cbuf_id], &pOwork->Poly_rgb, toumei);
    SortGT4_lno((TMD_HEAD*)pOwork->pTmd2, &((POLY_GT4*)pOwork->pPacket2)[G.Cbuf_id], &pOwork->Poly_rgb, toumei);

    // cells are squares of side 0x708 (1800). The grid turns about the object's position in
    // quarter turns (1024 of 4096 each): Vec starts at the centre of the first cell, half a side
    // from that position in x and in z, and XX and ZZ are the signed steps along x and z
    dir = pOwork->Cdir.vy / 1024;
    switch (dir)
    {
    case 0:
        XX = 0x708;
        Vec.vx = pOwork->M.t[0] + 900;
        ZZ = 0x708;
        Vec.vz = pOwork->M.t[2] + 900;
        break;
    case 1:
        XX = 0x708;
        Vec.vx = pOwork->M.t[0] + 900;
        ZZ = -0x708;
        Vec.vz = pOwork->M.t[2] - 900;
        break;
    case 2:
        XX = -0x708;
        Vec.vx = pOwork->M.t[0] - 900;
        ZZ = -0x708;
        Vec.vz = pOwork->M.t[2] - 900;
        break;
    case 3:
        XX = -0x708;
        Vec.vx = pOwork->M.t[0] - 900;
        ZZ = 0x708;
        Vec.vz = pOwork->M.t[2] + 900;
        break;
    }

    // each set bit takes the model's next quadrangle (a packet per display buffer, so pP goes on
    // by 2). The top byte of a packet's tag is its length in words: 0x0C is a whole POLY_GT4,
    // and with 0 the GPU draws nothing
    pP = (POLY_GT4*)pOwork->pPacket2;
    pP += G.Cbuf_id;
    Dx = Mizu_size_tbl[pOwork->Type][0];
    Dz = Mizu_size_tbl[pOwork->Type][1];
    pRow = &Mizu_struct_tbl[Mizu_tbl[pOwork->Type]];

    switch (dir)
    {
    case 0:
    case 2:
        // rows run along Z, cells along X
        for (i = 0; i < Dz; i++)
        {
            for (j = 0; j < Dx; j++)
            {
                if (*pRow & (0x8000 >> j))
                {
                    if (Hit_ck_point4((LONG*)&Vec, G.Cccut))
                    {
                        pP->tag |= 0x0C000000;
                    }
                    else
                    {
                        pP->tag &= 0x00FFFFFF;
                    }
                    pP += 2;
                }
                Vec.vx += XX;
            }
            pRow++;
            Vec.vx -= Dx * XX;
            Vec.vz += ZZ;
        }
        break;
    case 1:
    case 3:
        // rows run along X, cells along Z
        for (i = 0; i < Dz; i++)
        {
            for (j = 0; j < Dx; j++)
            {
                if (*pRow & (0x8000 >> j))
                {
                    if (Hit_ck_point4((LONG*)&Vec, G.Cccut))
                    {
                        pP->tag |= 0x0C000000;
                    }
                    else
                    {
                        pP->tag &= 0x00FFFFFF;
                    }
                    pP += 2;
                }
                Vec.vz += ZZ;
            }
            pRow++;
            Vec.vz -= Dx * ZZ;
            Vec.vx += XX;
        }
        break;
    }
}

ULONG Em_kind_search(ULONG Id)
{
    ULONG i;                        // byte offset of the pair in Em_kind_tbl

    // the test is the reverse of what the 0xFF end mark calls for: the body never runs
    for (i = 0; Em_kind_tbl[i] == 0xFF; i += 2)
    {
        if (Em_kind_tbl[i] == Id)
        {
            return Em_kind_tbl[i + 1];
        }
    }
    return 0x80;
}

VOID Sce_rnd_set(VOID)
{
    ULONG d0;                       // random state, then the new state
    ULONG d1;                       // the old state shifted left once

    // new high halfword: bits 0-14 of the old state's high halfword shifted up one, with bit 15 of
    // the low halfword brought in below. New low halfword: the old low halfword plus the new high
    // one, modulo 0x10000
    d0 = Sce.Random_base;
    d1 = d0 << 1;
    d0 += d1 >> 16;
    d0 &= 0xFFFF;
    d0 += d1 & 0xFFFF0000;
    Sce.Random_base = d0;
    G.SaveData.Sce_random = d0;
}

VOID Sce_model_init(VOID)
{
    ULONG i;                        // object number

    G.pOld_tim = 0;
    G.pOld_tmd = 0;
    for (i = 0; i < 32; i++)
    {
        Ob_model[i].Be_flg = 0;
    }
    for (i = 0; i < G.pRoom->nOmodel; i++)
    {
        Ob_model[i].Tpage = G.Ctpage;
        Ob_model[i].Clut = G.Cclut;
        if (G.pOld_tim != G.pRoom->pOmodel[i].Tim_adr)
        {
            G.pOld_tim = G.pRoom->pOmodel[i].Tim_adr;
            // an address equal to the room's own is a file offset of 0: no TIM
            if (G.pRoom->pOmodel[i].Tim_adr != (ULONG*)G.pRoom)
            {
                Mapping_tim(G.pRoom->pOmodel[i].Tim_adr);
            }
        }
        else
        {
            // same TIM as the previous model: share its texture page and CLUT
            Ob_model[i].Tpage = Ob_model[i - 1].Tpage;
            Ob_model[i].Clut = Ob_model[i - 1].Clut;
        }
    }
}

VOID Sce_work_clr(VOID)
{
    G.SaveData.F_atari = -1;
    G.SaveData.U_atari = -1;
    G.SaveData.Use_id = -1;
    G.SaveData.Get_id = -1;
    G.SaveData.Room_flg[1] = 0;
}

VOID Sce_work_clr_at(VOID)
{
    ULONG n;                        // live enemies seen
    ULONG max;                      // number of live enemies
    ENEMY_WORK* e;                  // enemy work
    OBJ_MODEL_WORK* o;              // room object work
    OBJ_MODEL_WORK* end;            // end of the room's object works

    // At_obj_no and the At_sce_no after it are written as one halfword
    *(USHORT*)&G.Player.At_obj_no = 0xFFFF;
    // the live slots need not be together: go on until Enemy_num of them have been seen
    e = G.Enemy;
    n = 0;
    max = G.Enemy_num;
    while (n < max)
    {
        if (e->Be_flg & 1)
        {
            *(USHORT*)&e->At_obj_no = 0xFFFF;
            n++;
        }
        e++;
    }
    end = &Ob_model[G.pRoom->nOmodel];
    for (o = Ob_model; o < end; o++)
    {
        if (o->Be_flg & 1)
        {
            *(USHORT*)&o->At_obj_no = 0xFFFF;
        }
    }
}

VOID Sce_work_clr_set(VOID)
{
    ULONG i;                        // task number

    for (i = 0; i < 10; i++)
    {
        Sce.Sce_task[i].Status = 0;
        Sce.Sce_task[i].Sub_ctr = 0;
        Sce.Sce_task[i].Ifel_ctr[0] = -1;
        Sce.Sce_task[i].Loop_ctr[0] = -1;
    }
    Sce_aot_init();
    G.SaveData.Em_set_max = 0xFF;
    G.SaveData.Room_flg[0] = 0;
    G.SaveData.Em_set_num = 0;
    G.Room_enemy_flg = 0;
    G.Room_player_flg = 0;
    Cc_work.Ccol_no = 0;
    G.Status_flg &= ~STAT_ROOM_ENTRY_B;
    G.Status_flg &= ~STAT_ROOM_ENTRY_A;
}

VOID Sce_aot_init(VOID)
{
    ULONG i;                        // table entry

    for (i = 0; i < 32; i++)
    {
        G.Sce_aot[i] = 0;
    }
    G.nSce_aot = 0;
}

VOID Event_init(SCE_TASK* pSce, ULONG Evt_no)
{
    UCHAR* pScd;                    // start of the current script; its halfword table gives each event's offset

    pSce->Status = 1;
    pSce->Routine0 = 0;
    pSce->Ifel_ctr[0] = -1;
    pSce->Loop_ctr[0] = -1;
    // the if-block stack emptied is that of the present depth, though the depths reset above are
    // those of depth 0
    pSce->pS_SP = pSce->Stack[pSce->Sub_ctr];
    pScd = Sce.pCScd;
    pSce->Data = pScd + ((USHORT*)pScd)[Evt_no];
}

VOID Event_exec(ULONG Task_level, ULONG Evt_no)
{
    ULONG i;                        // words of Spd left to clear
    ULONG* pSpd;                    // Spd of the task, as words

    if (Sce.Type == 0)
    {
        if (Task_level >= 10)
        {
            Task_level = 2;
            while (Sce.Sce_task[Task_level].Status != 0 && Task_level != 9)
            {
                Task_level++;
            }
        }
    }
    else
    {
        if (Task_level >= 14)
        {
            Task_level = 10;
            while (Sce.Sce_task[Task_level].Status != 0 && Task_level != 13)
            {
                Task_level++;
            }
        }
    }
    Sce.Sce_task[Task_level].Sub_ctr = 0;
    // clear the 12 halfwords of Spd, two at a time
    pSpd = (ULONG*)Sce.Sce_task[Task_level].Spd;
    i = 6;
    do
    {
        *pSpd++ = 0;
    } while (--i);
    Event_init(&Sce.Sce_task[Task_level], Evt_no);
}

VOID Sce_scheduler_set(VOID)
{
    Sce_rnd_set();
    Sce_work_clr();
    Sce_work_clr_set();
    Sce.Type = 0;
    Sce.pCScd = G.pRoom->pScdx;
    Event_exec(0, 0);
    Sce.pCScd = G.pRoom->pScd;
    Event_exec(1, 0);
    Enemy_work_clr();
    Sce.pC_em = G.Enemy;
    Sce.C_id = 0xFF;
    Sce.C_model_type = 0xFF;
    Sce.C_kind = 0xFF;
    G.Enemy_num = 0;
    Sce_scheduler_main();
    Col_chg_init();
}

VOID Sce_scheduler(VOID)
{
    if ((G.Stop_flg & STOP_SCE_SCHEDULER) == 0)
    {
        Sce_rnd_set();
        Sce.Type = 0;
        Sce.pCScd = G.pRoom->pScd;
        Event_exec(1, 1);
        Sce_scheduler_main();
    }
}

VOID Sce_scheduler_main(VOID)
{
    ULONG ret;                      // the opcode handler's return value
    ULONG level;                    // task number
    SCE_TASK* pSce;                 // task being run

    for (level = 0; level < 10; level++)
    {
        pSce = &Sce.Sce_task[level];
        if (pSce->Status == 0)
        {
            continue;
        }
        while (1)
        {
            // run records until one returns something other than 1
            while ((ret = Sce_jmp_tbl[*pSce->Data](pSce)) == 1)
            {
            }
            if (ret == 2)
            {
                break;
            }
            if (pSce->Ifel_ctr[pSce->Sub_ctr] < 0)
            {
                break;
            }
            // false inside an if block: go on at the address that Ifel_ck pushed
            pSce->Data = *--pSce->pS_SP;
            pSce->Ifel_ctr[pSce->Sub_ctr]--;
        }
    }
    Sce_work_clr();
    Sce_work_clr_at();
}
