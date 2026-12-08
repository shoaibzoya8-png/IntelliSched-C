#include <stdio.h>
#include "input.h"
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

    n = read_int("Number of processes (1-10): ", 1, MAX_P);
    r = read_int("Number of resource types (1-10): ", 1, MAX_R);
    printf("\nAllocation Matrix (%d values per row):\n", r);

    for (int i = 0; i < n; i++) {
        char prompt[16];
        snprintf(prompt, sizeof(prompt), "P%d: ", i);
        read_row(prompt, allocation[i], r, 0, 1000);
    }

    printf("\nMaximum Matrix (%d values per row):\n", r);

    for (int i = 0; i < n; i++) {
        char prompt[16];
        snprintf(prompt, sizeof(prompt), "P%d: ", i);

        int valid = 0;

        while (!valid) {
            read_row(prompt, maximum[i], r, 0, 1000);
            valid = 1;

            for (int j = 0; j < r; j++)
                if (maximum[i][j] < allocation[i][j])
                    valid = 0;

            if (!valid)
                printf("Maximum cannot be less than allocation.\n");
        }

        for (int j = 0; j < r; j++)
            need[i][j] = maximum[i][j] - allocation[i][j];
    }

    read_row("\nAvailable Resources: ", available, r, 0, 1000);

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
