#include <stdio.h>
#include "evaluation.h"
#include "knn.h"
#include "workload.h"

#define TRIALS     200
#define TEST_SEED  999u     /* different from the training seed */
#define APPROACHES 4

static const char *names[APPROACHES] = {"Classical (FCFS)", "Heuristic", "KNN (AI)", "Oracle"};

typedef struct {
    double waiting, turnaround, response;
    int optimal;
} Total;

static void test_one(const Process p[], int count, int quantum,
                     GanttChart *chart, Total total[])
{
    Algorithm choice[APPROACHES] = {
        ALGO_FCFS,
        heuristic_predict(p, count),
        knn_predict(p, count),
        oracle_best(p, count, quantum, chart)
    };

    float best = run_algorithm(choice[3], p, count, quantum, 0, chart).waiting;

    for (int a = 0; a < APPROACHES; a++) {
        Metrics m = run_algorithm(choice[a], p, count, quantum, 0, chart);

        total[a].waiting += m.waiting;
        total[a].turnaround += m.turnaround;
        total[a].response += m.response;
        total[a].optimal += m.waiting <= best + 0.0001f;
    }
}

static void report(const char *workload, int cases, const Total total[], FILE *csv)
{
    printf("\n--- %s (%d workloads) ---\n", workload, cases);
    printf("%-18s %-12s %-12s %-12s %-10s\n",
           "Approach", "Waiting", "Turnaround", "Response", "Optimal %");

    for (int a = 0; a < APPROACHES; a++) {
        double w = total[a].waiting / cases;
        double t = total[a].turnaround / cases;
        double r = total[a].response / cases;
        double o = 100.0 * total[a].optimal / cases;

        printf("%-18s %-12.2f %-12.2f %-12.2f %-10.1f\n", names[a], w, t, r, o);

        if (csv)
            fprintf(csv, "%s,%s,%.2f,%.2f,%.2f,%.1f\n", workload, names[a], w, t, r, o);
    }
}

/* Hand-made edge cases: {arrival, burst, priority} */
static int boundary_case(int which, Process p[])
{
    int count = which == 0 ? 1 : MAX_PROCESSES;

    for (int i = 0; i < count; i++) {
        p[i] = (Process){0};
        p[i].pid = i + 1;
        p[i].priority = 1;

        switch (which) {
        case 0: p[i].burst_time = 1; break;                       /* single process */
        case 1: p[i].burst_time = 10; break;                      /* all identical */
        case 2: p[i].burst_time = i == 0 ? MAX_BURST : 1; break;  /* convoy effect */
        case 3: p[i].arrival_time = i * 100; p[i].burst_time = 1; break; /* idle CPU */
        default: p[i].arrival_time = MAX_ARRIVAL;                 /* maximum values */
                 p[i].burst_time = MAX_BURST;
                 p[i].priority = MAX_PRIORITY; break;
        }
    }

    return count;
}

int run_evaluation(int quantum, const char *csv_path, GanttChart *chart)
{
    FILE *csv = fopen(csv_path, "w");

    if (csv == NULL)
        perror("Could not create CSV file (results shown on screen only)");
    else
        fprintf(csv, "workload,approach,avg_waiting,avg_turnaround,avg_response,optimal_percent\n");

    printf("\nTraining KNN (quantum = %d)...\n", quantum);
    knn_train(quantum, chart);

    Process p[MAX_PROCESSES];

    for (int type = LOAD_NORMAL; type <= LOAD_HEAVY; type++) {
        Total total[APPROACHES] = {{0}};
        workload_seed(TEST_SEED + type);

        for (int t = 0; t < TRIALS; t++) {
            int count = workload_generate(p, (LoadType)type);
            test_one(p, count, quantum, chart, total);
        }

        report(type == LOAD_NORMAL ? "Normal" : "Heavy", TRIALS, total, csv);
    }

    Total total[APPROACHES] = {{0}};

    for (int which = 0; which < 5; which++) {
        int count = boundary_case(which, p);
        test_one(p, count, quantum, chart, total);
    }

    report("Boundary", 5, total, csv);

    if (csv == NULL)
        return 0;

    if (fclose(csv) != 0) {
        perror("Error while saving CSV");
        return 0;
    }

    printf("\nResults saved to %s\n", csv_path);
    return 1;
}
