/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\DIEDEMO.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include "DIEDEMO.H"
#include "CD.H"
#include "EM_SUB.H"
#include "JOINT.H"
#include "MAIN.H"
#include "PLAYER.H"
#include "ROOM.H"
#include "SND.H"
#include "SUB.H"
#include "VIEW.H"
#include "DEF\FLAG.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
DIE_WORK Die_demo_ctrl;     // death sequence work
DIE_BACK Die_screen_tbl[4]; // the screen quarters
DIE_FONT Die_fonts[4];      // the four copies of the lettering
UCHAR Die_unk_z[4];         // unknown; no code names it

// steps of the death sequence; Die_demo_ctrl.Rno indexes this table
static VOID (*pDie_move_tbl[7])(VOID) =
{
    Die_move_fade_out,    // 0 //
    Die_move_delay,       // 1 //
    Die_move_set_cut,     // 2 //
    Die_move_hold,        // 3 //
    Die_move_flash,       // 4 //
    Die_move_out,         // 5 //
    Die_move_end          // 6 //
};

VOID Die_demo_init(VOID)
{
    Die_demo_ctrl.Rno = 0;
    Die_demo_ctrl.Ctr = 0;
}

VOID Die_demo(VOID)
{
    if (G.Player.Routine_0 == 6 || G.Player.Routine_0 == 3 || G.Player.Routine_0 == 7)
    {
        pDie_move_tbl[Die_demo_ctrl.Rno]();
    }
}

VOID Die_move_fade_out(VOID)
{
    Snd_bgm_fade_ON(60);    // 60 frames, started again by every call

    if (Die_demo_ctrl.Ctr == 0)
    {
        Die_demo_ctrl.Flg = 0;

        if (G.Player.Routine_0 == 3)
        {
            Die_demo_ctrl.Flg = 0x8000;
        }
        else
        {
            Memcpy(DIE_PL_SAVE, (ENEMY_WORK*)&G.Player, sizeof(PLAYER_WORK));
            Memcpy(DIE_SUB_SAVE, G.Player.pEnemy_ptr, sizeof(ENEMY_WORK));
            Memcpy(DIE_PARTS_SAVE, &G.Player.pSin_parts_ptr[8], sizeof(PARTS_W));
            Die_demo_ctrl.Cut_no = G.SaveData.Cut_no;
        }
    }

    if (++Die_demo_ctrl.Ctr == 50)
    {
        // additive: reaches nearly full white in 27 frames, the length of the next step
        Fade_set(0x100, 1213, 7, 0);
        Fade_adjust(0, 0, 0x101010, 0);
        Die_demo_ctrl.Ctr = 0;
        Die_demo_ctrl.Rno++;
    }
}

VOID Die_move_delay(VOID)
{
    if (++Die_demo_ctrl.Ctr >= 27)
    {
        Fade_set(0x100, -9558, 7, 0);
        Fade_adjust(0, 0, 0x101010, 0);
        Bg_set_mode(BG_MODE_CLEAR, 0);
        Die_demo_ctrl.Ctr = 0;
        G.System_flg |= SYS_PSP_TRANS;
        G.System_flg |= SYS_GAME_OVER;
        G.Status_flg |= STAT_PL_BUSY;
        G.System_flg |= SYS_DOOR_INIT;
        G.Status_flg &= ~(STAT_QUAKE_RASTA | STAT_QUAKE_LARGE | STAT_QUAKE_SMALL | STAT_CINESCO);
        Die_demo_ctrl.Rno++;
    }
}

