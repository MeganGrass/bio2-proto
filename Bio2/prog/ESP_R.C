/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ESP_R.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include <LIBGS.H>
// selects the INT forms of Blast_ck, Esp_call2 and Oba_ck_em_at (ATTACK.H, ESP.H, OBA.H)
#define ESP_R_C
#include "ESP_R.H"
#include "ATTACK.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"
#include "GAME.H"
#include "MAIN.H"
#include "OBA.H"
#include "SND.H"

VOID Esp_00(VOID)
{
}

VOID Esp_01(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    if (pEf_work->Mseq.Free3)
    {
        Esp_07();
    }
}

VOID Esp_02(VOID)
{
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Free0--;
    }
    else
    {
        // the spawn code's two bytes become the id and type fields of Esp_call's bit argument
        Esp_call2(((pEf_work->Mseq.Free1 >> 8) << 24) | ((UCHAR)pEf_work->Mseq.Free1 << 16) | pEf_work->Mseq.Free2,
                  pEf_work->DirY, &pEf_work->m, (VECTOR*)&pEf_work->Hot_x);
        if (pEf_work->Mseq.Free3)
        {
            Esp_07();
        }
    }
}

VOID Esp_03(VOID)
{
    if (pEf_work->Mseq.Free1)
    {
        pEf_work->Mseq.Free1--;
    }
    else
    {
        pEf_work->Be_flg = pEf_work->Mseq.Free0;
        if (pEf_work->Mseq.Free3)
        {
            Esp_07();
        }
    }
}

VOID Esp_04(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    if (pEf_work->Mseq.Free1)
    {
        pEf_work->Mseq.Free1--;
    }
    else
    {
        pEf_work->Be_flg = pEf_work->Mseq.Free2;
        if (pEf_work->Mseq.Free3)
        {
            Esp_07();
        }
    }
}

VOID Esp_05(VOID)
{
    pEf_work->Anm_cnt = pEf_work->Mseq.Free0;
    if (pEf_work->Mseq.Free3)
    {
        Esp_07();
    }
}

VOID Esp_06(VOID)
{
    pEf_work->Hot_x += pEf_work->Mseq.Free0;
    pEf_work->Hot_y += pEf_work->Mseq.Free1;
    pEf_work->Hot_z += pEf_work->Mseq.Free2;
    if (pEf_work->Mseq.Free3)
    {
        Esp_07();
    }
}

VOID Esp_07(VOID)
{
    pEf_work->Mov_cnt++;
    pEf_work->Mseq = pEf_work->pMoveseq[pEf_work->Mov_cnt];
}

VOID Esp_08(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    pEf_work->Tpage |= pEf_work->Mseq.Free1;
    Esp_call2(0x2000000 | (pEf_work->Mseq.Free2 << 16) | pEf_work->Mseq.Free3, pEf_work->DirY, &pEf_work->m,
              (VECTOR*)&pEf_work->Hot_x);
    Esp_07();
}

VOID Esp_09(VOID)
{
    VECTOR vec;                     // position of the effect

    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    Snd_se_stad(0x1000001, &vec);
    Game.Plight_flg = 1;
    Esp_07();
}

VOID Esp_0a(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    pEf_work->Tpage |= pEf_work->Mseq.Free1;
    pEf_work->Clut += pEf_work->Mseq.Free2 << 6;
    pEf_work->Anm_cnt = pEf_work->Mseq.Free3;
    Esp_07();
}

VOID Esp_0b(VOID)
{
    // the masks keep two bits each: 0xA gives 0, 2, 8 or 10; 0x14 gives 0, 4, 16 or 20
    pEf_work->Mseq.Speed_x -= Rnd() & 0xA;
    pEf_work->Mseq.Speed_y -= Rnd() & 0x14;
    pEf_work->Mseq.Speed_z += Rnd() & 0x14;
    pEf_work->Mseq.Routine1 = 0xC;
    pEf_work->Mseq.Routine0 = 0;
}

