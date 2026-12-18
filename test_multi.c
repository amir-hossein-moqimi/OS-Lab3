// Mission 06: multilevel scheduling with strict priority.
//   test_multi 1 -> Order of the City (one process in each queue)
//   test_multi 2 -> Change of Plans (setqueue Q3 -> Q1)
//   test_multi 3 -> preemption of a Q1 process by a Q0 process
// The parent blocks in wait() (not sleep) so it does not preempt the
// processes under test on every tick.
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
  int t0, ts, a, b, c, i;
  struct sched_info before, after;

  setup_parent();
  t0 = uptime();

  if(mode == 1){
    // each process leaves at a different tick, so the next queue gets the CPU
    spawn(0, 1, 1, 0, 10, 0, t0 + 30);      // P1 Q0
    spawn(1, 5, 1, 0, 10, 0, t0 + 60);      // P2 Q1
    spawn(2, 5, 1, 0, 10, 0, t0 + 90);      // P3 Q2
    spawn(3, 5, 1, 0, 10, 0, t0 + 120);     // P4 Q3
    for(i = 0; i < 4; i++)
      wait();
    load_trace();
    printf(1, "=== Mission 06, experiment 1 ===\n");
    print_segments(t0 + 4, t0 + 125);
  } else if(mode == 2){
    // A: prio 2, weight 3, group 5, tickets 40. It moves itself to Q3 as the
    // LAST step: in Q3 it starves behind B, so nothing may be left to set.
    a = fork();
    if(a == 0){
      setpriority(getpid(), 2);
      setweight(getpid(), 3);
      setgroup(getpid(), 5);
      settickets(getpid(), 40);
      setqueue(getpid(), 3);
      while(uptime() < t0 + 80)
        ;
      exit();
    }
    b = spawn(1, 5, 1, 0, 10, 0, t0 + 80);  // Q1 background, weight 1
    sleep(5);                               // let both set their attributes
    getschedinfo(a, &before);
    setqueue(a, 1);
    getschedinfo(a, &after);
    ts = uptime();
    wait();
    wait();
    load_trace();
    printf(1, "=== Mission 06, experiment 2 ===\n");
    show("before", &before);
    show("after ", &after);
    printf(1, "  other attributes unchanged: %s\n",
           (before.priority == after.priority && before.weight == after.weight &&
            before.group_id == after.group_id && before.tickets == after.tickets &&
            after.queue == 1) ? "yes" : "NO");
    printf(1, "  PID %d (moved) should now run 6-tick turns, PID %d 2-tick turns:\n", a, b);
    print_segments(ts, ts + 48);
  } else {
    // A (Q1, quantum 8) wakes C at t0+6 by writing to a pipe C is blocked on.
    // C (Q0) becomes ready in the middle of A's turn and must preempt it.
    int fd[2];
    char ch = 'x';

    pipe(fd);
    b = spawn(1, 5, 1, 0, 10, 0, t0 + 40);      // Q1, quantum 2
    a = fork();
    if(a == 0){
      setqueue(getpid(), 1);
      setweight(getpid(), 4);                   // quantum 8
      while(uptime() < t0 + 6)
        ;
      write(fd[1], &ch, 1);                     // C becomes runnable now
      while(uptime() < t0 + 40)
        ;
      exit();
    }
    c = fork();
    if(c == 0){
      setqueue(getpid(), 0);
      setpriority(getpid(), 3);
      read(fd[0], &ch, 1);                      // really asleep until A writes
      while(uptime() < t0 + 16)
        ;
      exit();
    }
    close(fd[0]);
    close(fd[1]);
    for(i = 0; i < 3; i++)
      wait();
    load_trace();
    printf(1, "=== Mission 06, experiment 3 (a=%d b=%d c=%d) ===\n", a, b, c);
    printf(1, "  C wakes while A runs: A is cut short, goes to the end of Q1's order:\n");
    print_segments(t0 + 3, t0 + 36);
  }
  exit();
}