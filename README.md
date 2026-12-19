# Simulador de escalonamento

Simula como um processador reparte o tempo entre processos e compara os tempos de espera. Trabalho de Sistemas Operativos, escrito em C.

## Algoritmos

- **FCFS:** pela ordem de chegada.
- **Round Robin:** fatias de tempo com a duração que escolheres.
- **Prioridades:** sem interromper o processo que está a correr.

## Correr

Precisas do `gcc` e do `make`.

```bash
make
./schedsim
```

O programa pergunta de onde vêm os processos (ficheiro, lista fixa ou aleatórios) e que algoritmo usar. No fim mostra as médias e guarda os resultados em `results.csv`.

## Usar um ficheiro

A primeira opção lê `data/input.txt`, que tens de criar. Cada linha é um processo, com identificador, chegada, duração e prioridade:

```
0 0 5 2
1 2 3 1
2 4 1 3
```