VOID Esp_0c(VOID)
{
    VECTOR vec;                     // position of the effect
    SHORT ground;                   // height of the floor surface at its x and z (Sca_get_ground)

    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    ground = Sca_get_ground(&vec, 0, 8, 0x100);
    if (ground < vec.vy)     // below the surface: y points down
    {
        // not the surface of the last call: step back off it
        if ((SHORT)pEf_work->Mseq.Free2 != ground)
        {
            if (pEf_work->Type == 3)
            {
                Snd_se_stad(0x1090001, &vec);
            }
            else
            {
                Snd_se_stad(0x1020001, &vec);
            }
            pEf_work->Mov_x -= pEf_work->Mseq.Speed_x;
            pEf_work->Mov_z -= pEf_work->Mseq.Speed_z;
            pEf_work->Mseq.Free2 = ground;
            pEf_work->Mseq.Speed_z = -(pEf_work->Mseq.Speed_z / 2);
            pEf_work->Mov_z += pEf_work->Mseq.Speed_z;
            return;
        }
        // Free3: bounced once already
        if (pEf_work->Mseq.Free3)
        {
            pEf_work->Be_flg = 0;
            return;
        }
        if (pEf_work->Type == 3)
        {
            Snd_se_stad(0x1090001, &vec);
        }
        else
        {
            Snd_se_stad(0x1020001, &vec);
        }
        pEf_work->Mov_y -= vec.vy - ground;
        pEf_work->Mseq.Free3 = 1;
        pEf_work->Mseq.Speed_x /= 2;
        pEf_work->Mseq.Speed_z /= 2;
        pEf_work->Mseq.Speed_y = (SHORT)(pEf_work->Mseq.Speed_y / 3) * -1;
    }
    pEf_work->Mseq.Free2 = ground;
}

VOID Esp_0d(VOID)
{
    VECTOR vec;                     // position of the effect
    SHORT ground;                   // height of the floor surface at its x and z (Sca_get_ground)

    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    ground = Sca_get_ground(&vec, 0, 8, 0x100);
    if (ground < vec.vy)
    {
        pEf_work->Mov_y -= vec.vy - ground;
        pEf_work->Be_flg = pEf_work->Mseq.Free0;
        if (pEf_work->Mseq.Free1)
        {
            pEf_work->Anm_cnt = pEf_work->Mseq.Free1;
        }
        if (pEf_work->Mseq.Free3)
        {
            Esp_07();
        }
    }
}

VOID Esp_0e(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    pEf_work->Anm_cnt = pEf_work->Mseq.Free1;
    if (pEf_work->Mseq.Free3)
    {
        Esp_07();
    }
}

VOID Esp_0f(VOID)
{
    // running, follows pMat, stands still, animation held; not drawn
    pEf_work->Be_flg = 0x65;
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Free0--;
    }
    else
    {
        Esp_call2(((pEf_work->Mseq.Free1 >> 8) << 24) | ((UCHAR)pEf_work->Mseq.Free1 << 16) | pEf_work->Mag,
                  pEf_work->DirY, pEf_work->pMat, (VECTOR*)&pEf_work->Hot_x);
        if (pEf_work->Mseq.Free3)
        {
            Esp_07();
        }
        else
        {
            pEf_work->Be_flg = 0;
        }
    }
}

VOID Esp_10(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    if (pEf_work->Mseq.Free1)
    {
        pEf_work->Mseq.Free1--;
    }
    else
    {
        pEf_work->Be_flg = pEf_work->Mseq.Free2;
        pEf_work->Anm_cnt = pEf_work->Mseq.Free3;
        Esp_07();
    }
}

VOID Esp_11(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    pEf_work->Tpage |= pEf_work->Mseq.Free1;
    pEf_work->Anm_cnt = Rnd() & 4;
    Esp_07();
    pEf_work->Mseq.Free0 = 1;
    pEf_work->Mseq.Free1 = 10;
    pEf_work->Mseq.Free2 = -20;
    pEf_work->Mseq.Free3 = 100;
}

