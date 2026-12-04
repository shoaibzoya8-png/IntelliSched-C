#include <stdio.h>
#include "scheduler.h"

void sjf_schedule(Process processes[], int count) {

    int completed[MAX_PROCESSES] = {0};
    int current_time = 0;
    int completed_count = 0;

    float total_waiting = 0;
    float total_turnaround = 0;

    printf("\n========== SJF SCHEDULING ==========\n");

    while (completed_count < count) {

        int shortest = -1;

        // Find the shortest available process
        for (int i = 0; i < count; i++) {

            if (!completed[i] &&
                processes[i].arrival_time <= current_time) {

                if (shortest == -1 ||
                    processes[i].burst_time <
                    processes[shortest].burst_time) {

                    shortest = i;
                }
            }
        }

        // CPU remains idle if no process has arrived
        if (shortest == -1) {
            current_time++;
            continue;
        }

        Process *p = &processes[shortest];

        p->start_time = current_time;
        p->completion_time = current_time + p->burst_time;

        p->turnaround_time =
            p->completion_time - p->arrival_time;

        p->waiting_time =
            p->turnaround_time - p->burst_time;

        p->response_time =
            p->start_time - p->arrival_time;

        current_time = p->completion_time;

        completed[shortest] = 1;
        completed_count++;

        total_waiting += p->waiting_time;
        total_turnaround += p->turnaround_time;
    }

    printf("\n%-10s %-10s %-10s %-12s %-12s %-12s\n",
           "PID", "Start", "Finish", "Waiting",
           "Turnaround", "Response");

    for (int i = 0; i < count; i++) {

        printf("P%-9d %-10d %-10d %-12d %-12d %-12d\n",
               processes[i].pid,
               processes[i].start_time,
               processes[i].completion_time,
               processes[i].waiting_time,
               processes[i].turnaround_time,
               processes[i].response_time);
    }

    printf("\nAverage Waiting Time: %.2f",
           total_waiting / count);

    printf("\nAverage Turnaround Time: %.2f\n",
           total_turnaround / count);
}
