#include "types.h"
#include "stat.h"
#include "user.h"
#include "schedinfo.h"

static void
show(char *tag, int pid)
{
  struct sched_info si;
  if(getschedinfo(pid, &si) < 0){
    printf(1, "%s: getschedinfo failed\n", tag);
    return;
  }
  printf(1, "%s pid=%d Q%d prio=%d weight=%d group=%d tickets=%d\n",
         tag, pid, si.queue, si.priority, si.weight, si.group_id, si.tickets);
}

int
main(void)
{
  int me = getpid();
  int pid;
  struct sched_info si;

  show("default      ", me);                 // expect Q2 5 1 0 10
  setpriority(me, 3);
  setweight(me, 2);
  setgroup(me, 4);
  settickets(me, 50);
  show("after set    ", me);                 // expect Q2 3 2 4 50

  pid = fork();
  if(pid == 0){
    show("child inherit", getpid());         // expect same as parent
    exit();
  }
  wait();

  printf(1, "invalid args (all -1): %d %d %d %d %d %d\n",
         setqueue(me, 4), setpriority(me, 10), setweight(me, 0),
         setgroup(me, 8), settickets(me, 101), setpriority(9999, 1));
  printf(1, "bad pid -> %d, bad ptr -> %d\n",
         getschedinfo(9999, &si),
         getschedinfo(me, (struct sched_info*)0xFFFFFFF0));

  setqueue(me, 1);
  show("setqueue(1)  ", me);                 // Q1, others unchanged
  exit();
}