VOID Esp_12(VOID)
{
    if (pEf_work->Mseq.Free1)
    {
        pEf_work->Mseq.Free1--;
        pEf_work->Mseq.Transx += pEf_work->Mseq.Free2;
        pEf_work->Mseq.Transy += pEf_work->Mseq.Free3;
    }
    else
    {
        // turn round: the next 10 calls change the size the opposite way
        pEf_work->Mseq.Free1 = 10;
        pEf_work->Mseq.Free0 = (SHORT)pEf_work->Mseq.Free0 * -1;
        pEf_work->Mseq.Free2 = (SHORT)pEf_work->Mseq.Free2 * -1;
        pEf_work->Mseq.Free3 = (SHORT)pEf_work->Mseq.Free3 * -1;
    }
}

VOID Esp_13(VOID)
{
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Free0--;
    }
    else
    {
        // Rnd() gives 0-255. The heading is 682 (about a sixth of a turn) times such a number
        Esp_call2(((pEf_work->Mseq.Free1 >> 8) << 24) | ((UCHAR)pEf_work->Mseq.Free1 << 16)
                      | (Rnd() + 0xC00),
                  Rnd() * 682, pEf_work->pMat, (VECTOR*)&pEf_work->Hot_x);
        if (pEf_work->Mseq.Free3)
        {
            Esp_07();
        }
    }
}

VOID Esp_14(VOID)
{
    INT time;                       // frames of the shrink
    USHORT stepx;                   // Transx step per frame
    USHORT stepy;                   // Transy step per frame

    // 0x64 has three bits set, so the time is one of eight values from 60 to 160
    time = (Rnd() & 0x64) + 0x3C;
    stepx = pEf_work->Mseq.Transx / (UINT)time;
    stepy = pEf_work->Mseq.Transy / (UINT)time;
    pEf_work->Mseq.Free0 = time;
    pEf_work->Mseq.Routine0 = 0x15;
    pEf_work->Mseq.Free1 = stepx;
    pEf_work->Mseq.Free2 = stepy;
}

VOID Esp_15(VOID)
{
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Transx -= pEf_work->Mseq.Free1;
        pEf_work->Mseq.Transy -= pEf_work->Mseq.Free2;
        pEf_work->Mseq.Free0--;
    }
    else
    {
        pEf_work->Be_flg = 0;
    }
}

VOID Esp_16(VOID)
{
    pEf_work->Mseq.Free0 = 0x20;
    pEf_work->Mseq.Free1 = pEf_work->Mseq.Free2 = 0x40;
    pEf_work->Mseq.Routine0 = 0x17;
}

VOID Esp_17(VOID)
{
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Transx += pEf_work->Mseq.Free1;
        pEf_work->Mseq.Transy += pEf_work->Mseq.Free2;
        pEf_work->Mseq.Free0--;
    }
    else
    {
        pEf_work->Mseq.Routine0 = 0x12;
        pEf_work->Mseq.Free0 = 1;
        pEf_work->Mseq.Free1 = 10;
        pEf_work->Mseq.Free2 = -20;
        pEf_work->Mseq.Free3 = 100;
    }
}

VOID Esp_18(VOID)
{
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Free0--;
    }
    else
    {
        Esp_07();
    }
    Esp_19();
}

VOID Esp_19(VOID)
{
    VECTOR vec;                     // position of the effect
    SHORT ground;                   // height of the floor surface at its x and z (Sca_get_ground)

    pEf_work->Mseq.Transx += 0x1E;
    pEf_work->Mseq.Transy += 0x1E;
    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    ground = Sca_get_ground(&vec, 0, 8, 0x100);
    if (Blast_ck(500, &vec, 0) || vec.vy >= ground)
    {
        // effect 3, type 0xC, at the effect's position
        Esp_call2((pEf_work->Mag + 500) | 0x30C0000, pEf_work->DirY, &GsIDMATRIX, &vec);
        Snd_se_stad(0x3030001, &vec);
        pEf_work->Mseq.Routine0 = pEf_work->Mseq.Routine1 = 0;
        pEf_work->Mseq.Speed_x = pEf_work->Mseq.Speed_y = pEf_work->Mseq.Speed_z = 0;
        pEf_work->Mseq.Add_x = pEf_work->Mseq.Add_y = pEf_work->Mseq.Add_z = 0;
        pEf_work->Anm_cnt = 0xD;
    }
}

VOID Esp_1a(VOID)
{
    VECTOR vec;                     // position of the effect

    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    Snd_se_stad(0x20A0001, &vec);
    Game.Plight_flg = 1;
    Esp_07();
}

