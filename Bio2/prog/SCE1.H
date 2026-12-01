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
    USHORT Data[3]; // handler data; the event handlers read {task, event, item id}
};

// globals
extern ULONG* Flg_addr[];           // flag arrays addressed by Ck and Set
// Map_aot_set calls since the last reset; Map_aot_check visits this many used slots
extern ULONG Map_aot_ctr;
extern MAP_AOT* Map_aot_ary[32];    // map screen areas, by the number the script gives

// prototypes

/*
    steps over the opcode (1 byte)
 */
ULONG Break_point(SCE_TASK* pSce);

/*
    steps over the opcode (1 byte)
 */
ULONG Nop(SCE_TASK* pSce);

/*
    in a subroutine, returns from it as Return does; at the top level, ends the
    task. 1 byte
 */
ULONG Evt_end(SCE_TASK* pSce);

/*
    steps over the opcode and yields, so the script goes on when the task is next
    run. 1 byte
 */
ULONG Evt_next(SCE_TASK* pSce);

/*
    replaces the running event with event [3] of the current script
 */
ULONG Evt_chain(SCE_TASK* pSce);

/*
    starts another event with Event_exec
    record, 4 bytes: [1] task number, [3] event number
 */
ULONG Evt_exec(SCE_TASK* pSce);

/*
    stops task [1]. 2 bytes
 */
ULONG Evt_kill(SCE_TASK* pSce);

/*
    opens an if block: pushes the address to go on at when a condition in the
    block is false, which is the block's length past this record. The condition
    records follow as the first opcodes of the block
    record, 4 bytes: halfword [2] length of the block
 */
ULONG Ifel_ck(SCE_TASK* pSce);

/*
    ends the true part of an if block: drops the block and jumps over the else
    part
    halfword [2] is the jump, counted from this record
 */
ULONG Else_ck(SCE_TASK* pSce);

/*
    closes an if block. 2 bytes
 */
ULONG Endif(SCE_TASK* pSce);

/*
    starts a sleep: pushes a counter on the loop stack for the Sleeping opcode
    that follows to count down. This opcode is 1 byte; the count it loads is
    halfword [2] from here, which is part of the Sleeping record
 */
ULONG Sleep(SCE_TASK* pSce);

/*
    counts the sleep down and yields, so a count of n lasts n runs of the task;
    at 0, steps past the record and drops the counter. A count of 0 lasts 0x10000
    runs
    record, 3 bytes: bytes [1] and [2] hold the count
 */
ULONG Sleeping(SCE_TASK* pSce);

/*
    pushes a loop level for the Wsleeping opcode that follows. 1 byte
 */
ULONG Wsleep(SCE_TASK* pSce);

/*
    waits for the voice and the message: yields, and once STAT_XA_VOICE and
    MESS_FLG_ACTIVE are both clear, also steps past the opcode (1 byte) and
    drops the loop level. For what clears STAT_XA_VOICE, see Xa_on (SCE2.H)
 */
ULONG Wsleeping(SCE_TASK* pSce);

/*
    opens a for loop with the count given in the script. The body runs before the
    count is tested, so a count of 0 runs it 0x10000 times
    record, 6 bytes: halfword [2] offset from the body to the loop exit (where
    Break goes), halfword [4] count
 */
ULONG For(SCE_TASK* pSce);

/*
    does what For does with the count taken from a script variable
    record, 6 bytes: halfword [2] as For, [5] variable number
 */
ULONG For2(SCE_TASK* pSce);

/*
    counts the for loop down; goes back to the start of its body, or at 0 drops
    the loop and steps past the record (2 bytes)
 */
ULONG Next(SCE_TASK* pSce);

/*
    opens a while loop and tests its condition; a false condition skips the loop.
    The condition is evaluated as While_main does it
    record: [1] length of the condition in bytes, halfword [2] offset from byte
    [4] to the loop exit; the condition starts at [4] and the body follows it
 */
ULONG While(SCE_TASK* pSce);

/*
    ends a while loop: goes back to its While record, which opens it again and
    tests the condition
 */
ULONG Ewhile(SCE_TASK* pSce);

/*
    opens a do loop, keeping its start and its exit
    record, 4 bytes: halfword [2] offset from the body to the loop exit
 */
ULONG Do(SCE_TASK* pSce);

/*
    ends a do loop: goes back to the start of its body while the condition holds,
    else drops the loop and goes on after the condition
    record: [1] length of the condition in bytes; the condition starts at [2]
 */
