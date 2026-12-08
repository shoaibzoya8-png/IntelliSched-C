#include "scheduler.h"

/* Put every newly arrived process in the queue, earliest arrival first */
static void admit(const Process p[], int count, int time, int added[],
                  int queue[], int *rear, int *size)
{
    while (1) {
        int next = -1;

        for (int i = 0; i < count; i++) {
            if (!added[i] && p[i].arrival_time <= time &&
                (next == -1 || p[i].arrival_time < p[next].arrival_time))
                next = i;
        }

        if (next == -1)
            return;

        queue[*rear] = next;
        *rear = (*rear + 1) % MAX_PROCESSES;
        (*size)++;
        added[next] = 1;
    }
}

void round_robin(Process p[], int count, int quantum, GanttChart *chart)
{
    int queue[MAX_PROCESSES];
    int added[MAX_PROCESSES] = {0};
    int front = 0, rear = 0, size = 0;
    int time = 0, done = 0;

    while (done < count) {
        admit(p, count, time, added, queue, &rear, &size);

        if (size == 0) {
            int next = -1;

            for (int i = 0; i < count; i++)
                if (!added[i] && (next == -1 || p[i].arrival_time < next))
                    next = p[i].arrival_time;

            add_gantt_segment(chart, -1, time, next);
            time = next;
            continue;
        }

        int i = queue[front];
        front = (front + 1) % MAX_PROCESSES;
        size--;

        if (p[i].start_time == -1)
            p[i].start_time = time;

        int run = p[i].remaining_time < quantum ? p[i].remaining_time : quantum;

        add_gantt_segment(chart, p[i].pid, time, time + run);
        time += run;
        p[i].remaining_time -= run;

        /* New arrivals go ahead of the process that was just preempted */
        admit(p, count, time, added, queue, &rear, &size);

        if (p[i].remaining_time > 0) {
            queue[rear] = i;
            rear = (rear + 1) % MAX_PROCESSES;
            size++;
        } else {
            p[i].completion_time = time;
            done++;
        }
    }
}