VOID Esp_1b(VOID)
{
    pEf_work->Mseq.Speed_x -= Rnd() & 0xA;
    pEf_work->Mseq.Speed_y -= Rnd() & 0x14;
    pEf_work->Mseq.Speed_z += Rnd() & 0x14;
    pEf_work->Mseq.Routine1 = 0x1C;
    pEf_work->Mseq.Free0 = 1;
    pEf_work->Mseq.Routine0 = 0;
}

VOID Esp_1c(VOID)
{
    VECTOR vec;                     // position of the effect
    SHORT ground;                   // height of the floor surface at its x and z (Sca_get_ground)

    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    ground = Sca_get_ground(&vec, 0, 8, 0x100);
    if (ground < vec.vy)
    {
        if ((SHORT)pEf_work->Mseq.Free2 != ground)
        {
            pEf_work->Mov_x -= pEf_work->Mseq.Speed_x;
            pEf_work->Mov_z -= pEf_work->Mseq.Speed_z;
            pEf_work->Mseq.Free2 = ground;
            pEf_work->Mseq.Speed_z = -(pEf_work->Mseq.Speed_z / 2);
            pEf_work->Mov_z += pEf_work->Mseq.Speed_z;
            return;
        }
        if (pEf_work->Mseq.Free3)
        {
            pEf_work->Be_flg = 0;
            return;
        }
        pEf_work->Mov_y -= vec.vy - ground;
        pEf_work->Mseq.Free3 = 1;
        pEf_work->Mseq.Speed_x /= 2;
        pEf_work->Mseq.Speed_z /= 2;
        pEf_work->Mseq.Speed_y = (SHORT)(pEf_work->Mseq.Speed_y / 3) * -1;
    }
    pEf_work->Mseq.Free2 = ground;
}

VOID Esp_1d(VOID)
{
    VECTOR vec;                     // position given to the sound
    INT y;                          // height of the effect

    y = pEf_work->Pos_y;
    if (y > 0)
    {
        if (!pEf_work->Mseq.Free3)
        {
            Snd_se_stad(0x10A0001, &vec);    // vec is not set on this path
            // running and drawn, stands still, animation held
            pEf_work->Be_flg = 0x63;
            pEf_work->Mseq.Routine0 = 0x1F;
            pEf_work->Mseq.Routine1 = 0;
        }
        else
        {
            pEf_work->Mseq.Speed_x -= pEf_work->Mseq.Speed_x / 3;
            pEf_work->Mov_y -= y;
            pEf_work->Mseq.Free3--;
            pEf_work->Mseq.Speed_y = (SHORT)(pEf_work->Mseq.Speed_y / 3) * -1;
            vec.vx = pEf_work->Pos_x;
            vec.vy = pEf_work->Pos_y;
            vec.vz = pEf_work->Pos_z;
            // Snd_se_stad does not read bits 8-15, where the bounces left are put
            Snd_se_stad((pEf_work->Mseq.Free3 << 8) | 0x10A0001, &vec);
        }
    }
}

VOID Esp_1e(VOID)
{
    pEf_work->Anm_cnt = 0x17;
    pEf_work->Be_flg = 3;
    pEf_work->Mseq.Routine1 = 0x1D;
    pEf_work->Mseq.Routine0 = 0;
    pEf_work->Mseq.Free2 = 0x2A;
    if (G.Player.Status_flg & PL_STAT_AIM_UP)
    {
        pEf_work->Mseq.Speed_x = 380;
        pEf_work->Mseq.Speed_y = -110;
        pEf_work->Mseq.Speed_z = 21;
        pEf_work->Mseq.Add_x = -2;
        pEf_work->Mseq.Free3 = Rnd() % 4 + 7;
    }
    else if (G.Player.Status_flg & PL_STAT_AIM_LEVEL)
    {
        pEf_work->Mseq.Speed_x = 280;
        pEf_work->Mseq.Speed_y = -50;
        pEf_work->Mseq.Speed_z = 24;
        pEf_work->Mseq.Add_x = -1;
        pEf_work->Mseq.Free3 = Rnd() % 4 + 7;
    }
    else if (G.Player.Status_flg & PL_STAT_AIM_DOWN)
    {
        pEf_work->Mseq.Speed_x = 80;
        pEf_work->Mseq.Speed_z = 1;
        pEf_work->Mseq.Add_x = -1;
        pEf_work->Mseq.Speed_y = 0;
        pEf_work->Mseq.Free3 = 5;
    }
}

