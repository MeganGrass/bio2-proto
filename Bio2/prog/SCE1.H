/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE1.H
 */

#ifndef SCE1_H
#define SCE1_H

#include "DEF\TYPES.H"
#include "EM_SUB.H"
#include "SCE0.H"

// one area of the map screen, added by a script opcode and read by the map screen
struct tagMAP_AOT
{
    UCHAR Type;     // index into Map_aot_func_tbl
    UCHAR unk01;    // unknown
    SHORT X;        // rectangle on the map screen: left
    SHORT Y;        // top
    USHORT W;       // width
    USHORT H;       // height
    USHORT Data[3]; // handler data
};

// globals
extern ULONG* Flg_addr[];           // flag arrays addressed by Ck and Set
// Map_aot_set calls since the last reset; Map_aot_check visits this many used slots
extern ULONG Map_aot_ctr;
extern MAP_AOT* Map_aot_ary[32];    // map screen areas, by the number the script gives

// prototypes

/*
    steps over the opcode
 */
ULONG Break_point(SCE_TASK* pSce);

/*
    steps over the opcode
 */
ULONG Nop(SCE_TASK* pSce);

/*
    returns from a subroutine, or ends the task at the top level
 */
ULONG Evt_end(SCE_TASK* pSce);

/*
    steps over the opcode and yields
 */
ULONG Evt_next(SCE_TASK* pSce);

/*
    replaces the running event with another one
 */
ULONG Evt_chain(SCE_TASK* pSce);

/*
    starts another event: the task number is the second byte of the opcode, the
    event number the fourth
 */
ULONG Evt_exec(SCE_TASK* pSce);

/*
    stops the task that the second byte numbers
 */
ULONG Evt_kill(SCE_TASK* pSce);

/*
    opens an if block and pushes the address to go on at when it is left
 */
ULONG Ifel_ck(SCE_TASK* pSce);

/*
    leaves the if block, jumping over the else part
 */
ULONG Else_ck(SCE_TASK* pSce);

/*
    closes an if block
 */
ULONG Endif(SCE_TASK* pSce);

/*
    pushes a sleep counter on the loop stack, for the Sleeping opcode that follows
    to count down
 */
ULONG Sleep(SCE_TASK* pSce);

/*
    counts the sleep down and yields; at 0, steps past the opcode and drops the
    counter
 */
ULONG Sleeping(SCE_TASK* pSce);

/*
    pushes a loop level for the Wsleeping opcode that follows
 */
ULONG Wsleep(SCE_TASK* pSce);

/*
    yields; once STAT_XA_VOICE and MESS_FLG_ACTIVE are both clear, steps past
    the opcode and drops the loop level
 */
ULONG Wsleeping(SCE_TASK* pSce);

/*
    opens a loop with the count given in the script
 */
ULONG For(SCE_TASK* pSce);

/*
    opens a loop whose count is a script variable
 */
ULONG For2(SCE_TASK* pSce);

/*
    counts the for loop down and goes back to its start until the count runs out
 */
ULONG Next(SCE_TASK* pSce);

/*
    opens a while loop and tests its condition; a false condition skips the loop
 */
ULONG While(SCE_TASK* pSce);

/*
    goes back to the While opcode at the end of a while loop
 */
ULONG Ewhile(SCE_TASK* pSce);

/*
    opens a do loop, keeping its start and its exit
 */
ULONG Do(SCE_TASK* pSce);

/*
    tests the condition of a do loop and goes back to its start while it holds
 */
ULONG Edwhile(SCE_TASK* pSce);

/*
    compares a script variable with the cases that follow and goes on in the
    matching one, in the default, or past the end
 */
ULONG Switch(SCE_TASK* pSce);

/*
    steps over a case label
 */
ULONG Case(SCE_TASK* pSce);

/*
    steps over the default label
 */
ULONG Default(SCE_TASK* pSce);

/*
    closes a switch
 */
ULONG Eswitch(SCE_TASK* pSce);

/*
    jumps, setting the if and loop depths of the target
 */
ULONG Goto(SCE_TASK* pSce);

/*
    calls an event as a subroutine, one Sub_ctr level deeper
 */
ULONG Gosub(SCE_TASK* pSce);

/*
    returns from a subroutine
 */
ULONG Return(SCE_TASK* pSce);

/*
    leaves the innermost loop or switch
 */
ULONG Break(SCE_TASK* pSce);

/*
    tests a flag bit: the second byte is the array number, the halfword after it
    the bit number (low byte) and, when its high byte is 0, inverts the result
 */
ULONG Ck(SCE_TASK* pSce);

/*
    does what Ck does with a script variable: the variable's value selects the
    flag word, but the bit within the word is taken from the variable's number
    (the low 5 bits), not from its value
 */
ULONG Ck2(SCE_TASK* pSce);

/*
    clears (0), sets (1) or toggles (7) a flag bit
 */
ULONG Set(SCE_TASK* pSce);

/*
    does what Set does, with the bit number taken from a script variable
 */
ULONG Set2(SCE_TASK* pSce);

/*
    compares a script variable with a constant; no return value is set for an
    unknown operator
 */
ULONG Cmp(SCE_TASK* pSce);

/*
    stores a constant in a script variable
 */
