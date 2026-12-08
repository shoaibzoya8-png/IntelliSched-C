#include <stdio.h>
#include "input.h"
#include "deadlock.h"

#define MAX_P 10
#define MAX_R 10

void deadlock_menu(void)
{
    int allocation[MAX_P][MAX_R];
    int request[MAX_P][MAX_R];
    int available[MAX_R];
    int work[MAX_R];

    int finish[MAX_P] = {0};
    int n, r;

    printf("\n========== DEADLOCK DETECTION ==========\n");

    n = read_int("Number of processes (1-10): ", 1, MAX_P);
    r = read_int("Number of resource types (1-10): ", 1, MAX_R);
    printf("\nAllocation Matrix (%d values per row):\n", r);

    for (int i = 0; i < n; i++) {
        char prompt[16];
        snprintf(prompt, sizeof(prompt), "P%d: ", i);
        read_row(prompt, allocation[i], r, 0, 1000);
    }

    printf("\nRequest Matrix (%d values per row):\n", r);

    for (int i = 0; i < n; i++) {
        char prompt[16];
        snprintf(prompt, sizeof(prompt), "P%d: ", i);
        read_row(prompt, request[i], r, 0, 1000);
    }

    read_row("\nAvailable Resources: ", available, r, 0, 1000);

    for (int j = 0; j < r; j++)
        work[j] = available[j];

    for (int i = 0; i < n; i++) {
        int zero_allocation = 1;

        for (int j = 0; j < r; j++) {
            if (allocation[i][j] != 0) {
                zero_allocation = 0;
                break;
            }
        }

        finish[i] = zero_allocation;
    }

    int progress = 1;

    while (progress) {
        progress = 0;

        for (int i = 0; i < n; i++) {
            if (finish[i])
                continue;

            int possible = 1;

            for (int j = 0; j < r; j++) {
                if (request[i][j] > work[j]) {
                    possible = 0;
                    break;
                }
            }

            if (possible) {
                for (int j = 0; j < r; j++) {
                    work[j] += allocation[i][j];
                }

                finish[i] = 1;
                progress = 1;
            }
        }
    }

    printf("\n========== DEADLOCK RESULT ==========\n");

    int deadlock_found = 0;

    for (int i = 0; i < n; i++) {
        if (!finish[i]) {
            printf("P%d is DEADLOCKED!\n", i);
            deadlock_found = 1;
        }
    }

    if (!deadlock_found) {
        printf("NO DEADLOCK DETECTED!\n");
        printf("All processes can complete.\n");
    }

    printf("=====================================\n");
}
