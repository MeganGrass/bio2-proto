/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\DEBUG.C
 */

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "DEBUG.H"
#include "GAME.H"
#include "MAIN.H"
#include "MOJIDISP.H"
#include "PAD.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

// globals without an initialiser
DMENU_WORK DbgMenu_wk;      // debug menu work
UCHAR Debug_unk_p9[4];      // unknown; no code names it
UCHAR Debug_unk_ap[4];      // unknown; no code names it

ULONG Unknown_debug_00 = 0x01E20000;    // unused

// the rooms, indexed by stage (0-5) and room number: the debug menu's jump list, and the player's
// position when the menu jumps to a room or a new game starts. The columns are Be_flg, X, Z, nFloor
// and Name; the names are romanised Japanese and English
ROOM_POS Room_pos[6][49] =
{
    // stage 1
    {
        { 0, -16221, -22346, 0, "              " }, // 0x00 //
        { 0, -16221, -22346, 0, "              " }, // 0x01 //
        { 1, -26000,  -8700, 0, "OFFICE B      " }, // 0x02 //
        { 1,  -8200, -22500, 0, "LOBBY         " }, // 0x03 //
        { 1, -22000,  -3200, 0, "LOBBY ROUKA   " }, // 0x04 //
        { 0, -16221, -22346, 0, "              " }, // 0x05 //
        { 1, -26378, -25630, 0, "KAIDAN 1      " }, // 0x06 //
        { 1,    850,   3600, 0, "OFFICE A      " }, // 0x07 //
        { 0, -16221, -22346, 0, "              " }, // 0x08 //
        { 1, -10200,   1400, 5, "SOTO B        " }, // 0x09 //
        { 1, -16221, -22346, 0, "KAIDAN 2     -" }, // 0x0A //
        { 1,  17164,  -7892, 5, "SOTO A        " }, // 0x0B //
        { 0, -16221, -22346, 0, "              " }, // 0x0C //
        { 0, -16221, -22346, 0, "              " }, // 0x0D //
        { 0, -16221, -22346, 0, "              " }, // 0x0E //
        { 0, -16221, -22346, 0, "              " }, // 0x0F //
        { 1, -18000, -25000, 0, "SIRYOUSITU MAE" }, // 0x10 //
        { 0, -16221, -22346, 0, "              " }, // 0x11 //
        { 0, -16221, -22346, 0, "              " }, // 0x12 //
        { 0, -16221, -22346, 0, "              " }, // 0x13 //
        { 0, -16221, -22346, 0, "              " }, // 0x14 //
        { 1, -17370, -11900, 0, "SHOCHO ROOM   " }, // 0x15 //
        { 1, -26000, -19220, 0, "HELI PORT MAE " }, // 0x16 //
        { 1,   3940,  14167, 4, "OKUJYOU       " }, // 0x17 //
        { 1, -21889, -25508, 0, "B1 ROUKA      " }, // 0x18 //
        { 1,   3050, -11650, 0, "SHOOTING RANGE" }, // 0x19 //
        { 1, -22487, -16764, 0, "BUKI  SOUKO   " }, // 0x1A //
        { 1, -26130, -18455, 0, "CHIKA CYUU B  " }, // 0x1B //
        { 1, -22604,  14455, 0, "CHIKA CYUU A  " }, // 0x1C //
        { 0, -16221, -22346, 0, "              " }, // 0x1D //
        { 1,  10000,  10000, 0, "B2 ROUKA      " }, // 0x1E //
        { 1, -24901,  -8038, 0, "BOIRA SHITSU  " }, // 0x1F //
        { 1, -19894, -25139, 0, "SHITAI OKIBA  " }, // 0x20 //
        { 1, -26420,  -2400, 0, "RYUUCHI SYO   " }, // 0x21 //
        { 1, -22176,  -6664, 0, "DOKUBOU 1     " }, // 0x22 //
        { 1, -16596,  -9870, 0, "DOKUBOU 2     " }, // 0x23 //
        { 1, -22202, -14073, 0, "DOKUBOU 3     " }, // 0x24 //
        { 1, -17012, -17784, 0, "DOKUBOU 4     " }, // 0x25 //
        { 1, -16796, -25105, 0, "DOKUBOU 5     " }, // 0x26 //
        { 1, -21889, -25508, 0, "L B1 ROUKA    " }, // 0x27 //
        { 0,      0,      0, 0, "" },               // 0x28 //
        { 0,      0,      0, 0, "" },               // 0x29 //
        { 0,      0,      0, 0, "" },               // 0x2A //
        { 0,      0,      0, 0, "" },               // 0x2B //
        { 0,      0,      0, 0, "" },               // 0x2C //
        { 0,      0,      0, 0, "" },               // 0x2D //
        { 0,      0,      0, 0, "" },               // 0x2E //
        { 0,      0,      0, 0, "" },               // 0x2F //
        { 0,      0,      0, 0, "" }                // 0x30 //
    },    // 0 //
    // stage 2
    {
        { 1,  -2500, -25000, 1, "L TSUURO      " }, // 0x00 //
        { 0,  -1600, -25000, 1, "ZONBIE TSUURO " }, // 0x01 //
        { 0, -16221, -22346, 0, "              " }, // 0x02 //
        { 0,  27000, -25000, 1, "L TSUURO 2    " }, // 0x03 //
        { 0, -16221, -22346, 0, "              " }, // 0x04 //
        { 0, -16221, -22346, 0, "              " }, // 0x05 //
        { 0, -16221, -22346, 0, "              " }, // 0x06 //
        { 0,  -2500, -25500, 1, "KUMO TSUURO   " }, // 0x07 //
        { 0, -25432, -16344, 3, "WANI BOSS ENT " }, // 0x08 //
        { 0,  -5527, -24012, 0, "WANI BOSS BEYA" }, // 0x09 //
        { 0,  -5527, -24012, 0, "WANI BOSS BEYA" }, // 0x0A //
        { 0,  -2500, -25000, 1, "L TSUURO      " }, // 0x0B //
        { 0,      0,      0, 0, "" },               // 0x0C //
        { 0,      0,      0, 0, "" },               // 0x0D //
        { 0,      0,      0, 0, "" },               // 0x0E //
        { 0,      0,      0, 0, "" },               // 0x0F //
        { 0,      0,      0, 0, "" },               // 0x10 //
        { 0,      0,      0, 0, "" },               // 0x11 //
        { 0,      0,      0, 0, "" },               // 0x12 //
        { 0,      0,      0, 0, "" },               // 0x13 //
        { 0,      0,      0, 0, "" },               // 0x14 //
        { 0,      0,      0, 0, "" },               // 0x15 //
        { 0,      0,      0, 0, "" },               // 0x16 //
        { 0,      0,      0, 0, "" },               // 0x17 //
        { 0,      0,      0, 0, "" },               // 0x18 //
        { 0,      0,      0, 0, "" },               // 0x19 //
        { 0,      0,      0, 0, "" },               // 0x1A //
        { 0,      0,      0, 0, "" },               // 0x1B //
        { 0,      0,      0, 0, "" },               // 0x1C //
        { 0,      0,      0, 0, "" },               // 0x1D //
        { 0,      0,      0, 0, "" },               // 0x1E //
        { 0,      0,      0, 0, "" },               // 0x1F //
        { 0,      0,      0, 0, "" },               // 0x20 //
        { 0,      0,      0, 0, "" },               // 0x21 //
        { 0,      0,      0, 0, "" },               // 0x22 //
        { 0,      0,      0, 0, "" },               // 0x23 //
        { 0,      0,      0, 0, "" },               // 0x24 //
        { 0,      0,      0, 0, "" },               // 0x25 //
        { 0,      0,      0, 0, "" },               // 0x26 //
        { 0,      0,      0, 0, "" },               // 0x27 //
        { 0,      0,      0, 0, "" },               // 0x28 //
        { 0,      0,      0, 0, "" },               // 0x29 //
        { 0,      0,      0, 0, "" },               // 0x2A //
        { 0,      0,      0, 0, "" },               // 0x2B //
        { 0,      0,      0, 0, "" },               // 0x2C //
        { 0,      0,      0, 0, "" },               // 0x2D //
        { 0,      0,      0, 0, "" },               // 0x2E //
        { 0,      0,      0, 0, "" },               // 0x2F //
        { 0,      0,      0, 0, "" }                // 0x30 //
    },    // 1 //
    // stage 3
    {
        { 1, -25968, -13901, 0, "SHIKICHI  A   " }, // 0x00 //
        { 1,  -9100,  11000, 0, "SHIKICHI  B   " }, // 0x01 //
        { 0, -22000, -16200, 0, "SHIKICHI  C   " }, // 0x02 //
        { 1, -25631, -16771, 0, "WATARI ROUKA  " }, // 0x03 //
        { 1, -24679,  -2216, 0, "KOUJYOU LINE A" }, // 0x04 //
        { 0,      0,      0, 0, "              " }, // 0x05 //
        { 1, -24000, -20000, 0, "SHIKICHI  D   " }, // 0x06 //
        { 1, -12500, -17000, 0, "SOUKO         " }, // 0x07 //
        { 1, -25000, -25000, 0, "SOUKO ELEVATOR" }, // 0x08 //
        { 1, -25220,  -1512, 0, "ROUKA         " }, // 0x09 //
        { 0,      0,      0, 0, "              " }, // 0x0A //
        { 0,      0,      0, 0, "              " }, // 0x0B //
        { 0,      0,      0, 0, "              " }, // 0x0C //
        { 0,      0,      0, 0, "              " }, // 0x0D //
        { 1, -19731, -23063, 0, "FORKURIFUTO   " }, // 0x0E //
        { 0,      0,      0, 0, "" },               // 0x0F //
        { 0,      0,      0, 0, "" },               // 0x10 //
        { 0,      0,      0, 0, "" },               // 0x11 //
        { 0,      0,      0, 0, "" },               // 0x12 //
        { 0,      0,      0, 0, "" },               // 0x13 //
        { 0,      0,      0, 0, "" },               // 0x14 //
        { 0,      0,      0, 0, "" },               // 0x15 //
        { 0,      0,      0, 0, "" },               // 0x16 //
        { 0,      0,      0, 0, "" },               // 0x17 //
        { 0,      0,      0, 0, "" },               // 0x18 //
        { 0,      0,      0, 0, "" },               // 0x19 //
        { 0,      0,      0, 0, "" },               // 0x1A //
        { 0,      0,      0, 0, "" },               // 0x1B //
        { 0,      0,      0, 0, "" },               // 0x1C //
        { 0,      0,      0, 0, "" },               // 0x1D //
        { 0,      0,      0, 0, "" },               // 0x1E //
        { 0,      0,      0, 0, "" },               // 0x1F //
        { 0,      0,      0, 0, "" },               // 0x20 //
        { 0,      0,      0, 0, "" },               // 0x21 //
        { 0,      0,      0, 0, "" },               // 0x22 //
        { 0,      0,      0, 0, "" },               // 0x23 //
        { 0,      0,      0, 0, "" },               // 0x24 //
        { 0,      0,      0, 0, "" },               // 0x25 //
        { 0,      0,      0, 0, "" },               // 0x26 //
        { 0,      0,      0, 0, "" },               // 0x27 //
        { 0,      0,      0, 0, "" },               // 0x28 //
        { 0,      0,      0, 0, "" },               // 0x29 //
        { 0,      0,      0, 0, "" },               // 0x2A //
        { 0,      0,      0, 0, "" },               // 0x2B //
        { 0,      0,      0, 0, "" },               // 0x2C //
        { 0,      0,      0, 0, "" },               // 0x2D //
        { 0,      0,      0, 0, "" },               // 0x2E //
        { 0,      0,      0, 0, "" },               // 0x2F //
        { 0,      0,      0, 0, "" }                // 0x30 //
    },    // 2 //
    // stage 4
    {
        { 1, -13000,  -3000, 0, "LABO ENTRANCE " }, // 0x00 //
        { 1, -21000, -24000, 0, "GUARDHOUSE    " }, // 0x01 //
        { 0,      0,      0, 0, "              " }, // 0x02 //
        { 1, -22866, -19960, 0, "MEINSYAFUTO   " }, // 0x03 //
        { 1, -26287,  17096, 0, "MIGITSUURO    " }, // 0x04 //
        { 0,      0,      0, 0, "              " }, // 0x05 //
        { 0,      0,      0, 0, "              " }, // 0x06 //
        { 0,      0,      0, 0, "              " }, // 0x07 //
        { 0, -26287,  17096, 0, "              " }, // 0x08 //
        { 1, -21000, -24600, 0, "JIKKENSHITSU  " }, // 0x09 //
        { 1, -24700, -14400, 0, "KENSASHITSU   " }, // 0x0A //
        { 0, -21000, -24600, 0, "BAIYOUSHITSU  " }, // 0x0B //
        { 0,      0,      0, 0, "" },               // 0x0C //
        { 0,      0,      0, 0, "" },               // 0x0D //
        { 0,      0,      0, 0, "" },               // 0x0E //
        { 0,      0,      0, 0, "" },               // 0x0F //
        { 0,      0,      0, 0, "" },               // 0x10 //
        { 0,      0,      0, 0, "" },               // 0x11 //
        { 0,      0,      0, 0, "" },               // 0x12 //
        { 0,      0,      0, 0, "" },               // 0x13 //
        { 0,      0,      0, 0, "" },               // 0x14 //
        { 0,      0,      0, 0, "" },               // 0x15 //
        { 0,      0,      0, 0, "" },               // 0x16 //
        { 0,      0,      0, 0, "" },               // 0x17 //
        { 0,      0,      0, 0, "" },               // 0x18 //
        { 0,      0,      0, 0, "" },               // 0x19 //
        { 0,      0,      0, 0, "" },               // 0x1A //
        { 0,      0,      0, 0, "" },               // 0x1B //
        { 0,      0,      0, 0, "" },               // 0x1C //
        { 0,      0,      0, 0, "" },               // 0x1D //
        { 0,      0,      0, 0, "" },               // 0x1E //
        { 0,      0,      0, 0, "" },               // 0x1F //
        { 0,      0,      0, 0, "" },               // 0x20 //
        { 0,      0,      0, 0, "" },               // 0x21 //
        { 0,      0,      0, 0, "" },               // 0x22 //
        { 0,      0,      0, 0, "" },               // 0x23 //
        { 0,      0,      0, 0, "" },               // 0x24 //
        { 0,      0,      0, 0, "" },               // 0x25 //
        { 0,      0,      0, 0, "" },               // 0x26 //
        { 0,      0,      0, 0, "" },               // 0x27 //
        { 0,      0,      0, 0, "" },               // 0x28 //
        { 0,      0,      0, 0, "" },               // 0x29 //
        { 0,      0,      0, 0, "" },               // 0x2A //
        { 0,      0,      0, 0, "" },               // 0x2B //
        { 0,      0,      0, 0, "" },               // 0x2C //
        { 0,      0,      0, 0, "" },               // 0x2D //
        { 0,      0,      0, 0, "" },               // 0x2E //
        { 0,      0,      0, 0, "" },               // 0x2F //
        { 0,      0,      0, 0, "" }                // 0x30 //
    },    // 3 //
    // stage 5
    {
        { 0, -16221, -22346, 0, "              " }, // 0x00 //
        { 1, -23732, -18041, 0, "GUARDHOUSE    " }, // 0x01 //
        { 0, -25000, -14900, 0, "              " }, // 0x02 //
        { 1, -25000, -13000, 0, "KANSEISHITSU  " }, // 0x03 //
        { 1,   1500, -15000, 0, "CORRIDOR 2-A  " }, // 0x04 //
        { 1, -26403, -17750, 0, "DENSANSHITSU  " }, // 0x05 //
        { 1, -25500, -11100, 0, "P4 LABORATORY " }, // 0x06 //
        { 0, -16221, -22346, 0, "              " }, // 0x07 //
        { 0, -16221, -22346, 0, "              " }, // 0x08 //
        { 0, -16221, -22346, 0, "              " }, // 0x09 //
        { 1, -12406,   4381, 0, "2-C TSUURO    " }, // 0x0A //
        { 0, -16221, -22346, 0, "              " }, // 0x0B //
        { 1,  -6975, -10005, 0, "3-A TSUURO    " }, // 0x0C //
        { 0, -25000, -22346, 3, "TEST          " }, // 0x0D //
        { 0, -16221, -22346, 0, "              " }, // 0x0E //
        { 0, -16221, -22346, 0, "              " }, // 0x0F //
        { 1, -23668, -16619, 0, "3-B TSUURO    " }, // 0x10 //
        { 1, -25000, -13000, 0, "F KANSEISHITSU" }, // 0x11 //
        { 1,   1500, -15000, 0, "F CORRIDOR 2-A" }, // 0x12 //
        { 0, -25000, -13000, 0, "              " }, // 0x13 //
        { 1, -12406,   4381, 0, "F 2-C TSUURO  " }, // 0x14 //
        { 0,      0,      0, 0, "" },               // 0x15 //
        { 0,      0,      0, 0, "" },               // 0x16 //
        { 0,      0,      0, 0, "" },               // 0x17 //
        { 0,      0,      0, 0, "" },               // 0x18 //
        { 0,      0,      0, 0, "" },               // 0x19 //
        { 0,      0,      0, 0, "" },               // 0x1A //
        { 0,      0,      0, 0, "" },               // 0x1B //
        { 0,      0,      0, 0, "" },               // 0x1C //
        { 0,      0,      0, 0, "" },               // 0x1D //
        { 0,      0,      0, 0, "" },               // 0x1E //
        { 0,      0,      0, 0, "" },               // 0x1F //
        { 0,      0,      0, 0, "" },               // 0x20 //
        { 0,      0,      0, 0, "" },               // 0x21 //
        { 0,      0,      0, 0, "" },               // 0x22 //
        { 0,      0,      0, 0, "" },               // 0x23 //
        { 0,      0,      0, 0, "" },               // 0x24 //
        { 0,      0,      0, 0, "" },               // 0x25 //
        { 0,      0,      0, 0, "" },               // 0x26 //
        { 0,      0,      0, 0, "" },               // 0x27 //
        { 0,      0,      0, 0, "" },               // 0x28 //
        { 0,      0,      0, 0, "" },               // 0x29 //
        { 0,      0,      0, 0, "" },               // 0x2A //
        { 0,      0,      0, 0, "" },               // 0x2B //
        { 0,      0,      0, 0, "" },               // 0x2C //
        { 0,      0,      0, 0, "" },               // 0x2D //
        { 0,      0,      0, 0, "" },               // 0x2E //
        { 0,      0,      0, 0, "" },               // 0x2F //
        { 0,      0,      0, 0, "" }                // 0x30 //
    },    // 4 //
    // stage 6
    {
        { 0,      0,      0, 0, "              " }, // 0x00 //
        { 0,      0,      0, 0, "              " }, // 0x01 //
        { 0,      0,      0, 0, "              " }, // 0x02 //
        { 1, -26373, -23641, 0, "UNTENSHITSU   " }, // 0x03 //
        { 1, -17460, -20566, 0, "DOURYOKUSHITSU" }, // 0x04 //
        { 0, -25950, -17000, 0, "DOURYOKUSHITSU" }, // 0x05 //
        { 0, -25950, -17000, 0, "DOURYOKUSHITSU" }, // 0x06 //
        { 0, -25950, -17000, 0, "DOURYOKUSHITSU" }, // 0x07 //
        { 0,      0,      0, 0, "" },               // 0x08 //
        { 0,      0,      0, 0, "" },               // 0x09 //
        { 0,      0,      0, 0, "" },               // 0x0A //
        { 0,      0,      0, 0, "" },               // 0x0B //
        { 0,      0,      0, 0, "" },               // 0x0C //
        { 0,      0,      0, 0, "" },               // 0x0D //
        { 0,      0,      0, 0, "" },               // 0x0E //
        { 0,      0,      0, 0, "" },               // 0x0F //
        { 0,      0,      0, 0, "" },               // 0x10 //
        { 0,      0,      0, 0, "" },               // 0x11 //
        { 0,      0,      0, 0, "" },               // 0x12 //
        { 0,      0,      0, 0, "" },               // 0x13 //
        { 0,      0,      0, 0, "" },               // 0x14 //
        { 0,      0,      0, 0, "" },               // 0x15 //
        { 0,      0,      0, 0, "" },               // 0x16 //
        { 0,      0,      0, 0, "" },               // 0x17 //
        { 0,      0,      0, 0, "" },               // 0x18 //
        { 0,      0,      0, 0, "" },               // 0x19 //
        { 0,      0,      0, 0, "" },               // 0x1A //
        { 0,      0,      0, 0, "" },               // 0x1B //
        { 0,      0,      0, 0, "" },               // 0x1C //
        { 0,      0,      0, 0, "" },               // 0x1D //
        { 0,      0,      0, 0, "" },               // 0x1E //
        { 0,      0,      0, 0, "" },               // 0x1F //
        { 0,      0,      0, 0, "" },               // 0x20 //
        { 0,      0,      0, 0, "" },               // 0x21 //
        { 0,      0,      0, 0, "" },               // 0x22 //
        { 0,      0,      0, 0, "" },               // 0x23 //
        { 0,      0,      0, 0, "" },               // 0x24 //
        { 0,      0,      0, 0, "" },               // 0x25 //
        { 0,      0,      0, 0, "" },               // 0x26 //
        { 0,      0,      0, 0, "" },               // 0x27 //
        { 0,      0,      0, 0, "" },               // 0x28 //
        { 0,      0,      0, 0, "" },               // 0x29 //
        { 0,      0,      0, 0, "" },               // 0x2A //
        { 0,      0,      0, 0, "" },               // 0x2B //
        { 0,      0,      0, 0, "" },               // 0x2C //
        { 0,      0,      0, 0, "" },               // 0x2D //
        { 0,      0,      0, 0, "" },               // 0x2E //
        { 0,      0,      0, 0, "" },               // 0x2F //
        { 0,      0,      0, 0, "" }                // 0x30 //
    }     // 5 //
};

