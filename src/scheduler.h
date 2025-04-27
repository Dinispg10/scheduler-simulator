#ifndef SCHEDULER_H
#define SCHEDULER_H

typedef struct
{
  int id;
  int arrival_time;
  int burst_time;
  int remaining_time;
  int priority;
  int start_time;
  int end_time;
  int completed;
} Process;

void print_process(Process p);

#endif