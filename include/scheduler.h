#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"
#include "gantt.h"

void fcfs_schedule(
    Process processes[],
    int count,
    GanttChart *chart
);

void sjf_schedule(Process processes[], int count);

void round_robin(Process processes[], int count, int quantum);

void priority_schedule(Process processes[], int count);

void mlfq_schedule(Process processes[], int count, GanttChart *chart);

#endif
