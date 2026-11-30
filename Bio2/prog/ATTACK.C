/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\ATTACK.C
 */

#include "DEF\TYPES.H"
#include <LIBGTE.H>
#include "ATTACK.H"
#include "EM_SUB.H"
#include "EM_SUB2.H"
#include "ESP.H"          // pEf_work: Blast_ck skips the part the running effect is attached to
#include "MAIN.H"
#include "OBA.H"
#include "SCA.H"
#include "SND.H"
#include "SUB.H"

// the absolute value, without the parentheses around the negated argument
#define ABS_(x) ((x) > 0 ? (x) : -x)
#define ABS(x) ((x) >= 0 ? (x) : -(x))

// hit test of each weapon
INT (*Atk_ck_tbl[22])() =
{
    Atk_ck_front,   // 0  //
    Atk_ck_circle,  // 1  //
    Atk_ck_circle,  // 2  //
    Atk_ck_front,   // 3  //
    Atk_ck_front,   // 4  //
    Atk_ck_front,   // 5  //
    Atk_ck_front,   // 6  //
    Atk_ck_front,   // 7  //
    Atk_ck_front,   // 8  //
    Atk_ck_circle2, // 9  //
    Atk_ck_circle2, // 10 //
    Atk_ck_circle2, // 11 //
    Atk_ck_front,   // 12 //
    Atk_ck_front,   // 13 //
    Atk_ck_circle2, // 14 //
    Atk_ck_circle2, // 15 //
    Atk_ck_circle2, // 16 //
    Atk_ck_circle2, // 17 //
    Atk_ck_circle2, // 18 //
    Atk_ck_front,   // 19 //
    Atk_ck_circle2, // 20 //
    Atk_ck_front    // 21 //
};

// size of each weapon's hit test, for the two player types
ATK_TBL Atk_range_tbl[2] =
{
    // (G.Player.Id & 4) == 0
    {
        {
            { 1000, 0 }, { 1100, 0 }, { 1000, 0 }, { 1000, 0 }, { 1100, 0 }, { 1000, 0 },
            { 1200, 0 }, { 1000, 0 }, { 1500, 0 }, { 1000, 0 }, { 1000, 0 }, { 1000, 0 },
            { 1300, 0 }, { 1800, 0 }, { 1000, 0 }, { 1000, 0 }, { 1000, 0 }, { 1000, 0 },
            { 1000, 0 }, { 1100, 0 }, { 1000, 0 }, { 1000, 0 }
        }
    },    // 0 //
    // (G.Player.Id & 4) != 0
    {
        {
            { 1000, 0 }, { 1100, 0 }, { 1000, 0 }, { 1000, 0 }, { 1100, 0 }, { 1000, 0 },
            { 1200, 0 }, { 1000, 0 }, { 1500, 0 }, { 1000, 0 }, { 1000, 0 }, { 1000, 0 },
            { 1300, 0 }, { 1800, 0 }, { 1000, 0 }, { 1000, 0 }, { 1000, 0 }, { 1000, 0 },
            { 1000, 0 }, { 1100, 0 }, { 1000, 0 }, { 1000, 0 }
        }
    }     // 1 //
};

