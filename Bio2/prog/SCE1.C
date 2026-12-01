/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE1.C
 */

#define _SCE1_C_
#include "DEF\TYPES.H"
#include <LIBGS.H>
#include "MAIN.H"
#include "ROOM.H"
#include "SCE0.H"
#include "SCE1.H"
#include "CUT.H"
#include "OM.H"
#include "EM_SUB.H"
#include "SUB.H"
#include "MOJIDISP.H"
#include "SCE_AT.H"
#include "DOOR.H"
#include "DEBUG.H"
#include "DEF\FLAG.H"
#include "DEF\SCENARIO.H"

// globals without an initialiser
ULONG Map_aot_ctr;          // Map_aot_set calls since the last reset
MAP_AOT* Map_aot_ary[32];   // map screen areas, by the number the script gives

static inline ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs)
{
    UCHAR* pEnd;                    // end of the condition
    ULONG ret;                      // the value so far
    ULONG r;                        // value of one further condition opcode
    USHORT op;                      // halfword operator: 0 = and, else or

    pEnd = pData + Ofs;
    ret = Sce_jmp_tbl[*pData](pSce);
    pData = pSce->Data;
    while (pData != pEnd)
    {
        op = *(USHORT*)pData;
        pData += 2;
        pSce->Data = pData;
        r = Sce_jmp_tbl[*pData](pSce);
        pData = pSce->Data;
        if (op != 0)
        {
            ret |= r;
        }
        else
        {
            ret &= r;
        }
    }
    return ret;
}

// flag arrays addressed by Ck and Set, by array number; bit 0 of an array is the top bit of its
// first word
ULONG* Flg_addr[14] =
{
    &G.System_flg,              // 0 //
    &G.Status_flg,              // 1 //
    &G.Stop_flg,                // 2 //
    G.SaveData.Scenario_flg,    // 3 //
    G.SaveData.Common_flg,      // 4 //
    G.SaveData.Room_flg,        // 5 //
    G.SaveData.unk274,          // 6 //
    G.SaveData.Enemy_flg,       // 7 //
    G.SaveData.Enemy_flg2,      // 8 //
    G.SaveData.Item_flg,        // 9 //
    G.SaveData.Map_flg,         // 10 //
    G.Use_flg,                  // 11 //
    (ULONG*)&Moji.Mess_flg,     // 12 //
    &G.SaveData.Map_scr_flg     // 13 //
};

ULONG Break_point(SCE_TASK* pSce)
{
    pSce->Data++;
    return 1;
}

ULONG Nop(SCE_TASK* pSce)
{
    pSce->Data++;
    return 1;
}

ULONG Evt_end(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr, then the caller's depth
    INT ifel;                       // the caller's if depth

    sub = pSce->Sub_ctr;
    switch (sub)
    {
    default:
        // in a subroutine: back to the caller, its if-block stack topped at its if depth
        sub--;
        pSce->Data = pSce->Ret_addr[sub];
        ifel = pSce->Ifel_ctr[sub];
        pSce->Sub_ctr = sub;
        pSce->pS_SP = &pSce->Stack[sub][ifel + 1];
        return 1;
    case 0:
        pSce->Status = 0;
        return 2;
    }
}

ULONG Evt_next(SCE_TASK* pSce)
{
    pSce->Data++;
    return 2;
}

ULONG Evt_chain(SCE_TASK* pSce)
{
    Event_init(pSce, pSce->Data[3]);
    return 1;
}

ULONG Evt_exec(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    UCHAR level;                    // task number
    UCHAR no;                       // event number

    pData = pSce->Data;
    level = pData[1];
    no = pData[3];
    pSce->Data = pData + 4;
    Event_exec(level, no);
    return 1;
}

ULONG Evt_kill(SCE_TASK* pSce)
{
    Sce.Sce_task[pSce->Data[1]].Status = 0;
    pSce->Data += 2;
    return 1;
}

ULONG Ifel_ck(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    UCHAR* next;                    // address after the opcode
    INT len;                        // length of the if block

    pData = pSce->Data;
    next = pData + 4;
    pSce->Data = next;
    len = *(USHORT*)&pData[2];
    pSce->Ifel_ctr[pSce->Sub_ctr]++;
    *pSce->pS_SP++ = next + len;
    return 1;
}

ULONG Else_ck(SCE_TASK* pSce)
{
    pSce->pS_SP--;
    pSce->Data = pSce->Data + *(USHORT*)&pSce->Data[2];
    pSce->Ifel_ctr[pSce->Sub_ctr]--;
    return 1;
}

ULONG Endif(SCE_TASK* pSce)
{
    pSce->pS_SP--;
    pSce->Data += 2;
    pSce->Ifel_ctr[pSce->Sub_ctr]--;
    return 1;
}

ULONG Sleep(SCE_TASK* pSce)
{
    LONG sub;                       // Sub_ctr
    UCHAR* pData;                   // the opcode
    SCHAR loop;                     // new loop depth

    pData = pSce->Data;
    sub = pSce->Sub_ctr;
    pSce->Data = pData + 1;
    loop = ++pSce->Loop_ctr[sub];
    pSce->Lcnt[sub][loop] = *(USHORT*)&pData[2];
    return 1;
}

ULONG Sleeping(SCE_TASK* pSce)
{
    LONG sub;                       // Sub_ctr

    sub = pSce->Sub_ctr;
    // the shift keeps the low 16 bits: the test is for the halfword counter reaching 0
    if ((--pSce->Lcnt[sub][pSce->Loop_ctr[sub]] << 16) == 0)
    {
        pSce->Data += 3;
        pSce->Loop_ctr[sub]--;
    }
    return 2;
}

ULONG Wsleep(SCE_TASK* pSce)
{
    pSce->Loop_ctr[pSce->Sub_ctr]++;
    pSce->Data++;
    return 1;
}

