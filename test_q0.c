// Mission 02: Priority scheduling in Q0.
//   test_q0 1  -> Emergency Comes First (priorities 1,3,5)
//   test_q0 2  -> Threats Equal (same priority, round robin)
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

int
main(int argc, char *argv[])
{
  int mode = argc > 1 ? atoi(argv[1]) : 1;
  int pids[3], i, t0, t1;
  static int prio[3] = {1, 3, 5};

  setup_parent();
  t0 = uptime();

  if(mode == 1){
    // each process stops at a different wall-clock tick, so the next one
    // in priority order gets the CPU
    for(i = 0; i < 3; i++)
      pids[i] = spawn(0, prio[i], 1, 0, 10, 0, t0 + 60 * (i + 1));
    t1 = t0 + 190;
  } else {
    for(i = 0; i < 3; i++)
      pids[i] = spawn(0, 2, 1, 0, 10, 0, t0 + 30);
    t1 = t0 + 35;
  }
  for(i = 0; i < 3; i++)       // wait(), not sleep(): sleep() wakes the parent
    wait();                    // (Q0) every tick and pollutes the trace
  load_trace();

  printf(1, "=== Mission 02, experiment %d ===\n", mode);
  if(mode == 1)
    print_segments(t0, t1);
  else
    print_order(t0, t1, 30);
  for(i = 0; i < 3; i++)
    printf(1, "PID %d: cpu=%d ticks, dispatches=%d\n", pids[i],
           cpu_time(pids[i], t0, t1), count_disp(pids[i], t0, t1));
  exit();
}