// damage of each weapon by enemy Id, from Id ATK_DMG_ID0. Ids 0x1B-0x1F, 0x24, 0x26, 0x2C-0x2F,
// 0x36 and 0x37 have all-zero records
ATK_TBL Atk_dmg_tbl[40] =
{
    // Id 0x10
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 0 //
    // Id 0x11
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 1 //
    // Id 0x12
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 2 //
    // Id 0x13
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 3 //
    // Id 0x14
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 4 //
    // Id 0x15
    {
        {
            {    0, 0 }, {   12, 0 }, {   24, 0 }, {   10, 0 }, {   10, 0 }, {   24, 0 },
            {   24, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 5 //
    // Id 0x16
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 6 //
    // Id 0x17
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 7 //
    // Id 0x18
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 8 //
    // Id 0x19
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 9 //
    // Id 0x1A
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 10 //
    // Id 0x1B
    { { { 0, 0 } } },     // 11 //
    // Id 0x1C
    { { { 0, 0 } } },     // 12 //
    // Id 0x1D
    { { { 0, 0 } } },     // 13 //
    // Id 0x1E
    { { { 0, 0 } } },     // 14 //
    // Id 0x1F
    { { { 0, 0 } } },     // 15 //
    // Id 0x20
    {
        {
            {    0, 0 }, {    5, 0 }, {   20, 0 }, {   10, 0 }, {   10, 0 }, {   24, 0 },
            {   24, 0 }, {  200, 0 }, {   40, 0 }, {  100, 0 }, {  100, 0 }, {  200, 0 },
            {   30, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {  100, 0 }, {  200, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 16 //
    // Id 0x21
    {
        {
            {    0, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 },
            {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 },
            {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 }, {    2, 0 },
            {    2, 0 }, {    2, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 17 //
    // Id 0x22
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {  200, 0 }, {   40, 0 }, {  200, 0 }, {   50, 0 }, {   50, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  200, 0 }, {   50, 0 }, {   50, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 18 //
    // Id 0x23
    {
        {
            {    0, 0 }, {    7, 0 }, {   30, 0 }, {    7, 0 }, {    7, 0 }, {   21, 0 },
            {   21, 0 }, {   50, 0 }, {   30, 0 }, {   70, 0 }, {   30, 0 }, {   30, 0 },
            {    8, 0 }, {   50, 0 }, {    8, 0 }, {   70, 0 }, {   30, 0 }, {   30, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 19 //
    // Id 0x24
    { { { 0, 0 } } },     // 20 //
    // Id 0x25
    {
        {
            {    0, 0 }, {    6, 0 }, {   24, 0 }, {   10, 0 }, {   10, 0 }, {   24, 0 },
            {   24, 0 }, {  200, 0 }, {   36, 0 }, {  100, 0 }, {   50, 0 }, {  200, 0 },
            {   10, 0 }, {  100, 0 }, {   10, 0 }, {  100, 0 }, {   50, 0 }, {  200, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 21 //
    // Id 0x26
    { { { 0, 0 } } },     // 22 //
    // Id 0x27
    {
        {
            {    0, 0 }, {    7, 0 }, {   30, 0 }, {   12, 0 }, {   12, 0 }, {   28, 0 },
            {   28, 0 }, {   50, 0 }, {   38, 0 }, {   40, 0 }, {   40, 0 }, {   70, 0 },
            {    8, 0 }, {   50, 0 }, {    8, 0 }, {   40, 0 }, {   40, 0 }, {   70, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 23 //
    // Id 0x28
    {
        {
            {    0, 0 }, {    7, 0 }, {   30, 0 }, {    6, 0 }, {    6, 0 }, {   18, 0 },
            {   18, 0 }, {   50, 0 }, {   38, 0 }, {   40, 0 }, {   40, 0 }, {   70, 0 },
            {    8, 0 }, {   50, 0 }, {    8, 0 }, {   40, 0 }, {   40, 0 }, {   70, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 24 //
    // Id 0x29
    {
        {
            {    0, 0 }, {    7, 0 }, {   30, 0 }, {   14, 0 }, {   14, 0 }, {   25, 0 },
            {   25, 0 }, {  200, 0 }, {   40, 0 }, {   50, 0 }, {  100, 0 }, {  200, 0 },
            {   10, 0 }, {   80, 0 }, {   15, 0 }, {   50, 0 }, {  100, 0 }, {  200, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 25 //
    // Id 0x2A
    {
        {
            {    0, 0 }, {    7, 0 }, {   30, 0 }, {   10, 0 }, {   10, 0 }, {   20, 0 },
            {   20, 0 }, {  200, 0 }, {   30, 0 }, {   50, 0 }, {  100, 0 }, {  200, 0 },
            {   10, 0 }, {   80, 0 }, {   15, 0 }, {   50, 0 }, {  100, 0 }, {  200, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 26 //
    // Id 0x2B
    {
        {
            {    0, 0 }, {    4, 0 }, {   16, 0 }, {   10, 0 }, {   10, 0 }, {   20, 0 },
            {   20, 0 }, {  200, 0 }, {   30, 0 }, {   50, 0 }, {  200, 0 }, {  100, 0 },
            {   10, 0 }, {   80, 0 }, {   10, 0 }, {   50, 0 }, {  200, 0 }, {  100, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 27 //
    // Id 0x2C
    { { { 0, 0 } } },     // 28 //
    // Id 0x2D
    { { { 0, 0 } } },     // 29 //
    // Id 0x2E
    { { { 0, 0 } } },     // 30 //
    // Id 0x2F
    { { { 0, 0 } } },     // 31 //
    // Id 0x30
    {
        {
            {    0, 0 }, {    7, 0 }, {   30, 0 }, {   15, 0 }, {   15, 0 }, {   28, 0 },
            {   28, 0 }, {   50, 0 }, {   40, 0 }, {   40, 0 }, {   70, 0 }, {   40, 0 },
            {    8, 0 }, {   50, 0 }, {    8, 0 }, {   40, 0 }, {   70, 0 }, {   40, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 32 //
    // Id 0x31
    {
        {
            {    0, 0 }, {    9, 0 }, {   36, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {   60, 0 }, {   38, 0 }, {   50, 0 }, {   50, 0 }, {   80, 0 },
            {    8, 0 }, {   48, 0 }, {    8, 0 }, {   50, 0 }, {   50, 0 }, {   80, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 33 //
    // Id 0x32
    {
        {
            {    0, 0 }, {    9, 0 }, {   36, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {   40, 0 }, {   30, 0 }, {   90, 0 }, {   60, 0 }, {   60, 0 },
            {    8, 0 }, {   60, 0 }, {   10, 0 }, {   90, 0 }, {   60, 0 }, {   60, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 34 //
    // Id 0x33
    {
        {
            {    0, 0 }, {    9, 0 }, {   36, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {   40, 0 }, {   30, 0 }, {   90, 0 }, {   60, 0 }, {   60, 0 },
            {    8, 0 }, {   60, 0 }, {   10, 0 }, {   90, 0 }, {   60, 0 }, {   60, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 35 //
    // Id 0x34
    {
        {
            {    0, 0 }, {    9, 0 }, {   36, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {   60, 0 }, {   30, 0 }, {   60, 0 }, {   60, 0 }, {   90, 0 },
            {   10, 0 }, {   40, 0 }, {    8, 0 }, {   60, 0 }, {   60, 0 }, {   90, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 36 //
    // Id 0x35
    {
        {
            {    0, 0 }, {    9, 0 }, {   36, 0 }, {    5, 0 }, {    5, 0 }, {   15, 0 },
            {   15, 0 }, {   60, 0 }, {   30, 0 }, {   60, 0 }, {   60, 0 }, {   90, 0 },
            {   10, 0 }, {   40, 0 }, {    8, 0 }, {   60, 0 }, {   60, 0 }, {   90, 0 },
            {  400, 0 }, {   20, 0 }, {    0, 0 }, {  100, 0 }
        }
    },    // 37 //
    // Id 0x36
    { { { 0, 0 } } },     // 38 //
    // Id 0x37
    { { { 0, 0 } } }      // 39 //
};

// the hit enemy's Routine_2, by G.Player.Be_flg >> 29
UCHAR Atk_rtn2_tbl[8] =
{
    7,      // 0 //
    0,      // 1 //
    1,      // 2 //
    7,      // 3 //
    2,      // 4 //
    0,      // 5 //
    0,      // 6 //
    0       // 7 //
};

// damage of each blast kind
USHORT Blast_damage[11] =
{
    10,     // 0 //
    20,     // 1 //
    1000,   // 2 //
    1000,   // 3 //
    1000,   // 4 //
    50,     // 5 //
    100,    // 6 //
    200,    // 7 //
    300,    // 8 //
    1000,   // 9 //
    0       // 10 //
};

// the hit enemy's Routine_1 for each blast kind
UCHAR Blast_rtn[11] =
{
    3,      // 0 //
    3,      // 1 //
    9,      // 2 //
    10,     // 3 //
    11,     // 4 //
    14,     // 5 //
    15,     // 6 //
    16,     // 7 //
    17,     // 8 //
    18,     // 9 //
    20      // 10 //
};

static ULONG Blast_range;   // distance of the nearest enemy a hit test has accepted; the radius of a blast
static SVECTOR Atk_vec;     // work vector of the hit tests
static ULONG Atk_unused;    // unused

INT Weapon_at_ck(UCHAR Wep, SVECTOR* pPos)
{
    ENEMY_WORK* pHit = 0;           // enemy chosen by the hit test, 0 if none
    UCHAR list[20];                 // indices of the enemies in use
    SVECTOR Ofs = { 0, 0, 0, 0 };   // zero offset for the quarter test
    ENEMY_WORK* pT;                 // enemy being looked at
    UCHAR i;                        // slot in G.Enemy
    UCHAR n;                        // entries of list still to test
    UCHAR cnt;                      // active enemies still to find
    INT bit;                        // bit 2 of the player's Id
    INT type;                       // range table index, 0 or 1
    ATK_ENT* pTbl;                  // range table entries of the player's type
    ATK_ENT* pDmg;                  // damage table entries of the hit enemy's Id
    VECTOR* pHitPos;                // position of the chosen enemy
    INT dy;                         // height difference to the chosen enemy
    LONG* pPlY;                     // pointer to G.Player.Pos_y; pPlY[-1] is Pos_x
    USHORT range;                   // size given to this weapon's hit test
    INT side;                       // horizontal offset to the enemy along the collision edge's axis
    INT width;                      // distance to the collision edge along that axis
    UCHAR k;                        // sign of the slope comparison, -1 when the enemy is above

    G.Player.Be_flg &= 0x1FFFFFFF;
    G.Player.Be_flg |= G.Player.Status_flg << 16;
    if (G.Enemy_num == 0)
    {
        return 0;
    }
    pT = G.Enemy;
    n = cnt = G.Enemy_num;
    for (i = 0; i < 20; i++, pT++)
    {
        if (pT->Be_flg & 1)
        {
            list[--cnt] = i;
        }
        if (cnt == 0)
        {
            break;
        }
    }
    Blast_range = 0x7FFFFFFF;
    pT = &G.Enemy[list[0]];
    bit = G.Player.Id & 4;
    {
        ATK_TBL* pBase = Atk_range_tbl;  // base of the table
        type = bit != 0;
        pTbl = pBase[type].Wep;
    }
    range = pTbl[Wep].Num;
    while (n-- != 0)
    {
        if (pT->Be_flg & G.Player.Be_flg & 0xE0000000)
        {
            // the word from Sca_info; its top byte is Damage_flg
            if ((*(ULONG*)&pT->Sca_info & 0x03000000) != 0x03000000)
            {
                if (Atk_ck_tbl[Wep](range, pT, pPos))
                {
                    pHit = pT;
                }
            }
        }
        pT = &G.Enemy[list[n]];
    }
    if (pHit != 0)
    {
        pHitPos = (VECTOR*)&pHit->Pos_x;
        if (Line_ck_pos(pHitPos))
        {
            return 0;
        }
        if (pHit->Id >= 0x40)
        {
            return 0;
        }
        pPlY = &G.Player.Pos_y;
        dy = ABS_(pHit->Pos_y - *pPlY);
        if (dy > 500 && Line_ck_ahead(pHitPos))
        {
            switch ((SHORT)Sca_get_side_dir((VECTOR*)(pPlY - 1), &Ofs, G.pEm->pSca_hit_data))
            {
            case 0x800:
                width = G.pEm->pSca_hit_data->W + G.pEm->pSca_hit_data->X;
                width -= G.Player.Pos_x;
                side = pHit->Pos_x - G.Player.Pos_x;
                break;
            case 0x400:
                width = G.pEm->pSca_hit_data->D + G.pEm->pSca_hit_data->Z;
                width -= G.Player.Pos_z;
                side = pHit->Pos_z - G.Player.Pos_z;
                break;
            case 0xC00:
                width = G.pEm->pSca_hit_data->Z;
                width -= G.Player.Pos_z;
                side = pHit->Pos_z - G.Player.Pos_z;
                break;
            case 0:
            case 0xF00:
                width = G.pEm->pSca_hit_data->X;
                width -= pPlY[-1];
                side = pHit->Pos_x - pPlY[-1];
                break;
            }
            {
                INT h;              // height limit of the sight line
                INT a;              // scaled height difference

                h = 2500;
                k = 1;
                if (pHit->Pos_y < G.Player.Pos_y)
                {
                    h = ABS_(pHit->Pos_y - G.Player.Pos_y) - 3420;
                    k = -1;
                }
                if ((a = k * ABS_((pHit->Pos_y - G.Player.Pos_y) * width)) > k * ABS_(h * side))
                {
                    return 0;
                }
            }
        }
        pHit->Damage_flg &= DAMAGE_FLG_BUSY;
        if ((Wep == 8 && Blast_range < 3000) || Wep == 7)
        {
            pHit->Damage_flg |= DAMAGE_FLG_HEAVY;
        }
        if (Wep == 1)
        {
            Snd_se_stad(0x1080001, &G.Player.Pos_x);
        }
        if (Cdir_ck(pHit))
        {
            pHit->Damage_flg |= DAMAGE_FLG_BEHIND;
        }
        if (pHit->Damage_flg & DAMAGE_FLG_BUSY)
        {
            pHit->Damage_flg |= DAMAGE_FLG_REHIT;
            Weapon_at_ck(Wep, pPos);
            return 1;
        }
        pHit->Routine_3 = 0;
        pHit->Routine_2 = Atk_rtn2_tbl[G.Player.Be_flg >> 29];
        if (G.Player.Pos_y < pHit->Pos_y && pHit->Routine_2 == 0)
        {
            pHit->Routine_2 = 1;
        }
        if (pHit->Pos_y < G.Player.Pos_y && pHit->Routine_2 == 2)
        {
            pHit->Routine_2 = 1;
        }
        pHit->Routine_1 = Wep;
        {
            ATK_TBL* pBase = Atk_dmg_tbl - ATK_DMG_ID0;  // where the record of Id 0 would be

            pDmg = pBase[pHit->Id].Wep;
        }
        pHit->Life -= pDmg[Wep].Num;
        pHit->Damage_flg |= DAMAGE_FLG_BUSY;
        if (pHit->Damage_flg & DAMAGE_FLG_HEAVY)
        {
            if (pHit->Id < 0x20)
            {
                pHit->Life = -1;
            }
        }
        pHit->Routine_0 = 2;
        if (pHit->Life < 0)
        {
            pHit->Routine_0 = 3;
        }
        return 1;
    }
    return 0;
}

INT Atk_ck_front(INT Range, ENEMY_WORK* pEm)
{
    SVECTOR v0;                     // first near corner of the strip
    SVECTOR v1;                     // second near corner
    SVECTOR v2;                     // first far corner
    SVECTOR v3;                     // second far corner
    INT r;                          // the enemy's hit radius
    SHORT* pDir;                    // the player's heading

    pDir = &G.Player.Cdir_y;
    r = pEm->pAt_size->W;
    Atk_vec.vx = 50;
    Atk_vec.vy = 0;
    Atk_vec.vz = r + 200;
    Rot_vector(*pDir, &Atk_vec, &v0);
    Atk_vec.vz = -r - 200;
    Rot_vector(*pDir, &Atk_vec, &v1);
    Atk_vec.vx = 650;
    Atk_vec.vz = r + Range;
    Rot_vector(*pDir, &Atk_vec, &v2);
    Atk_vec.vz = -r - Range;
    Rot_vector(*pDir, &Atk_vec, &v3);
    Atk_vec.vz = 0;
    Rot_vector(*pDir, &Atk_vec, &Atk_vec);
    if (Atk_ck_strip(&v0, &v1, pEm) == 0)
    {
        return Atk_ck_strip(&v2, &v3, pEm) != 0;
    }
    return 1;
}

INT Atk_ck_strip(SVECTOR* pA, SVECTOR* pB, ENEMY_WORK* pEm)
{
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z

    x = pEm->Pos_x - G.Player.Pos_x;
    z = pEm->Pos_z - G.Player.Pos_z;
    if (Atk_cross(Atk_vec.vx, Atk_vec.vz, x - pA->vx, z - pA->vz) > 0)
    {
        return 0;
    }
    if (Atk_cross(Atk_vec.vx, Atk_vec.vz, x - pB->vx, z - pB->vz) < 0)
    {
        return 0;
    }
    if (Atk_cross(pA->vx - pB->vx, pA->vz - pB->vz, x - Atk_vec.vx, z - Atk_vec.vz) > 0)
    {
        return 0;
    }
    d = SquareRoot0(x * x + z * z);
    if (d < Blast_range)
    {
        Blast_range = d;
        return 1;
    }
    return 0;
}

INT Atk_ck_circle(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos)
{
    VECTOR Vec[2];                  // unused
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z
    ULONG r;                        // radius that counts as a hit

    x = pEm->Pos_x - pPos->vx;
    z = pEm->Pos_z - pPos->vz;
    r = pEm->pAt_size->W + Range;
    d = SquareRoot0(x * x + z * z);
    if (d < r)
    {
        if (d < Blast_range)
        {
            Blast_range = d;
            return 1;
        }
    }
    return 0;
}

INT Atk_ck_circle2(USHORT Range, ENEMY_WORK* pEm, SVECTOR* pPos)
{
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z
    ULONG r;                        // radius that counts as a hit

    x = pEm->Pos_x - pPos->vx;
    z = pEm->Pos_z - pPos->vz;
    r = pEm->pAt_size->W + Range;
    d = SquareRoot0(x * x + z * z);
    if (d < r)
    {
        if (d < Blast_range)
        {
            Blast_range = d;
            return 1;
        }
    }
    return 0;
}

INT Atk_cross(INT ax, INT ay, INT bx, INT by)
{
    return ax * by - ay * bx;
}

INT Atk_cross_add(INT ax, INT ay, INT bx, INT by)
{
    return ax * by + ay * bx;
}

ULONG Em_atk_flg_set29(ULONG Len)
{
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z

    x = G.Player.Pos_x - G.pEm->Pos_x;
    z = G.Player.Pos_z - G.pEm->Pos_z;
    d = SquareRoot0(x * x + z * z);
    if (d < Len)
    {
        G.pEm->Be_flg |= 0x20000000;
    }
    return d;
}

ULONG Em_atk_flg_set31(ULONG Len)
{
    INT x;                          // x difference
    INT z;                          // z difference
    ULONG d;                        // distance in x/z

    x = G.Player.Pos_x - G.pEm->Pos_x;
    z = G.Player.Pos_z - G.pEm->Pos_z;
    d = SquareRoot0(x * x + z * z);
    if (d < Len)
    {
        G.pEm->Be_flg |= 0x80000000;
    }
    return d;
}

ULONG Em_atk_flg_set(INT Len)
{
    ENEMY_WORK* pEm;                // the current enemy
    INT n;                          // height difference in floors of 1800
    INT x;                          // x difference to the player
    INT y;                          // height difference to the player
    INT z;                          // z difference to the player
    ULONG d;                        // distance in x/z

    pEm = G.pEm;
    y = G.Player.Pos_y - pEm->Pos_y;
    x = G.Player.Pos_x - pEm->Pos_x;
    z = G.Player.Pos_z - pEm->Pos_z;
    pEm->Be_flg &= 0x1FFFFFFF;
    n = y / 1800;
    if ((UINT)n < 2)
    {
        G.pEm->Be_flg |= 0x40000000;
    }
    d = SquareRoot0(x * x + z * z);
    if (d < Len + ABS(n) * 1000 && ABS(n) * 1000 < (INT)d)
    {
        if (n <= 0)
        {
            G.pEm->Be_flg |= 0x20000000;
        }
        else
        {
            G.pEm->Be_flg |= 0x80000000;
        }
    }
    return d;
}

INT Blast_player_ck(ULONG range, VECTOR* pos)
{
    ENEMY_WORK* pl;                 // the player's work when it is inside the blast, else 0

    Blast_range = range;
    pl = Blast_in_range((ENEMY_WORK*)&G.Player, pos) ? (ENEMY_WORK*)&G.Player : 0;

    if (pl != 0)
    {
        if (!(pl->Damage_flg & DAMAGE_FLG_BUSY))
        {
            pl->Routine_0 = 2;
            pl->Life -= 5;
            pl->Routine_1 = Cdir_ck(pl) + 2;
            pl->Routine_2 = 0;
            pl->Damage_flg |= DAMAGE_FLG_BUSY;

            if (pl->Life < 0)
            {
                pl->Routine_0 = 3;
                pl->Routine_1 = 0;
                pl->Routine_2 = 0;
            }
        }

        return 1;
    }

    return 0;
}

UCHAR Blast_in_range(ENEMY_WORK* em, VECTOR* pos)
{
    LONG x = em->Pos_x - pos->vx;    // x difference to pos
    LONG z = em->Pos_z - pos->vz;    // z difference to pos

    if (SquareRoot0(x * x + z * z) < Blast_range)
    {
        INT h = em->pAt_size->H + Blast_range;  // half height that counts as a hit
        INT y = em->pAt_pos->y + em->Pos_y - pos->vy;  // height difference to pos

        if (-h < y && y < h)
        {
            return 1;
        }
    }

    return 0;
}

UCHAR Blast_ck(USHORT r, VECTOR* pos, UCHAR kind)
{
    ENEMY_WORK* list[20];           // enemies the blast reaches
    ENEMY_WORK* em;                 // work being damaged
    ENEMY_WORK* pw;                 // work being tested
    UCHAR n;                        // active enemies still to find
    UCHAR num = 0;                  // entries in list
    UCHAR hit = 0;                  // number of works hit

    pw = G.Enemy;
    n = G.Enemy_num;
    while (n != 0)
    {
        if (pw->Be_flg & 1)
        {
            n--;

            if (Oba_ck_at(pw, pos, r))
            {
                list[num++] = pw;
            }
        }

        pw++;
    }

    pw = (ENEMY_WORK*)&G.Player;
    if (Oba_ck_at(pw, pos, r))
    {
        em = (ENEMY_WORK*)&G.Player;
        if (!(G.Player.Damage_flg & DAMAGE_FLG_BUSY))
        {
            G.Player.Life -= Blast_damage[kind];

            if (kind < 2)
            {
                Snd_se_enem(10);

                if ((Rnd() & 1) * (Rnd() & 1))
                {
                    G.Player.Status_flg |= PL_STAT_POISON;
                }
            }

            em->Routine_0 = 2;
            em->Routine_1 = Cdir_ck2(em, pos->vx, pos->vz) + 2;
            em->Routine_2 = 0;
            em->Damage_flg |= DAMAGE_FLG_BUSY;

            if (em->Life < 0)
            {
                em->Routine_0 = 3;
                em->Routine_1 = 0;
                em->Routine_2 = 0;
            }
        }

        hit++;
    }

    while (num != 0)
    {
        em = list[--num];

        if (&em->pSin_parts_ptr->Workm == pEf_work->pMat)
        {
            continue;
        }

        // the word from Sca_info; its top byte is Damage_flg
        if ((*(ULONG*)&em->Sca_info & 0x3000000) == 0x3000000)
        {
            continue;
        }

        if (kind < 2)
        {
            Snd_se_enem(10);
        }

        em->Damage_flg &= DAMAGE_FLG_BUSY;

        if (Cdir_ck2(em, pos->vx, pos->vz))
        {
            em->Damage_flg |= DAMAGE_FLG_BEHIND;
        }

        if (em->Damage_flg & DAMAGE_FLG_BUSY)
        {
            em->Damage_flg |= DAMAGE_FLG_REHIT;
            hit++;
        }
        else
        {
            em->Routine_3 = 0;
            em->Routine_2 = 1;
            em->Routine_1 = Blast_rtn[kind];
            em->Life -= Blast_damage[kind];
            em->Damage_flg |= DAMAGE_FLG_BUSY;
            em->Routine_0 = 2;

            if (em->Life < 0)
            {
                em->Routine_0 = 3;
            }

            hit++;
        }
    }

    return hit;
}
