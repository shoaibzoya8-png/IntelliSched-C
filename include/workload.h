#ifndef WORKLOAD_H
#define WORKLOAD_H

#include "process.h"

typedef enum { LOAD_NORMAL, LOAD_HEAVY } LoadType;

/* Small repeatable random generator: same seed gives same workloads */
void workload_seed(unsigned int seed);
int workload_generate(Process p[], LoadType type);

#endif