VOID Die_move_set_cut(VOID)
{
    LIGHT_CUT_DATA* pLight;         // lights of the cut
    LONG x;                         // x difference
    LONG z;                         // z difference

    Die_spr_load();
    Die_poly_init();

    Die_demo_ctrl.Ctr = 0;
    Die_demo_ctrl.Prad = 0;

    // Theta: the direction in x and z from part 0 to part 8 of the player, less 0xD2C
    Die_demo_ctrl.pTarget = &(&G.Player.pSin_parts_ptr)[0][8].Workm;
    {
        x = Die_demo_ctrl.pTarget->t[0];
        z = Die_demo_ctrl.pTarget->t[2];

        Die_demo_ctrl.pTarget = &(&G.Player.pSin_parts_ptr)[0]->Workm;
        x -= Die_demo_ctrl.pTarget->t[0];
        z -= Die_demo_ctrl.pTarget->t[2];
        Die_demo_ctrl.Theta = ratan2(z, x) - 0xD2C;
    }

    Die_demo_ctrl.Rcut.View_p[0] = G.pRoom->pRcut[Die_demo_ctrl.Cut_no].View_p[0];
    Die_demo_ctrl.Rcut.View_p[2] = G.pRoom->pRcut[Die_demo_ctrl.Cut_no].View_p[2];
    Die_demo_ctrl.Rcut.View_p[1] = G.pRoom->pRcut[Die_demo_ctrl.Cut_no].View_p[1];

    {
        x = Die_demo_ctrl.Rcut.View_p[0] - Die_demo_ctrl.pTarget->t[0];
        z = Die_demo_ctrl.Rcut.View_p[2] - Die_demo_ctrl.pTarget->t[2];

        Die_demo_ctrl.Radius = SquareRoot0(z * z + x * x);
    }

    // Die_set_view runs three times before step 5 (below and twice in step 4). Over the three
    // the distance goes to 3300, rounding aside, and the height to that of the look-at point set
    // here, each in equal thirds, while the angle turns 900 each time
    Die_demo_ctrl.P_radius = (Die_demo_ctrl.Radius - 0xCE4) / 3;
    Die_demo_ctrl.Prad = 900;
    Die_demo_ctrl.Rcut.View_r[0] = Die_demo_ctrl.pTarget->t[0];
    Die_demo_ctrl.Rcut.View_r[2] = Die_demo_ctrl.pTarget->t[2];
    Die_demo_ctrl.Rcut.View_r[1] = Die_demo_ctrl.pTarget->t[1] - 400;
    Die_demo_ctrl.Addpos = (Die_demo_ctrl.Rcut.View_p[1] - Die_demo_ctrl.Rcut.View_r[1]) / 3;

    if (!(Die_demo_ctrl.Flg & 0x8000))
    {
        Memcpy((ENEMY_WORK*)&G.Player, DIE_PL_SAVE, sizeof(PLAYER_WORK));
        Memcpy(G.Player.pEnemy_ptr, DIE_SUB_SAVE, sizeof(ENEMY_WORK));
        Memcpy(&(&G.Player.pSin_parts_ptr)[0][8], DIE_PARTS_SAVE, sizeof(PARTS_W));
    }

    // light 2 of the cut is changed in the room data: its colour to grey and its Pos to +500 in
    // x and z and +3000 in y (downward) from the look-at point. Its Mode is left as it is
    pLight = &G.pRoom->pLight[G.SaveData.Cut_no];
    pLight->Pos[2][0] = Die_demo_ctrl.Rcut.View_r[0] + 500;
    pLight->Pos[2][1] = Die_demo_ctrl.Rcut.View_r[1] + 3000;
    pLight->Pos[2][2] = Die_demo_ctrl.Rcut.View_r[2] + 500;
    pLight->Col[2][0] = 0x84;
    pLight->Col[2][1] = 0x84;
    pLight->Col[2][2] = 0x84;

    Die_demo_ctrl.Rno++;
    Die_set_view();
    Die_demo_ctrl.Ctr = -1;
}

VOID Die_move_hold(VOID)
{
    Die_back_trans();

    if (++Die_demo_ctrl.Ctr >= 19)
    {
        Die_demo_ctrl.Ctr = 0;

        // count the views held, in the bits below bit 15
        if ((++Die_demo_ctrl.Flg & 0x7FFF) < 3)
        {
            Die_demo_ctrl.Rno++;
        }
        else
        {
            Die_demo_ctrl.Rno += 2;
        }
    }
}

