// Mission 09, experiment 3: FIFO order and PID tie-break of Boost.
// Run on ViceOS 3.0.  Victims are in Q0 with priority 5 behind a priority-1 hog.
// Everybody leaves at the same deadline; the parent blocks in wait().
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

int
main(void)
{
  int pids[5], t0, dl;

  setup_parent();
  pids[0] = spawn(0, 1, 1, 0, 10, 0, uptime() + 303);   // hog: keeps Q0 busy
  sleep(3);                                             // let it set its priority
  t0 = uptime();
  dl = t0 + 300;
  pids[1] = spawn_by_parent(0, 5, 1, 0, 10, dl);        // V1 at +0
  sleep(10);
  pids[2] = spawn_by_parent(0, 5, 1, 0, 10, dl);        // V2 at +10
  sleep(10);
  align_tick();                                         // V3 and V4 in the same tick
  pids[3] = spawn_by_parent(0, 5, 1, 0, 10, dl);        // -> PID order decides
  pids[4] = spawn_by_parent(0, 5, 1, 0, 10, dl);
  wait(); wait(); wait(); wait(); wait();
  load_trace();

  printf(1, "=== Mission 09, experiment 3: hog=%d V1=%d V2=%d V3=%d V4=%d ===\n",
         pids[0], pids[1], pids[2], pids[3], pids[4]);
  print_trace(t0 + 248, t0 + 290);
  exit();
}