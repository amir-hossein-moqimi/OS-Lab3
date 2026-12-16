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

#endif