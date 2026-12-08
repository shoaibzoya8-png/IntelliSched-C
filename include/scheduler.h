#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"
#include "gantt.h"

#define ALGO_COUNT 5

typedef enum { ALGO_FCFS, ALGO_SJF, ALGO_RR, ALGO_PRIORITY, ALGO_MLFQ } Algorithm;

typedef struct {
    float waiting;
    float turnaround;
    float response;
} Metrics;

/* Each scheduler fills start/completion times and the Gantt chart.
   None of them prints anything. */
void fcfs_schedule(Process p[], int count, GanttChart *chart);
void sjf_schedule(Process p[], int count, GanttChart *chart);
void round_robin(Process p[], int count, int quantum, GanttChart *chart);
void priority_schedule(Process p[], int count, GanttChart *chart);
void mlfq_schedule(Process p[], int count, GanttChart *chart);

const char *algorithm_name(Algorithm a);

/* Runs one algorithm on a COPY of the input, so every algorithm
   sees exactly the same workload. out may be NULL. */
Metrics run_algorithm(Algorithm a, const Process input[], int count,
                      int quantum, Process out[], GanttChart *chart);

#endif
