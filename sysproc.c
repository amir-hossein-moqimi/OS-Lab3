#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"
#include "schedinfo.h"

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

int
sys_setqueue(void)
{
  int pid, q;
  if(argint(0, &pid) < 0 || argint(1, &q) < 0)
    return -1;
  return setqueue(pid, q);
}

int
sys_setpriority(void)
{
  int pid, v;
  if(argint(0, &pid) < 0 || argint(1, &v) < 0)
    return -1;
  return setschedattr(pid, ATTR_PRIORITY, v);
}

int
sys_setweight(void)
{
  int pid, v;
  if(argint(0, &pid) < 0 || argint(1, &v) < 0)
    return -1;
  return setschedattr(pid, ATTR_WEIGHT, v);
}

int
sys_setgroup(void)
{
  int pid, v;
  if(argint(0, &pid) < 0 || argint(1, &v) < 0)
    return -1;
  return setschedattr(pid, ATTR_GROUP, v);
}

int
sys_settickets(void)
{
  int pid, v;
  if(argint(0, &pid) < 0 || argint(1, &v) < 0)
    return -1;
  return setschedattr(pid, ATTR_TICKETS, v);
}

int
sys_getschedinfo(void)
{
  int pid;
  struct sched_info *info;
  struct sched_info tmp;

  if(argint(0, &pid) < 0 || argptr(1, (char**)&info, sizeof(*info)) < 0)
    return -1;
  if(getschedinfo(pid, &tmp) < 0)
    return -1;
  memmove(info, &tmp, sizeof(tmp));
  return 0;
}

int
sys_getschedtrace(void)
{
  struct sched_event *ev;
  int max;

  if(argint(1, &max) < 0 || max < 0)
    return -1;
  if(max > SCHED_TRACE_SIZE)
    max = SCHED_TRACE_SIZE;
  if(argptr(0, (char**)&ev, max * sizeof(*ev)) < 0)
    return -1;
  return schedlogread(ev, max);
}
