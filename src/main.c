#include <stdio.h>

#include "process.h"
#include "scheduler.h"
#include "input.h"
#include "knn.h"
#include "evaluation.h"
#include "memory.h"
#include "bankers.h"
#include "deadlock.h"
#include "real_exec.h"

static GanttChart chart;    /* large, so not kept on the stack */

static void print_result(Algorithm a, const Process p[], int count, int quantum)
{
    Process out[MAX_PROCESSES];
    Metrics m = run_algorithm(a, p, count, quantum, out, &chart);

    printf("\n========== %s ==========\n", algorithm_name(a));
    printf("%-8s %-8s %-12s %-10s %-12s %-10s\n",
           "PID", "Start", "Completion", "Waiting", "Turnaround", "Response");

    for (int i = 0; i < count; i++)
        printf("P%-7d %-8d %-12d %-10d %-12d %-10d\n",
               out[i].pid, out[i].start_time, out[i].completion_time,
               out[i].waiting_time, out[i].turnaround_time, out[i].response_time);

    printf("Average Waiting %.2f | Turnaround %.2f | Response %.2f\n",
           m.waiting, m.turnaround, m.response);

    display_gantt_chart(&chart);
}

static void compare_all(const Process p[], int count, int quantum)
{
    for (int a = 0; a < ALGO_COUNT; a++)
        print_result((Algorithm)a, p, count, quantum);

    printf("\n========== COMPARISON ==========\n");
    printf("%-15s %-12s %-12s %-12s\n", "Algorithm", "Waiting", "Turnaround", "Response");

    for (int a = 0; a < ALGO_COUNT; a++) {
        Metrics m = run_algorithm((Algorithm)a, p, count, quantum, 0, &chart);
        printf("%-15s %-12.2f %-12.2f %-12.2f\n",
               algorithm_name((Algorithm)a), m.waiting, m.turnaround, m.response);
    }
}

/* The AI makes the scheduling decision and that algorithm is executed */
static void ai_schedule(const Process p[], int count, int quantum)
{
    knn_train(quantum, &chart);

    Algorithm chosen = knn_predict(p, count);
    Algorithm best = oracle_best(p, count, quantum, &chart);

    printf("\nKNN chose: %s. Running it now.\n", algorithm_name(chosen));
    print_result(chosen, p, count, quantum);

    float ai = run_algorithm(chosen, p, count, quantum, 0, &chart).waiting;
    float top = run_algorithm(best, p, count, quantum, 0, &chart).waiting;

    printf("\nCheck against oracle: best is %s (%.2f), KNN got %.2f\n",
           algorithm_name(best), top, ai);
}

/* AI picks the algorithm, then real Linux processes run in that order */
static void ai_real_run(const Process p[], int count, int quantum)
{
    knn_train(quantum, &chart);

    Algorithm chosen = knn_predict(p, count);
    Metrics m = run_algorithm(chosen, p, count, quantum, 0, &chart);

    printf("\nKNN chose: %s. Starting real processes (Ctrl+C to stop)...\n\n",
           algorithm_name(chosen));

    if (run_real(p, count, &chart))
        printf("Simulated average waiting: %.1f ms\n", m.waiting * TICK_MS);
}

int main(void)
{
    Process processes[MAX_PROCESSES];
    int count = 0;
    int quantum = 2;

    while (1) {
        printf("\n====================================\n");
        printf("          INTELLISCHED-C\n");
        printf("====================================\n");
        printf("1. Enter processes (current: %d)\n", count);
        printf("2. Set time quantum (current: %d)\n", quantum);
        printf("3. Run and compare all schedulers\n");
        printf("4. AI scheduler (KNN decides)\n");
        printf("5. Evaluation experiments (saves results.csv)\n");
        printf("6. Page replacement\n");
        printf("7. Banker's algorithm\n");
        printf("8. Deadlock detection\n");
        printf("9. AI scheduler on REAL processes\n");
        printf("0. Exit\n");

        int choice = read_int("Choice: ", 0, 9);

        if ((choice == 3 || choice == 4 || choice == 9) && count == 0) {
            printf("\nEnter processes first (option 1).\n");
            continue;
        }

        switch (choice) {
        case 0: return 0;
        case 1: input_processes(processes, &count);
                display_processes(processes, count); break;
        case 2: quantum = read_int("Time quantum (1-100): ", 1, MAX_QUANTUM); break;
        case 3: compare_all(processes, count, quantum); break;
        case 4: ai_schedule(processes, count, quantum); break;
        case 5: run_evaluation(quantum, "results.csv", &chart); break;
        case 6: memory_menu(); break;
        case 7: bankers_menu(); break;
        case 8: deadlock_menu(); break;
        case 9: ai_real_run(processes, count, quantum); break;
        }
    }
}
