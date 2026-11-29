/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\DOOR.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBSND.H>
#include <MEMORY.H>
#include "DEF\GTE.H"
#include "DOOR.H"
#include "CD.H"
#include "MAIN.H"
#include "MD_SUB.H"
#include "MONITOR.H"
#include "SCE0.H"
#include "SCE_AT.H"
#include "SND.H"
#include "SUB.H"
#include "VIEW.H"
#include "DEF\FLAG.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
DOOR_CAMERA Door_Camera_Work;   // camera of the door sequence
DOOR_WORK* pDwork[10];          // door work slot pointers; Door_init sets the first four
ULONG* DrOfs_tbl;               // walks the door file's offset table
DOOR Door;                      // door drawing work

// CD file numbers of the door texture and sound files, by Dtex_type
USHORT Dtex_file[1] =
{
    DOOR00_DO2 // 0 //
};

// steps run by Door_main, 0 ends the list
DOOR_PROC pDoor_proc_tbl[4] =
{
    Door_init,    // 0 //
    Door_move,    // 1 //
    Door_exit,    // 2 //
    0             // 3 //
};

VOID Door_main(VOID)
{
    INT i = 0;                      // step in pDoor_proc_tbl

    while (pDoor_proc_tbl[i] != 0)
    {
        pDoor_proc_tbl[i]();
        i++;
    }
}

VOID Door_init(VOID)
{
    INT i;                          // door work slot
    USHORT* p;                      // halfword being cleared
    ULONG* pTop;                    // start of the door file
    ULONG* pVh;                     // the file's VAB header offset
    ULONG* pVb;                     // the file's VAB body offset

    Main.Vloop = 0;
    G.System_flg |= SYS_DOOR_PROCESS;

    for (i = 3; i >= 0; i--)
    {
        pDwork[i] = (DOOR_WORK*)DOOR_WORK_ADDR + i;
    }

    for (p = (USHORT*)pDwork[0]; p <= &pDwork[3]->Attribute2; p++)
    {
        *p = 0;
    }

    for (p = (USHORT*)&Door_Camera_Work; p <= &Door_Camera_Work.unk20[7]; p++)
    {
        *p = 0;
    }

    pTop = (ULONG*)DOOR_DATA_ADDR;
    pVh = (ULONG*)(DOOR_DATA_ADDR + 4);
    pVb = (ULONG*)(DOOR_DATA_ADDR + 8);
    DrOfs_tbl = (ULONG*)(*pTop + (ULONG)pTop);
    *pVh += (ULONG)pTop;
    *pVb += (ULONG)pTop;
    Door_snd_load(*pVb - *pVh);

    *DrOfs_tbl += DOOR_DATA_ADDR + 0xC;
    DrOfs_tbl++;
    *DrOfs_tbl += DOOR_DATA_ADDR + 0xC;
    DrOfs_tbl++;
    *DrOfs_tbl += DOOR_DATA_ADDR + 0xC;

    *(USHORT*)&G.Ctpage = 0x1F15;
    Mapping_tim(*DrOfs_tbl);

    Door.pPrepacket = (ULONG*)DOOR_PACKET_ADDR;
    DrOfs_tbl -= 2;
    Door.pTmd_adr = (ULONG*)*DrOfs_tbl;
    Mapping_tmd(2, Door.pTmd_adr, 0, 0);
    Door.pTmd_adr += 3;

    DrOfs_tbl++;
    Door_scd_copy(DrOfs_tbl[1] - DrOfs_tbl[0]);

    Sce.pCScd = (UCHAR*)*DrOfs_tbl;
    Event_init(&Sce.Sce_task[10], 0);

    Door.Divp.ndiv = 2;
    Door.Divp.pih = 320;
    Door.Divp.piv = 240;

    Fade_off(0);
    Bg_set_mode(BG_MODE_CLEAR, 0);
    InitGeom(0);
    SetGeomOffset(160, 120);
    SetBackColor(255, 255, 255);

    Door_Camera_Work.View_p[0] = 30000;
    Door_Camera_Work.View_p[1] = 0;
    Door_Camera_Work.View_p[2] = 0;
    Door_Camera_Work.View_r[0] = 22000;
    Door_Camera_Work.View_r[1] = 0;
    Door_Camera_Work.View_r[2] = 0;
    Set_view(&Door_Camera_Work);

    G.SaveData.Door_type = G.pSce_aot_on->Door_type;
}

VOID Door_move(VOID)
{
    while (Sce.Sce_task[10].Status != 0)
    {
        Door_scheduler_main();
        Door_Trans();
        Task_sleep(1);
    }
}

