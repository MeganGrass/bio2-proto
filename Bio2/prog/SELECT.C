/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SELECT.C
 */

#define _SELECT_C_
#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include <LIBGPU.H>
#include "MAIN.H"
#include "EM_SUB.H"
#include "PLAYER.H"
#include "JOINT.H"
#include "MD_SUB.H"
#include "ROOM.H"
#include "SUB.H"
#include "CUT.H"
#include "VIEW.H"
#include "CD.H"
#include "MONITOR.H"
#include "MOJIDISP.H"
#include "SCE_AT.H"
#include "GAME.H"
#include "SELECT.H"
#include "DEF\CONTROLLER.H"
#include "DEF\FILECODE.H"
#include "DEF\FLAG.H"

// Select_name_init: the name sprites, { screen x, y, width, height, u, v }, two for each player, left
// then right. Select_name_disp draws only the first of each two
static SELECT_NAME_DATA Select_name_data[4] =
{
    { 16, 48, 136, 24, 0, 0 },      // 0 //
    { 24, 216, 128, 14, 8, 26 },    // 1 //
    { 168, 48, 136, 24, 0, 48 },    // 2 //
    { 176, 216, 128, 14, 8, 74 }    // 3 //
};

// Select_name_move: where the two sprites of the chosen name go, x and y in 16.16. The tables for the
// left and the right player hold the same places
static LONG Select_name_pos0[2][2] = { { 11 << 16, 20 << 16 }, { 176 << 16, 208 << 16 } };   // left chosen
static LONG Select_name_pos1[2][2] = { { 11 << 16, 20 << 16 }, { 176 << 16, 208 << 16 } };   // right chosen

// Select_panel_init: the panel of each player, { screen x, y, u, v }; each is 120 x 48
static SELECT_PANEL_DATA Select_panel_data[2] = { { 24, 168, 0, 88 }, { 176, 168, 0, 136 } };

// Select_main: routines by Select_wk->Main_no
static CODE_PTR Select_main_proc_tbl[3] = { &Select_init, &Select_cursor_move, &Select_decide };

// Select_decide: routines by Select_wk->Decide_no
static CODE_PTR Select_decide_tbl[6] =
{
    &Select_decide_mask_start,    // 0 //
    &Select_decide_mask_wait,     // 1 //
    &Select_decide_walk_set,      // 2 //
    &Select_decide_walk,          // 3 //
    &Select_decide_fade_out,      // 4 //
    &Select_exit                  // 5 //
};

static USHORT Select_pl_cd[2] = { PL00_PLD, PL04_PLD };              // player files by work number
static UCHAR Select_weapon_cd[2] = { PL00W03_PLW, PL04W04_PLW };     // weapon hand files by work number
static LONG Select_cam_z = -20000;                                   // the camera's starting z (Select_pos_disp)

static SELECT_WORK* Select_wk;     // work of the player select screen

static VOID Select_mask_init(VOID)
{
    SELECT_MASK* pMask;     // the mask work

    pMask = &Select_wk->Mask;
    pMask->Step = 0;
    pMask->Ot_flg.All = 0;
    SetTile(&pMask->T[0][0]);
    setXY0(&pMask->T[0][0], 0, 0);
    setWH(&pMask->T[0][0], 320, 40);
    setRGB0(&pMask->T[0][0], 0, 0, 0);
    setSemiTrans(&pMask->T[0][0], 1);
    pMask->T[0][1] = pMask->T[0][2] = pMask->T[1][0] = pMask->T[0][0];
    setXY0(&pMask->T[0][1], 0, 40);
    setWH(&pMask->T[0][1], 160, 200);
    setRGB0(&pMask->T[0][1], 0, 0, 0);
    pMask->T[1][1] = pMask->T[0][1];
    setXY0(&pMask->T[0][2], 160, 40);
    setWH(&pMask->T[0][2], 160, 200);
    setRGB0(&pMask->T[0][2], 0, 0, 0);
    pMask->T[1][2] = pMask->T[0][2];
    // semi-transparency rate 2: the tile's colour is subtracted from what is behind it
    SetDrawMode(&pMask->Dr_mode[0][0], 0, 0, GetTPage(0, 2, 320, 256), 0);
    pMask->Dr_mode[0][1] = pMask->Dr_mode[1][0] = pMask->Dr_mode[0][0];
    pMask->Dr_mode[1][1] = pMask->Dr_mode[0][1];
}