VOID Esp_1f(VOID)
{
    VECTOR vec;                     // position of the effect

    // the spawns are all effect 3, at a point 500 above the slot: type 0x19 with magnification
    // 0x5000 at counts 7 and 2, type 0xB with 0x5400 at count 2 and with 0x5800 at count 0
    if (pEf_work->Mseq.Free2)
    {
        if (pEf_work->Mseq.Free2 == 7)
        {
            Game.Plight_flg = 1;
            // running, stands still, animation held; no longer drawn
            pEf_work->Be_flg = 0x61;
            vec.vx = pEf_work->Pos_x;
            vec.vy = pEf_work->Pos_y - 500;
            vec.vz = pEf_work->Pos_z;
            Blast_ck(500, &vec, 2);
            Esp_call2(0x3195000, pEf_work->DirY, &GsIDMATRIX, &vec);
            Snd_se_stad(0x4080001, &vec);
        }
        if (pEf_work->Mseq.Free2 == 2)
        {
            vec.vx = pEf_work->Pos_x;
            vec.vy = pEf_work->Pos_y - 500;
            vec.vz = pEf_work->Pos_z;
            Esp_call2(0x3195000, pEf_work->DirY, &GsIDMATRIX, &vec);
            Esp_call2(0x30B5400, pEf_work->DirY, &GsIDMATRIX, &vec);
        }
        pEf_work->Mseq.Free2--;
    }
    else
    {
        vec.vx = pEf_work->Pos_x;
        vec.vy = pEf_work->Pos_y - 500;
        vec.vz = pEf_work->Pos_z;
        pEf_work->Be_flg = 0;
        Esp_call2(0x30B5800, pEf_work->DirY, &GsIDMATRIX, &vec);
    }
}

VOID Esp_20(VOID)
{
    pEf_work->Mseq.Free0 = 0x20;
    pEf_work->Mseq.Free1 = pEf_work->Mseq.Free2 = 0x40;
    pEf_work->Mseq.Routine0 = 0x21;
}

VOID Esp_21(VOID)
{
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Transx -= pEf_work->Mseq.Free1;
        pEf_work->Mseq.Transy -= pEf_work->Mseq.Free2;
        pEf_work->Mseq.Free0--;
    }
    else
    {
        pEf_work->Mseq.Routine0 = 0x12;
        pEf_work->Mseq.Free0 = 1;
        pEf_work->Mseq.Free1 = 10;
        pEf_work->Mseq.Free2 = -20;
        pEf_work->Mseq.Free3 = 100;
    }
}

VOID Esp_22(VOID)
{
    pEf_work->Mag += 0x100;
}

VOID Esp_23(VOID)
{
    pEf_work->Mag -= 0x100;
}

VOID Esp_24(VOID)
{
    VECTOR vec;                     // position of the effect
    SHORT ground;                   // height of the floor surface at its x and z (Sca_get_ground)

    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    ground = Sca_get_ground(&vec, 0, 8, 0x100);
    if (ground < vec.vy)
    {
        pEf_work->Mseq.Routine1 = 0x25;
        pEf_work->Mseq.Speed_x = 0;
        pEf_work->Mseq.Speed_y = 0;
        pEf_work->Mseq.Speed_z = 0;
    }
    else
    {
        pEf_work->Mseq.Free2 = ground;
    }
}

VOID Esp_25(VOID)
{
    if (pEf_work->Pos_y > (SHORT)pEf_work->Mseq.Free2)
    {
        pEf_work->Be_flg = pEf_work->Mseq.Free0;
        pEf_work->Anm_cnt = pEf_work->Mseq.Free1;
        Esp_07();
    }
}

VOID Esp_26(VOID)
{
    if (G.Player.Type == 8)
    {
        pEf_work->Mseq.Free1 = 0x17;
    }
    else
    {
        pEf_work->Mseq.Free1 = 3;
    }
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    pEf_work->Mseq.Routine0 = 0x10;
}

