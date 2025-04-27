#include <stdio.h>
#include "utils.h"

void sort_by_arrival(Process *processes, int count)
{
  for (int i = 0; i < count - 1; i++)
  {
    for (int j = 0; j < count - i - 1; j++)
    {
      if (processes[j].arrival_time > processes[j + 1].arrival_time)
      {
        Process temp = processes[j];
        processes[j] = processes[j + 1];
        processes[j + 1] = temp;
      }
    }
  }
}

void sort_by_burst(Process *processes, int count)
{
  for (int i = 0; i < count - 1; i++)
  {
    for (int j = 0; j < count - i - 1; j++)
    {
      if (processes[j].burst_time > processes[j + 1].burst_time)
      {
        Process temp = processes[j];
        processes[j] = processes[j + 1];
        processes[j + 1] = temp;
      }
    }
  }
}

void sort_by_priority(Process *processes, int count)
{
  for (int i = 0; i < count - 1; i++)
  {
    for (int j = 0; j < count - i - 1; j++)
    {
      if (processes[j].priority > processes[j + 1].priority)
      {
        Process temp = processes[j];
        processes[j] = processes[j + 1];
        processes[j + 1] = temp;
      }
    }
  }
}

#include <stdio.h>

void export_to_csv(Process *processes, int count, const char *filename)
{
  FILE *f = fopen(filename, "w");
  if (!f)
  {
    perror("Erro ao criar ficheiro CSV");
    return;
  }

  fprintf(f, "ID,Arrival,Burst,Start,End,Waiting,Turnaround,Priority\n");

  for (int i = 0; i < count; i++)
  {
    int waiting = processes[i].start_time - processes[i].arrival_time;
    int turnaround = processes[i].end_time - processes[i].arrival_time;

    fprintf(f, "%d,%d,%d,%d,%d,%d,%d,%d\n",
            processes[i].id, processes[i].arrival_time, processes[i].burst_time,
            processes[i].start_time, processes[i].end_time,
            waiting, turnaround, processes[i].priority);
  }

  fclose(f);
  printf("[CSV] EstatÃsticas guardadas em: %s\n", filename);
}