ULONG Save(SCE_TASK* pSce);

/*
    copies one script variable to another
 */
ULONG Copy(SCE_TASK* pSce);

/*
    applies an operator to a script variable and a constant
 */
ULONG Calc(SCE_TASK* pSce);

/*
    applies an operator to two script variables
 */
ULONG Calc2(SCE_TASK* pSce);

/*
    applies operator Exp to *Ans with Num: add, subtract, multiply, divide,
    remainder, or, and, exclusive or, not and shifts. An unknown operator leaves
    *Ans unchanged
 */
VOID Calc_branch(ULONG Exp, SHORT* Ans, LONG Num);

/*
    steps the script random number
 */
ULONG Sce_rnd(SCE_TASK* pSce);

/*
    switches to another cut and sets STAT_CAM_LOCK, keeping the previous cut
 */
ULONG Cut_chg(SCE_TASK* pSce);

/*
    goes back to the cut that Cut_chg left and clears STAT_CAM_LOCK
 */
ULONG Cut_old(SCE_TASK* pSce);

/*
    clears STAT_CAM_LOCK when its operand is 1, and sets it otherwise
 */
ULONG Cut_auto(SCE_TASK* pSce);

/*
    exchanges two cut numbers in the room's camera switch table. When the record
    at G.Cccut_next then belongs to the first of them, changes to the second
 */
ULONG Cut_replace(SCE_TASK* pSce);

/*
    shows a message; the halfword of the opcode is the high half of the mask passed
    to Mess_set
 */
ULONG Message_on(SCE_TASK* pSce);

/*
    registers a script area record (four-point records are longer)
 */
ULONG Aot_set(SCE_TASK* pSce);

/*
    registers a door area record
 */
ULONG Door_aot_set(SCE_TASK* pSce);

/*
    registers an item area; when the item's flag is already set, disables it and
    its object model
 */
ULONG Item_aot_set(SCE_TASK* pSce);

/*
    rewrites the id, type and first three data halfwords of an area record
 */
ULONG Aot_reset(SCE_TASK* pSce);

/*
    runs the handler of an area record at once
 */
ULONG Aot_on(SCE_TASK* pSce);

/*
    adds a record to the map screen's area list
 */
ULONG Map_aot_set(SCE_TASK* pSce);

/*
    rewrites the first two bytes and three data halfwords of a map area record
 */
ULONG Aot_reset2(SCE_TASK* pSce);

/*
    sets up one room object model from the script record. When the slot's Be_flg
    is not 0 it is cleared; else it takes the record's bits and OM_ENABLED. The
    other members are set either way. Om_init is skipped when the room's TMD
    offset for the object is 0
 */
ULONG Obj_model_set(SCE_TASK* pSce);

/*
    parents the script's work to the world, the player, an enemy or an object, and
    places it
 */
ULONG Super_set(SCE_TASK* pSce);

/*
    detaches the script's work from its parent, keeping its world position, and
    takes its angles from the record
 */
ULONG Super_reset(SCE_TASK* pSce);

/*
    clears all 12 speed values and selects the work that the script drives
 */
ULONG Work_set(SCE_TASK* pSce);

/*
    does what Work_set does, with the number taken from a script variable
 */
ULONG Work_set2(SCE_TASK* pSce);

/*
    sets one speed value
 */
ULONG Speed_set(SCE_TASK* pSce);

/*
    adds the speeds to the position and angle of the work
 */
ULONG Add_speed(SCE_TASK* pSce);

/*
    adds the accelerations to the speeds
 */
ULONG Add_aspeed(SCE_TASK* pSce);

/*
    places the work
 */
ULONG Pos_set(SCE_TASK* pSce);

/*
    turns the work
 */
ULONG Dir_set(SCE_TASK* pSce);

/*
    sets a member of the work to a constant
 */
ULONG Member_set(SCE_TASK* pSce);

/*
    sets a member of the work from a script variable
 */
ULONG Member_set2(SCE_TASK* pSce);

/*
    stores Num in member number Member
 */
VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG Num);

/*
    copies a member of the work into a script variable
 */
ULONG Member_copy(SCE_TASK* pSce);

/*
    compares a member of the work with a constant; no return value is set for an
    unknown operator
 */
ULONG Member_cmp(SCE_TASK* pSce);

/*
    returns member number Member; no return value is set for a number above 19
 */
LONG Load_member_branch(ENEMY_WORK* pW, ULONG Member);

/*
    applies an operator with a constant, through Calc_branch, to the halfword at
    a member's address: of a word member only the low half is used, and for a
    byte member the neighbouring byte is included (a byte member at an odd
    address makes the access unaligned)
 */
ULONG Member_calc(SCE_TASK* pSce);

/*
    does what Member_calc does, with a script variable as the operand
 */
ULONG Member_calc2(SCE_TASK* pSce);

/*
    returns the address of member number Member as a SHORT pointer, whatever the
    member's size; no return value is set for a number above 19
 */
SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member);

#ifdef _SCE1_C_

/*
    evaluates a loop condition: the opcodes from pData up to pData + Ofs, each one
    after the first preceded by a halfword operator (0 = and, else or)
 */
static inline ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs);

#endif
#endif      // SCE1_H