ULONG Wsleeping(SCE_TASK* pSce)
{
    if (Flg_ck(&G.Status_flg, STAT_XA_VOICE_NO) == 0 && (Moji.Mess_flg & MESS_FLG_ACTIVE) == 0)
    {
        pSce->Data++;
        pSce->Loop_ctr[pSce->Sub_ctr]--;
    }
    return 2;
}

ULONG For(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    UCHAR* pData;                   // the opcode, then the loop start
    INT loop;                       // new loop depth
    INT len;                        // offset from the loop start to its exit
    INT cnt;                        // loop count

    sub = pSce->Sub_ctr;
    pData = pSce->Data;
    loop = ++pSce->Loop_ctr[sub];
    len = *(SHORT*)&pData[2];
    cnt = *(USHORT*)&pData[4];
    pData += 6;
    pSce->Lcnt[sub][loop] = cnt;
    pSce->Data = pData;
    pSce->Lbreak[sub][loop] = pData + len;
    pSce->Lstack[sub][loop] = pData;
    pSce->Loop_if_class[sub][loop] = pSce->Ifel_ctr[sub];
    return 1;
}

ULONG For2(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    UCHAR* pData;                   // the opcode, then the loop start
    INT loop;                       // new loop depth
    INT len;                        // offset from the loop start to its exit
    INT no;                         // script variable that holds the count

    sub = pSce->Sub_ctr;
    pData = pSce->Data;
    loop = ++pSce->Loop_ctr[sub];
    len = *(SHORT*)&pData[2];
    no = pData[5];
    pData += 6;
    pSce->Lcnt[sub][loop] = (&G.SaveData.F_atari)[no];
    pSce->Data = pData;
    pSce->Lbreak[sub][loop] = pData + len;
    pSce->Lstack[sub][loop] = pData;
    pSce->Loop_if_class[sub][loop] = pSce->Ifel_ctr[sub];
    return 1;
}

ULONG Next(SCE_TASK* pSce)
{
    LONG sub;                       // Sub_ctr
    LONG loop;                      // loop depth

    sub = pSce->Sub_ctr;
    loop = pSce->Loop_ctr[sub];
    if ((--pSce->Lcnt[sub][loop] << 16) != 0)
    {
        pSce->Data = pSce->Lstack[sub][loop];
    }
    else
    {
        pSce->Data += 2;
        pSce->Loop_ctr[sub]--;
    }
    return 1;
}

ULONG While(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    INT loop;                       // new loop depth
    UCHAR* pData;                   // script read position
    UCHAR* pEnd;                    // end of the condition
    ULONG ret;                      // the exit offset first, then the condition's value
    ULONG r;                        // value of one further condition opcode
    USHORT op;                      // halfword operator: 0 = and, else or

    sub = pSce->Sub_ctr;
    pData = pSce->Data;
    loop = ++pSce->Loop_ctr[sub];
    ret = *(SHORT*)&pData[2];
    pSce->Lstack[sub][loop] = pData;
    pData += 4;
    pSce->Data = pData;
    pSce->Lbreak[sub][loop] = pData + ret;
    pSce->Loop_if_class[sub][loop] = pSce->Ifel_ctr[sub];
    // byte [1] of this record is the length of the condition; the evaluation that follows is
    // the same as While_main's
    pEnd = pData + pData[-3];
    ret = Sce_jmp_tbl[*pData](pSce);
    pData = pSce->Data;
    while (pData != pEnd)
    {
        op = *(USHORT*)pData;
        pData += 2;
        pSce->Data = pData;
        r = Sce_jmp_tbl[*pData](pSce);
        pData = pSce->Data;
        if (op != 0)
        {
            ret |= r;
        }
        else
        {
            ret &= r;
        }
    }
    if (ret != 0)
    {
        return 1;
    }
    else
    {
        pSce->Data = pSce->Lbreak[sub][loop];
        pSce->Loop_ctr[sub]--;
        return 1;
    }
}

ULONG Ewhile(SCE_TASK* pSce)
{
    LONG sub;                       // Sub_ctr

    sub = pSce->Sub_ctr;
    pSce->Data = pSce->Lstack[sub][pSce->Loop_ctr[sub]];
    pSce->Loop_ctr[sub]--;
    return 1;
}

ULONG Do(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    UCHAR* pData;                   // the opcode, then the loop start
    INT loop;                       // new loop depth
    INT len;                        // offset from the loop start to its exit

    sub = pSce->Sub_ctr;
    pData = pSce->Data;
    loop = ++pSce->Loop_ctr[sub];
    len = *(SHORT*)&pData[2];
    pData += 4;
    pSce->Data = pData;
    pSce->Lstack[sub][loop] = pData;
    pSce->Lbreak[sub][loop] = pData + len;
    pSce->Loop_if_class[sub][loop] = pSce->Ifel_ctr[sub];
    return 1;
}

ULONG Edwhile(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    UCHAR* pCmd;                    // the opcode
    UCHAR* pData;                   // start of the condition

    pCmd = pSce->Data;
    pData = pCmd + 2;
    pSce->Data = pData;
    sub = pSce->Sub_ctr;
    if (While_main(pSce, pData, pCmd[1]) != 0)
    {
        pSce->Data = pSce->Lstack[sub][pSce->Loop_ctr[sub]];
        return 1;
    }
    else
    {
        pSce->Loop_ctr[sub]--;
        return 1;
    }
}

