#include <stdio.h>
#include "scheduler.h"

void print_process(Process p)
{
  printf("ID: %d | Chegada: %d | Burst: %d | Prioridade: %d\n",
         p.id, p.arrival_time, p.burst_time, p.priority);
}

float calcular_media_espera(Process *processes, int count)
{
  int total = 0;
  for (int i = 0; i < count; i++)
  {
    total += processes[i].start_time - processes[i].arrival_time;
  }
  return (float)total / count;
}

float calcular_media_turnaround(Process *processes, int count)
{
  int total = 0;
  for (int i = 0; i < count; i++)
  {
    total += processes[i].end_time - processes[i].arrival_time;
  }
  return (float)total / count;
}