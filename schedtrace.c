#include "types.h"
#include "stat.h"
#include "user.h"
#include "schedinfo.h"

static struct sched_event ev[SCHED_TRACE_SIZE];

static char*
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

int
main(int argc, char *argv[])
{
  int max = SCHED_TRACE_SIZE;
  int n, i;
  struct sched_event *e;

  if(argc > 1){
    max = atoi(argv[1]);
    if(max <= 0 || max > SCHED_TRACE_SIZE)
      max = SCHED_TRACE_SIZE;
  }
  n = getschedtrace(ev, max);
  if(n < 0){
    printf(2, "schedtrace: getschedtrace failed\n");
    exit();
  }
  printf(1, "==========================================\n");
  printf(1, "VICE OS - SCHEDULER LOG (%d events)\n", n);
  printf(1, "==========================================\n");
  for(i = 0; i < n; i++){
    e = &ev[i];
    if(e->type == EV_DISPATCH)
      printf(1, "[%d] PID %d | DISPATCH | Q%d\n", e->tick, e->pid, e->from_queue);
    else
      printf(1, "[%d] PID %d | %s | Q%d -> Q%d\n", e->tick, e->pid,
             evname(e->type), e->from_queue, e->to_queue);
  }
  exit();
}