static INT Dmenu_state;             // open menu: 0 window fade in, 1 menu, 2 close, 3 page
static ULONG Dmenu_unused0;         // unused
static ULONG Dmenu_unused1;         // unused
static ULONG (*Dmenu_func)(ULONG);  // page opened from the menu

VOID Debug_menu(VOID)
{
    // Select opens the menu, or closes the open one
    if (G.Padd1_trg & PAD_SELECT)
    {
        if (DbgMenu_wk.Menu_flg == 0)
        {
            DbgMenu_wk.Menu_flg ^= 1;
            Pad_rep_set(PAD_UP | PAD_RIGHT | PAD_DOWN | PAD_LEFT, 5, 1);
            Dmenu_state = 1;
            DbgMenu_wk.J_stage = G.SaveData.Stage_no;
            G.Stop_flg |= STOP_GAME_PROCESS;
            DbgMenu_wk.J_room[DbgMenu_wk.J_stage] = G.SaveData.Room_no;
            DbgMenu_wk.Wnd_x = 0x20;
            DbgMenu_wk.Wnd_y = 0x4C;
            DbgMenu_wk.Wnd_w = 0x100;
            DbgMenu_wk.Wnd_h = 0x38;
            DbgMenu_wk.Wnd_col = 0xFF;
        }
        else
        {
            Dmenu_state = 2;
        }
    }

    if (DbgMenu_wk.Menu_flg == 0)
    {
        return;
    }

    switch (Dmenu_state)
    {
    case 0:
        // fades the window in; nothing selects this state, since opening goes straight to 1
        Back_tile_trans();
        DbgMenu_wk.Wnd_col += 8;

        if (DbgMenu_wk.Wnd_col > 0x40)
        {
            Dmenu_state = 1;
        }
        break;

    case 1:
        // negative means SYS_PAD_REPEAT (bit 31): the cursor moves on a new press and on each repeat
        if ((LONG)G.System_flg < 0)
        {
            if ((G.Padd1 & PAD_UP) && DbgMenu_wk.Menu_no != 0)
            {
                DbgMenu_wk.Menu_no--;
            }
            if ((G.Padd1 & PAD_DOWN) && DbgMenu_wk.Menu_no < 2)
            {
                DbgMenu_wk.Menu_no++;
            }
        }

        if (G.Padd1_trg & PAD_X)
        {
            Dmenu_state = 2;
            break;
        }

        switch (DbgMenu_wk.Menu_no)
        {
        case 0:     // "UTILITY MENU" does nothing
            break;

        case 1:     // "JUMP": choose a stage and a room, Square goes there
            if ((LONG)G.System_flg < 0)
            {
                if (G.Padd1 & PAD_RIGHT)
                {
                    // on to the next listed room (Be_flg not 0), wrapping after 0x30
                    do
                    {
                        DbgMenu_wk.J_room[DbgMenu_wk.J_stage]++;

                        if (DbgMenu_wk.J_room[DbgMenu_wk.J_stage] > 0x30)
                        {
                            DbgMenu_wk.J_room[DbgMenu_wk.J_stage] = 0;
                        }
                    } while (Room_pos[DbgMenu_wk.J_stage][DbgMenu_wk.J_room[DbgMenu_wk.J_stage]].Be_flg == 0);
                }

                if (G.Padd1 & PAD_LEFT)
                {
                    // back to the listed room before. From room 0 the search goes on at 0x2E:
                    // 0x2F is stored, then decremented before it is looked at
                    do
                    {
                        if (DbgMenu_wk.J_room[DbgMenu_wk.J_stage] == 0)
                        {
                            DbgMenu_wk.J_room[DbgMenu_wk.J_stage] = 0x2F;
                        }

                        DbgMenu_wk.J_room[DbgMenu_wk.J_stage]--;
                    } while (Room_pos[DbgMenu_wk.J_stage][DbgMenu_wk.J_room[DbgMenu_wk.J_stage]].Be_flg == 0);
                }
            }

            if (G.Padd1_trg & PAD_TRIANGLE)
            {
                // next stage, passing over any whose entry 0 has Be_flg 2 (no entry of Room_pos
                // does); the stage's remembered room then moves on to a listed one
                for (;;)
                {
                    DbgMenu_wk.J_stage++;

                    if (DbgMenu_wk.J_stage > 5)
                    {
                        DbgMenu_wk.J_stage = 0;
                    }

                    if (Room_pos[DbgMenu_wk.J_stage][0].Be_flg != 2)
                    {
                        while (Room_pos[DbgMenu_wk.J_stage][DbgMenu_wk.J_room[DbgMenu_wk.J_stage]].Be_flg == 0)
                        {
                            DbgMenu_wk.J_room[DbgMenu_wk.J_stage]++;

                            if (DbgMenu_wk.J_room[DbgMenu_wk.J_stage] > 0x30)
                            {
                                DbgMenu_wk.J_room[DbgMenu_wk.J_stage] = 0;
                            }
                        }

                        break;
                    }
                }
            }

            if (G.Padd1_trg & PAD_SQUARE)
            {
                // leaves the room with no door record, so that Set_door takes the room chosen here
                Game.Doordemo_flg = DOORDEMO_FADE_OUT;
                G.pSce_aot_on = 0;
                DbgMenu_wk.Menu_flg = 0;
                return;
            }
            break;

        case 2:     // "MEMORY VIEWER": Square opens the page in a taller window
            if (G.Padd1_trg & PAD_SQUARE)
            {
                Dmenu_state = 3;
                Dmenu_func = Dmenu_mem_viewer;
                DbgMenu_wk.Wnd_x = 0x20;
                DbgMenu_wk.Wnd_y = 0x38;
                DbgMenu_wk.Wnd_w = 0x100;
                DbgMenu_wk.Wnd_h = 0x68;
            }
            break;
        }

        Back_tile_trans();
        // Print8 positions are y << 16 | x; the three menu lines are 8 pixels apart from y = 100
        Print8(0x540068, 3, "- DEBUG MENU -", 0);
        Print8(0x640060, 3, "UTILITY MENU", 0);
        Print8(0x6C0060, 3, "JUMP %d", DbgMenu_wk.J_stage + 1);
        Print8(0x6C0090, 3, "%2X", DbgMenu_wk.J_room[DbgMenu_wk.J_stage]);
        Print8(0x6C00A8, 3, "%s", Room_pos[DbgMenu_wk.J_stage][DbgMenu_wk.J_room[DbgMenu_wk.J_stage]].Name);
        Print8(0x740060, 3, "MEMORY VIEWER", 0);
        Print8(((DbgMenu_wk.Menu_no * 8 + 100) << 16) | 0x50, 3, ">", 0);    // cursor
        break;

    case 2:     // close the menu and let the game run again
        DbgMenu_wk.Menu_flg = 0;
        G.Stop_flg &= ~STOP_GAME_PROCESS;
        break;

    case 3:
        // the page returns the next state: 1 goes back to the menu, and so does the X button
        Back_tile_trans();
        Dmenu_state = Dmenu_func(Dmenu_state);

        if ((G.Padd1_trg & PAD_X) || Dmenu_state == 1)
        {
            DbgMenu_wk.Wnd_x = 0x20;
            DbgMenu_wk.Wnd_y = 0x4C;
            DbgMenu_wk.Wnd_w = 0x100;
            Dmenu_state = 1;
            DbgMenu_wk.Wnd_h = 0x38;
        }
        break;
    }
}