static VOID Select_mask_move(VOID)
{
    SELECT_MASK* pMask;     // the mask work
    TILE* pTile;            // tile being drawn
    UCHAR Kido;             // grey level of the tiles
    ULONG i;                // tile number

    pMask = &Select_wk->Mask;
    switch (pMask->Step)
    {
    case 0:
        pMask->Mode = 1;
        pMask->Step++;
        break;
    case 1:
        pMask->Kido += 4;
        // from 0, the byte wraps on the 64th call: stop at full
        if (pMask->Kido == 0)
        {
            pMask->Kido = 0xFF;
            pMask->Step++;
        }
        Kido = pMask->Kido;
        for (i = 0; i < 3; i++)
        {
            pTile = &pMask->T[G.Cbuf_id][i];
            setRGB0(pTile, Kido, Kido, Kido);
            if (pMask->Ot_flg.B[i] == 2)
            {
                addPrim(G.Ot2[G.Cbuf_id], pTile);
            }
            else
            {
                addPrim(G.Ot0[G.Cbuf_id], pTile);
            }
        }
        break;
    case 2:
        pMask->Mode = 0;
        break;
    }
    addPrim(G.Ot0[G.Cbuf_id], &pMask->Dr_mode[G.Cbuf_id][0]);
    addPrim(G.Ot2[G.Cbuf_id], &pMask->Dr_mode[G.Cbuf_id][1]);
}

static VOID Select_shade_init(VOID)
{
    SELECT_SHADE* pShade;       // the shade work
    SELECT_SHADE_ELEM* pElem;   // shade being set up
    TILE* pTile;                // its first tile
    ULONG i;                    // side

    pShade = &Select_wk->Shade;
    pShade->Mode = 0;
    pShade->Kido = 0x80;
    for (i = 0; i < 2; i++)
    {
        pElem = &pShade->Elem[i];
        pTile = &pElem->T[0];
        SetTile(pTile);
        setWH(pTile, 160, 200);
        setRGB0(pTile, 0, 0, 0);
        // these colours are replaced by Elem[].Kido whenever Select_shade_trans draws
        if (i != 0)
        {
            setXY0(pTile, 160, 40);
            setRGB0(pTile, 0, 0, 0);
        }
        else
        {
            setXY0(pTile, 0, 40);
            setRGB0(pTile, 128, 128, 128);
        }
        setSemiTrans(pTile, 1);
        pElem->T[1] = pElem->T[0];
    }
    SetDrawMode(&pShade->Dr_mode[0], 0, 0, GetTPage(0, 2, 320, 256), 0);
    pShade->Dr_mode[1] = pShade->Dr_mode[0];
}

static VOID Select_shade_move(VOID)
{
    switch (Select_wk->Shade.Mode)
    {
    case 1:
        if (Select_wk->Shade.Kido >= 0x80)
        {
            Select_wk->Shade.Mode++;
        }
        // fall through
    case 0:
        Select_shade_set();
        // fall through
    case 2:
        Select_shade_trans();
        break;
    }
}

static VOID Select_shade_trans(VOID)
{
    SELECT_SHADE* pShade;       // the shade work
    SELECT_SHADE_ELEM* pElem;   // shade being drawn
    TILE* pTile;                // its tile for this buffer
    UCHAR Kido;                 // its grey level
    ULONG i;                    // side

    pShade = &Select_wk->Shade;
    pElem = pShade->Elem;
    i = 1;
    do
    {
        pTile = &pElem->T[G.Cbuf_id];
        Kido = pElem->Kido;
        setRGB0(pTile, Kido, Kido, Kido);
        addPrim(&G.Ot1[G.Cbuf_id][3], pTile);
        pElem++;
    } while (i-- != 0);
    // added last, so it comes before the tiles in the ordering table entry
    addPrim(&G.Ot1[G.Cbuf_id][3], &pShade->Dr_mode[G.Cbuf_id]);
}

static VOID Select_shade_set(VOID)
{
    SELECT_SHADE* pShade;   // the shade work
    SHORT Kido;             // grey level of the side not chosen

    pShade = &Select_wk->Shade;
    if (pShade->Kido < 0x80)
    {
        pShade->Kido += 8;
    }
    Kido = pShade->Kido;
    pShade->Elem[Select_wk->Cursor_no].Kido = 0x80 - Kido;
    pShade->Elem[Select_wk->Cursor_no ^ 1].Kido = Kido;
}

