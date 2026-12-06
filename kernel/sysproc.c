#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "vm.h"
#include "pinfo.h"

uint64
sys_exit(void)
{
  int n;
  argint(0, &n);
  kexit(n);
  return 0; // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return kfork();
}

uint64
sys_wait(void)
{
  uint64 p;
  argaddr(0, &p);
  return kwait(p);
}

uint64
sys_sbrk(void)
{
  uint64 addr;
  int t;
  int n;

  argint(0, &n);
  argint(1, &t);
  addr = myproc()->sz;

  if (t == SBRK_EAGER || n < 0) {
    if (growproc(n) < 0) {
      return -1;
    }
  } else {
    // Lazily allocate memory for this process: increase its memory
    // size but don't allocate memory. If the processes uses the
    // memory, vmfault() will allocate it.
    if (addr + n < addr)
      return -1;
    if (addr + n > TRAPFRAME)
      return -1;
    myproc()->sz += n;
  }
  return addr;
}

uint64
sys_pause(void)
{
  int n;
  uint ticks0;

  argint(0, &n);
  if (n < 0)
    n = 0;
  acquire(&tickslock);
  ticks0 = ticks;
  while (ticks - ticks0 < n) {
    if (killed(myproc())) {
      release(&tickslock);
      return -1;
    }
    sleep_prepare(&ticks);
    release(&tickslock);
    sleep();
    acquire(&tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  argint(0, &pid);
  return kkill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_setsjf(void)
{
#ifdef MLFQ
  int burst, conf;
  argint(0, &burst);
  argint(1, &conf);

  if (burst <= 0 || conf < 0 || conf > 100)
    return -1;

  struct proc *p = myproc();
  acquire(&p->lock);
  p->burst_time = burst;
  p->confidence = conf;
  release(&p->lock);
  return 0;
#else
  return -1;
#endif
}
int
sys_getprocs(void)
{
  uint64 uaddr;
  int max;

  argaddr(0, &uaddr);
  argint(1, &max);

  return getprocss(uaddr, max);
}

uint64
sys_setnice(void)
{
#ifdef CFS
  int pid, nice;

  argint(0, &pid);
  argint(1, &nice);

  return setnice(pid, nice);
#else
  return -1;
#endif
}


uint64
sys_getcputicks(void)
{
#ifdef CFS
  return getcputicks();
#else
  return -1;
#endif
}