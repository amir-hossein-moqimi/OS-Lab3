#ifndef SCHED_TEST_H
#define SCHED_TEST_H

#include "schedinfo.h"

static struct sched_event tev[SCHED_TRACE_SIZE];
static int tn;

// Put the test driver in Q0 / priority 0 so it can always control the others.
static inline void
setup_parent(void)
{
  int me = getpid();
  setqueue(me, 0);
  setpriority(me, 0);
}

// Child sets its own attributes, sleeps `delay` ticks, then burns CPU until
// uptime() reaches `deadline` (0 = forever, parent must kill it).
static inline int
spawn(int q, int prio, int weight, int group, int tickets, int delay, int deadline)
{
  int pid = fork();
  int me;

  if(pid < 0){
    printf(1, "fork failed\n");
    exit();
  }
  if(pid == 0){
    me = getpid();
    setqueue(me, q);
    setpriority(me, prio);
    setweight(me, weight);
    setgroup(me, group);
    settickets(me, tickets);
    if(delay > 0)
      sleep(delay);
    while(deadline == 0 || uptime() < deadline)
      ;
    exit();
  }
  return pid;
}

// Parent sets the child's attributes (child never touches them).
// The child burns CPU until uptime() reaches `deadline` (0 = forever).
static inline int
spawn_by_parent(int q, int prio, int weight, int group, int tickets, int deadline)
{
  int pid = fork();

  if(pid < 0){
    printf(1, "fork failed\n");
    exit();
  }
  if(pid == 0){
    while(deadline == 0 || uptime() < deadline)
      ;
    exit();
  }
  setqueue(pid, q);
  setpriority(pid, prio);
  setweight(pid, weight);
  setgroup(pid, group);
  settickets(pid, tickets);
  return pid;
}

// Spin until the next timer tick starts (so a burst of forks lands in one tick).
static inline void
align_tick(void)
{
  int s = uptime();
  while(uptime() == s)
    ;
}

static inline void
kill_wait(int *pids, int n)
{
  int i;
  for(i = 0; i < n; i++)
    kill(pids[i]);
  for(i = 0; i < n; i++)
    wait();
}

static inline void
load_trace(void)
{
  tn = getschedtrace(tev, SCHED_TRACE_SIZE);
  if(tn < 0){
    printf(1, "getschedtrace failed\n");
    exit();
  }
}

static inline char*
evname(int t)
{
  switch(t){
  case EV_DISPATCH:    return "DISPATCH";
  case EV_AGING:       return "AGING";
  case EV_BOOST_START: return "BOOST_START";
  case EV_BOOST_END:   return "BOOST_END";
  }
  return "UNKNOWN";
}

static inline int
count_disp(int pid, int t0, int t1)
{
  int i, n = 0;
  for(i = 0; i < tn; i++)
    if(tev[i].type == EV_DISPATCH && tev[i].pid == pid &&
       tev[i].tick >= t0 && tev[i].tick < t1)
      n++;
  return n;
}

static inline int
first_disp(int pid, int t0, int t1)
{
  int i;
  for(i = 0; i < tn; i++)
    if(tev[i].type == EV_DISPATCH && tev[i].pid == pid &&
       tev[i].tick >= t0 && tev[i].tick < t1)
      return tev[i].tick;
  return -1;
}

// CPU ticks of pid in [t0,t1): each DISPATCH lasts until the next DISPATCH.
static inline int
cpu_time(int pid, int t0, int t1)
{
  int i, j, end, total = 0;

  for(i = 0; i < tn; i++){
    if(tev[i].type != EV_DISPATCH || tev[i].pid != pid)
      continue;
    if(tev[i].tick < t0 || tev[i].tick >= t1)
      continue;
    end = t1;
    for(j = i + 1; j < tn; j++)
      if(tev[j].type == EV_DISPATCH){
        end = tev[j].tick;
        break;
      }
    if(end > t1)
      end = t1;
    total += end - tev[i].tick;
  }
  return total;
}

static inline int
count_ev(int type, int pid, int t0, int t1)
{
  int i, n = 0;
  for(i = 0; i < tn; i++)
    if(tev[i].type == type && tev[i].pid == pid &&
       tev[i].tick >= t0 && tev[i].tick < t1)
      n++;
  return n;
}

// prints num/den as a percentage with two decimals
static inline void
printpct(int num, int den)
{
  int v = den > 0 ? num * 10000 / den : 0;
  printf(1, "%d.%d%d%%", v / 100, (v / 10) % 10, v % 10);
}

// PIDs of the first maxn dispatches in [t0,t1)
static inline void
print_order(int t0, int t1, int maxn)
{
  int i, n = 0;

  printf(1, "  order:");
  for(i = 0; i < tn && n < maxn; i++){
    if(tev[i].type != EV_DISPATCH || tev[i].tick < t0 || tev[i].tick >= t1)
      continue;
    printf(1, " %d", tev[i].pid);
    n++;
  }
  printf(1, "\n");
}

// Consecutive dispatches of the same pid are merged into one segment.
static inline void
print_segments(int t0, int t1)
{
  int i, e, pid = -1, q = 0, start = 0;

  for(i = 0; i < tn; i++){
    e = tev[i].tick;
    if(tev[i].type != EV_DISPATCH || e < t0 || e >= t1)
      continue;
    if(tev[i].pid != pid){
      if(pid >= 0)
        printf(1, "  [+%d] PID %d (Q%d) ran %d ticks\n",
               start - t0, pid, q, e - start);
      pid = tev[i].pid;
      q = tev[i].from_queue;
      start = e;
    }
  }
  if(pid >= 0)
    printf(1, "  [+%d] PID %d (Q%d) ran %d ticks\n", start - t0, pid, q, t1 - start);
}

// every event of the trace in [t0,t1), same format as schedtrace
static inline void
print_trace(int t0, int t1)
{
  int i;
  struct sched_event *e;

  for(i = 0; i < tn; i++){
    e = &tev[i];
    if(e->tick < t0 || e->tick >= t1)
      continue;
    if(e->type == EV_DISPATCH)
      printf(1, "  [%d] PID %d | DISPATCH | Q%d\n", e->tick - t0, e->pid, e->from_queue);
    else
      printf(1, "  [%d] PID %d | %s | Q%d -> Q%d\n", e->tick - t0, e->pid,
             evname(e->type), e->from_queue, e->to_queue);
  }
}

// AGING / BOOST events of one pid (times relative to t0)
static inline void
print_events(int pid, int t0, int t1)
{
  int i;
  struct sched_event *e;

  for(i = 0; i < tn; i++){
    e = &tev[i];
    if(e->pid != pid || e->type == EV_DISPATCH || e->tick < t0 || e->tick >= t1)
      continue;
    printf(1, "   [%d] PID %d | %s | Q%d -> Q%d\n", e->tick - t0, e->pid,
           evname(e->type), e->from_queue, e->to_queue);
  }
}

// number of Boost activations and gaps between them
static inline void
print_boosts(int pid, int t0, int t1)
{
  int i, n = 0, last = -1;

  for(i = 0; i < tn; i++){
    if(tev[i].type != EV_BOOST_START || tev[i].pid != pid ||
       tev[i].tick < t0 || tev[i].tick >= t1)
      continue;
    if(last >= 0)
      printf(1, "   boost #%d at +%d (gap %d)\n", n + 1, tev[i].tick - t0, tev[i].tick - last);
    else
      printf(1, "   boost #%d at +%d\n", n + 1, tev[i].tick - t0);
    last = tev[i].tick;
    n++;
  }
  printf(1, "   total boosts: %d\n", n);
}

#endif