VOID Door_scheduler_main(VOID)
{
    ULONG i;                        // script task number
    SCE_TASK* pSce;                 // script task being run
    INT ret;                        // result of the opcode handler

    Sce.Type = 1;
    Sce.pCScd = (UCHAR*)*DrOfs_tbl;

    for (i = 10; i < 14; i++)
    {
        pSce = &Sce.Sce_task[i];

        if (pSce->Status != 0)
        {
next:
            ret = Sce_jmp_tbl[*pSce->Data](pSce);

            if (ret == 1)
            {
                goto next;
            }

            if (ret != 2 && pSce->Ifel_ctr[pSce->Sub_ctr] >= 0)
            {
                pSce->Data = *--pSce->pS_SP;
                pSce->Ifel_ctr[pSce->Sub_ctr]--;
                goto next;
            }
        }

        if (*pSce->Data == 1)
        {
            pSce->Status = 0;
        }
    }
}

VOID Door_exit(VOID)
{
    while (Fade_status(0) == 0)
    {
        Task_sleep(1);
    }

    Main.Vloop = 2;
    G.System_flg &= ~SYS_DOOR_PROCESS;
    Task_exit();
}

VOID Door_Trans(VOID)
{
    DOOR_WORK* pw;                  // door work being drawn
    LONG i;                         // door work slot
    ULONG* pPacket;                 // DivideGT3 packet buffer of this frame

    pPacket = (ULONG*)DOOR_TRANS_PACKET0;
    if (G.Cbuf_id != 0)
    {
        pPacket = (ULONG*)DOOR_TRANS_PACKET1;
    }
    Door.pPackettop = pPacket;

    pw = pDwork[0];
    for (i = 0; i < 4; i++, pw++)
    {
        RotMatrix((SVECTOR*)&pw->Cdir_x, (MATRIX*)pw->M);
        if (pw->Be_flg != 0)
        {
            if (pw->pSuper == 0)
            {
                gte_CompMatrix(&GsWSMATRIX, (MATRIX*)pw->M, &pw->Workm);
            }
            else
            {
                gte_CompMatrix(pw->pSuper, (MATRIX*)pw->M, &pw->Workm);
            }
            if (pw->Attribute & 0x10)
            {
                gte_SetLightMatrix(&pw->Workm);
            }
            if (pw->Attribute2 & DOOR_ATTR2_FRAME_ANIM)
            {
                pw->Free += 4;
                pw->Poly_rgb = (pw->Free << 16) | (pw->Free << 8) | pw->Free;
            }
            gte_SetRotMatrix(&pw->Workm);
            gte_SetTransMatrix(&pw->Workm);
            pw->Attribute &= ~0xE00;
            DoorSort((DOOR_MW*)&pw->Attribute, pw);
        }
    }
}

VOID DoorSort(DOOR_MW* pMw, DOOR_WORK* pw)
{
    ULONG Mask;                     // address mask of an ordering table link
    ULONG Len;                      // packet length field of a POLY_GT3 tag
    SVECTOR* s1;                    // second vertex of the next triangle
    SVECTOR* s2;                    // third vertex
    SVECTOR* s3;                    // first vertex
    SVECTOR* sp;                    // vertex table
    SHORT* p_prim;                  // index record of the triangle
    POLY_GT3* bp;                   // packet of the current display buffer
    ULONG* pOt;                     // ordering table entry
    ULONG n;                        // triangles left
    ULONG* pTmd;                    // TMD object header of the model
    SVECTOR V0;                     // copy of the first vertex, for DivideGT3
    SVECTOR V1;                     // copy of the second vertex
    SVECTOR V2;                     // copy of the third vertex
    LONG Opz;                       // normal clip result
    ULONG Otz;                      // ordering table depth, then the old link

    pTmd = pMw->pTmd;
    bp = (POLY_GT3*)pMw->pPacket + G.Cbuf_id;
    n = pTmd[5];
    sp = (SVECTOR*)pTmd[0];
    p_prim = (SHORT*)pTmd[4];
    pMw->Rgb.cd = 0x34;
    gte_ldrgb(&pMw->Rgb);
    Mask = 0xFFFFFF;
    Len = 0x9000000;

    s3 = sp + p_prim[1];
    s1 = sp + p_prim[3];
    s2 = sp + p_prim[5];

    while (n != 0)
    {
        gte_ldv3(s3, s1, s2);
        gte_rtpt();
        V0 = *s3;
        V1 = *s1;
        V2 = *s2;
        n--;
        p_prim += 6;
        s1 = sp + p_prim[3];
        s2 = sp + p_prim[5];
        gte_stsxy3_gt3(bp);
        gte_nclip();
        s3 = sp + p_prim[1];
        gte_stopz(&Opz);
        if (Opz < 0)
        {
            bp += 2;
            continue;
        }

        gte_avsz3();
        *(ULONG*)&bp->r0 |= 0x34000000;
        *(ULONG*)&bp->r0 = *(ULONG*)&pMw->Rgb;
        *(ULONG*)&bp->r1 = *(ULONG*)&pMw->Rgb;
        *(ULONG*)&bp->r2 = *(ULONG*)&pMw->Rgb;
        gte_stotz(&Otz);
        switch (pw->Attribute2 & 0xC0)
        {
        case 0xC0:
            if (Fade_status(0) != 0)
            {
                pOt = G.Ot0[G.Cbuf_id];
                pOt += Otz >> 11;
                break;
            }
        case 0x80:
            pOt = G.Ot1[G.Cbuf_id];
            pOt += Otz >> 4;
            break;
        case 0x40:
            pOt = G.Ot2[G.Cbuf_id];
            pOt += Otz >> 10;
            break;
        }
        if (pw->Attribute2 & DOOR_ATTR2_SUBDIV_ACTIVE)
        {
            Door.pPackettop = DivideGT3(&V0, &V1, &V2,
                (ULONG*)&bp->u0, (ULONG*)&bp->u1, (ULONG*)&bp->u2,
                (CVECTOR*)&bp->r0, (CVECTOR*)&bp->r1, (CVECTOR*)&bp->r2,
                (POLY_GT3*)Door.pPackettop, pOt, &Door.Divp);
        }
        else
        {
            Otz = *pOt;
            *pOt = (ULONG)bp & Mask;
            *(ULONG*)bp = (Mask & Otz) | Len;
        }
        bp += 2;
    }
}

