// Scheduler event history: circular buffer of SCHED_TRACE_SIZE events.
#include "types.h"
#include "defs.h"
#include "param.h"
#include "spinlock.h"
#include "schedinfo.h"

static struct {
  struct spinlock lock;
  struct sched_event ev[SCHED_TRACE_SIZE];
  int head;     // next slot to write
  int count;    // number of valid events (<= SCHED_TRACE_SIZE)
} sl;

void
schedloginit(void)
{
  initlock(&sl.lock, "schedlog");
  sl.head = 0;
  sl.count = 0;
}

// May be called with ptable.lock held (lock order: ptable.lock -> sl.lock).
void
schedlog(int type, int pid, int from_q, int to_q)
{
  struct sched_event *e;

  acquire(&sl.lock);
  e = &sl.ev[sl.head];
  e->tick = ticks;
  e->pid = pid;
  e->type = type;
  e->from_queue = from_q;
  e->to_queue = to_q;
  sl.head = (sl.head + 1) % SCHED_TRACE_SIZE;
  if(sl.count < SCHED_TRACE_SIZE)
    sl.count++;                    // when full, the oldest is overwritten
  release(&sl.lock);
}

// Copies the newest min(max, count) events to dst, oldest first.
// Does not consume anything. Returns the number of events copied.
int
schedlogread(struct sched_event *dst, int max)
{
  int n, i, start;

  acquire(&sl.lock);
  n = sl.count < max ? sl.count : max;
  start = (sl.head + SCHED_TRACE_SIZE - n) % SCHED_TRACE_SIZE;
  for(i = 0; i < n; i++)
    dst[i] = sl.ev[(start + i) % SCHED_TRACE_SIZE];
  release(&sl.lock);
  return n;
}