static VOID Select_name_init(VOID)
{
    SELECT_NAME* pName;         // the name work
    SELECT_NAME_ELEM* pElem;    // name sprite being set up
    USHORT Clut;                // CLUT of the sprites
    ULONG i;                    // sprite number

    pName = &Select_wk->Name;
    pName->Mode = 0;
    Clut = GetClut(0, 502);         // where Select_init put the CLUT of SELECTH3.TIM
    pElem = pName->Elem;
    for (i = 0; i < 4; pElem++, i++)
    {
        pElem->On = 1;
        pElem->Y.L = 0;
        pElem->X.L = 0;
        pElem->X.S.Int = Select_name_data[i].X;
        pElem->Y.S.Int = Select_name_data[i].Y;
        SetSprt(&pElem->S[0]);
        setRGB0(&pElem->S[0], 128, 128, 128);
        pElem->S[0].w = Select_name_data[i].W;
        pElem->S[0].h = Select_name_data[i].H;
        pElem->S[0].u0 = Select_name_data[i].U;
        pElem->S[0].v0 = Select_name_data[i].V;
        pElem->S[0].clut = Clut;
        pElem->S[1] = pElem->S[0];
    }
    SetDrawMode(&pName->Dr_mode[0], 0, 0, GetTPage(1, 0, 320, 256), 0);
    pName->Dr_mode[1] = pName->Dr_mode[0];
}

static VOID Select_name_move(VOID)
{
    SELECT_NAME* pName;         // the name work
    SELECT_NAME_ELEM* pElem;    // sprite being set on its way or moved
    SELECT_NAME_ELEM* pOther;   // first sprite of the other name
    LONG* pPos;                 // where the chosen name goes
    LONG Dx;                    // x speed of a sprite
    LONG Dy;                    // y speed of a sprite
    ULONG i;                    // sprite number

    pName = &Select_wk->Name;
    switch (pName->Mode)
    {
    case 2:
        pName->Mode++;
        if (Select_wk->Cursor_no != 0)
        {
            pPos = Select_name_pos1[0];
            pElem = &pName->Elem[2];
            pOther = &pName->Elem[0];
        }
        else
        {
            pPos = Select_name_pos0[0];
            pElem = &pName->Elem[0];
            pOther = &pName->Elem[2];
        }
        // the table holds x, y for the first sprite, then for the second
        for (i = 0; i < 2; pElem++, i++)
        {
            Dx = (*pPos++ - pElem->X.L) / 40;
            Dy = (*pPos++ - pElem->Y.L) / 40;
            pElem->Dx = Dx;
            pElem->Dy = Dy;
        }
        pOther[1].On = 0;
        pOther[0].On = 0;
        pName->Timer = 40;
        break;
    case 3:
        // the sprites also move on the frame that finds Timer at 0
        if (pName->Timer-- == 0)
        {
            pName->Mode++;
        }
        pElem = pName->Elem;
        for (i = 0; i < 4; pElem++, i++)
        {
            if (pElem->On != 0)
            {
                pElem->X.L += pElem->Dx;
                pElem->Y.L += pElem->Dy;
            }
        }
        break;
    }
    Select_name_disp();
}

static VOID Select_name_disp(VOID)
{
    SELECT_NAME* pName;         // the name work
    SELECT_NAME_ELEM* pElem;    // sprite being drawn
    SPRT* pSprt;                // its primitive for this buffer
    ULONG i;                    // sprites left after this one; only odd counts are drawn

    pName = &Select_wk->Name;
    pElem = pName->Elem;
    i = 3;
    do
    {
        if (pElem->On != 0 && (i & 1) != 0)
        {
            pSprt = &pElem->S[G.Cbuf_id];
            pSprt->x0 = pElem->X.S.Int;
            pSprt->y0 = pElem->Y.S.Int;
            addPrim(&G.Ot1[G.Cbuf_id][4], pSprt);
        }
        pElem++;
    } while (i-- != 0);
    addPrim(&G.Ot1[G.Cbuf_id][4], &pName->Dr_mode[G.Cbuf_id]);
}

