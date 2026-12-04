#include <stdio.h>
#include "scheduler.h"

#define LEVELS 3

static const int quantum[LEVELS] = {2, 4, 8};

/* Add a process to a circular queue */
static int enqueue(
    int queue[LEVELS][MAX_PROCESSES],
    int rear[LEVELS],
    int size[LEVELS],
    int level,
    int index
) {
    if (size[level] >= MAX_PROCESSES)
        return 0;

    queue[level][rear[level]] = index;
    rear[level] = (rear[level] + 1) % MAX_PROCESSES;
    size[level]++;

    return 1;
}

/* Remove a process from a circular queue */
static int dequeue(
    int queue[LEVELS][MAX_PROCESSES],
    int front[LEVELS],
    int size[LEVELS],
    int level
) {
    int index = queue[level][front[level]];

    front[level] = (front[level] + 1) % MAX_PROCESSES;
    size[level]--;

    return index;
}

/* Find the next process arrival */
static int find_next_arrival(
    Process processes[],
    int count,
    int added[],
    int current_time
) {
    int next = -1;

    for (int i = 0; i < count; i++) {
        if (!added[i] &&
            processes[i].arrival_time > current_time) {

            if (next == -1 ||
                processes[i].arrival_time <
                processes[next].arrival_time) {
                next = i;
            }
        }
    }

    return next;
}

/* MLFQ Scheduling */
void mlfq_schedule(
    Process processes[],
    int count,
    GanttChart *chart
) {
    if (count <= 0 || count > MAX_PROCESSES) {
        printf("Invalid process count!\n");
        return;
    }

    int remaining[MAX_PROCESSES];
    int quantum_left[MAX_PROCESSES];

    int queue[LEVELS][MAX_PROCESSES] = {0};

    int front[LEVELS] = {0};
    int rear[LEVELS] = {0};
    int size[LEVELS] = {0};

    int added[MAX_PROCESSES] = {0};

    int completed = 0;
    int current_time = 0;

    float total_waiting = 0;
    float total_turnaround = 0;
    float total_response = 0;

    initialize_gantt(chart);

    /* Initialize processes */
    for (int i = 0; i < count; i++) {

        if (processes[i].arrival_time < 0 ||
            processes[i].burst_time <= 0) {

            printf("Invalid arrival time or burst time!\n");
            return;
        }

        remaining[i] = processes[i].burst_time;
        quantum_left[i] = quantum[0];

        processes[i].start_time = -1;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].response_time = 0;
        processes[i].remaining_time = remaining[i];
    }

    printf("\n========== MLFQ SCHEDULING ==========\n");
    printf("Level 1 Quantum: 2\n");
    printf("Level 2 Quantum: 4\n");
    printf("Level 3 Quantum: 8\n");

    while (completed < count) {

        /* Admit arrived processes into Level 1 */
        for (int i = 0; i < count; i++) {

            if (!added[i] &&
                processes[i].arrival_time <= current_time) {

                if (!enqueue(
                    queue, rear, size, 0, i
                )) {
                    printf("Queue overflow!\n");
                    return;
                }

                added[i] = 1;
            }
        }

        /* Select highest-priority non-empty queue */
        int selected_level = -1;

        for (int level = 0; level < LEVELS; level++) {
            if (size[level] > 0) {
                selected_level = level;
                break;
            }
        }

        /* Handle CPU idle time */
        if (selected_level == -1) {

            int next = find_next_arrival(
                processes, count, added, current_time
            );

            if (next == -1)
                break;

            int next_time = processes[next].arrival_time;

            if (next_time > current_time) {
                add_gantt_segment(
                    chart, -1, current_time, next_time
                );

                current_time = next_time;
            }

            continue;
        }

        /* Get process from selected queue */
        int index = dequeue(
            queue, front, size, selected_level
        );

        Process *p = &processes[index];

        /* Calculate first response time */
        if (p->start_time == -1) {
            p->start_time = current_time;
            p->response_time =
                current_time - p->arrival_time;

            total_response += p->response_time;
        }

        /* Determine execution duration */
        int execution = remaining[index];

        if (execution > quantum_left[index]) {
            execution = quantum_left[index];
        }

        /* Lower-priority levels can be interrupted
           by newly arriving Level 1 processes */
        if (selected_level > 0) {

            int next = find_next_arrival(
                processes, count, added, current_time
            );

            if (next != -1) {

                int until_arrival =
                    processes[next].arrival_time - current_time;

                if (execution > until_arrival) {
                    execution = until_arrival;
                }
            }
        }

        int start = current_time;

        current_time += execution;
        remaining[index] -= execution;
        quantum_left[index] -= execution;

        processes[index].remaining_time = remaining[index];

        add_gantt_segment(
            chart, p->pid, start, current_time
        );

        /* Admit newly arrived processes */
        for (int i = 0; i < count; i++) {

            if (!added[i] &&
                processes[i].arrival_time <= current_time) {

                if (!enqueue(
                    queue, rear, size, 0, i
                )) {
                    printf("Queue overflow!\n");
                    return;
                }

                added[i] = 1;
            }
        }

        /* Case 1: Process completed */
        if (remaining[index] == 0) {

            p->completion_time = current_time;

            p->turnaround_time =
                p->completion_time - p->arrival_time;

            p->waiting_time =
                p->turnaround_time - p->burst_time;

            total_waiting += p->waiting_time;
            total_turnaround += p->turnaround_time;

            completed++;
        }

        /* Case 2: Time quantum expired */
        else if (quantum_left[index] == 0) {

            if (selected_level < LEVELS - 1) {

                int next_level = selected_level + 1;

                quantum_left[index] = quantum[next_level];

                if (!enqueue(
                    queue,
                    rear,
                    size,
                    next_level,
                    index
                )) {
                    printf("Queue overflow!\n");
                    return;
                }
            }

            else {
                /* Level 3 uses Round Robin */
                quantum_left[index] = quantum[selected_level];

                if (!enqueue(
                    queue,
                    rear,
                    size,
                    selected_level,
                    index
                )) {
                    printf("Queue overflow!\n");
                    return;
                }
            }
        }

        /* Case 3: Interrupted by higher-priority arrival */
        else {

            if (!enqueue(
                queue,
                rear,
                size,
                selected_level,
                index
            )) {
                printf("Queue overflow!\n");
                return;
            }
        }
    }

    /* Display process results */
    printf("\n%-10s %-12s %-12s %-12s %-12s\n",
           "PID",
           "Completion",
           "Waiting",
           "Turnaround",
           "Response");

    for (int i = 0; i < count; i++) {

        printf("P%-9d %-12d %-12d %-12d %-12d\n",
               processes[i].pid,
               processes[i].completion_time,
               processes[i].waiting_time,
               processes[i].turnaround_time,
               processes[i].response_time);
    }

    /* Display averages */
    printf("\nAverage Waiting Time: %.2f\n",
           total_waiting / count);

    printf("Average Turnaround Time: %.2f\n",
           total_turnaround / count);

    printf("Average Response Time: %.2f\n",
           total_response / count);
}
