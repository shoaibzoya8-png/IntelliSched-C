#include <stdio.h>
#include "scheduler.h"

void round_robin(Process processes[], int count, int quantum) {

    if (count <= 0 || count > MAX_PROCESSES || quantum <= 0) {
        printf("Error: Invalid process count or time quantum.\n");
        return;
    }

    int queue[MAX_PROCESSES];
    int front = 0;
    int rear = 0;
    int queue_size = 0;

    int visited[MAX_PROCESSES] = {0};
    int completed = 0;
    int current_time = 0;

    float total_waiting = 0;
    float total_turnaround = 0;

    // Reset process information
    for (int i = 0; i < count; i++) {

        if (processes[i].arrival_time < 0 ||
            processes[i].burst_time <= 0) {
            printf("Error: Invalid process data.\n");
            return;
        }

        processes[i].remaining_time = processes[i].burst_time;
        processes[i].start_time = -1;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].response_time = 0;
    }

    printf("\n========== ROUND ROBIN SCHEDULING ==========\n");
    printf("Time Quantum: %d\n", quantum);

    while (completed < count) {

        // Add all processes that have arrived
        for (int i = 0; i < count; i++) {

            if (!visited[i] &&
                processes[i].arrival_time <= current_time) {

                queue[rear] = i;
                rear = (rear + 1) % MAX_PROCESSES;
                queue_size++;

                visited[i] = 1;
            }
        }

        // If queue is empty, jump to next arrival
        if (queue_size == 0) {

            int next_arrival = -1;

            for (int i = 0; i < count; i++) {

                if (!visited[i]) {

                    if (next_arrival == -1 ||
                        processes[i].arrival_time <
                        next_arrival) {

                        next_arrival = processes[i].arrival_time;
                    }
                }
            }

            if (next_arrival == -1) {
                break;
            }

            current_time = next_arrival;
            continue;
        }

        // Remove process from front of queue
        int index = queue[front];
        front = (front + 1) % MAX_PROCESSES;
        queue_size--;

        Process *p = &processes[index];

        // Record first response
        if (p->start_time == -1) {
            p->start_time = current_time;
            p->response_time =
                current_time - p->arrival_time;
        }

        // Calculate execution time
        int execution_time;

        if (p->remaining_time > quantum) {
            execution_time = quantum;
        } else {
            execution_time = p->remaining_time;
        }

        current_time += execution_time;
        p->remaining_time -= execution_time;

        // Add newly arrived processes before re-queueing
        for (int i = 0; i < count; i++) {

            if (!visited[i] &&
                processes[i].arrival_time <= current_time) {

                queue[rear] = i;
                rear = (rear + 1) % MAX_PROCESSES;
                queue_size++;

                visited[i] = 1;
            }
        }

        // Re-queue unfinished process
        if (p->remaining_time > 0) {

            queue[rear] = index;
            rear = (rear + 1) % MAX_PROCESSES;
            queue_size++;

        } else {

            p->completion_time = current_time;

            p->turnaround_time =
                p->completion_time - p->arrival_time;

            p->waiting_time =
                p->turnaround_time - p->burst_time;

            total_waiting += p->waiting_time;
            total_turnaround += p->turnaround_time;

            completed++;
        }
    }

    printf("\n%-10s %-12s %-12s %-12s %-12s\n",
           "PID", "Completion", "Waiting",
           "Turnaround", "Response");

    for (int i = 0; i < count; i++) {

        printf("P%-9d %-12d %-12d %-12d %-12d\n",
               processes[i].pid,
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
