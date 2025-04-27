#include <stdio.h>
#include "fcfs.h"

void simulate_fcfs(Process *processes, int count)
{
  int time = 0;
  int total_wait = 0, total_turnaround = 0;

  printf("\n[FCFS] Escalonamento:\n");

  for (int i = 0; i < count; i++)
  {
    if (time < processes[i].arrival_time)
      time = processes[i].arrival_time;

    processes[i].start_time = time;
    time += processes[i].burst_time;
    processes[i].end_time = time;

    int turnaround = processes[i].end_time - processes[i].arrival_time;
    int waiting = processes[i].start_time - processes[i].arrival_time;

    total_wait += waiting;
    total_turnaround += turnaround;

    printf("Processo %d - Início: %d, Fim: %d, Espera: %d, Turnaround: %d\n",
           processes[i].id, processes[i].start_time, processes[i].end_time,
           waiting, turnaround);
  }

  printf("\nMédia de espera: %.2f\n", (float)total_wait / count);
  printf("Média de turnaround: %.2f\n", (float)total_turnaround / count);
}