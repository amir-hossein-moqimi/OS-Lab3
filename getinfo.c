#include "types.h"
#include "stat.h"
#include "user.h"
#include "schedinfo.h"

int
main(int argc, char *argv[])
{
  int i;
  struct sched_info si;

  if(argc < 2){
    printf(2, "usage: getinfo pid...\n");
    exit();
  }
  for(i = 1; i < argc; i++){
    int pid = atoi(argv[i]);
    if(getschedinfo(pid, &si) < 0){
      printf(1, "pid %d: not found\n", pid);
      continue;
    }
    printf(1, "pid %d: Q%d prio=%d weight=%d group=%d tickets=%d\n",
           pid, si.queue, si.priority, si.weight, si.group_id, si.tickets);
  }
  exit();
}