INT Door_model_set(SCE_TASK* pSce)
{
    DOOR_MODEL_SET_REC* pData = (DOOR_MODEL_SET_REC*)pSce->Data;  // the script record
    UCHAR no = pData->No;           // door work slot
    DOOR_WORK* pw = pDwork[no];     // door work being filled
    USHORT attr;                    // the record's Attribute2
    ULONG flg;                      // attr, tested for the parent bits

    pw->Id = pData->Id;
    pw->Type = pData->Type;
    pw->Be_flg = pData->Be_flg;
    pw->Model_no = pData->Model_no;
    attr = pData->Attribute2;
    pw->Attribute2 = attr;
    flg = attr;
    pw->Attribute = pData->Attribute;
    pw->Pos_x = pData->Pos_x;
    pw->Pos_y = pData->Pos_y;
    pw->Pos_z = pData->Pos_z;
    pw->Cdir_x = pData->Cdir_x;
    pw->Cdir_y = pData->Cdir_y;
    pw->Cdir_z = pData->Cdir_z;

    switch (flg & 8)
    {
    case 0:
        pw->pSuper = 0;
        break;
    case 8:
        pw->pSuper = &pDwork[flg & 7]->Workm;
        break;
    }

    pSce->Data = (UCHAR*)(pData + 1);
    Door_model_init(no, pw->Model_no);

    return 1;
}

VOID Door_model_init(UCHAR no, ULONG model_no)
{
    DOOR_WORK* pw = pDwork[no];     // door work being bound
    MD_WORK* pMw;                   // model work at &pw->Attribute

    pw->pTmd = Door.pTmd_adr + model_no * 14;
    pw->pTmd2 = pw->pTmd + 7;
    pw->Poly_rgb = 0x808080;

    pMw = (MD_WORK*)&pw->Attribute;
    Door.pPrepacket = PresetObjectGT3_neo(pMw, Door.pPrepacket);
    Door.pPrepacket = PresetObjectGT4_neo(pMw, Door.pPrepacket);
}

VOID Door_snd_load(ULONG size)
{
    memcpy((UCHAR*)DOOR_VH_ADDR, ((ULONG*)DOOR_DATA_ADDR)[1], size);

    Vab_hdr[0] = (ULONG*)(*(ULONG*)(DOOR_VH_ADDR + size - 8) + DOOR_VH_ADDR);

    if (Vab_id[0] >= 0)
    {
        SsVabClose(Vab_id[0]);
        Vab_id[0] = -1;
    }

    do
    {
        Vab_id[0] = SsVabOpenHeadSticky((UCHAR*)Vab_hdr[0], 0, 0x1020);
    } while (Vab_id[0] == -1);

    SsVabTransBody((UCHAR*)((ULONG*)DOOR_DATA_ADDR)[2], Vab_id[0]);
    SsVabTransCompleted(1);
}

VOID Door_scd_copy(ULONG size)
{
    USHORT* src = (USHORT*)DrOfs_tbl;  // next halfword read
    USHORT* dst = (USHORT*)(DOOR_PACKET_ADDR - size);  // next halfword written, below the packet area
    ULONG n;                        // halfwords left

    for (n = size >> 1; n != 0; n--)
    {
        *dst++ = *src++;
    }
}

VOID Door_texture_load(VOID)
{
    Cd_read(Dtex_file[G.pSce_aot_on->Dtex_type], (ULONG*)DOOR_DATA_ADDR, 1, "DOOR TEXTURE");
}
