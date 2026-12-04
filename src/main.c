#include <stdio.h>
#include <string.h>

#include "knn.h"
#include "ai_scheduler.h"
#include "process.h"
#include "scheduler.h"
#include "gantt.h"
#include "memory.h"
#include "bankers.h"
#include "deadlock.h"
#include "comparison.h"

int main() {

    Process processes[MAX_PROCESSES];
    Process fcfs_processes[MAX_PROCESSES];
    Process sjf_processes[MAX_PROCESSES];
    Process rr_processes[MAX_PROCESSES];
    Process priority_processes[MAX_PROCESSES];
    Process mlfq_processes[MAX_PROCESSES];

    GanttChart chart;

    ComparisonResult results[MAX_ALGORITHMS] = {0};
    int result_count = 0;

    int count = 0;

    printf("\n====================================\n");
    printf("          INTELLISCHED-C\n");
    printf("    AI-Based CPU Scheduling System\n");
    printf("====================================\n");

    printf("\nWelcome to Scheduler Kingdom!\n");

    input_processes(processes, &count);

    if (count == 0) {
        printf("\nNo valid processes entered.\n");
        return 1;
    }

    display_processes(processes, count);

    // FCFS
    memcpy(fcfs_processes, processes, count * sizeof(Process));

    fcfs_schedule(fcfs_processes, count, &chart);
    display_gantt_chart(&chart);

    record_comparison(fcfs_processes, count,
                      "FCFS", results, &result_count);

    // SJF
    memcpy(sjf_processes, processes, count * sizeof(Process));

    sjf_schedule(sjf_processes, count);

    record_comparison(sjf_processes, count,
                      "SJF", results, &result_count);

    // Round Robin
    memcpy(rr_processes, processes, count * sizeof(Process));

    int quantum;

    printf("\nEnter Time Quantum for Round Robin: ");
    scanf("%d", &quantum);

    if (quantum <= 0) {
        printf("Invalid time quantum!\n");
        return 1;
    }

    round_robin(rr_processes, count, quantum);

    record_comparison(rr_processes, count,
                      "Round Robin", results, &result_count);

    // Priority
    memcpy(priority_processes, processes, count * sizeof(Process));

    priority_schedule(priority_processes, count);

    record_comparison(priority_processes, count,
                      "Priority", results, &result_count);

    // MLFQ
    memcpy(mlfq_processes, processes, count * sizeof(Process));

    mlfq_schedule(mlfq_processes, count, &chart);
    display_gantt_chart(&chart);

    record_comparison(mlfq_processes, count,
                      "MLFQ", results, &result_count);

    // Display comparison
    display_comparison(results, result_count);
    // AI Recommendation
    recommend_best_algorithm(results, result_count);
    // AI Scheduler
    ai_scheduler_recommend(processes, count, results, result_count); 

    // KNN Machine Learning
    knn_recommend(processes, count, results, result_count);
    
    // Other OS modules
    memory_menu();

    bankers_menu();

    deadlock_menu();

    return 0;
}
