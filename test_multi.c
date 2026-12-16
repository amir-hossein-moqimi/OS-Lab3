// Mission 06: multilevel scheduling with strict priority.
//   test_multi 1 -> Order of the City (one process in each queue)
//   test_multi 2 -> Change of Plans (setqueue Q3 -> Q1)
//   test_multi 3 -> preemption of a Q1 process by a Q0 process
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

static void
show(char *tag, struct sched_info *si)
{
  printf(1, "  %s: Q%d prio=%d weight=%d group=%d tickets=%d\n", tag,
         si->queue, si->priority, si->weight, si->group_id, si->tickets);
}

int
main(int argc, char *argv[])
{
  int mode = argc > 1 ? atoi(argv[1]) : 1;
  int t0, a, b, i;
  struct sched_info before, after;

  setup_parent();
  t0 = uptime();

  if(mode == 1){
    // each process leaves at a different tick, so the next queue gets the CPU
    spawn(0, 1, 1, 0, 10, 0, t0 + 30);      // P1 Q0
    spawn(1, 5, 1, 0, 10, 0, t0 + 60);      // P2 Q1
    spawn(2, 5, 1, 0, 10, 0, t0 + 90);      // P3 Q2
    spawn(3, 5, 1, 0, 10, 0, t0 + 120);     // P4 Q3
    sleep(130);
    load_trace();
    printf(1, "=== Mission 06, experiment 1 ===\n");
    print_segments(t0, t0 + 130);
    for(i = 0; i < 4; i++)
      wait();
  } else if(mode == 2){
    a = spawn(3, 2, 3, 5, 40, 0, 0);        // Q3, prio 2, weight 3, group 5, tickets 40
    b = spawn(1, 5, 1, 0, 10, 0, 0);        // Q1 background, weight 1
    sleep(3);
    getschedinfo(a, &before);
    setqueue(a, 1);
    getschedinfo(a, &after);
    t0 = uptime();
    sleep(48);
    load_trace();
    printf(1, "=== Mission 06, experiment 2 ===\n");
    show("before", &before);
    show("after ", &after);
    printf(1, "  other attributes unchanged: %s\n",
           (before.priority == after.priority && before.weight == after.weight &&
            before.group_id == after.group_id && before.tickets == after.tickets &&
            after.queue == 1) ? "yes" : "NO");
    printf(1, "  PID %d (moved) should now run 6-tick turns, PID %d 2-tick turns:\n", a, b);
    print_segments(t0, t0 + 48);
    kill(a);
    kill(b);
    wait();
    wait();
  } else {
    int c;
    a = spawn(1, 5, 4, 0, 10, 0, 0);            // Q1, quantum 8
    b = spawn(1, 5, 1, 0, 10, 0, 0);            // Q1, quantum 2
    c = spawn(0, 3, 1, 0, 10, 3, t0 + 16);      // Q0: wakes after 3 ticks
    sleep(40);
    load_trace();
    printf(1, "=== Mission 06, experiment 3 (a=%d b=%d c=%d) ===\n", a, b, c);
    printf(1, "  A is cut short when C wakes, goes to the end of Q1's order:\n");
    print_segments(t0, t0 + 40);
    kill(a);
    kill(b);
    wait();
    wait();
    wait();
  }
  exit();
}