VOID Die_move_flash(VOID)
{
    Die_back_trans();

    if (Die_demo_ctrl.Ctr == 0)
    {
        Fade_set(0x100, 10922, 7, 0);
        Fade_adjust(0, 0, 0x101010, 0);
    }
    else if (Die_demo_ctrl.Ctr == 2)
    {
        Fade_set(0x100, -10922, 7, 0);
        Fade_adjust(0, 0, 0x101010, 0);
        Die_demo_ctrl.Ctr = 0;
        Die_set_view();
        Die_demo_ctrl.Rno--;
    }

    Die_demo_ctrl.Ctr++;
}

VOID Die_move_out(VOID)
{
    Die_back_trans();

    if (Die_demo_ctrl.Ctr == 0)
    {
        Fade_set(0x100, 2047, 7, 0);
        Fade_adjust(0, 0, 0x101010, 0);
    }
    else if (Die_demo_ctrl.Ctr == 15)
    {
        Fade_set(0x100, -2048, 7, 0);
        Fade_adjust(0, 0, 0x101010, 0);
        // from here the camera climbs 100 a frame (y points down) and circles by 12 a frame
        Die_demo_ctrl.Addpos = 100;
        Die_demo_ctrl.Theta = 0x80;
        Die_demo_ctrl.P_radius = 0;
        Die_demo_ctrl.Prad = 12;
        Die_demo_ctrl.Ctr = 0;
        Die_demo_ctrl.Rno++;
    }

    Die_demo_ctrl.Ctr++;
}

VOID Die_move_end(VOID)
{
    Die_demo_ctrl.Ctr++;
    Die_poly_move();
    Die_set_view();

    if (Die_demo_ctrl.Ctr == 80)
    {
        Fade_set(0x200, 1024, 7, 3);
        Fade_adjust(0, 0, 0x101010, 0);
    }
    else if (Die_demo_ctrl.Ctr >= 109)
    {
        G.System_flg &= ~SYS_GAME_OVER;
        G.System_flg &= ~SYS_IN_GAME;
        Snd_sys_init2();
    }
}

VOID Die_set_view(VOID)
{
    RCUT* pRcut;                    // the sequence's camera
    LONG y;                         // look-at height plus 400

    pRcut = &Die_demo_ctrl.Rcut;

    Die_demo_ctrl.Radius -= Die_demo_ctrl.P_radius;
    pRcut->View_p[1] -= Die_demo_ctrl.Addpos;
    pRcut->View_p[0] = (rcos(Die_demo_ctrl.Theta) * Die_demo_ctrl.Radius >> 12) + Die_demo_ctrl.pTarget->t[0];
    pRcut->View_p[2] = (rsin(Die_demo_ctrl.Theta) * Die_demo_ctrl.Radius >> 12) + Die_demo_ctrl.pTarget->t[2];
    Die_demo_ctrl.Theta = (Die_demo_ctrl.Theta - Die_demo_ctrl.Prad) & 0xFFF;

    // easing: each call covers 1/60 of the way left in x and z, 1/20 in y
    Die_demo_ctrl.pTarget = &G.Player.pSin_parts_ptr->Workm;
    Die_demo_ctrl.Center_x += (Die_demo_ctrl.pTarget->t[0] - Die_demo_ctrl.Center_x) / 60;
    Die_demo_ctrl.Center_z += (Die_demo_ctrl.pTarget->t[2] - Die_demo_ctrl.Center_z) / 60;
    pRcut->View_r[0] += (Die_demo_ctrl.pTarget->t[0] - pRcut->View_r[0]) / 60;
    pRcut->View_r[2] += (Die_demo_ctrl.pTarget->t[2] - pRcut->View_r[2]) / 60;
    y = pRcut->View_r[1] + 400;
    pRcut->View_r[1] += (Die_demo_ctrl.pTarget->t[1] - y) / 20;

    Set_view(pRcut);
}