VOID Back_tile_trans(VOID)
{
    DbgMenu_wk.Tile[G.Cbuf_id].x0 = DbgMenu_wk.Wnd_x;
    DbgMenu_wk.Tile[G.Cbuf_id].w = DbgMenu_wk.Wnd_w;
    DbgMenu_wk.Tile[G.Cbuf_id].y0 = DbgMenu_wk.Wnd_y;
    DbgMenu_wk.Tile[G.Cbuf_id].h = DbgMenu_wk.Wnd_h;
    DbgMenu_wk.Tile[G.Cbuf_id].r0 = DbgMenu_wk.Wnd_col;
    DbgMenu_wk.Tile[G.Cbuf_id].g0 = DbgMenu_wk.Wnd_col;
    DbgMenu_wk.Tile[G.Cbuf_id].b0 = 0;
    SetTile(&DbgMenu_wk.Tile[G.Cbuf_id]);
    SetSemiTrans(&DbgMenu_wk.Tile[G.Cbuf_id], 1);
    // texture page 0x40 selects subtractive blending (picture minus tile): the tile has no blue,
    // so it darkens only red and green
    SetDrawMode(&DbgMenu_wk.Mode[G.Cbuf_id], 1, 0, 0x40, 0);
    // AddPrim inserts at the head of the slot: the draw mode, added last, takes effect first
    AddPrim(&G.Ot0[G.Cbuf_id][4], &DbgMenu_wk.Tile[G.Cbuf_id]);
    AddPrim(&G.Ot0[G.Cbuf_id][4], &DbgMenu_wk.Mode[G.Cbuf_id]);
}