ULONG Switch(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    INT loop;                       // new loop depth
    INT no;                         // script variable switched on
    INT len;                        // length of the switch, then of one case
    INT val;                        // the variable's value
    INT v;                          // a case's value
    UCHAR* pData;                   // script read position

    sub = pSce->Sub_ctr;
    pData = pSce->Data;
    len = *(USHORT*)&pData[2];
    no = pData[1];
    pData += 4;
    loop = ++pSce->Loop_ctr[sub];
    pSce->Lbreak[sub][loop] = pData + len;
    pSce->Loop_if_class[sub][loop] = pSce->Ifel_ctr[sub];
    // script variable n is the halfword n places after F_atari, here and in the handlers below
    val = (&G.SaveData.F_atari)[no];
    while (1)
    {
        // opcode 0x15, Default: no case matched, so run from here
        if (*pData == 0x15)
        {
            pData += 2;
            break;
        }
        // opcode 0x16, Eswitch: nothing to run, so drop the level just opened
        if (*pData == 0x16)
        {
            pSce->Loop_ctr[sub]--;
            pData += 2;
            break;
        }
        len = *(USHORT*)&pData[2];
        v = *(SHORT*)&pData[4];
        pData += 6;
        if (val == v)
        {
            break;
        }
        pData += len;
    }
    pSce->Data = pData;
    return 1;
}

ULONG Case(SCE_TASK* pSce)
{
    pSce->Data += 6;
    return 1;
}

ULONG Default(SCE_TASK* pSce)
{
    pSce->Data += 2;
    return 1;
}

ULONG Eswitch(SCE_TASK* pSce)
{
    pSce->Loop_ctr[pSce->Sub_ctr]--;
    pSce->Data += 2;
    return 1;
}

ULONG Goto(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    UCHAR* pData;                   // the opcode
    UCHAR ifel;                     // if depth of the target
    UCHAR loop;                     // loop depth of the target
    INT ofs;                        // jump offset

    sub = pSce->Sub_ctr;
    pData = pSce->Data;
    ifel = pData[1];
    loop = pData[2];
    ofs = *(SHORT*)&pData[4];
    pSce->Ifel_ctr[sub] = ifel;
    // ifel is unsigned: a depth byte of 0xFF would count as 255 here, not -1
    pSce->pS_SP = &pSce->Stack[sub][ifel + 1];
    pSce->Loop_ctr[sub] = loop;
    pSce->Data = pData + ofs;
    return 1;
}

ULONG Gosub(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr, then the new depth
    INT no;                         // event number
    UCHAR* pData;                   // the opcode, then the script start

    pData = pSce->Data;
    sub = pSce->Sub_ctr;
    no = pData[1];
    pData += 2;
    pSce->Ret_addr[sub] = pData;
    sub++;
    pSce->Ifel_ctr[sub] = -1;
    pSce->Loop_ctr[sub] = -1;
    pSce->pS_SP = pSce->Stack[sub];
    pData = Sce.pCScd;
    pSce->Data = pData + ((USHORT*)pData)[no];
    pSce->Sub_ctr = sub;
    return 1;
}

ULONG Return(SCE_TASK* pSce)
{
    INT sub;                        // the caller's depth

    sub = --pSce->Sub_ctr;
    pSce->Data = pSce->Ret_addr[sub];
    pSce->pS_SP = &pSce->Stack[sub][pSce->Ifel_ctr[sub] + 1];
    return 1;
}

ULONG Break(SCE_TASK* pSce)
{
    INT sub;                        // Sub_ctr
    INT loop;                       // loop depth

    sub = pSce->Sub_ctr;
    loop = pSce->Loop_ctr[sub];
    pSce->Data = pSce->Lbreak[sub][loop];
    pSce->Ifel_ctr[sub] = pSce->Loop_if_class[sub][loop];
    pSce->Loop_ctr[sub] = (UCHAR)loop - 1;
    return 1;
}

ULONG Ck(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    INT no;                         // flag array number
    INT sel;                        // bit number (low byte); a zero high byte inverts the result

    pData = pSce->Data;
    no = pData[1];
    sel = *(USHORT*)&pData[2];
    pSce->Data = pData + 4;
    return ((Flg_addr[no][(sel & 0xFF) >> 5] & (0x80000000 >> (sel & 0x1F))) != 0) ^ ((sel >> 8) == 0);
}

ULONG Ck2(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    INT sel;                        // variable number (low byte) and invert selector (high byte)
    INT no;                         // flag array number
    SHORT bit;                      // the variable's value; only selects the flag word

    pData = pSce->Data;
    sel = *(USHORT*)&pData[2];
    no = pData[1];
    bit = (&G.SaveData.F_atari)[sel & 0xFF];
    pSce->Data = pData + 4;
    return ((Flg_addr[no][bit >> 5] & (0x80000000 >> (sel & 0x1F))) != 0) ^ ((sel >> 8) == 0);
}

ULONG Set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    UCHAR no;                       // flag array number
    INT bit;                        // bit number
    INT op;                         // 0 clear, 1 set, 7 toggle
    ULONG* pFlg;                    // flag word holding the bit
    ULONG top = 0x80000000;         // the top bit, shifted down to the flag's bit
    LONG sh;                        // bit number within the word

    pData = pSce->Data;
    no = pData[1];
    bit = pData[2];
    op = pData[3];
    pSce->Data = pData + 4;
    pFlg = Flg_addr[no] + (bit >> 5);
    sh = bit & 0x1F;
    switch (op)
    {
    case 0:    // clear
        *pFlg &= ~(top >> sh);
        return 1;
    case 1:    // set
        *pFlg |= top >> sh;
        return 1;
    case 7:    // toggle
        *pFlg ^= top >> sh;
        return 1;
    }
    return 1;
}

ULONG Set2(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    INT no;                         // flag array number
    INT var;                        // script variable holding the bit number
    INT op;                         // 0 clear, 1 set, 7 toggle
    ULONG* pFlg;                    // flag word holding the bit
    ULONG top = 0x80000000;         // the top bit, shifted down to the flag's bit
    INT bit;                        // bit number
    INT sh;                         // bit number within the word

    pData = pSce->Data;
    var = pData[2];
    no = pData[1];
    op = pData[3];
    bit = (&G.SaveData.F_atari)[var];
    pSce->Data = pData + 4;
    pFlg = Flg_addr[no] + (bit >> 5);
    sh = bit & 0x1F;
    switch (op)
    {
    case 0:
        *pFlg &= ~(top >> sh);
        return 1;
    case 1:
        *pFlg |= top >> sh;
        return 1;
    case 7:
        *pFlg ^= top >> sh;
        return 1;
    }
    return 1;
}

