#include <stdio.h>
#include "scheduler.h"
#include "gantt.h"

void fcfs_schedule(Process processes[], int count, GanttChart *chart) {

    // Initialize Gantt Chart
    initialize_gantt(chart);

    // Sort processes according to arrival time
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {

            if (processes[j].arrival_time >
                processes[j + 1].arrival_time) {

                Process temp = processes[j];
                processes[j] = processes[j + 1];
                processes[j + 1] = temp;
            }
        }
    }

    int current_time = 0;
    float total_waiting = 0;
    float total_turnaround = 0;

    printf("\n========== FCFS SCHEDULING ==========\n");

    for (int i = 0; i < count; i++) {

        // Record CPU idle time
        if (current_time < processes[i].arrival_time) {

            add_gantt_segment(
                chart,
                -1,
                current_time,
                processes[i].arrival_time
            );

            current_time = processes[i].arrival_time;
        }

        processes[i].start_time = current_time;

        int start = current_time;

        current_time += processes[i].burst_time;

        processes[i].completion_time = current_time;

        // Record process execution
        add_gantt_segment(
            chart,
            processes[i].pid,
            start,
            current_time
        );

        processes[i].turnaround_time =
            processes[i].completion_time -
            processes[i].arrival_time;

        processes[i].waiting_time =
            processes[i].turnaround_time -
            processes[i].burst_time;

        processes[i].response_time =
            processes[i].start_time -
            processes[i].arrival_time;

        total_waiting += processes[i].waiting_time;
        total_turnaround += processes[i].turnaround_time;
    }

    printf("\n%-10s %-10s %-10s %-12s %-12s %-12s\n",
           "PID", "Start", "Finish",
           "Waiting", "Turnaround", "Response");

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