static VOID Select_panel_init(VOID)
{
    SELECT_PANEL* pPanel;       // the panel work
    SELECT_PANEL_ELEM* pElem;   // panel being set up
    USHORT Clut;                // CLUT of the sprites
    ULONG i;                    // panel number

    pPanel = &Select_wk->Panel;
    pPanel->Mode = 0;
    Clut = GetClut(0, 502);
    pElem = pPanel->Elem;
    for (i = 0; i < 2; i++, pElem++)
    {
        pElem->On = 1;
        SetSprt(&pElem->S[0][0]);
        setRGB0(&pElem->S[0][0], 128, 128, 128);
        pElem->S[0][0].x0 = Select_panel_data[i].X;
        pElem->S[0][0].y0 = Select_panel_data[i].Y;
        pElem->S[0][0].w = 120;
        pElem->S[0][0].h = 48;
        pElem->S[0][0].u0 = Select_panel_data[i].U;
        pElem->S[0][0].v0 = Select_panel_data[i].V;
        pElem->S[0][0].clut = Clut;
        pElem->S[0][1] = pElem->S[1][0] = pElem->S[0][0];
        setSemiTrans(&pElem->S[0][1], 1);
        pElem->S[1][1] = pElem->S[0][1];
    }
    SetDrawMode(&pPanel->Dr_mode[0], 0, 0, GetTPage(1, 1, 320, 256), 0);
    pPanel->Dr_mode[1] = pPanel->Dr_mode[0];
}

static VOID Select_panel_move(VOID)
{
    SELECT_PANEL* pPanel;       // the panel work
    SELECT_PANEL_ELEM* pElem;   // panel being drawn
    SPRT* pSprt;                // its primitive for this buffer
    SHORT Kido;                 // grey level while fading
    ULONG i;                    // panel number

    pPanel = &Select_wk->Panel;
    pElem = pPanel->Elem;
    if (pPanel->Mode != 0)
    {
        if (pPanel->Timer != 0)
        {
            pPanel->Timer--;
        }
    }
    i = 1;
    do
    {
        // Panel.Mode picks the opaque (0) or the semi-transparent (1) sprite
        pSprt = &pElem->S[G.Cbuf_id][pPanel->Mode];
        if (pPanel->Mode != 0)
        {
            Kido = pPanel->Timer << 2;
            setRGB0(pSprt, Kido, Kido, Kido);
        }
        addPrim(&G.Ot1[G.Cbuf_id][6], pSprt);
        pElem++;
    } while (i-- != 0);
    addPrim(&G.Ot1[G.Cbuf_id][6], &pPanel->Dr_mode[G.Cbuf_id]);
}

static VOID Select_main(VOID)
{
    InitGeom();
    SetGeomScreen(1000);
    SetGeomOffset(160, 120);
    Select_wk = SELECT_WORK_ADDR;
    Select_wk->Main_no = Select_wk->Decide_no = 0;
    while (1)
    {
        Select_main_proc_tbl[Select_wk->Main_no]();
        Select_name_move();
        Select_shade_move();
        Select_panel_move();
        Select_pl_move();
        Select_pos_disp(&G.Enemy[0]);
        Task_sleep(1);
    }
}

static VOID Select_init(VOID)
{
    Select_wk->Main_no++;
    // SELECTH3.TIM, the texture of the names and panels, goes to texture page 21 (VRAM 320, 256)
    // with its CLUT at row 22 (VRAM y 502): one store sets G.Ctpage and G.Cclut
    Cd_read(SELECTH3_TIM, (ULONG*)TIMFile, 0, "Selecth3.tim");
    *(USHORT*)&G.Ctpage = 0x1615;
    Mapping_tim((ULONG*)TIMFile);
    // SELECTH.TIM stays in the TIM buffer as the background picture
    Bg_image_set(320, 240, 1);
    Cd_read(SELECTH_TIM, (ULONG*)TIMFile, 0, "Selecth.tim");
    Select_pl_set();
    Bg_set_mode(BG_MODE_PICTURE, 0);
    Select_wk->Cursor_no = 0;
    Select_mask_init();
    Select_view_init();
    Select_shade_init();
    Select_name_init();
    Select_panel_init();
    // fade in from black: fade 0, subtractive
    Fade_set(0x200, -0x400, 7, 3);
    Fade_adjust(0, 0x2200, 0x101010, 0);
}