ULONG Cmp(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ULONG word;                     // variable number (low byte) and comparison (high byte)
    INT val;                        // constant compared with
    INT var;                        // the variable's value

    pData = pSce->Data;
    word = *(USHORT*)&pData[2];
    val = *(SHORT*)&pData[4];
    pSce->Data = pData + 6;
    var = (&G.SaveData.F_atari)[word & 0xFF];
    switch (word >> 8)
    {
    case CMP_EQ:
        return var == val;
    case CMP_GT:
        return var > val;
    case CMP_GE:
        return var >= val;
    case CMP_LT:
        return var < val;
    case CMP_LE:
        return var <= val;
    case CMP_NE:
        return var != val;
    case CMP_AND:
        return (var & val) != 0;
    }
}

ULONG Save(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    UCHAR no;                       // script variable
    INT val;                        // constant stored

    pData = pSce->Data;
    no = pData[1];
    val = *(SHORT*)&pData[2];
    pSce->Data = pData + 4;
    (&G.SaveData.F_atari)[no] = val;
    return 1;
}

ULONG Copy(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    UCHAR dst;                      // destination variable
    UCHAR src;                      // source variable

    pData = pSce->Data;
    dst = pData[1];
    src = pData[2];
    pSce->Data = pData + 3;
    (&G.SaveData.F_atari)[dst] = (&G.SaveData.F_atari)[src];
    return 1;
}

ULONG Calc(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    USHORT word;                    // operator (low byte) and variable number (high byte)
    INT val;                        // constant operand

    pData = pSce->Data;
    word = *(USHORT*)&pData[2];
    val = *(SHORT*)&pData[4];
    pSce->Data = pData + 6;
    Calc_branch(word & 0xFF, &(&G.SaveData.F_atari)[word >> 8], val);
    return 1;
}

ULONG Calc2(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    INT op;                         // operator
    INT dst;                        // destination variable
    INT val;                        // value of the source variable

    pData = pSce->Data;
    op = pData[1];
    dst = pData[2];
    val = (&G.SaveData.F_atari)[pData[3]];
    pSce->Data = pData + 4;
    Calc_branch(op, &(&G.SaveData.F_atari)[dst], val);
    return 1;
}

VOID Calc_branch(ULONG Exp, SHORT* Ans, LONG Num)
{
    LONG val;                       // result to store

    switch (Exp)
    {
    // multiply, divide and remainder store at once; the others leave the result in val
    case CALC_ADD:
        val = (USHORT)*Ans + Num;
        break;
    case CALC_SUB:
        val = (USHORT)*Ans - Num;
        break;
    case CALC_MUL:
        *Ans = *Ans * Num;
        return;
    case CALC_DIV:
        *Ans = *Ans / Num;
        return;
    case CALC_MOD:
        *Ans = *Ans % Num;
        return;
    case CALC_OR:
        val = (USHORT)*Ans | Num;
        break;
    case CALC_AND:
        val = (USHORT)*Ans & Num;
        break;
    case CALC_XOR:
        val = (USHORT)*Ans ^ Num;
        break;
    case CALC_NOT:
        val = ~(USHORT)*Ans;
        break;
    case CALC_SL:
        val = (USHORT)*Ans << Num;
        break;
    case CALC_SR_16BIT:
        val = (USHORT)*Ans >> Num;
        break;
    case CALC_SR_32BIT:
        val = *Ans >> Num;
        break;
    default:
        return;
    }
    *Ans = val;
}

ULONG Sce_rnd(SCE_TASK* pSce)
{
    pSce->Data++;
    Sce_rnd_set();
    return 1;
}

ULONG Cut_chg(SCE_TASK* pSce)
{
    ULONG no;                       // new cut number

    no = pSce->Data[1];
    G.Status_flg |= STAT_CAM_LOCK;
    Sce.Cut_old = G.SaveData.Cut_no;
    G.SaveData.Cut_no_old = G.SaveData.Cut_no;
    Main.Bg_chg_flg = 1;
    G.SaveData.Cut_no = no;
    Cut_change(no);
    pSce->Data += 2;
    return 1;
}

ULONG Cut_old(SCE_TASK* pSce)
{
    ULONG no;                       // the previous cut

    no = Sce.Cut_old;
    Main.Bg_chg_flg = 1;
    G.SaveData.Cut_no_old = G.SaveData.Cut_no;
    G.SaveData.Cut_no = no;
    Cut_change(no);
    G.Status_flg &= ~STAT_CAM_LOCK;
    pSce->Data++;
    return 1;
}

ULONG Cut_auto(SCE_TASK* pSce)
{
    if (pSce->Data[1] == 1)
    {
        G.Status_flg &= ~STAT_CAM_LOCK;
    }
    else
    {
        G.Status_flg |= STAT_CAM_LOCK;
    }
    pSce->Data += 2;
    return 1;
}

ULONG Cut_replace(SCE_TASK* pSce)
{
    ULONG a;                        // first cut number
    ULONG b;                        // second cut number
    VCUT* pCut;                     // camera switch entry

    pCut = G.pRoom->pVcut;
    a = pSce->Data[1];
    b = pSce->Data[2];
    while (pCut->Fcut != 0xFF)
    {
        if (pCut->Fcut == a)
        {
            pCut->Fcut = b;
        }
        else if (pCut->Fcut == b)
        {
            pCut->Fcut = a;
        }
        if (pCut->Tcut == a)
        {
            pCut->Tcut = b;
        }
        else if (pCut->Tcut == b)
        {
            pCut->Tcut = a;
        }
        pCut++;
    }
    // true when Cccut_next was cut b's record, which the exchange has renamed to a: look cut b up
    // again. A record of cut a, now renamed to b, is left in place
    if (G.Cccut_next->Fcut == a)
    {
        Cut_change(b);
    }
    pSce->Data += 3;
    return 1;
}

