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

// overlay tasks: file number (floc[]), entry function, cell holding the load address.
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

    pToT = (ULONG*)KERNEL_TOT_ADDR;
    for (i = 0; i < 3; i++)
    {
        Monitor.Task[i].Status = 0;
        Monitor.Task[i].pTcb = &((struct TCB*)pToT[KERNEL_TCB_BASE_IDX])[i + 1];
        Monitor.Task[i].pTcb->reg[TCB_SR_REG_IDX] = TCB_SR_INIT;
        Monitor.Task[i].Exec.gp = GetGp();
    }

    Monitor.Task[0].Sp = TASK0_STACK_TOP;
    Monitor.Task[1].Sp = TASK1_STACK_TOP;
    Monitor.Task[2].Sp = TASK2_STACK_TOP;
    Monitor.Gp = GetGp();
}

VOID Scheduler(VOID)
{
    TASK* t = Monitor.Task;         // the slot being run

    do
    {
        Monitor.pCtcb = t;
        switch (t->Status)
        {
        case 2:
            EnterCriticalSection();
            t->Th = OpenTh((LONG (*)())t->Func, t->Sp, t->Exec.gp);
            ExitCriticalSection();
            t->Status = 0x7F;
            ChangeTh(t->Th);
            break;

        case 1:
            if (--t->Sleep_ctr > 0)
            {
                break;
            }
            // fall through
        case 4:
            t->Status = 0x7F;
            ChangeTh(t->Th);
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
    Monitor.Task[Level].Func = func;
    Monitor.Task[Level].Status = 2;
}

VOID Task_sleep(ULONG Sleep_counter)
{
    TASK* t = Monitor.pCtcb;        // the current task's slot

    t->Sleep_ctr = Sleep_counter;
    t->Status = 1;
    ChangeTh(0xFF000000);
}

VOID Task_exit(VOID)
{
    TASK* t = Monitor.pCtcb;        // the current task's slot

    t->Status = 0;
    EnterCriticalSection();
    CloseTh(t->Th);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

VOID Task_kill(ULONG Level)
{
    TASK* t = &Monitor.Task[Level]; // slot Level

    if (t->Status != 0)
    {
        t->Status = 0;
        EnterCriticalSection();
        CloseTh(t->Th);
        ExitCriticalSection();
    }
}

VOID Task_chain(VOID (*func)())
{
    TASK* t = Monitor.pCtcb;        // the current task's slot

    t->Status = 2;
    t->Func = func;
    EnterCriticalSection();
    CloseTh(t->Th);
    ExitCriticalSection();
    ChangeTh(0xFF000000);
}

VOID Task_suspend(ULONG Level)
{
    Monitor.Task[Level].Status |= 0x40;
}

VOID Task_signal(ULONG Level)
{
    Monitor.Task[Level].Status &= ~0x40;
}
