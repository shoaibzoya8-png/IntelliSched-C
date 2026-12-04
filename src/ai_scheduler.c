#include <stdio.h>
#include "ai_scheduler.h"

void ai_scheduler_recommend(
    Process processes[],
    int count,
    ComparisonResult results[],
    int result_count
) {
    (void)processes;

    if (count <= 0 || result_count <= 0) {
        printf("\nAI Scheduler: Insufficient data.\n");
        return;
    }

    printf("\n========== AI SCHEDULER RECOMMENDATION ==========\n");

    printf("Processes analyzed: %d\n", count);

    int best_index = 0;

    for (int i = 1; i < result_count; i++) {
        if (results[i].avg_waiting_time <
            results[best_index].avg_waiting_time) {
            best_index = i;
        }
    }

    printf("Recommended Algorithm: %s\n",
           results[best_index].algorithm_name);

    printf("Average Waiting Time: %.2f\n",
           results[best_index].avg_waiting_time);

    printf("Average Turnaround Time: %.2f\n",
           results[best_index].avg_turnaround_time);

    printf("Average Response Time: %.2f\n",
           results[best_index].avg_response_time);

    printf("=================================================\n");
}