VOID Die_poly_init(VOID)
{
    INT i;                          // copy, then quarter
    DIE_FONT* pf;                   // copy being set up
    POLY_GT4* p;                    // its quad
    INT x;                          // screen x
    INT y;                          // screen y

    // the lettering is u 0-255, v 0-63 of the 8-bit page at (320, 256), with the CLUT at
    // (0, 511) and additive blending. A colour word is r, g, b and the code byte, from the low
    // byte up: 0x3E is a semi-transparent POLY_GT4
    for (i = 0; i < 4; i++)
    {
        pf = &Die_fonts[i];
        p = &pf->Poly;
        SetPolyGT4(p);
        p->tpage = GetTPage(1, 1, 320, 256);
        p->clut = 0x7FC0;    // GetClut(0, 511)
        *(ULONG*)&p->r0 = 0x3E00001C;
        *(ULONG*)&p->r1 = 0x3E00001C;
        *(ULONG*)&p->r2 = 0x3E00001C;
        *(ULONG*)&p->r3 = 0x3E00001C;
        setXY4(p, 32, 88, 288, 88, 32, 152, 288, 152);
        setUV4(p, 0, 0, 255, 0, 0, 63, 255, 63);
        // the copies' top left corners start on a 2 by 2 grid and move toward (32, 88), a
        // fiftieth of the way a frame (16.16)
        pf->X = ((i & 1) * 32 + 16) << 16;
        pf->Y = ((i & 2) * 16 + 72) << 16;
        pf->Add_x = (0x200000 - pf->X) / 50;
        pf->Add_y = (0x580000 - pf->Y) / 50;
        x = pf->X >> 16;
        y = pf->Y >> 16;
        p->x0 = x;
        p->y0 = y;
        p->x1 = x + 256;
        p->y1 = y;
        p->x2 = x;
        p->y2 = y + 64;
        p->x3 = x + 256;
        p->y3 = y + 64;
        pf->Angle = i << 8;
    }

    // the background: the 160 by 120 texels at u 0, v 64 of the same page (CLUT at (0, 511)),
    // mirrored into each quarter of the screen. Vertex 0 is the screen's corner and vertex 3 its
    // centre; bit 0 of i takes the right half, bit 1 the lower one
    for (i = 0; i < 4; i++)
    {
        p = &Die_screen_tbl[i].Poly;
        SetPolyGT4(p);
        SetSemiTrans(p, 0);
        p->tpage = GetTPage(1, 1, 320, 256);
        p->clut = GetClut(0, 511);
        p->r0 = 128;
        p->g0 = 128;
        p->b0 = 128;
        p->r1 = 128;
        p->g1 = 128;
        p->b1 = 128;
        p->r2 = 128;
        p->g2 = 128;
        p->b2 = 128;
        p->r3 = 128;
        p->g3 = 128;
        p->b3 = 128;
        p->x0 = (i & 1) ? 320 : 0;
        p->y0 = (i & 2) ? 240 : 0;
        p->x1 = 160;
        p->y1 = (i & 2) ? 240 : 0;
        p->x2 = (i & 1) ? 320 : 0;
        p->y2 = 120;
        p->x3 = 160;
        p->y3 = 120;
        p->u0 = 0;
        p->v0 = 64;
        p->u1 = 159;
        p->v1 = 64;
        p->u2 = 0;
        p->v2 = 183;
        p->u3 = 159;
        p->v3 = 183;
    }
}