ULONG Edwhile(SCE_TASK* pSce);

/*
    opens a switch on a script variable and goes on in the first case with its
    value, else at the default, else past the end of the switch (which is then
    not left open). Once there, cases fall through until a Break
    record, 4 bytes: [1] variable number, halfword [2] offset from the first
    case to the exit of the switch. The cases follow, each a Case record; the
    search stops at a Default or Eswitch opcode
 */
ULONG Switch(SCE_TASK* pSce);

/*
    steps over a case label met while running through the cases
    record, 6 bytes: halfword [2] length of the case after this record (to the
    next label), halfword [4] value, signed; Switch reads both
 */
ULONG Case(SCE_TASK* pSce);

/*
    steps over the default label (2 bytes)
 */
ULONG Default(SCE_TASK* pSce);

/*
    closes a switch. 2 bytes
 */
ULONG Eswitch(SCE_TASK* pSce);

/*
    jumps, and sets the if and loop depths to those of the target
    record: [1] if depth, [2] loop depth, halfword [4] offset of the target from
    this record, signed
 */
ULONG Goto(SCE_TASK* pSce);

/*
    calls an event of the current script as a subroutine, one Gosub level deeper,
    with if and loop stacks of its own
    record, 2 bytes: [1] event number
 */
ULONG Gosub(SCE_TASK* pSce);

/*
    returns from a subroutine to the record after its Gosub
 */
ULONG Return(SCE_TASK* pSce);

/*
    leaves the innermost loop or switch: jumps to its exit and restores the if
    depth saved when it was opened. The top of the if-block stack, pS_SP, is not
    moved back with it
 */
ULONG Break(SCE_TASK* pSce);

/*
    condition: tests a flag bit. Bit 0 is the top bit of the first word
    record, 4 bytes: [1] flag array (index into Flg_addr), [2] bit number,
    [3] state asked for: 0 true when the bit is clear, else true when it is set
 */
ULONG Ck(SCE_TASK* pSce);

/*
    does what Ck does with a bit number held in a script variable, except that
    only the flag word comes from the variable's value: the bit within the word
    is the low 5 bits of the variable's number
    record, 4 bytes: [1] flag array, [2] variable number, [3] as Ck
 */
ULONG Ck2(SCE_TASK* pSce);

/*
    changes a flag bit
    record, 4 bytes: [1] flag array, [2] bit number, [3] 0 clear, 1 set,
    7 toggle; other values do nothing
 */
ULONG Set(SCE_TASK* pSce);

/*
    does what Set does, with the bit number taken from a script variable
    record, 4 bytes: [1] flag array, [2] variable number, [3] as Set
 */
ULONG Set2(SCE_TASK* pSce);

/*
    condition: compares a script variable with a constant. No return value is
    set for an unknown operator
    record, 6 bytes: [2] variable number, [3] operator (CMP_*), halfword [4]
    constant, signed
 */
ULONG Cmp(SCE_TASK* pSce);

/*
    stores a constant in a script variable
    record, 4 bytes: [1] variable number, halfword [2] constant
 */
ULONG Save(SCE_TASK* pSce);

/*
    copies one script variable to another
    record, 3 bytes: [1] destination, [2] source
 */
ULONG Copy(SCE_TASK* pSce);

/*
    applies an operator to a script variable and a constant
    record, 6 bytes: [2] operator (CALC_*), [3] variable number, halfword [4]
    constant, signed
 */
ULONG Calc(SCE_TASK* pSce);

/*
    applies an operator to two script variables; the first takes the result
    record, 4 bytes: [1] operator (CALC_*), [2] destination, [3] source
 */
ULONG Calc2(SCE_TASK* pSce);

/*
    applies operator Exp (CALC_*) to *Ans with Num and keeps the low 16 bits of
    the result. Multiply, divide, remainder and CALC_SR_32BIT take *Ans as
    signed, CALC_SR_16BIT as unsigned. CALC_NOT does not use Num. A divisor of 0
    is not checked for. An unknown operator leaves *Ans unchanged
 */
VOID Calc_branch(ULONG Exp, SHORT* Ans, LONG Num);

/*
    steps the script random number (variable 13). 1 byte
 */
ULONG Sce_rnd(SCE_TASK* pSce);

/*
    switches to cut [1] and sets STAT_CAM_LOCK, which stops the cut from
    changing as the player moves; the cut left is kept for Cut_old. 2 bytes
 */
