#include <stdio.h>
#include "bankers.h"

#define MAX_P 10
#define MAX_R 10

void bankers_menu(void) {

    int allocation[MAX_P][MAX_R];
    int maximum[MAX_P][MAX_R];
    int need[MAX_P][MAX_R];
    int available[MAX_R];

    int finish[MAX_P] = {0};
    int safe_sequence[MAX_P];

    int n, r;

    printf("\n========== BANKER'S ALGORITHM ==========\n");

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

    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);

        for (int j = 0; j < r; j++) {
            if (scanf("%d", &allocation[i][j]) != 1 ||
                allocation[i][j] < 0) {
                printf("Invalid allocation!\n");
                return;
            }
        }
    }

    printf("\nEnter Maximum Matrix:\n");

    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);

        for (int j = 0; j < r; j++) {
            if (scanf("%d", &maximum[i][j]) != 1 ||
                maximum[i][j] < allocation[i][j]) {
                printf("Invalid maximum claim!\n");
                return;
            }

            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    printf("\nEnter Available Resources:\n");

    for (int j = 0; j < r; j++) {
        if (scanf("%d", &available[j]) != 1 ||
            available[j] < 0) {
            printf("Invalid available resources!\n");
            return;
        }
    }

    printf("\n========== NEED MATRIX ==========\n");

    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);

        for (int j = 0; j < r; j++)
            printf("%d ", need[i][j]);

        printf("\n");
    }

    int work[MAX_R];

    for (int j = 0; j < r; j++)
        work[j] = available[j];

    int count = 0;

    while (count < n) {

        int found = 0;

        for (int i = 0; i < n; i++) {

            if (finish[i])
                continue;

            int possible = 1;

            for (int j = 0; j < r; j++) {
                if (need[i][j] > work[j]) {
                    possible = 0;
                    break;
                }
            }

            if (possible) {

                for (int j = 0; j < r; j++)
                    work[j] += allocation[i][j];

                safe_sequence[count++] = i;
                finish[i] = 1;

                found = 1;
            }
        }

        if (!found)
            break;
    }

    printf("\n========== BANKER'S RESULT ==========\n");

    if (count == n) {

        printf("SYSTEM IS IN SAFE STATE!\n");

        printf("Safe Sequence: ");

        for (int i = 0; i < n; i++) {
            printf("P%d", safe_sequence[i]);

            if (i < n - 1)
                printf(" -> ");
        }

        printf("\n");

    } else {

        printf("SYSTEM IS NOT IN A SAFE STATE!\n");
        printf("No safe sequence found.\n");
    }
}