static VOID Select_cursor_move(VOID)
{
    if ((G.Padd1_trg & (PAD_START | PAD_TRIANGLE | PAD_CIRCLE | PAD_X | PAD_SQUARE)) != 0)
    {
        Select_wk->Main_no++;
        Select_wk->Shade.Mode++;
    }
    if (Select_wk->Shade.Kido >= 0x80 && (G.Padd1_trg & (PAD_LEFT | PAD_RIGHT)) != 0)
    {
        Select_wk->Shade.Kido = 0;
        Select_wk->Cursor_no ^= 1;
    }
}

static VOID Select_decide(VOID)
{
    Select_decide_tbl[Select_wk->Decide_no]();
}

static VOID Select_decide_mask_start(VOID)
{
    Select_wk->Decide_no++;
    Select_wk->Mask.Kido = 0;
    // tiles 1 and 2 are the left and right halves; the chosen half's goes behind its model
    Select_wk->Mask.Ot_flg.B[Select_wk->Cursor_no + 1] = 2;
    Select_mask_move();
    Select_wk->Panel.Mode = 1;
    Select_wk->Panel.Timer = 32;
}

static VOID Select_decide_mask_wait(VOID)
{
    Select_mask_move();
    if (Select_wk->Mask.Mode == 0)
    {
        Select_wk->Decide_no++;
        Select_wk->Shade.Mode++;
        Bg_set_mode(BG_MODE_CLEAR, 0);
        G.Enemy[Select_wk->Cursor_no ^ 1].Be_flg = 0;
        Select_wk->Timer = 0;
        Select_wk->Name.Mode = 2;
    }
}

static VOID Select_decide_walk_set(VOID)
{
    if (Select_wk->Timer-- == 0)
    {
        Select_wk->Decide_no++;
        G.Enemy[Select_wk->Cursor_no ^ 1].Be_flg = 0;
        Select_wk->Timer = 40;
        // the model starts at x -1568 or 1568; the middle of the screen is x 0
        Select_wk->Walk_spd = G.Enemy[Select_wk->Cursor_no].Pos_x / 40;
        Select_wk->Cam_spd = 20;
    }
}

static VOID Select_decide_walk(VOID)
{
    UCHAR unused[40];       // not used

    G.Enemy[Select_wk->Cursor_no].Pos_x -= Select_wk->Walk_spd;
    G.Enemy[Select_wk->Cursor_no].Cdir_y += 8;      // 4096 = one turn
    Select_wk->Room.Cut[0].View_p[2] += Select_wk->Cam_spd;
    Select_wk->Cam_spd += 10;
    Set_view(&Select_wk->Room.Cut[0]);
    if (Select_wk->Timer-- == 0)
    {
        Select_wk->Timer = 60;
        Select_wk->Decide_no++;
    }
}

static VOID Select_decide_fade_out(VOID)
{
    if (Select_wk->Timer-- == 0)
    {
        // fade out to black
        Fade_set(0x200, 0x400, 7, 3);
        Fade_adjust(0, 0x200, 0x101010, 0);
        Select_wk->Decide_no++;
    }
}

static VOID Select_exit(VOID)
{
    if (Fade_status(0) != 0)
    {
        G.Enemy[1].Be_flg = 0;
        G.Enemy[0].Be_flg = 0;
        G.Player.Id = Select_wk->Cursor_no << 2;
        if (G.Player.Id != 0)
        {
            G.Status_flg |= STAT_PLAYER;
        }
        else
        {
            G.Status_flg &= ~STAT_PLAYER;
        }
        Bg_image_set(320, 240, 0);
        Task_chain(Game_loop);
    }
}

