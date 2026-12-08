#include <stdio.h>
#include "process.h"
#include "input.h"

void input_processes(Process processes[], int *count)
{
    int n = read_int("\nNumber of processes (1-100): ", 1, MAX_PROCESSES);

    for (int i = 0; i < n; i++) {
        printf("\n--- Process P%d ---\n", i + 1);

        processes[i] = (Process){0};
        processes[i].pid = i + 1;
        processes[i].arrival_time = read_int("Arrival Time (0-10000): ", 0, MAX_ARRIVAL);
        processes[i].burst_time = read_int("CPU Burst Time (1-1000): ", 1, MAX_BURST);
        processes[i].priority = read_int("Priority (1 = highest, max 100): ", 1, MAX_PRIORITY);
    }

    *count = n;
}

void display_processes(const Process processes[], int count)
{
    printf("\n========== PROCESS TABLE ==========\n");
    printf("%-10s %-15s %-15s %-10s\n", "PID", "Arrival Time", "Burst Time", "Priority");

    for (int i = 0; i < count; i++) {
        printf("P%-9d %-15d %-15d %-10d\n",
               processes[i].pid, processes[i].arrival_time,
               processes[i].burst_time, processes[i].priority);
    }
}
