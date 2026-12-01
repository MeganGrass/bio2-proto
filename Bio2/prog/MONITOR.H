/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MONITOR.H
 */

#ifndef MONITOR_H
#define MONITOR_H

#include "DEF\TYPES.H"
#include <KERNEL.H>

// task slot
struct tagTASK
{
    USHORT Tcb_status;      // 0 free, 1 sleep, 2 start, 4 resume, 0x7F running, |0x40 suspended
    SHORT Tcb_sleep_ctr;    // Scheduler passes left to sleep
    CODE_PTR pTcb_pc;       // entry point
    ULONG Tcb_th;           // kernel thread handle
    struct TCB* pTcb;       // kernel TCB of the thread (KERNEL.H)
    ULONG Tcb_init_sp;      // initial sp, 2nd argument of OpenTh
    EXEC Tcb_exec;          // kernel EXEC block (KERNEL.H); only gp is used, OpenTh's 3rd argument
    UCHAR unk50[0x30];      // unknown
};

// the task scheduler's state
struct tagMONITOR
{
    ULONG Gp;               // gp, stored after the task slots are set up
    TASK Task[4];           // the task slots; only slots 0-2 are set up and run by the scheduler
    TASK* pCtcb;            // the slot Scheduler is running
};

// overlay task, an entry of Ld_task_tbl
struct tagLOADTASK
{
    ULONG File_no;          // index into floc[]
    CODE_PTR Func;          // overlay task entry point
    ULONG* const* Ld_adr;   // address of the cell holding the load address (MEM_OVL)
};

// kernel Table of Tables (KERNEL_TOT_ADDR, MEM_MAP.H): the word that holds the address of the TCB array
#define KERNEL_TCB_BASE_IDX     4
// the status register's index in a kernel TCB's reg[], and the value a new task starts with: bit 2
// (the previous interrupt enable, which becomes current on the switch to the thread) and bit 10
// (which lets the hardware interrupt through)
#define TCB_SR_REG_IDX          35
#define TCB_SR_INIT             0x404

// globals
extern MONITOR Monitor;         // the task scheduler's state
extern LOADTASK Ld_task_tbl[];  // the overlay tasks

// prototypes

/*
    sets up task slots 0-2: marks them free, takes the kernel TCB of threads
    1-3, presets its status register, and sets gp and the initial stack pointer
 */
VOID Init_scheduler(VOID);

/*
    one pass over task slots 0-2: opens and starts a thread for a slot in the
    start state, counts down a sleeping one and switches to it once the count is
    not above 0, and switches to one in the resume state
 */
VOID Scheduler(VOID);

/*
    loads overlay task Task_no and requests that slot Level start its entry
    function. Returns the number of bytes read
 */
ULONG Task_lexecute(ULONG Level, ULONG Task_no);

/*
    loads overlay task Task_no and replaces the current task with its entry
    function
 */
VOID Task_lchain(ULONG Task_no);

/*
    requests that slot Level start func when Scheduler next reaches the slot, in
    the same pass when Level is above the caller's slot; a thread already open
    in the slot is not closed
 */
VOID Task_execute(INT Level, VOID (*func)());

/*
    puts the current task to sleep for Sleep_counter Scheduler passes
 */
VOID Task_sleep(ULONG Sleep_counter);

/*
    frees the current task's slot and closes its thread
 */
VOID Task_exit(VOID);

/*
    ends the task in slot Level, if the slot is in use
 */
VOID Task_kill(ULONG Level);

/*
    replaces the current task with func
 */
VOID Task_chain(VOID (*func)());

/*
    sets the suspend bit of slot Level: Scheduler passes the slot over, and a
    sleep count stands still, until Task_signal. The running state 0x7F already
    holds the bit, so this does not change a running slot
 */
VOID Task_suspend(ULONG Level);

/*
    clears the suspend bit of slot Level
 */
VOID Task_signal(ULONG Level);

#endif      // MONITOR_H
