/*
 *  Resident Evil 2 Prototype (1996.11.06)
 *  Complete Decompilation (MIPS R3000A ASM -> C)
 *
 *  Sony PlayStation (1994)
 *  PSX.EXE
 *
 *  D:\Bio2\prog\MONITOR.C
 */

#include "DEF\TYPES.H"
#include <KERNEL.H>
#include "CD.H"
#include "MONITOR.H"
#include "TITLE.H"
#include "STAGE1.H"
#include "STAGE2.H"
#include "STAGE3.H"
#include "STAGE4.H"
#include "STAGE5.H"
#include "STAGE6.H"
#include "DEF\MEM_OVL.H"
#include "DEF\FILECODE.H"

// globals without an initialiser
MONITOR Monitor;            // the task scheduler's state

// overlay tasks, indexed by task number (0 the title, 1-6 stages 1-6): file number (floc[]), entry
// function, cell holding the load address. All the cells named hold the same address;
// Stage3_task's entry names Stage2's cell
LOADTASK Ld_task_tbl[7] =
{
    { TITLE_BIN,  Title_task,  &Title_adr   },    // 0 //
    { STAGE1_BIN, Stage1_task, &Stage1_adr  },    // 1 //
    { STAGE2_BIN, Stage2_task, &Stage2_adr  },    // 2 //
    { STAGE3_BIN, Stage3_task, &Stage2_adr  },    // 3 //
    { STAGE4_BIN, Stage4_task, &Stage4_adr  },    // 4 //
    { STAGE5_BIN, Stage5_task, &Stage5_adr  },    // 5 //
    { STAGE6_BIN, Stage6_task, &Stage6_adr  }     // 6 //
};

VOID Init_scheduler(VOID)
{
    register LONG i;                // task slot index
    register ULONG* pToT;           // the kernel Table of Tables

    // the tasks are kernel threads. Kernel TCB 0 is the main thread's, the one that runs Scheduler;
    // slot i uses TCB i + 1
    pToT = (ULONG*)KERNEL_TOT_ADDR;
    for (i = 0; i < 3; i++)
    {
        Monitor.Task[i].Tcb_status = 0;
        Monitor.Task[i].pTcb = &((struct TCB*)pToT[KERNEL_TCB_BASE_IDX])[i + 1];
        Monitor.Task[i].pTcb->reg[TCB_SR_REG_IDX] = TCB_SR_INIT;
        Monitor.Task[i].Tcb_exec.gp = GetGp();
    }

    Monitor.Task[0].Tcb_init_sp = TASK0_STACK_TOP;
    Monitor.Task[1].Tcb_init_sp = TASK1_STACK_TOP;
    Monitor.Task[2].Tcb_init_sp = TASK2_STACK_TOP;
    Monitor.Gp = GetGp();
}

VOID Scheduler(VOID)
{
    TASK* t = Monitor.Task;         // the slot being run

    do
    {
        Monitor.pCtcb = t;
        switch (t->Tcb_status)
        {
        // ChangeTh runs the task and returns here when it switches back. Free and suspended
        // slots match no case
        case 2:     // start: open a thread at the entry point
            EnterCriticalSection();
            t->Tcb_th = OpenTh((LONG (*)())t->pTcb_pc, t->Tcb_init_sp, t->Tcb_exec.gp);
            ExitCriticalSection();
            t->Tcb_status = 0x7F;
            ChangeTh(t->Tcb_th);
            break;

        case 1:     // sleeping
            if (--t->Tcb_sleep_ctr > 0)
            {
                break;
            }
            // fall through
        case 4:     // resume; nothing stores this state
            t->Tcb_status = 0x7F;
            ChangeTh(t->Tcb_th);
            break;
        }
        t++;
    } while (t < &Monitor.Task[3]);
}

ULONG Task_lexecute(ULONG Level, ULONG Task_no)
{
    ULONG Size;                     // bytes read from the overlay file

    Size = Cd_read(Ld_task_tbl[Task_no].File_no, *Ld_task_tbl[Task_no].Ld_adr, 0);
    Task_execute(Level, (&Ld_task_tbl[Task_no])->Func);
    return Size;
}

VOID Task_lchain(ULONG Task_no)
{
    Cd_read(Ld_task_tbl[Task_no].File_no, *Ld_task_tbl[Task_no].Ld_adr, 0);
    Task_chain(Ld_task_tbl[Task_no].Func);
}

VOID Task_execute(INT Level, VOID (*func)())
{
    Monitor.Task[Level].pTcb_pc = func;
    Monitor.Task[Level].Tcb_status = 2;
}

VOID Task_sleep(ULONG Sleep_counter)
{
    TASK* t = Monitor.pCtcb;        // the current task's slot

    t->Tcb_sleep_ctr = Sleep_counter;
    t->Tcb_status = 1;
    ChangeTh(0xFF000000);       // the main thread's handle: back to Scheduler
}

VOID Task_exit(VOID)
{
    TASK* t = Monitor.pCtcb;        // the current task's slot

    t->Tcb_status = 0;
    EnterCriticalSection();
    CloseTh(t->Tcb_th);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

VOID Task_kill(ULONG Level)
{
    TASK* t = &Monitor.Task[Level]; // slot Level

    if (t->Tcb_status != 0)
    {
        t->Tcb_status = 0;
        EnterCriticalSection();
        CloseTh(t->Tcb_th);
        ExitCriticalSection();
    }
}

VOID Task_chain(VOID (*func)())
{
    TASK* t = Monitor.pCtcb;        // the current task's slot

    // the slot is left in the start state, so Scheduler opens a new thread at func when it next
    // reaches the slot
    t->Tcb_status = 2;
    t->pTcb_pc = func;
    EnterCriticalSection();
    CloseTh(t->Tcb_th);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

VOID Task_suspend(ULONG Level)
{
    Monitor.Task[Level].Tcb_status |= 0x40;
}

VOID Task_signal(ULONG Level)
{
    Monitor.Task[Level].Tcb_status &= ~0x40;
}
