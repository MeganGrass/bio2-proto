/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\SCE0.H
 */

#ifndef SCE0_H
#define SCE0_H

#include "DEF\TYPES.H"
#include <LIBGPU.H>
#include "EM_SUB.H"
#include "OM.H"

// files of one room object model (ROOM_WORK.pOmodel[])
struct tagMODEL_LINK_INFO
{
    ULONG* Tim_adr;     // the model's TIM
    ULONG* Tmd_adr;     // the model's TMD
};

// one script task. in the arrays of [4], the first index is Sub_ctr (the Gosub depth). the second
// index is the loop depth in Loop_if_class, Lstack, Lbreak and Lcnt, the if-block level in Stack.
// no depth is range checked
struct tagSCE_TASK
{
    UCHAR Routine0;             // cleared by Event_init, no other use found
    UCHAR Status;               // 0 = idle, 1 = running
    SCHAR Sub_ctr;              // Gosub depth
    UCHAR Task_level;           // the task's number
    SCHAR Ifel_ctr[4];          // if-block depth, -1 = none
    SCHAR Loop_ctr[4];          // loop depth, -1 = none
    UCHAR Loop_if_class[4][4];  // if-block depth saved by For, For2, While, Do and Switch
    UCHAR* Data;                // script read position
    UCHAR* Lstack[4][4];        // loop start
    UCHAR* Lbreak[4][4];        // loop exit
    USHORT Lcnt[4][4];          // loop and sleep counters
    UCHAR* Stack[4][8];         // if-block jump targets
    UCHAR** pS_SP;              // next free entry of Stack[Sub_ctr]
    UCHAR* Ret_addr[4];         // Gosub return positions
    ENEMY_WORK* pWork;          // work the script drives; an object or door work is cast to this
    SHORT Spd[12];              // SPEED_*: [0..5] speeds of position and direction, [6..11] their
                                // accelerations
};

// script state
struct tagSCENARIO
{
    SCE_TASK Sce_task[14];  // 0-9 the room script; 10-13 the door and map screen scripts
    ULONG Random_base;      // script random state
    UCHAR* pCScd;           // current script: a table of halfword event offsets, then the events
    ENEMY_WORK* pC_em;      // enemy that last had a model loaded; later enemies share its data
    UCHAR C_id;             // Id of that model
    UCHAR C_model_type;     // its Model_type
    UCHAR Type;             // script being run: 0 the room's, 1 the door's, 2 the map screen's
    UCHAR Cut_old;          // cut that Cut_chg left, for Cut_old
    UCHAR C_kind;           // Em_kind_search result of the last enemy set up
    UCHAR unk1431[3];       // unknown
};

/*
    script opcode handler. A script is a string of records, each starting with
    an opcode byte that indexes Sce_jmp_tbl. The handler finds its record at
    pSce->Data and normally moves Data past it. It returns 1 to run the next
    record at once and 2 to give up the task until it is next run. A condition
    (Ck, Cmp and the like) returns 1 when true and 0 when false: a While or
    Edwhile that runs it takes that as its value, and when the task loop itself
    gets 0, it leaves the innermost if block

    in the handler docs, [n] is the byte at position n of the record, [0] being
    the opcode; "halfword [n]" starts at that byte, low byte first
 */
typedef ULONG (*SCE_JMP_FUNC)(SCE_TASK* pSce);

// globals
extern UCHAR Mizu_size_tbl[][2];    // water grid size per Type: cells per row, rows
extern UCHAR Mizu_tbl[];            // first row in Mizu_struct_tbl per Type
extern USHORT Mizu_struct_tbl[];    // rows of the water grids: bit 15 - n set when cell n has water
extern SCE_JMP_FUNC Sce_jmp_tbl[];  // script opcode handlers, by opcode
extern UCHAR Em_kind_tbl[];         // (Id, kind) byte pairs
extern SCENARIO Sce;                // script state

// prototypes

/*
    script set-up at the start of a game: seeds the script random state, clears
    the script flag arrays 3 to 11 of Flg_addr, script variables 0 to 3 and the
    area table, and resets all 14 script tasks
 */
VOID Sce_test_init(VOID);

/*
    draws a water model. Its quadrangles are taken in turn as the water cells of
    a grid (Mizu_size_tbl, Mizu_struct_tbl) turned by the quarter turn that
    Cdir.vy is in; only the cells whose centre is inside the camera region
    G.Cccut are left visible
 */
VOID Mizu_trans(OBJ_MODEL_WORK* pOwork, ULONG toumei);

/*
    looks an enemy Id up in Em_kind_tbl; returns its kind, or 0x80 when it is not
    found. The loop runs only while the first byte of the pair about to be
    compared is 0xFF. The first pair's is not, so with this table every Id
    returns 0x80
 */
ULONG Em_kind_search(ULONG Id);

/*
    steps the script random state and stores its low halfword in Sce_random,
    which scripts read as variable 13
 */
VOID Sce_rnd_set(VOID);

/*
    disables the room object works, then gives each of the room's object models
    its texture page and CLUT row and uploads its TIM, if it has one. A model
    with the same TIM as the one before it shares that one's page and row
 */
VOID Sce_model_init(VOID);

/*
    clears the results the scripts read: sets F_atari, U_atari, Use_id and
    Get_id to -1 and clears the second word of Room_flg
 */
VOID Sce_work_clr(VOID);

/*
    clears the contact records (sets At_obj_no and At_sce_no to 0xFF) of the
    player, the live enemies and the live room objects
 */
VOID Sce_work_clr_at(VOID);

/*
    resets for a new room: the 10 room script tasks, the script area table, the
    enemy count and limit, the first word of Room_flg, the enemies' and the
    player's room flags, the colour-change work and the STAT_ROOM_ENTRY_A and
    _B bits
 */
VOID Sce_work_clr_set(VOID);

/*
    empties the script area table
 */
VOID Sce_aot_init(VOID);

/*
    starts event Evt_no of the current script (Sce.pCScd) on a task, at its
    present Gosub depth. The if and loop depths reset are those of Gosub depth 0,
    whatever the present depth is
 */
VOID Event_init(SCE_TASK* pSce, ULONG Evt_no);

/*
    starts an event on task Task_level, with its speeds and Sub_ctr cleared; a
    task that is running is restarted. A task number of 10 or more (Sce.Type 0)
    or 14 or more (other types) takes the first idle task of 2-9 or 10-13
    instead, or the last of them when none is idle
 */
VOID Event_exec(ULONG Task_level, ULONG Evt_no);

/*
    on room entry: resets the script work, starts event 0 of the pScdx script on
    task 0 and event 0 of the main script on task 1, clears the enemy slots, the
    enemy count and the record of the last enemy set up, runs the tasks and calls
    Col_chg_init
 */
VOID Sce_scheduler_set(VOID);

/*
    runs the scripts of a frame: starts event 1 of the main script on task 1 and
    runs tasks 0-9. Does nothing while STOP_SCE_SCHEDULER is set
 */
VOID Sce_scheduler(VOID);

/*
    runs each active task of 0-9 until it yields. An opcode handler returns 1 to
    go on and 2 to yield; any other value (a false condition) leaves the
    innermost if block, or yields when there is none. Then calls Sce_work_clr and
    Sce_work_clr_at, so the results the tasks have read are dropped
 */
VOID Sce_scheduler_main(VOID);

#endif      // SCE0_H