static VOID Select_pl_set(VOID)
{
    ENEMY_WORK* pEm;        // work of the player model
    UCHAR Clut;             // G.Cclut before the models are mapped
    UCHAR Tpage;            // G.Ctpage before the models are mapped
    UCHAR* pTop;            // load address of the player file
    UCHAR* pPacket;         // packet area of the model
    LONG* pDir;             // offset table of the file
    ULONG Tmd;              // address of the model data
    ULONG i;                // work number

    Clut = G.Cclut;
    Tpage = G.Ctpage;
    for (i = 0; i < 2; i++)
    {
        pEm = &G.Enemy[i];
        // with the camera 20000 back and a projection distance of 1000, x -1568 and 1568 come
        // out about 78 dots left and right of the screen's centre
        if (i != 0)
        {
            pTop = pPL01;
            pPacket = PL01_WORK;
            pEm->Pos_x = 1568;
            pEm->Pos_y = 2036;
            pEm->Pos_z = 0;
            pEm->Clut = 19;
            pEm->Tpage = 5;
        }
        else
        {
            pTop = (UCHAR*)pPL00;
            pPacket = (UCHAR*)PL00_WORK;
            pEm->Pos_x = -1568;
            pEm->Pos_y = 2036;
            pEm->Pos_z = 0;
            pEm->Clut = 16;
            pEm->Tpage = 23;
        }
        pEm->Cdir_y = 1028;
        pEm->Poly_rgb = 0x808080;
        *(ULONG*)&pEm->Routine_0 = 0;       // all four routine bytes
        // the file's first word is the offset of its offset table: [0] and [1] motion data,
        // [2] the model (TMD), [3] the texture (TIM)
        Cd_read(Select_pl_cd[i], (ULONG*)pTop, 0, "PLAYER PLD");
        pDir = (LONG*)(*(LONG*)pTop + (ULONG)pTop);
        pEm->pSeq_t_ptr = (ULONG*)(pDir[0] + (ULONG)pTop);
        pEm->pKan_t_ptr = (KAN_HEAD*)(pDir[1] + (ULONG)pTop);
        pEm->pTmd = (ULONG*)(pDir[2] + (ULONG)pTop);
        G.Cclut = pEm->Clut;
        G.Ctpage = pEm->Tpage;
        Mapping_tmd(2, pEm->pTmd, pEm->Tpage, pEm->Clut);
        Tmd = (ULONG)pEm->pTmd;
        pEm->Move_no = 2;       // a motion of the weapon file (Select_pl_move)
        pEm->Move_cnt = 0;
        // the TMD's first two object entries, after its 12-byte header and 28 bytes apart:
        // triangles, then quadrangles
        pEm->pTmd = (ULONG*)(Tmd + 0xC);
        pEm->pTmd2 = (ULONG*)(Tmd + 0x28);
        Mapping_tim((ULONG*)(pDir[3] + (ULONG)pTop));
        // the TIM is in VRAM now, so the part work is built over it
        PartsWork_set(pEm, pDir[3] + (ULONG)pTop);
        PartsWork_link(pEm, (ULONG*)pPacket);
        if (i != 0)
        {
            PARTS_W* pHair;     // the hair parts

            // the right model: hide parts 15 and 16, and set up the hair chain, parts 17-20,
            // which Op_PartsSort05 swings: positions, yaw and swing speeds, and flag 0x40 so
            // that their world matrices are not computed from the parent with the other parts
            pEm->pSin_parts_ptr[15].Be_flg = 0;
            pEm->pSin_parts_ptr[16].Be_flg = 0;
            pHair = pEm->pSin_parts_ptr;
            pHair[17].M.t[0] = -115;
            pHair[17].M.t[1] = -346;
            pHair[17].M.t[2] = 0;
            pHair[17].Free.Neck.N_rot_y = 0;
            pHair[17].Free.Neck.N_rot_z = 0;
            pHair[17].Cdir.vy = 0;
            pHair[17].Be_flg |= 0x40;
            pHair[18].M.t[0] = -45;
            pHair[18].M.t[1] = -32;
            pHair[18].M.t[2] = 0;
            pHair[18].Free.Neck.N_rot_y = 0;
            pHair[18].Free.Neck.N_rot_z = 0;
            pHair[18].Cdir.vy = 0;
            pHair[18].Be_flg |= 0x40;
            pHair[19].M.t[0] = -101;
            pHair[19].M.t[1] = 97;
            pHair[19].M.t[2] = 0;
            pHair[19].Free.Neck.N_rot_y = 0;
            pHair[19].Free.Neck.N_rot_z = 0;
            pHair[19].Cdir.vy = 0;
            pHair[19].Be_flg |= 0x40;
            pHair[20].M.t[0] = -1;
            pHair[20].M.t[1] = 106;
            pHair[20].M.t[2] = 0;
            pHair[20].Free.Neck.N_rot_y = 0;
            pHair[20].Free.Neck.N_rot_z = 0;
            pHair[20].Cdir.vy = 0;
            pHair[20].Be_flg |= 0x40;
        }
        else
        {
            PARTS_W* pParts;    // the body parts

            // the left model: hang part 15 on part 2, and hide part 16
            pParts = pEm->pSin_parts_ptr;
            pParts[15].pSuper = &pEm->pSin_parts_ptr[2].Workm;
            pParts[15].pOya_parts = &pEm->pSin_parts_ptr[2];
            pParts[15].M.t[0] = -9;
            pParts[15].M.t[1] = 102;
            pParts[15].M.t[2] = -148;
            pParts[15].Cdir.vx = 0;
            pParts[15].Cdir.vy = 0;
            pParts[15].Cdir.vz = 0;
            RotMatrix(&pParts[15].Cdir, &pParts[15].M);
            pEm->pSin_parts_ptr[16].Be_flg = 0;
        }
        pEm->Type = 1;
        pEm->Be_flg = 1;
    }
    G.Cclut = Clut;
    G.Ctpage = Tpage;
    G.Random = 451;
    Select_weapon_set();
}

