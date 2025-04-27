#include <stdio.h>
#include "priority.h"
#include "utils.h"

void simulate_priority(Process *processes, int count)
{
  int time = 0;
  int completed = 0;

  printf("\n[Priority Scheduling - Não Preemptivo]:\n");

  while (completed < count)
  {
    int min_priority = 9999;
    int index = -1;

    for (int i = 0; i < count; i++)
    {
      if (!processes[i].completed && processes[i].arrival_time <= time)
      {
        if (processes[i].priority < min_priority)
        {
          min_priority = processes[i].priority;
          index = i;
        }
      }
    }

    if (index == -1)
    {
      time++;
      continue;
    }

    if (processes[index].start_time == -1)
      processes[index].start_time = time;

    time += processes[index].burst_time;
    processes[index].end_time = time;
    processes[index].completed = 1;
    completed++;

    int waiting = processes[index].start_time - processes[index].arrival_time;
    int turnaround = processes[index].end_time - processes[index].arrival_time;

    printf("Processo %d - Início: %d, Fim: %d, Espera: %d, Turnaround: %d\n",
           processes[index].id, processes[index].start_time, processes[index].end_time,
           waiting, turnaround);
  }

  float avg_wait = calcular_media_espera(processes, count);
  float avg_turnaround = calcular_media_turnaround(processes, count);

  printf("\nMédia de espera: %.2f\n", avg_wait);
  printf("Média de turnaround: %.2f\n", avg_turnaround);
}