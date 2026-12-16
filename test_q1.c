// Mission 03: Weighted Round Robin in Q1 (weights 1,2,3).
// The parent blocks in wait() (not sleep): sleep() wakes it on every tick and,
// being in Q0, it would preempt the Q1 processes and cut their quanta short.
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

static int w[3] = {1, 2, 3};

int
main(void)
{
  int pids[3], ct[3], i, t0, a, b, total = 0;

  setup_parent();
  t0 = uptime();
  for(i = 0; i < 3; i++)
    pids[i] = spawn(1, 5, w[i], 0, 10, 0, t0 + 150);   // exits by itself
  for(i = 0; i < 3; i++)
    wait();
  load_trace();

  a = t0 + 6;                          // skip the start-up ticks
  b = a + 132;                         // 11 full cycles of 12 ticks

  printf(1, "=== Mission 03, experiment 1: quantum per turn ===\n");
  print_segments(a, a + 36);           // expect 2 / 4 / 6 ticks per turn

  printf(1, "=== Mission 03, experiment 2: CPU distribution (%d ticks) ===\n", b - a);
  for(i = 0; i < 3; i++){
    ct[i] = cpu_time(pids[i], a, b);
    total += ct[i];
  }
  for(i = 0; i < 3; i++){
    printf(1, "PID %d weight %d: cpu=%d theory=", pids[i], w[i], ct[i]);
    printpct(w[i], 6);
    printf(1, " observed=");
    printpct(ct[i], total);
    printf(1, "\n");
  }
  exit();
}