static VOID Select_view_init(VOID)
{
    ROOM_WORK* pRoom;           // the stand-in room
    RCUT* pCut;                 // its camera
    LIGHT_CUT_DATA* pLight;     // its lights
    VCUT* pVcut;                // its camera region

    pRoom = &Select_wk->Room;
    pCut = &Select_wk->Room.Cut[0];
    pLight = &Select_wk->Light;
    pCut->View_p[2] = -20000;
    pLight->Mag = 1;
    // Mode not 0: Pos is the way each light shines
    pLight->Mode[0] = pLight->Mode[1] = pLight->Mode[2] = 1;
    pLight->Ambient[0] = 76;
    pLight->Ambient[1] = 76;
    pLight->Ambient[2] = 86;
    pLight->Pos[0][0] = -4600;
    pLight->Pos[0][1] = -4000;
    pLight->Pos[0][2] = -23200;
    pLight->Pos[1][0] = -99;
    pLight->Pos[1][1] = -2000;
    pLight->Pos[1][2] = -29200;
    pCut->View_p[0] = pCut->View_p[1] = 0;
    pCut->View_r[0] = 0;
    pCut->View_r[1] = 0;
    pCut->View_r[2] = 0;
    pLight->Col[0][0] = pLight->Col[0][1] = pLight->Col[0][2] = pLight->Col[1][0] = pLight->Col[1][1] =
        pLight->Col[1][2] = pLight->Col[2][0] = pLight->Col[2][1] = pLight->Col[2][2] = 128;
    pLight->Pos[2][0] = pLight->Pos[2][1] = pLight->Pos[2][2] = 2000;
    pLight->L[0] = 20000;
    pLight->L[1] = 10000;
    pLight->L[2] = 20000;
    // one camera region for cut 0, a square 25000 each way in x and z: both models stand inside,
    // so Joint_trans2 draws them
    pVcut = &Select_wk->Vcut;
    pVcut->unk00 = 128;
    pVcut->nFloor = pVcut->Fcut = pVcut->Tcut = 0;
    pVcut->Xz[0][0] = pVcut->Xz[0][1] = pVcut->Xz[1][0] = pVcut->Xz[3][1] = -25000;
    pVcut->Xz[1][1] = pVcut->Xz[2][0] = pVcut->Xz[2][1] = pVcut->Xz[3][0] = 25000;
    G.pRoom = pRoom;
    G.pRoom->pRcut = pCut;
    G.pRoom->pLight = pLight;
    G.pRoom->pVcut = pVcut;
    G.SaveData.Cut_no = 0;
    G.Next_cut_no = 0;
    G.Cccut = Ccut_serach(0);
    Set_view(pCut);
}

static VOID Select_pl_move(VOID)
{
    ULONG i;        // work number

    for (i = 0; i < 2; i++)
    {
        if (G.Enemy[i].Be_flg != 0)
        {
            G.pEm = &G.Enemy[i];
            // plays motion Move_no of the model's weapon file, forward
            Joint_move(G.pEm->pSub0_kan_t_ptr, G.pEm->pSub0_seq_t_ptr, 0, 0x200);
            // only the right model has the hair chain
            if (i != 0)
            {
                Op_PartsSort05(G.pEm);
            }
            Joint_trans2(G.pEm);
        }
    }
}