ULONG Cut_chg(SCE_TASK* pSce);

/*
    goes back to the cut that Cut_chg left and clears STAT_CAM_LOCK. 1 byte
 */
ULONG Cut_old(SCE_TASK* pSce);

/*
    turns the automatic cut changes on (clears STAT_CAM_LOCK) when [1] is 1, and
    off otherwise. 2 bytes
 */
ULONG Cut_auto(SCE_TASK* pSce);

/*
    exchanges cut numbers [1] and [2] throughout the room's camera switch table,
    both as the cut a record belongs to and as the cut it switches to. When the
    record at G.Cccut_next then belongs to cut [1], calls Cut_change for cut [2].
    3 bytes
 */
ULONG Cut_replace(SCE_TASK* pSce);

/*
    shows a message of the room's, unless a message is active
    record, 4 bytes: [1] message number, halfword [2] bits 16-31 of the
    G.Stop_flg bits that are set while the message is active
 */
ULONG Message_on(SCE_TASK* pSce);

/*
    enters a script area in the area table. The table points into the script: the
    SCE_AOT record starts at byte [2], and is followed by 6 bytes of handler data
    record: [1] area number (not range checked); 0x14 bytes, or 0x1C for a
    four-point area (SCE_POINT4 in the type)
 */
ULONG Aot_set(SCE_TASK* pSce);

/*
    does what Aot_set does with the longer record of a door area, whose handler
    data is 18 bytes (it starts with an IN_DOOR_WORK): 0x20 bytes, or 0x28 for a
    four-point area
 */
ULONG Door_aot_set(SCE_TASK* pSce);

/*
    does what Aot_set does for an item area, whose handler data is the 8 bytes of
    an ITEM_AOT_DATA (MD_SUB.H): 0x16 bytes, or 0x1E for a four-point area. When
    the item's bit of Item_flg is already set (the item has been taken), sets the
    area's Id to SCE_NOTHING and writes OM_SLOT_FREED over the Be_flg of its
    object model's slot: the object is not live, and an Obj_model_set that follows
    for the slot finds Be_flg set and clears it. The object number is not range
    checked
 */
ULONG Item_aot_set(SCE_TASK* pSce);

/*
    changes an area in the table: its Id, its type bits (SCE_POINT4 is kept as it
    was) and the first three halfwords of its handler data. The record lies in
    the script, which is therefore written to
    record, 10 bytes: [1] area number, [2] Id, [3] type bits without
    SCE_POINT4, halfwords [4], [6] and [8] the data
 */
ULONG Aot_reset(SCE_TASK* pSce);

/*
    runs the handler of area [1] at once, whatever the area's region and type. It
    does not set pCAot or G.pEm, which some handlers use. 2 bytes
 */
ULONG Aot_on(SCE_TASK* pSce);

/*
    enters an area in the map screen's list. The list points into the script: the
    MAP_AOT record starts at byte [2]
    record, 0x12 bytes: [1] area number (not range checked)
 */
ULONG Map_aot_set(SCE_TASK* pSce);

/*
    changes a map screen area: its Type, unk01 and three data halfwords
    record, 10 bytes: [1] area number, [2] Type, [3] unk01, halfwords [4], [6]
    and [8] Data
 */
ULONG Aot_reset2(SCE_TASK* pSce);

/*
    sets up one room object model. When the slot's Be_flg is not 0 it is cleared,
    which removes the object; else it takes the record's bits, sign extended, and
    OM_ENABLED. The other members are set either way. Om_init is skipped when the
    room's TMD offset for the object is 0
    record, 0x22 bytes: [1] object number (Ob_model slot), [2] Id, [3] Type,
    [4] floor, [5] parent (SUPER_WORK_TYPE_*; for the player and enemies the
    parent is the work's own matrix, for objects the world matrix), halfword [6]
    Be_flg bits, halfword [8] Attribute, halfwords [0xA] to [0xE] position x, y,
    z, halfwords [0x10] to [0x14] rotation x, y, z, then at [0x16] the AT_SIZE,
    which pAt_size points at in the script
 */
ULONG Obj_model_set(SCE_TASK* pSce);

/*
    parents the script's work to the world, the player, an enemy or an object, and
    places it relative to that parent
    record, 0x10 bytes: [2] parent (SUPER_WORK_TYPE_*), [3] for the player or an
    enemy: SUPER_SUB_PART and a part number to hang it on a body part,
    halfwords [4] to [8] position x, y, z, halfwords [0xA] to [0xE] angles x, y, z
 */
