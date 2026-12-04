#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

#include "process.h"

/* Safely read an integer from the user */
static int read_integer(const char *prompt, int *value) {

    char input[128];
    char *end;
    long number;

    while (1) {

        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return 0;
        }

        errno = 0;
        number = strtol(input, &end, 10);

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (end == input ||
            *end != '\0' ||
            errno == ERANGE ||
            number < INT_MIN ||
            number > INT_MAX) {

            printf("Invalid input! Please enter a valid integer.\n");
            continue;
        }

        *value = (int)number;
        return 1;
    }
}

void input_processes(Process processes[], int *count) {

    printf("\nHow many processes do you want to enter? ");

    if (!read_integer("", count)) {
        *count = 0;
        return;
    }

    while (*count < 1 || *count > MAX_PROCESSES) {

        printf("Invalid number! Enter between 1 and %d.\n",
               MAX_PROCESSES);

        if (!read_integer("Number of processes: ", count)) {
            *count = 0;
            return;
        }
    }

    for (int i = 0; i < *count; i++) {

        printf("\n--- Process P%d ---\n", i + 1);

        processes[i].pid = i + 1;

        while (1) {

            if (!read_integer("Arrival Time: ",
                              &processes[i].arrival_time)) {
                *count = 0;
                return;
            }

            if (processes[i].arrival_time >= 0)
                break;

            printf("Arrival time cannot be negative!\n");
        }

        while (1) {

            if (!read_integer("CPU Burst Time: ",
                              &processes[i].burst_time)) {
                *count = 0;
                return;
            }

            if (processes[i].burst_time > 0)
                break;

            printf("Burst time must be greater than zero!\n");
        }

        while (1) {

            if (!read_integer("Priority (1 = highest): ",
                              &processes[i].priority)) {
                *count = 0;
                return;
            }

            if (processes[i].priority > 0)
                break;

            printf("Priority must be greater than zero!\n");
        }

        processes[i].remaining_time = processes[i].burst_time;
        processes[i].start_time = -1;
        processes[i].completion_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].response_time = 0;
    }
}

void display_processes(Process processes[], int count) {

    printf("\n========== PROCESS TABLE ==========\n");

    printf("%-10s %-15s %-15s %-10s\n",
           "PID", "Arrival Time", "Burst Time", "Priority");

    for (int i = 0; i < count; i++) {

        printf("P%-9d %-15d %-15d %-10d\n",
               processes[i].pid,
               processes[i].arrival_time,
               processes[i].burst_time,
               processes[i].priority);
    }
}