VOID Die_poly_move(VOID)
{
    LONG Vx[4];                     // corner x positions on the wobble circle
    LONG Vy[4];                     // corner y positions
    DIE_FONT* pf;                   // copy being moved
    INT i;                          // copy
    INT j;                          // corner
    INT a;                          // wobble angle
    INT r;                          // wobble radius
    INT col;                        // brightness
    INT full;                       // the full brightness
    INT x;                          // screen x of the copy
    INT y;                          // screen y of the copy

    full = 0x80;
    for (i = 0; i < 4; i++)
    {
        pf = &Die_fonts[i];
        a = (pf->Angle + 0x80) & 0xFFF;
        pf->Angle = a;
        if (Die_demo_ctrl.Ctr >= 16)
        {
            if (Die_demo_ctrl.Ctr < 65)
            {
                pf->X += pf->Add_x;
                pf->Y += pf->Add_y;
                x = pf->X >> 16;
                y = pf->Y >> 16;
                col = Die_demo_ctrl.Ctr * 2 - 2;
                if (col > 0x80)
                {
                    col = 0x80;
                }
                // each corner is moved round a circle, whose radius shrinks as the brightness
                // grows, 1/32 of a turn apart from the next. It is also pushed outward, by 32
                // in x and 8 in y for each frame left before frame 65
                j = 0;
                r = (full - col) >> 2;
                for (; j < 4; j++)
                {
                    Vx[j] = x + (r * rcos(a + j * 0x80) >> 12);
                    Vy[j] = y + (r * rsin(a + j * 0x80) >> 12);
                    if (!(j & 1))
                    {
                        Vx[j] -= (65 - Die_demo_ctrl.Ctr) * 32;
                    }
                    else
                    {
                        Vx[j] += (65 - Die_demo_ctrl.Ctr) * 32;
                    }
                    if (j & 2)
                    {
                        Vy[j] += (65 - Die_demo_ctrl.Ctr) * 8;
                    }
                    else
                    {
                        Vy[j] -= (65 - Die_demo_ctrl.Ctr) * 8;
                    }
                }
                // add the quad's size, 256 by 64
                pf->Poly.x0 = Vx[0];
                pf->Poly.y0 = Vy[0];
                pf->Poly.x1 = Vx[1] + 0x100;
                pf->Poly.y1 = Vy[1];
                pf->Poly.x2 = Vx[2];
                pf->Poly.y2 = Vy[2] + 0x40;
                pf->Poly.x3 = Vx[3] + 0x100;
                pf->Poly.y3 = Vy[3] + 0x40;
            }
            else
            {
                setXY4(&pf->Poly, 8, 80, 312, 80, 8, 160, 312, 160);
                if (Die_demo_ctrl.Ctr < 75)
                {
                    col = 0x80;
                }
                else
                {
                    col = full - (Die_demo_ctrl.Ctr - 75) * 4;
                }
                if (col < 0)
                {
                    col = 0;
                }
            }
            // twice the brightness, in red only
            col <<= 1;
            if (col > 0xFF)
            {
                col = 0xFF;
            }
            col |= 0x3E000000;
            *(ULONG*)&pf->Poly.r0 = col;
            *(ULONG*)&pf->Poly.r1 = col;
            *(ULONG*)&pf->Poly.r2 = col;
            *(ULONG*)&pf->Poly.r3 = col;
            // entry 0 of this buffer's Ot0, on top of the screen
            AddPrim((ULONG*)(G.Cbuf_id * sizeof(G.Ot0[0]) + (ULONG)G.Ot0), &Die_fonts[i].Poly);
        }
    }
    Die_back_trans();
}

VOID Die_back_trans(VOID)
{
    INT i;                          // quarter

    for (i = 0; i < 4; i++)
    {
        // entry 0 of this buffer's Ot2, the table drawn before the scene
        AddPrim((ULONG*)(G.Cbuf_id * sizeof(G.Ot2[0]) + (ULONG)G.Ot2), &Die_screen_tbl[i].Poly);
    }
}

VOID Die_spr_load(VOID)
{
    Cd_read(YOUDIED_TIM, (ULONG*)DIE_TIM_ADDR, 0, "YOUDIED.TIM");
    // texture page 21, at VRAM (320, 256), and CLUT row 31, line 511
    *(USHORT*)&G.Ctpage = 0x1F15;
    Mapping_tim(DIE_TIM_ADDR);
}