VOID Esp_27(VOID)
{
    VECTOR vec;                     // origin of the new slots
    ESP_WORK* p;                    // unused
    INT no;                         // slot returned by Esp_call2

    // each piece is effect 4 with this slot's magnification. Be_flg 3 replaces the waiting
    // state Esp_call2 leaves, so Esp_move does not run a start routine. Over the three calls
    // the headings go from 0 to 0xD70 in steps of 0x2B0, about a sixth of a turn
    vec.vx = pEf_work->Hot_x + 0x19;
    vec.vy = pEf_work->Hot_y;
    vec.vz = pEf_work->Hot_z;
    switch (pEf_work->Mseq.Free0)
    {
    case 0:
        pEf_work->Be_flg = 1;       // running but not drawn
        pEf_work->Mseq.Free0 = 1;
        no = Esp_call2(pEf_work->Mag | 0x4000000, 0, &pEf_work->m, &vec);
        Espwk[no].Be_flg = 3;
        Espwk[no].Mseq.Routine0 = 0;
        Espwk[no].Mseq.Routine1 = 0x28;
        Espwk[no].Mseq.Add_y = 10;
        Espwk[no].Mseq.Transx = 0x1000;
        Espwk[no].Mseq.Transy = 0x1000;
        no = Esp_call2(pEf_work->Mag | 0x4000000, 0x2B0, &pEf_work->m, &vec);
        Espwk[no].Be_flg = 3;
        Espwk[no].Mseq.Routine0 = 0;
        Espwk[no].Mseq.Routine1 = 0x28;
        Espwk[no].Mseq.Add_y = 8;
        Espwk[no].Mseq.Transx = 0x1000;
        Espwk[no].Mseq.Transy = 0x1000;
        break;
    case 1:
        pEf_work->Mseq.Free0 = 2;
        no = Esp_call2(pEf_work->Mag | 0x4000000, 0x560, &pEf_work->m, &vec);
        Espwk[no].Be_flg = 3;
        Espwk[no].Mseq.Routine0 = 0;
        Espwk[no].Mseq.Routine1 = 0x28;
        Espwk[no].Mseq.Add_y = 8;
        Espwk[no].Mseq.Transx = 0x1000;
        Espwk[no].Mseq.Transy = 0x1000;
        no = Esp_call2(pEf_work->Mag | 0x4000000, 0x810, &pEf_work->m, &vec);
        Espwk[no].Be_flg = 3;
        Espwk[no].Mseq.Routine0 = 0;
        Espwk[no].Mseq.Routine1 = 0x28;
        Espwk[no].Mseq.Add_y = 11;
        Espwk[no].Mseq.Transx = 0x1000;
        Espwk[no].Mseq.Transy = 0x1000;
        no = Esp_call2(pEf_work->Mag | 0x4000000, 0xAC0, &pEf_work->m, &vec);
        Espwk[no].Be_flg = 3;
        Espwk[no].Mseq.Routine0 = 0;
        Espwk[no].Mseq.Routine1 = 0x28;
        Espwk[no].Mseq.Add_y = 9;
        Espwk[no].Mseq.Transx = 0x1000;
        Espwk[no].Mseq.Transy = 0x1000;
        break;
    case 2:
        pEf_work->Be_flg = 0;
        pEf_work->Mseq.Routine0 = 0;
        pEf_work->Mseq.Routine1 = 0;
        no = Esp_call2(pEf_work->Mag | 0x4000000, 0xD70, &pEf_work->m, &vec);
        Espwk[no].Be_flg = 3;
        Espwk[no].Mseq.Routine1 = 0x28;
        Espwk[no].Mseq.Add_y = 12;
        Espwk[no].Mseq.Routine0 = 0;
        Espwk[no].Mseq.Transx = 0x1000;
        Espwk[no].Mseq.Transy = 0x1000;
        break;
    }
}