ULONG Message_on(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    UCHAR no;                       // message number
    USHORT stop;                    // high half of Mess_set's stop mask

    pData = pSce->Data;
    no = pData[1];
    stop = *(USHORT*)&pData[2];
    pSce->Data = pData + 4;
    Mess_set(0, 0x300, no, stop << 16);
    return 1;
}

ULONG Aot_set(SCE_TASK* pSce)
{
    SCE_AOT** ppAot;                // the area table entry being set

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == 0)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    if (pSce->Data[3] & SCE_POINT4)
    {
        pSce->Data += 0x1C;
    }
    else
    {
        pSce->Data += 0x14;
    }
    return 1;
}

ULONG Door_aot_set(SCE_TASK* pSce)
{
    SCE_AOT** ppAot;                // the area table entry being set

    ppAot = &G.Sce_aot[pSce->Data[1]];
    if (*ppAot == 0)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pSce->Data + 2);
    if (pSce->Data[3] & SCE_POINT4)
    {
        pSce->Data += 0x28;
    }
    else
    {
        pSce->Data += 0x20;
    }
    return 1;
}

ULONG Item_aot_set(SCE_TASK* pSce)
{
    SCE_AOT** ppAot;                // the area table entry being set
    UCHAR* pData;                   // the opcode
    USHORT Flg_bit;                 // the item's flag number
    ULONG Om_no;                    // the item's object model

    pData = pSce->Data;
    // the item data follows the region, which is 8 bytes longer for a four-point area
    if (pData[3] & SCE_POINT4)
    {
        Flg_bit = *(USHORT*)(pData + 0x1A);
        Om_no = pData[0x1C];
        pSce->Data = pData + 0x1E;
    }
    else
    {
        Flg_bit = *(USHORT*)(pData + 0x12);
        Om_no = pData[0x14];
        pSce->Data = pData + 0x16;
    }
    ppAot = &G.Sce_aot[pData[1]];
    if (*ppAot == 0)
    {
        G.nSce_aot++;
    }
    *ppAot = (SCE_AOT*)(pData + 2);
    if (Flg_ck(Flg_addr[FLAG_ITEM], Flg_bit))
    {
        (*ppAot)->Id = SCE_NOTHING;
        Ob_model[Om_no].Be_flg = OM_SLOT_FREED;
    }
    return 1;
}

ULONG Aot_reset(SCE_TASK* pSce)
{
    SCE_AOT* pAot;                  // area record rewritten
    UCHAR* pData;                   // the opcode
    USHORT* pArg;                   // its three data halfwords
    ULONG Old;                      // its type byte, then the four-point bit

    pData = pSce->Data;
    pAot = G.Sce_aot[(SCHAR)pData[1]];
    Old = pAot->Type;
    pAot->Id = pData[2];
    Old &= SCE_POINT4;
    pAot->Type = Old + pData[3];
    if (Old)
    {
        pArg = (USHORT*)((UCHAR*)pAot + 0x14);
    }
    else
    {
        pArg = (USHORT*)((UCHAR*)pAot + 0xC);
    }
    pArg[0] = *(USHORT*)(pData + 4);
    pArg[1] = *(USHORT*)(pData + 6);
    pArg[2] = *(USHORT*)(pData + 8);
    pSce->Data = pData + 10;
    return 1;
}

ULONG Aot_on(SCE_TASK* pSce)
{
    SCE_AOT* pAot;                  // area record
    UCHAR* pArg;                    // its handler data

    pAot = G.Sce_aot[pSce->Data[1]];
    if (pAot->Type & SCE_POINT4)
    {
        pArg = (UCHAR*)pAot + 0x14;
    }
    else
    {
        pArg = (UCHAR*)pAot + 0xC;
    }
    Sce_at_jump_tbl[pAot->Id](pArg);
    pSce->Data += 2;
    return 1;
}

ULONG Map_aot_set(SCE_TASK* pSce)
{
    UCHAR* p;                       // the opcode, stepped to the record number
    ULONG No;                       // record number

    p = pSce->Data;
    p++;
    No = *p;
    Map_aot_ary[No] = (MAP_AOT*)(pSce->Data + 2);
    Map_aot_ctr++;
    pSce->Data += 0x12;
    return 1;
}

ULONG Aot_reset2(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    MAP_AOT* pRec;                  // record rewritten

    pData = pSce->Data;
    pRec = Map_aot_ary[(SCHAR)pData[1]];
    pRec->Type = pData[2];
    pRec->unk01 = pData[3];
    pRec->Data[0] = *(USHORT*)(pData + 4);
    pRec->Data[1] = *(USHORT*)(pData + 6);
    pRec->Data[2] = *(USHORT*)(pData + 8);
    pSce->Data = pData + 10;
    return 1;
}