static VOID Select_weapon_set(VOID)
{
    ENEMY_WORK* pEm;        // work of the player model
    PARTS_W* pParts;        // weapon hand part of the first model
    MD_WORK* pHand;         // its model
    UCHAR* pTop;            // load address of the weapon file
    LONG* pDir;             // offset table of the file
    ULONG Tmd;              // address of the file's model
    TIM_IMAGE Tim;          // TIM header of the file's picture
    TIM_IMAGE* pTim;        // ReadTIM's result
    ULONG i;                // work number

    pEm = G.Enemy;
    // set once: both passes work on the first model's part 11
    pParts = &G.Enemy[0].pSin_parts_ptr[11];
    pHand = &pParts->Model;
    for (i = 0; i < 2; i++, pEm++)
    {
        pTop = PL_WEP_LOAD_TOP;
        if (i != 0)
        {
            pTop = SELECT_WEP1_LOAD_ADDR;
        }
        // laid out as the player file is: offset table of motion data, model and picture
        Cd_read(Select_weapon_cd[i], (ULONG*)pTop, 0);
        pDir = (LONG*)(*(LONG*)pTop + (ULONG)pTop);
        pEm->pSub0_seq_t_ptr = (ULONG*)(pDir[0] + (ULONG)pTop);
        pEm->pSub0_kan_t_ptr = (KAN_HEAD*)(pDir[1] + (ULONG)pTop);
        OpenTIM((ULONG*)(pDir[3] + (ULONG)pTop));
        pTim = ReadTIM(&Tim);
        // a 28 x 32 halfword rectangle of VRAM. For a texture page of 16-31, x is 100 halfwords
        // into the page and y 224 lines into it; the first model's page is 23. For the second
        // model's page, 5, the same sum gives a negative x
        pTim->prect->x = pEm->Tpage * 0x40 - 0x39C;
        pTim->prect->y = 0x1E0;
        pTim->prect->w = 0x1C;
        pTim->prect->h = 0x20;
        LoadImage(pTim->prect, pTim->paddr);
        DrawSync(0);
        // 16 CLUT entries from x 224. The row comes from G.Player.Clut, not from pEm->Clut
        pTim->crect->x = 0xE0;
        pTim->crect->y = G.Player.Clut + 0x1E1;
        pTim->crect->w = 0x10;
        LoadImage(pTim->crect, pTim->caddr);
        DrawSync(0);
        Mapping_tmd(2, (ULONG*)(pDir[2] + (ULONG)pTop), pEm->Tpage, pEm->Clut);
        Tmd = pDir[2] + (ULONG)pTop;
        pParts->Model.pTmd = (TMD_HEAD*)(Tmd + 0xC);
        pParts->Model.pTmd2 = (TMD_HEAD*)(Tmd + 0x28);
        PresetObjectGT4_neo(pHand, PresetObjectGT3_neo(pHand, PL_WEP_PACKET_TOP));
    }
}

static VOID Select_pos_disp(ENEMY_WORK* pEm)
{
    if (0)      // switched off
    {
        Print8(0x640000, 1, "POS X = %d", pEm->Pos_x);
        Print8(0x6C0000, 1, "POS Y = %d", pEm->Pos_y);
        Print8(0x740000, 1, "CAM Z = %d", Select_cam_z);
    }
}

static VOID Select_angle_disp(ENEMY_WORK* pEm)
{
    if ((G.Padd1 & PAD_UP) != 0)
    {
        pEm->Cdir_x -= 16;
    }
    if ((G.Padd1 & PAD_DOWN) != 0)
    {
        pEm->Cdir_x += 16;
    }
    if ((G.Padd1 & PAD_LEFT) != 0)
    {
        pEm->Cdir_y -= 16;
    }
    if ((G.Padd1 & PAD_RIGHT) != 0)
    {
        pEm->Cdir_y += 16;
    }
    Print8(0x640000, 1, "ANGLE X = %d", pEm->Cdir_x);
    Print8(0x6C0000, 1, "ANGLE Y = %d", pEm->Cdir_y);
    Print8(0x740000, 1, "ANGLE Z = %d\0\0\x10", pEm->Cdir_z);    // the bytes after the first \0 are not printed
}