VOID Esp_28(VOID)
{
    VECTOR vec;                     // position of the effect
    SHORT ground;                   // height of the floor surface at its x and z (Sca_get_ground)

    vec.vx = pEf_work->Pos_x;
    vec.vy = pEf_work->Pos_y;
    vec.vz = pEf_work->Pos_z;
    ground = Sca_get_ground(&vec, 0, 8, 0x100);
    if (ground < vec.vy)
    {
        if ((SHORT)pEf_work->Mseq.Free2 != ground)
        {
            if (pEf_work->Type == 3)
            {
                Snd_se_stad(0x1080001, &vec);
            }
            else
            {
                Snd_se_stad(0x1020001, &vec);
            }
            pEf_work->Mov_x -= pEf_work->Mseq.Speed_x;
            pEf_work->Mov_z -= pEf_work->Mseq.Speed_z;
            pEf_work->Mseq.Free2 = ground;
            pEf_work->Mseq.Speed_z = -(pEf_work->Mseq.Speed_z / 2);
            pEf_work->Mov_z += pEf_work->Mseq.Speed_z;
            return;
        }
        if (pEf_work->Mseq.Free3)
        {
            pEf_work->Be_flg = 0;
            return;
        }
        if (pEf_work->Type == 3)
        {
            Snd_se_stad(0x1080001, &vec);
        }
        else
        {
            Snd_se_stad(0x1020001, &vec);
        }
        pEf_work->Mov_y -= vec.vy - ground;
        // Rnd() & 0xA is 0, 2, 8 or 10
        pEf_work->Mseq.Speed_x = (Rnd() & 0xA) * 6;
        pEf_work->Mseq.Speed_y = (Rnd() & 0xA) * 3 - 30;
        pEf_work->Mseq.Speed_z = (Rnd() & 0xA) * 6;
        pEf_work->Mseq.Free3 = 1;
    }
    pEf_work->Mseq.Free2 = ground;
}

VOID Esp_29(VOID)
{
    pEf_work->Be_flg = pEf_work->Mseq.Free0;
    if (pEf_work->Mseq.Free1)
    {
        pEf_work->Mseq.Free1--;
    }
    else
    {
        pEf_work->Be_flg = pEf_work->Mseq.Free2;
        pEf_work->Anm_cnt = pEf_work->Mseq.Free3;
        Esp_07();
        pEf_work->Mseq.Add_y += Rnd() & 3;
    }
}

VOID Esp_2a(VOID)
{
    VECTOR vec;                     // position of the effect

    if (pEf_work->Mseq.Free0 < pEf_work->Mseq.Free3)
    {
        pEf_work->Mseq.Free0++;
        if (pEf_work->Id == 0xB)
        {
            vec.vx = pEf_work->Pos_x;
            vec.vy = pEf_work->Pos_y;
            vec.vz = pEf_work->Pos_z;
            if (Oba_ck_em_at(&vec, 0x2D))
            {
                pEf_work->Be_flg |= 0x20;
            }
            else
            {
                // running, drawn and semi-transparent, moving again
                pEf_work->Be_flg = 0x13;
            }
            if (pEf_work->Mseq.Free0 >= 0x10)
            {
                pEf_work->Mseq.Transy += 0x300;
            }
        }
    }
    else
    {
        pEf_work->Mseq = pEf_work->pMoveseq[0];
        pEf_work->Mseq.Free1 = 0;
        pEf_work->Mov_z = pEf_work->Mov_y = pEf_work->Mov_x = 0;
        pEf_work->Mov_cnt = 0;
        pEf_work->Anm_cnt = 1;
        pEf_work->Anm_time = pEf_work->pAnmseq[pEf_work->Anm_cnt].Time;
    }
}

VOID Esp_2b(VOID)
{
    if (pEf_work->Mseq.Free0)
    {
        pEf_work->Mseq.Free0--;
    }
    else
    {
        Esp_call2((pEf_work->Id << 24) | (pEf_work->Type << 16) | pEf_work->Mag, pEf_work->DirY, pEf_work->pMat,
                  (VECTOR*)&pEf_work->Hot_x);
        if (pEf_work->Mseq.Free3)
        {
            Esp_07();
        }
    }
}

VOID Esp_2c(VOID)
{
}

VOID Esp_2d(VOID)
{
}

VOID Esp_2e(VOID)
{
}

VOID Esp_2f(VOID)
{
}
