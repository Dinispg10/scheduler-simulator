#ifndef GENERATOR_H
#define GENERATOR_H

#include "scheduler.h"

Process *generate_static_processes(int *count);
Process *generate_random_processes(int count);
Process *read_processes_from_file(const char *filename, int *count);

#endif