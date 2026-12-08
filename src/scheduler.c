#include <string.h>
#include "scheduler.h"

const char *algorithm_name(Algorithm a)
{
    static const char *names[ALGO_COUNT] = {"FCFS", "SJF", "Round Robin", "Priority", "MLFQ"};
    return names[a];
}

Metrics run_algorithm(Algorithm a, const Process input[], int count,
                      int quantum, Process out[], GanttChart *chart)
{
    Process work[MAX_PROCESSES];
    memcpy(work, input, count * sizeof(Process));

    for (int i = 0; i < count; i++) {
        work[i].start_time = -1;
        work[i].completion_time = 0;
        work[i].remaining_time = work[i].burst_time;
    }

    initialize_gantt(chart);

    switch (a) {
    case ALGO_FCFS:     fcfs_schedule(work, count, chart); break;
    case ALGO_SJF:      sjf_schedule(work, count, chart); break;
    case ALGO_RR:       round_robin(work, count, quantum, chart); break;
    case ALGO_PRIORITY: priority_schedule(work, count, chart); break;
    case ALGO_MLFQ:     mlfq_schedule(work, count, chart); break;
    }

    Metrics m = {0, 0, 0};

    for (int i = 0; i < count; i++) {
        Process *p = &work[i];

        p->turnaround_time = p->completion_time - p->arrival_time;
        p->waiting_time = p->turnaround_time - p->burst_time;
        p->response_time = p->start_time - p->arrival_time;

        m.waiting += p->waiting_time;
        m.turnaround += p->turnaround_time;
        m.response += p->response_time;
    }

    m.waiting /= count;
    m.turnaround /= count;
    m.response /= count;

    if (out != NULL)
        memcpy(out, work, count * sizeof(Process));

    return m;
}