ULONG Super_set(SCE_TASK* pSce);

/*
    detaches the script's work from its parent: its position becomes the world
    position it had, and its angles are taken from the record
    record, 8 bytes: halfwords [2] to [6] angles x, y, z
 */
ULONG Super_reset(SCE_TASK* pSce);

/*
    selects the work that the script drives, and clears all 12 speed values. A
    kind not listed leaves the work as it was
    record, 3 bytes: [1] kind (WORK_TYPE_PLAYER, _ENEMY, _OBJECT or _DOOR),
    [2] number
 */
ULONG Work_set(SCE_TASK* pSce);

/*
    does what Work_set does, with the number taken from a script variable
    record, 3 bytes: [1] kind, [2] variable number
 */
ULONG Work_set2(SCE_TASK* pSce);

/*
    sets one of the task's speed values
    record, 4 bytes: [1] which (SPEED_*, not range checked), halfword [2] value
 */
ULONG Speed_set(SCE_TASK* pSce);

/*
    moves the work by one step: adds the speeds to its position and the rotation
    speeds to its angles. 1 byte
 */
ULONG Add_speed(SCE_TASK* pSce);

/*
    adds the accelerations to the speeds. 1 byte
 */
ULONG Add_aspeed(SCE_TASK* pSce);

/*
    places the work
    record, 8 bytes: halfwords [2] to [6] position x, y, z, signed
 */
ULONG Pos_set(SCE_TASK* pSce);

/*
    turns the work
    record, 8 bytes: halfwords [2] to [6] angles x, y, z
 */
ULONG Dir_set(SCE_TASK* pSce);

/*
    sets a member of the work to a constant
    record, 4 bytes: [1] member (MEMBER_*), halfword [2] value, signed
 */
ULONG Member_set(SCE_TASK* pSce);

/*
    sets a member of the work from a script variable
    record, 3 bytes: [1] member (MEMBER_*), [2] variable number
 */
ULONG Member_set2(SCE_TASK* pSce);

/*
    stores Num in member number Member (MEMBER_*) of a work; other numbers do
    nothing. MEMBER_SCE_FLAG, MEMBER_STATUS_FLAG and MEMBER_GROUND lie past the
    end of an object work: on one, they reach memory after it
 */
VOID Member_set_branch(ENEMY_WORK* pW, ULONG Member, LONG Num);

/*
    copies a member of the work into a script variable, keeping the low 16 bits
    record, 3 bytes: [1] variable number, [2] member (MEMBER_*)
 */
ULONG Member_copy(SCE_TASK* pSce);

/*
    condition: compares a member of the work with a constant. No return value is
    set for an unknown operator
    record, 6 bytes: [2] member (MEMBER_*), [3] operator (CMP_*), halfword [4]
    constant, signed
 */
ULONG Member_cmp(SCE_TASK* pSce);

/*
    returns member number Member (MEMBER_*) of a work; no return value is set for
    a number above 19
 */
LONG Load_member_branch(ENEMY_WORK* pW, ULONG Member);

/*
    applies an operator with a constant, through Calc_branch, to the halfword at
    a member's address: of a word member only the low half is used, and for a
    byte member the neighbouring byte is included (a byte member at an odd
    address makes the access unaligned)
    record, 6 bytes: [2] operator (CALC_*), [3] member (MEMBER_*), halfword [4]
    constant, signed
 */
ULONG Member_calc(SCE_TASK* pSce);

/*
    does what Member_calc does, with a script variable as the operand
    record, 4 bytes: [1] operator, [2] member, [3] variable number
 */
ULONG Member_calc2(SCE_TASK* pSce);

/*
    returns the address of member number Member (MEMBER_*) of a work as a SHORT
    pointer, whatever the member's size; no return value is set for a number
    above 19
 */
SHORT* Load_member_addr_branch(ENEMY_WORK* pW, ULONG Member);

#ifdef _SCE1_C_

/*
    evaluates a loop condition and returns its value. The condition is Ofs bytes
    from pData: a condition record, then any number of pairs of a halfword
    operator (0 = and, else or) and a condition record. All of them run, and
    their results are combined bit by bit strictly from left to right
 */
static inline ULONG While_main(SCE_TASK* pSce, UCHAR* pData, UCHAR Ofs);

#endif
#endif      // SCE1_H
