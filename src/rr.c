#include <stdio.h>
#include "rr.h"

void simulate_rr(Process *processes, int count, int quantum)
{
  int time = 0, completed = 0;
  int i = 0;
  int done[count];

  for (int j = 0; j < count; j++)
    done[j] = 0;

  printf("\n[RR] Escalonamento (Quantum = %d):\n", quantum);

  while (completed < count)
  {
    int all_idle = 1;
    for (int j = 0; j < count; j++)
    {
      if (processes[j].arrival_time <= time && !processes[j].completed)
      {
        all_idle = 0;
        if (processes[j].start_time == -1)
          processes[j].start_time = time;

        int slice = (processes[j].remaining_time < quantum) ? processes[j].remaining_time : quantum;
        time += slice;
        processes[j].remaining_time -= slice;

        if (processes[j].remaining_time == 0)
        {
          processes[j].end_time = time;
          processes[j].completed = 1;
          completed++;
        }
      }
    }

    if (all_idle)
      time++; // avança no tempo se nenhum processo chegou ainda
  }

  int total_wait = 0, total_turnaround = 0;

  for (int j = 0; j < count; j++)
  {
    int turnaround = processes[j].end_time - processes[j].arrival_time;
    int waiting = turnaround - processes[j].burst_time;
    total_wait += waiting;
    total_turnaround += turnaround;

    printf("Processo %d - Início: %d, Fim: %d, Espera: %d, Turnaround: %d\n",
           processes[j].id, processes[j].start_time, processes[j].end_time,
           waiting, turnaround);
  }

  printf("\nMédia de espera: %.2f\n", (float)total_wait / count);
  printf("Média de turnaround: %.2f\n", (float)total_turnaround / count);
}