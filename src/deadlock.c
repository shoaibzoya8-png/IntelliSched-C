#include <stdio.h>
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

    printf("Enter number of processes (1-10): ");

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_P) {
        printf("Invalid process count!\n");
        return;
    }

    printf("Enter number of resource types (1-10): ");

    if (scanf("%d", &r) != 1 || r < 1 || r > MAX_R) {
        printf("Invalid resource count!\n");
        return;
    }

    printf("\nEnter Allocation Matrix:\n");
    printf("Enter %d values on each process line.\n", r);

    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);

        for (int j = 0; j < r; j++) {
            if (scanf("%d", &allocation[i][j]) != 1 ||
                allocation[i][j] < 0) {
                printf("Invalid allocation value!\n");
                return;
            }
        }
    }

    printf("\nEnter Request Matrix:\n");
    printf("Enter %d values on each process line.\n", r);

    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);

        for (int j = 0; j < r; j++) {
            if (scanf("%d", &request[i][j]) != 1 ||
                request[i][j] < 0) {
                printf("Invalid request value!\n");
                return;
            }
        }
    }

    printf("\nEnter Available Resources (%d values):\n", r);

    for (int j = 0; j < r; j++) {
        if (scanf("%d", &available[j]) != 1 ||
            available[j] < 0) {
            printf("Invalid available resource value!\n");
            return;
        }

        work[j] = available[j];
    }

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