ULONG Obj_model_set(SCE_TASK* pSce)
{
    OBJ_MODEL_WORK* pOm;            // object work being set up
    UCHAR* pData;                   // the opcode
    ULONG Om_no;                    // object number
    ULONG Sup_flg;                  // parent selector: bits 6-7 the kind, rest the number
    ULONG* pTmd;                    // the room model's TMD

    // Mem[0] and, at the end, Mem[5] count the free work that object models use, for the debug
    // display
    DbgMenu_wk.Mem[0] = (ULONG)G.pFree_work;
    pData = pSce->Data;
    Om_no = pData[1];
    pOm = &Ob_model[Om_no];
    pOm->Id = pData[2];
    pOm->Type = pData[3];
    pOm->nFloor = pData[4];
    Sup_flg = pData[5];
    if (pOm->Be_flg)
    {
        pOm->Be_flg = 0;
    }
    else
    {
        pOm->Be_flg = (SHORT)(*(USHORT*)(pData + 6) | OM_ENABLED);
    }
    pOm->Attribute = *(SHORT*)(pData + 8);
    pOm->M.t[0] = *(SHORT*)(pData + 0xA);
    pOm->M.t[1] = *(SHORT*)(pData + 0xC);
    pOm->M.t[2] = *(SHORT*)(pData + 0xE);
    pOm->Cdir.vx = *(USHORT*)(pData + 0x10);
    pOm->Cdir.vy = *(USHORT*)(pData + 0x12);
    pOm->Cdir.vz = *(USHORT*)(pData + 0x14);
    pOm->pAt_size = (AT_SIZE*)(pData + 0x16);
    // bits 6-7 of the parent byte give the kind; for an enemy or object, taking the kind's value
    // from the whole byte leaves the number
    switch (Sup_flg & 0xC0)
    {
    case SUPER_WORK_TYPE_IDMATRIX:
        pOm->pSuper = &GsIDMATRIX;
        break;
    case SUPER_WORK_TYPE_PLAYER:
        pOm->pSuper = (MATRIX*)G.Player.M;
        break;
    case SUPER_WORK_TYPE_ENEMY:
        pOm->pSuper = (MATRIX*)G.Enemy[Sup_flg - SUPER_WORK_TYPE_ENEMY].M;
        break;
    case SUPER_WORK_TYPE_OBJECT:
        pOm->pSuper = &Ob_model[Sup_flg - SUPER_WORK_TYPE_OBJECT].Workm;
        break;
    }
    pSce->Data = pData + 0x22;
    pTmd = G.pRoom->pOmodel[Om_no].Tmd_adr;
    // an address equal to the room's own is a file offset of 0: no model
    if (pTmd != (ULONG*)G.pRoom)
    {
        Om_init(Om_no, pTmd);
    }
    DbgMenu_wk.Mem[5] += G.pFree_work - (UCHAR*)DbgMenu_wk.Mem[0];
    return 1;
}

ULONG Super_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ENEMY_WORK* pW;                 // the script's work
    ULONG Sup_val;                  // parent selector: bits 6-7 the kind, rest the number
    UCHAR Sup_no;                   // bit 7: parent to a body part, bits 0-6 its number

    // (G.Enemy - SUPER_WORK_TYPE_ENEMY)[Sup_val] below is G.Enemy[Sup_val - 0x80], the enemy
    // that bits 0-5 number
    pData = pSce->Data;
    pW = pSce->pWork;
    Sup_val = pData[2];
    Sup_no = pData[3];
    switch (Sup_val & 0xC0)
    {
    case SUPER_WORK_TYPE_IDMATRIX:
        pW->pSuper = &GsIDMATRIX;
        break;
    case SUPER_WORK_TYPE_PLAYER:
        if (Sup_no & SUPER_SUB_PART)
        {
            pW->pSuper = &G.Player.pSin_parts_ptr[Sup_no & 0x7F].Workm;
        }
        else
        {
            pW->pSuper = (MATRIX*)G.Player.M;
        }
        break;
    case SUPER_WORK_TYPE_ENEMY:
        if (Sup_no & SUPER_SUB_PART)
        {
            pW->pSuper = &(G.Enemy - SUPER_WORK_TYPE_ENEMY)[Sup_val].pSin_parts_ptr[Sup_no & 0x7F].Workm;
        }
        else
        {
            pW->pSuper = (MATRIX*)(G.Enemy - SUPER_WORK_TYPE_ENEMY)[Sup_val].M;
        }
        break;
    case SUPER_WORK_TYPE_OBJECT:
        pW->pSuper = &Ob_model[Sup_val - SUPER_WORK_TYPE_OBJECT].Workm;
        break;
    }
    pW->Pos_x = *(SHORT*)(pData + 4);
    pW->Pos_y = *(SHORT*)(pData + 6);
    pW->Pos_z = *(SHORT*)(pData + 8);
    pW->Cdir_x = *(USHORT*)(pData + 0xA);
    pW->Cdir_y = *(USHORT*)(pData + 0xC);
    pW->Cdir_z = *(USHORT*)(pData + 0xE);
    pSce->Data = pData + 0x10;
    return 1;
}

ULONG Super_reset(SCE_TASK* pSce)
{
    ENEMY_WORK* pW;                 // the script's work
    UCHAR* pData;                   // the opcode
    LONG x;                         // world x
    LONG y;                         // world y
    LONG z;                         // world z

    pW = pSce->pWork;
    pData = pSce->Data;
    x = pW->Workm.t[0];
    y = pW->Workm.t[1];
    z = pW->Workm.t[2];
    pW->pSuper = &GsIDMATRIX;
    pW->Pos_x = x;
    pW->Pos_y = y;
    pW->Pos_z = z;
    pW->Cdir_x = *(USHORT*)(pData + 2);
    pW->Cdir_y = *(USHORT*)(pData + 4);
    pW->Cdir_z = *(USHORT*)(pData + 6);
    pSce->Data = pData + 8;
    return 1;
}

ULONG Work_set(SCE_TASK* pSce)
{
    ULONG* p;                       // Spd, as words
    UCHAR* pData;                   // the opcode
    ULONG D0;                       // loop count, then the work kind
    ULONG D1;                       // work number

    // clear the 12 halfwords of Spd, two at a time
    p = (ULONG*)pSce->Spd;
    for (D0 = 6; D0 != 0; D0--)
    {
        *p++ = 0;
    }
    pData = pSce->Data;
    D0 = pData[1];
    D1 = pData[2];
    pSce->Data = pData + 3;
    switch (D0)
    {
    case WORK_TYPE_PLAYER:
        pSce->pWork = (ENEMY_WORK*)&G.Player;
        break;
    case WORK_TYPE_ENEMY:
        pSce->pWork = &G.Enemy[D1];
        break;
    case WORK_TYPE_OBJECT:
        pSce->pWork = (ENEMY_WORK*)&Ob_model[D1];
        break;
    case WORK_TYPE_DOOR:
        pSce->pWork = (ENEMY_WORK*)pDwork[D1];
        break;
    }
    return 1;
}

