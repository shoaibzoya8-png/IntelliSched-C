#include "nonpreemptive.h"

static int more_important(const Process *a, const Process *b)
{
    return a->priority < b->priority;   /* 1 = highest */
}

void priority_schedule(Process p[], int count, GanttChart *chart)
{
    run_nonpreemptive(p, count, chart, more_important);
}
