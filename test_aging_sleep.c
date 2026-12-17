// Mission 08: sleeping time must not count as waiting time.
// Run on ViceOS 2.0 (make qemu-nox VER=2).
//
// B must be SLEEPING for real. sleep(n) in xv6 wakes the process on every tick,
// so a process in Q3 would be RUNNABLE (and aging) all the time. Instead B
// blocks in read() on a pipe; it is woken only when the parent writes a byte.
// (The parent samples B's queue at fixed times, so it does use sleep(); that
//  only adds parent dispatches and does not change B's counters.)
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

static void
show(char *tag, int pid, int t0)
{
  struct sched_info si;
  if(getschedinfo(pid, &si) == 0)
    printf(1, "  t=+%d %s: B is in Q%d\n", uptime() - t0, tag, si.queue);
}

int
main(void)
{
  int pids[2], t0, fd[2];
  char c = 'x';

  setup_parent();
  pipe(fd);
  t0 = uptime();
  pids[0] = spawn(0, 5, 1, 0, 10, 0, 0);      // A keeps Q0 busy

  pids[1] = fork();                           // B
  if(pids[1] == 0){
    int me = getpid();
    setqueue(me, 3);
    setpriority(me, 5);
    read(fd[0], &c, 1);                       // really asleep until the parent writes
    for(;;)
      ;
  }

  printf(1, "=== Mission 08, sleeping process ===\n");
  sleep(140);
  show("B asleep (expect Q3)", pids[1], t0);
  sleep(10);
  write(fd[1], &c, 1);                        // wake B at about +150
  printf(1, "  t=+%d B woken up\n", uptime() - t0);
  sleep(60);
  show("60 ticks after wake (expect Q3)", pids[1], t0);
  sleep(60);
  show("120 ticks after wake (expect Q2)", pids[1], t0);
  sleep(100);
  show("220 ticks after wake (expect Q1)", pids[1], t0);
  load_trace();
  print_events(pids[1], t0, t0 + 400);
  kill_wait(pids, 2);
  exit();
}