#include <stdio.h>
#include <string.h>
#include "comparison.h"

void record_comparison(
    Process processes[],
    int count,
    const char *name,
    ComparisonResult results[],
    int *result_count
) {
    if (count <= 0 || *result_count >= MAX_ALGORITHMS)
        return;

    float total_waiting = 0;
    float total_turnaround = 0;
    float total_response = 0;

    for (int i = 0; i < count; i++) {
        total_waiting += processes[i].waiting_time;
        total_turnaround += processes[i].turnaround_time;
        total_response += processes[i].response_time;
    }

    ComparisonResult *result = &results[*result_count];

    snprintf(result->algorithm_name,
             sizeof(result->algorithm_name), "%s", name);

    result->avg_waiting_time = total_waiting / count;
    result->avg_turnaround_time = total_turnaround / count;
    result->avg_response_time = total_response / count;

    (*result_count)++;
}

void display_comparison(
    ComparisonResult results[],
    int result_count
) {
    printf("\n========== SCHEDULING COMPARISON ==========\n");

    printf("%-15s %-15s %-15s %-15s\n",
           "Algorithm",
           "Avg Waiting",
           "Avg Turnaround",
           "Avg Response");

    for (int i = 0; i < result_count; i++) {
        printf("%-15s %-15.2f %-15.2f %-15.2f\n",
               results[i].algorithm_name,
               results[i].avg_waiting_time,
               results[i].avg_turnaround_time,
               results[i].avg_response_time);
    }
}

void recommend_best_algorithm(
    ComparisonResult results[],
    int result_count
) {
    if (result_count <= 0) {
        printf("\nNo comparison data available.\n");
        return;
    }

    int best_waiting = 0;
    int best_response = 0;

    for (int i = 1; i < result_count; i++) {
        if (results[i].avg_waiting_time <
            results[best_waiting].avg_waiting_time) {
            best_waiting = i;
        }

        if (results[i].avg_response_time <
            results[best_response].avg_response_time) {
            best_response = i;
        }
    }

    printf("\n========== AI SCHEDULER RECOMMENDATION ==========\n");

    printf("Best Waiting Time: %s\n",
           results[best_waiting].algorithm_name);

    printf("Best Response Time: %s\n",
           results[best_response].algorithm_name);

    printf("Recommendation: %s\n",
           results[best_waiting].algorithm_name);

    printf("Reason: Lowest Average Waiting Time.\n");
}