ULONG Work_set2(SCE_TASK* pSce)
{
    ULONG* p;                       // Spd, as words
    UCHAR* pData;                   // the opcode
    ULONG D0;                       // loop count, then the work kind
    LONG D1;                        // work number

    p = (ULONG*)pSce->Spd;
    for (D0 = 6; D0 != 0; D0--)
    {
        *p++ = 0;
    }
    pData = pSce->Data;
    D1 = (&G.SaveData.F_atari)[pData[2]];
    D0 = pData[1];
    pSce->Data = pData + 3;
    switch (D0)
    {
    case WORK_TYPE_PLAYER:
        pSce->pWork = (ENEMY_WORK*)&G.Player;
        break;
    case WORK_TYPE_ENEMY:
        pSce->pWork = &G.Enemy[D1];
        break;
    case WORK_TYPE_OBJECT:
        pSce->pWork = (ENEMY_WORK*)&Ob_model[D1];
        break;
    case WORK_TYPE_DOOR:
        pSce->pWork = (ENEMY_WORK*)pDwork[D1];
        break;
    }
    return 1;
}

ULONG Speed_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    UCHAR No;                       // Spd entry
    USHORT Val;                     // value stored

    pData = pSce->Data;
    No = pData[1];
    Val = *(USHORT*)(pData + 2);
    pSce->Data = pData + 4;
    pSce->Spd[No] = Val;
    return 1;
}

ULONG Add_speed(SCE_TASK* pSce)
{
    ENEMY_WORK* pW;                 // the script's work

    pW = pSce->pWork;
    pW->Pos_x += pSce->Spd[SPEED_SPD_X];
    pW->Pos_y += pSce->Spd[SPEED_SPD_Y];
    pW->Pos_z += pSce->Spd[SPEED_SPD_Z];
    pW->Cdir_x += pSce->Spd[SPEED_DSPD_X];
    pW->Cdir_y += pSce->Spd[SPEED_DSPD_Y];
    pW->Cdir_z += pSce->Spd[SPEED_DSPD_Z];
    pSce->Data++;
    return 1;
}

ULONG Add_aspeed(SCE_TASK* pSce)
{
    pSce->Spd[SPEED_SPD_X] += pSce->Spd[SPEED_ASPD_X];
    pSce->Spd[SPEED_SPD_Y] += pSce->Spd[SPEED_ASPD_Y];
    pSce->Spd[SPEED_SPD_Z] += pSce->Spd[SPEED_ASPD_Z];
    pSce->Spd[SPEED_DSPD_X] += pSce->Spd[SPEED_ADSPD_X];
    pSce->Spd[SPEED_DSPD_Y] += pSce->Spd[SPEED_ADSPD_Y];
    pSce->Spd[SPEED_DSPD_Z] += pSce->Spd[SPEED_ADSPD_Z];
    pSce->Data++;
    return 1;
}

ULONG Pos_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ENEMY_WORK* pW;                 // the script's work

    pData = pSce->Data;
    pW = pSce->pWork;
    pW->Pos_x = *(SHORT*)(pData + 2);
    pW->Pos_y = *(SHORT*)(pData + 4);
    pW->Pos_z = *(SHORT*)(pData + 6);
    pSce->Data = pData + 8;
    return 1;
}

ULONG Dir_set(SCE_TASK* pSce)
{
    UCHAR* pData;                   // the opcode
    ENEMY_WORK* pW;                 // the script's work

    pData = pSce->Data;
    pW = pSce->pWork;
    pW->Cdir_x = *(USHORT*)(pData + 2);
    pW->Cdir_y = *(USHORT*)(pData + 4);
    pW->Cdir_z = *(USHORT*)(pData + 6);
    pSce->Data = pData + 8;
    return 1;
}

ULONG Member_set(SCE_TASK* pSce)
{
    Member_set_branch(pSce->pWork, pSce->Data[1], *(SHORT*)(pSce->Data + 2));
    pSce->Data += 4;
    return 1;
}

ULONG Member_set2(SCE_TASK* pSce)
{
    Member_set_branch(pSce->pWork, pSce->Data[1], (&G.SaveData.F_atari)[pSce->Data[2]]);
    pSce->Data += 3;
    return 1;
}

VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG Num)
{
    switch (Member)
    {
    case MEMBER_POS_X: pW->Pos_x = Num; break;
    case MEMBER_POS_Y: pW->Pos_y = Num; break;
    case MEMBER_POS_Z: pW->Pos_z = Num; break;
    case MEMBER_CDIR_X: pW->Cdir_x = Num; break;
    case MEMBER_CDIR_Y: pW->Cdir_y = Num; break;
    case MEMBER_CDIR_Z: pW->Cdir_z = Num; break;
    case MEMBER_BE_FLG: pW->Be_flg = Num; break;
    case MEMBER_WORK_NO: *(ULONG*)&pW->Work_no = Num; break;
    case MEMBER_ROUTINE0: pW->Routine_0 = Num; break;
    case MEMBER_ROUTINE1: pW->Routine_1 = Num; break;
    case MEMBER_ROUTINE2: pW->Routine_2 = Num; break;
    case MEMBER_ROUTINE3: pW->Routine_3 = Num; break;
    case MEMBER_TYPE: pW->Type = Num; break;
    case MEMBER_ID: pW->Id = Num; break;
    case MEMBER_AT_OBJ_NO: pW->At_obj_no = Num; break;
    case MEMBER_AT_SCE_NO: pW->At_sce_no = Num; break;
    case MEMBER_SCE_FLAG: pW->Sce_flg = Num; break;
    case MEMBER_STATUS_FLAG: pW->Status_flg = Num; break;
    case MEMBER_NFLOOR: pW->nFloor = Num; break;
    case MEMBER_GROUND: pW->Ground = Num; break;
    }
}

