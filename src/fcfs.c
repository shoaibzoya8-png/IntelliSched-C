#include "nonpreemptive.h"

static int arrived_first(const Process *a, const Process *b)
{
    return a->arrival_time < b->arrival_time;
}

void fcfs_schedule(Process p[], int count, GanttChart *chart)
{
    run_nonpreemptive(p, count, chart, arrived_first);
}
