// Mission 09, experiment 3: FIFO order and PID tie-break of Boost.
// Run on ViceOS 3.0.  Victims are in Q0 with priority 5 behind a priority-1 hog.
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

int
main(void)
{
  int pids[5], t0;

  setup_parent();
  t0 = uptime();
  pids[0] = spawn(0, 1, 1, 0, 10, 0, 0);             // hog: keeps Q0 busy
  pids[1] = spawn_by_parent(0, 5, 1, 0, 10);         // V1 at +0
  sleep(10);
  pids[2] = spawn_by_parent(0, 5, 1, 0, 10);         // V2 at +10
  sleep(10);
  pids[3] = spawn_by_parent(0, 5, 1, 0, 10);         // V3 and V4 in the same tick
  pids[4] = spawn_by_parent(0, 5, 1, 0, 10);         // -> PID order decides
  sleep(310 - (uptime() - t0));
  load_trace();

  printf(1, "=== Mission 09, experiment 3: hog=%d V1=%d V2=%d V3=%d V4=%d ===\n",
         pids[0], pids[1], pids[2], pids[3], pids[4]);
  print_trace(t0 + 245, t0 + 300);
  kill_wait(pids, 5);
  exit();
}