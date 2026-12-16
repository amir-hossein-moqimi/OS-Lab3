// Mission 08: sleeping time must not count as waiting time.
// Run on ViceOS 2.0 (make qemu-nox VER=2).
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
  int pids[2], t0;

  setup_parent();
  t0 = uptime();
  pids[0] = spawn(0, 5, 1, 0, 10, 0, 0);      // keeps Q0 busy
  pids[1] = spawn(3, 5, 1, 0, 10, 150, 0);    // B sleeps 150 ticks, then wants CPU

  printf(1, "=== Mission 08, sleeping process ===\n");
  sleep(140);
  show("B still sleeping  (expect Q3)", pids[1], t0);
  sleep(70);
  show("60 ticks after wake (expect Q3)", pids[1], t0);
  sleep(60);
  show("110 ticks after wake (expect Q2)", pids[1], t0);
  load_trace();
  print_events(pids[1], t0, t0 + 300);
  kill_wait(pids, 2);
  exit();
}