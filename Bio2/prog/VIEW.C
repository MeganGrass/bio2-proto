/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\VIEW.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include <LIBGS.H>
#include "MAIN.H"
#include "MD_SUB.H"
#include "SUB.H"
#include "ROOM.H"
#include "VIEW.H"

// globals without an initialiser
MATRIX GsWSMATRIX;          // world-to-screen matrix, set by Set_view

// light direction matrix of the lit models, one light per row; set by Set_Light_data
MATRIX Shitai_light_mat =
{
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
    { 0, 0, 0 }
};

// light colour matrix, one light per column; set by Set_Light_data
MATRIX Shitai_color_mat =
{
    { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, 0 } },
    { 0, 0, 0 }
};

VOID Set_view(RCUT* pCut)
{
    MATRIX Mat;                     // rotation being built
    LONG Sx;                        // sine of the angle
    SHORT Cx;                       // cosine of the angle
    SHORT Ns;                       // minus the sine
    LONG F1;                        // distance from the camera to the look-at point
    LONG F2;                        // that distance in the x/z plane
    LONG d;                         // a component difference; also the x/z distance, tested against 0
    VECTOR V;                       // camera position, negated

    // the rotation turns the direction from View_p to View_r onto +z, the depth axis: a turn
    // about y (yaw) first, then one about x (pitch). Sines and cosines come from ratios of
    // lengths, 4096 = 1.0, so no angle is computed. As the matrices are multiplied on the
    // right, the one applied to a point first is multiplied in last
    GsWSMATRIX = GsIDMATRIX;

    F1 = SquareRoot0((pCut->View_r[0] - pCut->View_p[0]) * (pCut->View_r[0] - pCut->View_p[0]) +
                     (pCut->View_r[1] - pCut->View_p[1]) * (pCut->View_r[1] - pCut->View_p[1]) +
                     (pCut->View_r[2] - pCut->View_p[2]) * (pCut->View_r[2] - pCut->View_p[2]));
    d = pCut->View_p[1] - pCut->View_r[1];
    Sx = (d << 12) / F1;
    Ns = -Sx;
    d = SquareRoot0((pCut->View_r[0] - pCut->View_p[0]) * (pCut->View_r[0] - pCut->View_p[0]) +
                     (pCut->View_r[2] - pCut->View_p[2]) * (pCut->View_r[2] - pCut->View_p[2]));
    Cx = (d << 12) / F1;
    F2 = d;

    // pitch: sine = height difference / F1, cosine = x/z distance / F1
    Mat = GsIDMATRIX;
    Mat.m[1][1] = Cx;
    Mat.m[2][2] = Cx;
    Mat.m[1][2] = Sx;
    Mat.m[2][1] = Ns;
    MulMatrix(&GsWSMATRIX, &Mat);

    // yaw, from the x and z differences over F2; none when the view is straight up or down
    if (d != 0)
    {
        d = pCut->View_r[0] - pCut->View_p[0];
        Sx = (d << 12) / F2;
        d = pCut->View_r[2] - pCut->View_p[2];
        Cx = (d << 12) / F2;
        Ns = -Sx;
        Mat = GsIDMATRIX;
        Mat.m[0][0] = Cx;
        Mat.m[2][2] = Cx;
        Mat.m[0][2] = Ns;
        Mat.m[2][0] = Sx;
        MulMatrix(&GsWSMATRIX, &Mat);
    }

    // translation: the rotated negation of the camera position, which puts the camera at 0
    V.vx = -pCut->View_p[0];
    V.vy = -pCut->View_p[1];
    V.vz = -pCut->View_p[2];
    ApplyMatrixLV(&GsWSMATRIX, &V, (VECTOR*)&GsWSMATRIX.t);
}

VOID Set_light(VECTOR* pV)
{
    LONG i;                         // light number
    LONG Dis;                       // falloff distance left at the object
    VECTOR Vec;                     // direction from the light
    UCHAR Col[4];                   // light colour at the object
    LIGHT_CUT_DATA* pLight;         // the room's light records

    for (i = 0; i < 3; i++)
    {
        pLight = G.pRoom->pLight;
        if (pLight[G.SaveData.Cut_no].Mode[i] == 0)
        {
            // a light at a point, shining from there to the object. Its colour falls linearly
            // with the x/z distance, from full at 0 to black at L; distances in units of 16
            // (an L of 1-15 would divide by 0)
            Vec.vx = (pV->vx - pLight[G.SaveData.Cut_no].Pos[i][0]) >> 4;
            Vec.vy = (pV->vy - G.pRoom->pLight[G.SaveData.Cut_no].Pos[i][1]) >> 4;
            Vec.vz = (pV->vz - G.pRoom->pLight[G.SaveData.Cut_no].Pos[i][2]) >> 4;
            Dis = (G.pRoom->pLight[G.SaveData.Cut_no].L[i] >> 4) - SquareRoot0(Vec.vx * Vec.vx + Vec.vz * Vec.vz);
            if (Dis < 0)
            {
                Dis = 0;
            }
            if (G.pRoom->pLight[G.SaveData.Cut_no].L[i] != 0)
            {
                Col[0] = G.pRoom->pLight[G.SaveData.Cut_no].Col[i][0] * Dis / (G.pRoom->pLight[G.SaveData.Cut_no].L[i] >> 4);
                Col[1] = G.pRoom->pLight[G.SaveData.Cut_no].Col[i][1] * Dis / (G.pRoom->pLight[G.SaveData.Cut_no].L[i] >> 4);
                Col[2] = G.pRoom->pLight[G.SaveData.Cut_no].Col[i][2] * Dis / (G.pRoom->pLight[G.SaveData.Cut_no].L[i] >> 4);
            }
            else
            {
                *(ULONG*)Col = 0;
            }
            Set_Light_data(i, &Vec, Col);
        }
        else
        {
            // a light with one direction everywhere: Pos is that direction; full colour
            Vec.vx = pLight[G.SaveData.Cut_no].Pos[i][0];
            Vec.vy = G.pRoom->pLight[G.SaveData.Cut_no].Pos[i][1];
            Vec.vz = G.pRoom->pLight[G.SaveData.Cut_no].Pos[i][2];
            Set_Light_data(i, &Vec, G.pRoom->pLight[G.SaveData.Cut_no].Col[i]);
        }
    }
    SetBackColor(G.pRoom->pLight[G.SaveData.Cut_no].Ambient[0], G.pRoom->pLight[G.SaveData.Cut_no].Ambient[1],
                 G.pRoom->pLight[G.SaveData.Cut_no].Ambient[2]);
}

VOID Set_Light_data(ULONG No, VECTOR* pLig, UCHAR* pRgb)
{
    VECTOR normVec;                 // the light direction, normalised

    VectorNormal(pLig, &normVec);
    // negated, the row points from the object toward the light. Colour 0-255 times 16, near
    // the GTE's 4096 = 1.0
    Shitai_light_mat.m[No][0] = normVec.vx * -G.pRoom->pLight[G.SaveData.Cut_no].Mag;
    Shitai_light_mat.m[No][1] = normVec.vy * -G.pRoom->pLight[G.SaveData.Cut_no].Mag;
    Shitai_light_mat.m[No][2] = normVec.vz * -G.pRoom->pLight[G.SaveData.Cut_no].Mag;
    Shitai_color_mat.m[0][No] = pRgb[0] << 4;
    Shitai_color_mat.m[1][No] = pRgb[1] << 4;
    Shitai_color_mat.m[2][No] = pRgb[2] << 4;
}
