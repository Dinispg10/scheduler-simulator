#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "generator.h"
#include "scheduler.h"

Process *generate_static_processes(int *count)
{
  *count = 4;
  Process *list = malloc(sizeof(Process) * (*count));

  list[0] = (Process){0, 0, 5, 5, 2, -1, -1, 0};
  list[1] = (Process){1, 2, 3, 3, 1, -1, -1, 0};
  list[2] = (Process){2, 4, 1, 1, 3, -1, -1, 0};
  list[3] = (Process){3, 6, 7, 7, 2, -1, -1, 0};

  return list;
}

int random_burst()
{
  return rand() % 10 + 1;
}

int random_arrival()
{
  return rand() % 10;
}

Process *generate_random_processes(int count)
{
  srand(time(NULL));
  Process *list = malloc(sizeof(Process) * count);

  for (int i = 0; i < count; i++)
  {
    int burst = random_burst();
    list[i] = (Process){
        .id = i,
        .arrival_time = random_arrival(),
        .burst_time = burst,
        .remaining_time = burst,
        .priority = rand() % 5,
        .start_time = -1,
        .end_time = -1,
        .completed = 0};
  }

  return list;
}

Process *read_processes_from_file(const char *filename, int *count)
{
  FILE *file = fopen(filename, "r");
  if (!file)
  {
    perror("Erro ao abrir ficheiro de entrada");
    exit(EXIT_FAILURE);
  }

  Process *processes = malloc(sizeof(Process) * 100);
  *count = 0;
  char line[128];

  while (fgets(line, sizeof(line), file))
  {
    if (line[0] == '#' || strlen(line) < 3)
      continue;

    int id, arrival, burst, priority;
    if (sscanf(line, "%d %d %d %d", &id, &arrival, &burst, &priority) == 4)
    {
      processes[*count] = (Process){
          .id = id,
          .arrival_time = arrival,
          .burst_time = burst,
          .remaining_time = burst,
          .priority = priority,
          .start_time = -1,
          .end_time = -1,
          .completed = 0};
      (*count)++;
    }
  }

  fclose(file);
  return processes;
}