ULONG Member_copy(SCE_TASK* pSce)
{
    SCHAR* pData;                   // the opcode
    LONG Dst;                       // destination variable
    LONG Member;                    // member number

    pData = (SCHAR*)pSce->Data;
    Dst = pData[1];
    Member = pData[2];
    pSce->Data = (UCHAR*)(pData + 3);
    (&G.SaveData.F_atari)[Dst] = Load_member_branch(pSce->pWork, Member);
    return 1;
}

ULONG Member_cmp(SCE_TASK* pSce)
{
    INT Cmp_word;                   // member number (low byte) and comparison (high byte)
    INT Val;                        // constant compared with
    INT Mem;                        // the member's value
    UCHAR* pData;                   // the opcode

    pData = pSce->Data;
    Cmp_word = *(USHORT*)(pData + 2);
    Val = *(SHORT*)(pData + 4);
    pSce->Data = pData + 6;
    Mem = Load_member_branch(pSce->pWork, Cmp_word & 0xFF);
    switch (Cmp_word >> 8)
    {
    case CMP_EQ: return Mem == Val;
    case CMP_GT: return Mem > Val;
    case CMP_GE: return Mem >= Val;
    case CMP_LT: return Mem < Val;
    case CMP_LE: return Mem <= Val;
    case CMP_NE: return Mem != Val;
    case CMP_AND: return (Mem & Val) != 0;
    }
}

LONG Load_member_branch(ENEMY_WORK* pW, ULONG Member)
{
    switch (Member)
    {
    case MEMBER_POS_X: return pW->Pos_x;
    case MEMBER_POS_Y: return pW->Pos_y;
    case MEMBER_POS_Z: return pW->Pos_z;
    case MEMBER_CDIR_X: return pW->Cdir_x;
    case MEMBER_CDIR_Y: return pW->Cdir_y;
    case MEMBER_CDIR_Z: return pW->Cdir_z;
    case MEMBER_BE_FLG: return pW->Be_flg;
    case MEMBER_WORK_NO: return *(ULONG*)&pW->Work_no;
    case MEMBER_ROUTINE0: return pW->Routine_0;
    case MEMBER_ROUTINE1: return pW->Routine_1;
    case MEMBER_ROUTINE2: return pW->Routine_2;
    case MEMBER_ROUTINE3: return pW->Routine_3;
    case MEMBER_TYPE: return pW->Type;
    case MEMBER_ID: return pW->Id;
    case MEMBER_AT_OBJ_NO: return pW->At_obj_no;
    case MEMBER_AT_SCE_NO: return pW->At_sce_no;
    case MEMBER_SCE_FLAG: return pW->Sce_flg;
    case MEMBER_STATUS_FLAG: return pW->Status_flg;
    case MEMBER_NFLOOR: return pW->nFloor;
    case MEMBER_GROUND: return pW->Ground;
    }
}

ULONG Member_calc(SCE_TASK* pSce)
{
    USHORT Cmd;                     // operator (low byte) and member number (high byte)
    LONG Imm;                       // constant operand

    Cmd = *(USHORT*)(pSce->Data + 2);
    Imm = *(SHORT*)(pSce->Data + 4);
    Calc_branch(Cmd & 0xFF, Load_member_addr_branch(pSce->pWork, Cmd >> 8), Imm);
    pSce->Data += 6;
    return 1;
}

ULONG Member_calc2(SCE_TASK* pSce)
{
    SHORT* pAns;                    // address of the member

    pAns = Load_member_addr_branch(pSce->pWork, pSce->Data[2]);
    Calc_branch(pSce->Data[1], pAns, (&G.SaveData.F_atari)[pSce->Data[3]]);
    pSce->Data += 4;
    return 1;
}

SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member)
{
    switch (Member)
    {
    case MEMBER_POS_X: return (SHORT*)&pW->Pos_x;
    case MEMBER_POS_Y: return (SHORT*)&pW->Pos_y;
    case MEMBER_POS_Z: return (SHORT*)&pW->Pos_z;
    case MEMBER_CDIR_X: return &pW->Cdir_x;
    case MEMBER_CDIR_Y: return &pW->Cdir_y;
    case MEMBER_CDIR_Z: return &pW->Cdir_z;
    case MEMBER_BE_FLG: return (SHORT*)&pW->Be_flg;
    case MEMBER_WORK_NO: return (SHORT*)&pW->Work_no;
    case MEMBER_ROUTINE0: return (SHORT*)&pW->Routine_0;
    case MEMBER_ROUTINE1: return (SHORT*)&pW->Routine_1;
    case MEMBER_ROUTINE2: return (SHORT*)&pW->Routine_2;
    case MEMBER_ROUTINE3: return (SHORT*)&pW->Routine_3;
    case MEMBER_TYPE: return (SHORT*)&pW->Type;
    case MEMBER_ID: return (SHORT*)&pW->Id;
    case MEMBER_AT_OBJ_NO: return (SHORT*)&pW->At_obj_no;
    case MEMBER_AT_SCE_NO: return (SHORT*)&pW->At_sce_no;
    case MEMBER_SCE_FLAG: return (SHORT*)&pW->Sce_flg;
    case MEMBER_STATUS_FLAG: return (SHORT*)&pW->Status_flg;
    case MEMBER_NFLOOR: return (SHORT*)&pW->nFloor;
    case MEMBER_GROUND: return &pW->Ground;
    }
}
