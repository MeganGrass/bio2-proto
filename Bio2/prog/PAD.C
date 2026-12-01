/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\PAD.C
 */

#include "DEF\TYPES.H"
#include <LIBETC.H>
#include "MAIN.H"
#include "PAD.H"
#include "DEF\FLAG.H"
#include "DEF\CONTROLLER.H"

// Key_type0 to Key_type2: entry n holds the pad buttons (PAD_*, CONTROLLER.H) that set game key bit
// n (KEY_*): 0-3 up, right, down, left; 4-5 aim up and down; 6 fire while aiming; 7 inspect; 8 aim;
// 9 run; 10-11 no KEY_ name; 12-13 previous and next; 14 confirm; 15 cancel

// button masks of the 16 game keys, configuration 0: Square fires, inspects and confirms
USHORT Key_type0[16] =
{
    0x1000,    // 0 //
    0x2000,    // 1 //
    0x4000,    // 2 //
    0x8000,    // 3 //
    0x1000,    // 4 //
    0x4000,    // 5 //
    0x0080,    // 6 //
    0x0080,    // 7 //
    0x0008,    // 8 //
    0x0040,    // 9 //
    0x0008,    // 10 //
    0x0004,    // 11 //
    0x8000,    // 12 //
    0x2000,    // 13 //
    0x0080,    // 14 //
    0x0040     // 15 //
};

// button masks of the 16 game keys, configuration 1: as 0, with Circle in place of Square
USHORT Key_type1[16] =
{
    0x1000,    // 0 //
    0x2000,    // 1 //
    0x4000,    // 2 //
    0x8000,    // 3 //
    0x1000,    // 4 //
    0x4000,    // 5 //
    0x0020,    // 6 //
    0x0020,    // 7 //
    0x0008,    // 8 //
    0x0040,    // 9 //
    0x0008,    // 10 //
    0x0004,    // 11 //
    0x8000,    // 12 //
    0x2000,    // 13 //
    0x0020,    // 14 //
    0x0040     // 15 //
};

// button masks of the 16 game keys, configuration 2: as 1, but keys 1 and 3 (right, left) are on R1
// and L1 and key 8 (aim) is on R2
USHORT Key_type2[16] =
{
    0x1000,    // 0 //
    0x0008,    // 1 //
    0x4000,    // 2 //
    0x0004,    // 3 //
    0x1000,    // 4 //
    0x4000,    // 5 //
    0x0020,    // 6 //
    0x0020,    // 7 //
    0x0002,    // 8 //
    0x0040,    // 9 //
    0x0008,    // 10 //
    0x0004,    // 11 //
    0x8000,    // 12 //
    0x2000,    // 13 //
    0x0020,    // 14 //
    0x0040     // 15 //
};

// the 16 button masks of each configuration (SaveData.Key_idx); the last is the set CONFIG builds
USHORT* Key_type[4] =
{
    Key_type0,             // 0 //
    Key_type1,             // 1 //
    Key_type2,             // 2 //
    G.SaveData.Pad_conv    // 3 //
};

// key-repeat countdown
UCHAR Key_wait = 1;

VOID Pad_set(VOID)
{
    UCHAR Cnt;                      // game-key number, counted down from 15

    // Padd_trg and Key_old hold the last call's state until the new presses are worked out below
    G.Padd_trg = G.Padd;
    G.Padd = PadRead(0);
    G.Key_old = G.Key;
    G.Key = 0;

    // game key bit Cnt is set while any button of its mask is held
    Cnt = 16;
    while (Cnt)
    {
        Cnt--;
        if (G.Padd & Key_type[G.SaveData.Key_idx][Cnt])
        {
            G.Key |= 1 << Cnt;
        }
    }

    if (G.Stop_flg & STOP_PAD_LOCK)
    {
        G.Key &= (KEY_PREV | KEY_NEXT | KEY_CONFIRM | KEY_CANCEL);
    }

    // newly pressed: changed since the last call, and now down
    G.Padd_trg = (G.Padd_trg ^ G.Padd) & G.Padd;
    G.Key_trg = (G.Key_old ^ G.Key) & G.Key;
    G.Padd1 = G.Padd;
    G.Padd2 = G.Padd >> 16;
    G.Padd1_trg = G.Padd_trg;
    G.Padd2_trg = G.Padd_trg >> 16;

    // auto-repeat: a new press loads the first wait; each time the countdown is found at 0, it is
    // reloaded with the repeat interval. Both ways set SYS_PAD_REPEAT for this frame
    if (G.Padd_trg & Main.Pad_rmask)
    {
        Key_wait = Main.Pad_wait_time;
        goto repeat;
    }
    if (Key_wait == 0)
    {
        Key_wait = Main.Pad_repeat_time;
    repeat:
        G.System_flg |= SYS_PAD_REPEAT;
    }
    else
    {
        if (G.Padd & Main.Pad_rmask)
        {
            Key_wait--;
        }
        G.System_flg &= ~SYS_PAD_REPEAT;
    }
}

VOID Pad_rep_set(ULONG Mask, UCHAR Wait, UCHAR Repeat)
{
    Main.Pad_rmask = Mask;
    Main.Pad_wait_time = Wait;
    Main.Pad_repeat_time = Repeat;
}
