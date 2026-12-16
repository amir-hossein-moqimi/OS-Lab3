#ifndef SCHEDINFO_H
#define SCHEDINFO_H

#define NQUEUE            4

#define DEFAULT_QUEUE     2
#define DEFAULT_PRIORITY  5
#define DEFAULT_WEIGHT    1
#define DEFAULT_GROUP     0
#define DEFAULT_TICKETS   10

#define ATTR_PRIORITY     0
#define ATTR_WEIGHT       1
#define ATTR_GROUP        2
#define ATTR_TICKETS      3

struct sched_info {
  int queue;
  int priority;
  int weight;
  int group_id;
  int tickets;
};

#define SCHED_TRACE_SIZE  4096

#define EV_DISPATCH    1
#define EV_AGING       2
#define EV_BOOST_START 3
#define EV_BOOST_END   4

struct sched_event {
  int tick;
  int pid;
  int type;
  int from_queue;
  int to_queue;
};

#define NGROUP        8
#define BASE_QUANTUM  2
#define LOTTERY_SEED  0     // 0 = seed from the CPU timestamp counter at first draw

// ---- ViceOS versions ----
// 1 = no Aging, no Boost; 2 = Aging only; 3 = Aging + Boost
#ifndef VICEOS_VERSION
#define VICEOS_VERSION 3
#endif
#define AGING_ENABLED   (VICEOS_VERSION >= 2)
#define BOOST_ENABLED   (VICEOS_VERSION >= 3)
#define AGING_THRESHOLD 100
#define BOOST_THRESHOLD 250

#endif