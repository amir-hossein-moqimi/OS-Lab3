// test_starve <scenario> [ticks]
//  1: A in Q0 (prio 5) busy, B in Q3 (prio 5)  -> equal priority after reaching Q0
//  2: A in Q0 (prio 1) busy, B in Q3 (prio 5)  -> lower priority even in Q0
//  3: A in Q0 (prio 1) busy, B in Q0 (prio 5)  -> starvation inside Q0
// The parent blocks in wait() (not sleep). Both processes leave at the
// deadline (the victim exits as soon as it gets the CPU after A is gone).
// The measurement window is [t0+5, deadline).
#include "types.h"
#include "stat.h"
#include "user.h"
#include "sched_test.h"

// Queue of pid at the end of the window, derived from the AGING / BOOST_END events.
static int
final_queue(int pid, int initq, int t0, int t1)
{
  int i, q = initq;

  for(i = 0; i < tn; i++)
    if(tev[i].pid == pid && tev[i].tick >= t0 && tev[i].tick < t1 &&
       (tev[i].type == EV_AGING || tev[i].type == EV_BOOST_END))
      q = tev[i].to_queue;
  return q;
}

static void
report(char *name, int pid, int initq, int t0, int t1)
{
  int first = first_disp(pid, t0, t1);
  int ct = cpu_time(pid, t0, t1);

  printf(1, "%s PID %d: dispatches=%d cpu=%d ticks (", name, pid,
         count_disp(pid, t0, t1), ct);
  printpct(ct, t1 - t0);
  printf(1, ")\n");
  if(first < 0)
    printf(1, "   never ran: waited the whole %d ticks\n", t1 - t0);
  else
    printf(1, "   first run after %d ticks\n", first - t0);
  printf(1, "   queue at start Q%d, at end Q%d\n", initq,
         final_queue(pid, initq, t0, t1));
  printf(1, "   AGING events=%d\n", count_ev(EV_AGING, pid, t0, t1));
  print_events(pid, t0, t1);
  print_boosts(pid, t0, t1);
}

int
main(int argc, char *argv[])
{
  int scen = argc > 1 ? atoi(argv[1]) : 1;
  int dur = argc > 2 ? atoi(argv[2]) : 600;
  int pids[2], t0, t1, bq;

  setup_parent();
  t0 = uptime() + 5;
  t1 = t0 + dur;
  bq = 3;
  if(scen == 1){
    pids[0] = spawn(0, 5, 1, 0, 10, 0, t1);
    pids[1] = spawn(3, 5, 1, 0, 10, 0, t1);
  } else if(scen == 2){
    pids[0] = spawn(0, 1, 1, 0, 10, 0, t1);
    pids[1] = spawn(3, 5, 1, 0, 10, 0, t1);
  } else {
    pids[0] = spawn(0, 1, 1, 0, 10, 0, t1);
    pids[1] = spawn(0, 5, 1, 0, 10, 0, t1);
    bq = 0;
  }
  wait();
  wait();
  load_trace();

  printf(1, "=== ViceOS %d.0, scenario %d, %d ticks ===\n", VICEOS_VERSION, scen, dur);
  report("A (important)", pids[0], 0, t0, t1);
  report("B (victim)   ", pids[1], bq, t0, t1);
  exit();
}