ULONG Dmenu_mem_viewer(ULONG rtn)
{
    ULONG use = (ULONG)G.pFree_work - RDTFile;  // bytes from the overlay load address to the free-work pointer
    ULONG left = EM_WORK_LIMIT - (ULONG)G.pFree_work;  // free work left below the enemy work limit

    // the total printed, 0x90000, is EM_WORK_LIMIT - RDTFile
    Print8(0x40005C, 0, "- MEMORY VIEWER -", 0);
    Print8(0x500028, 0, "Free Work Total     : %X", 0x90000);
    Print8(0x580028, 0, "Free Work Use       : %X", use);
    Print8(0x600028, 0, "Free Work Left      : %X", left);
    Print8(0x700028, 0, "Stage Bin Size      : %X", DbgMenu_wk.Mem[1]);
    Print8(0x780028, 0, "RDT Size            : %X", DbgMenu_wk.Mem[2]);
    Print8(0x800028, 0, "Pri Sprite Size     : %X", DbgMenu_wk.Mem[3]);
    Print8(0x880028, 0, "Enemy work Size     : %X", DbgMenu_wk.Mem[4]);
    Print8(0x900028, 0, "Obj model work Size : %X", DbgMenu_wk.Mem[5]);

    if (G.Padd1_trg & PAD_SQUARE)
    {
        rtn = 1;
    }

    return rtn;
}
