// Mission 04: Group Fair Scheduling in Q2.
//   test_q2 1  -> Business Fair   (group1: 4 procs, group2: 2 procs)
//   test_q2 2  -> Business Is Closed (group 2 sleeps, then wakes up)
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

static int
gcpu(int *pids, int *grp, int n, int g, int a, int b)
{
  int i, s = 0;
  for(i = 0; i < n; i++)
    if(grp[i] == g)
      s += cpu_time(pids[i], a, b);
  return s;
}

static void
group_line(int *pids, int *grp, int n, int a, int b)
{
  int g1 = gcpu(pids, grp, n, 1, a, b);
  int g2 = gcpu(pids, grp, n, 2, a, b);

  printf(1, "   group1=%d ticks (", g1);
  printpct(g1, g1 + g2);
  printf(1, ")  group2=%d ticks (", g2);
  printpct(g2, g1 + g2);
  printf(1, ")\n");
}

static int grp1[6] = {1, 1, 1, 1, 2, 2};
static int grp2[4] = {1, 1, 2, 2};

int
main(int argc, char *argv[])
{
  int mode = argc > 1 ? atoi(argv[1]) : 1;
  int pids[6], i, t0, t1, total = 0, ct[6];

  setup_parent();
  t0 = uptime();

  if(mode == 1){
    for(i = 0; i < 6; i++)
      pids[i] = spawn(2, 5, 1, grp1[i], 10, 0, t0 + 150);
    for(i = 0; i < 6; i++)     // wait(), not sleep(): see test_q1.c
      wait();
    t0 += 6;                   // skip start-up ticks
    t1 = t0 + 132;
    load_trace();
    printf(1, "=== Mission 04, experiment 1 ===\n");
    print_order(t0, t0 + 24, 24);
    for(i = 0; i < 6; i++){
      ct[i] = cpu_time(pids[i], t0, t1);
      total += ct[i];
    }
    for(i = 0; i < 6; i++){
      printf(1, "PID %d group %d: cpu=%d (", pids[i], grp1[i], ct[i]);
      printpct(ct[i], total);
      printf(1, ")\n");
    }
    group_line(pids, grp1, 6, t0, t1);       // expect ~50 / 50
  } else {
    for(i = 0; i < 4; i++)
      pids[i] = spawn(2, 5, 1, grp2[i], 10, grp2[i] == 2 ? 60 : 0, t0 + 140);
    for(i = 0; i < 4; i++)
      wait();
    load_trace();
    printf(1, "=== Mission 04, experiment 2 ===\n");
    printf(1, " group 2 asleep  [+5,+55):\n");
    group_line(pids, grp2, 4, t0 + 5, t0 + 55);      // expect ~100 / 0
    printf(1, " order around wake-up [+60,+80):\n");
    print_order(t0 + 60, t0 + 80, 20);
    printf(1, " both active     [+70,+130):\n");
    group_line(pids, grp2, 4, t0 + 70, t0 + 130);    // expect ~50 / 50
  }
  exit();
}