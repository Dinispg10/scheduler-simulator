#ifndef UTILS_H
#define UTILS_H

#include "scheduler.h"

void sort_by_arrival(Process *processes, int count);
void sort_by_burst(Process *processes, int count);
void sort_by_priority(Process *processes, int count);

float calcular_media_espera(Process *processes, int count);
float calcular_media_turnaround(Process *processes, int count);

void export_to_csv(Process *processes, int count, const char *filename);

#endif