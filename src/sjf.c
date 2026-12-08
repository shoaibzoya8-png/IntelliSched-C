#include "nonpreemptive.h"

static int shorter(const Process *a, const Process *b)
{
    return a->burst_time < b->burst_time;
}

void sjf_schedule(Process p[], int count, GanttChart *chart)
{
    run_nonpreemptive(p, count, chart, shorter);
}
