#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "scheduler.h"
#include "generator.h"
#include "fcfs.h"
#include "rr.h"
#include "priority.h"
#include "utils.h"

void reset_processes(Process *processes, int count)
{
  for (int i = 0; i < count; i++)
  {
    processes[i].remaining_time = processes[i].burst_time;
    processes[i].start_time = -1;
    processes[i].end_time = -1;
    processes[i].completed = 0;
  }
}

int main()
{
  int count;
  Process *processes = NULL;

  int escolha, modo;
  int quantum;

  printf("===== Simulador de Escalonamento de CPU =====\n");
  printf("1 - Usar ficheiro input.txt\n");
  printf("2 - Gerar processos estaticamente (definidos no código)\n");
  printf("3 - Gerar processos aleatórios\n");
  printf("Escolha modo de entrada: ");
  scanf("%d", &modo);

  if (modo == 1)
  {
    processes = read_processes_from_file("data/input.txt", &count);
  }
  else if (modo == 2)
  {
    processes = generate_static_processes(&count);
  }
  else if (modo == 3)
  {
    printf("Quantos processos aleatórios? ");
    scanf("%d", &count);
    processes = generate_random_processes(count);
  }
  else
  {
    printf("Opção inválida.\n");
    return 1;
  }

  printf("\nAlgoritmo:\n");
  printf("1 - FCFS\n");
  printf("2 - Round Robin\n");
  printf("3 - Priority (Não Preemptivo)\n");
  printf("Escolha: ");
  scanf("%d", &escolha);

  if (escolha == 1)
  {
    simulate_fcfs(processes, count);
  }
  else if (escolha == 2)
  {
    printf("Quantum: ");
    scanf("%d", &quantum);
    simulate_rr(processes, count, quantum);
  }
  else if (escolha == 3)
  {
    simulate_priority(processes, count);
  }
  else
  {
    printf("Algoritmo inválido.\n");
    free(processes);
    return 1;
  }

  export_to_csv(processes, count, "results.csv");

  free(processes);
  return 0;
}