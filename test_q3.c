// Mission 05: Lottery scheduling in Q3.
//   test_q3 60 1       -> short interval, one run
//   test_q3 1200 3     -> long interval, 3 runs, average
// The parent blocks in wait() (not sleep): sleep() wakes it on every tick and
// pollutes the trace. The children leave by themselves at the deadline.
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

static int tk[3] = {10, 20, 30};

int
main(int argc, char *argv[])
{
  int dur = argc > 1 ? atoi(argv[1]) : 60;
  int runs = argc > 2 ? atoi(argv[2]) : 1;
  int pids[3], cnt[3], sum[3] = {0, 0, 0};
  int r, i, t0, a, b, total, sumtotal = 0;

  setup_parent();
  for(r = 0; r < runs; r++){
    t0 = uptime();
    a = t0 + 5;                      // skip the start-up ticks
    b = a + dur;
    for(i = 0; i < 3; i++)
      pids[i] = spawn(3, 5, 1, 0, tk[i], 0, b);
    for(i = 0; i < 3; i++)
      wait();
    load_trace();

    printf(1, "=== Mission 05, run %d (%d ticks) ===\n", r + 1, dur);
    if(dur <= 100)
      print_order(a, b, 24);
    total = 0;
    for(i = 0; i < 3; i++){
      cnt[i] = count_disp(pids[i], a, b);
      total += cnt[i];
      sum[i] += cnt[i];
    }
    sumtotal += total;
    for(i = 0; i < 3; i++){
      printf(1, "PID %d tickets %d: picked %d times, theory=", pids[i], tk[i], cnt[i]);
      printpct(tk[i], 60);
      printf(1, " observed=");
      printpct(cnt[i], total);
      printf(1, "\n");
    }
  }
  if(runs > 1){
    printf(1, "=== average over %d runs ===\n", runs);
    for(i = 0; i < 3; i++){
      printf(1, "tickets %d: theory=", tk[i]);
      printpct(tk[i], 60);
      printf(1, " average=");
      printpct(sum[i], sumtotal);
      printf(1, "\n");
    }
  }
  exit();
}