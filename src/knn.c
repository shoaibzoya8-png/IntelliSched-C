#include <math.h>
#include "knn.h"
#include "workload.h"

#define TRAINING_SEED 12345u

typedef struct {
    float f[KNN_FEATURES];
    Algorithm label;
} Sample;

static Sample data[KNN_TRAINING_SIZE];
static float low[KNN_FEATURES], high[KNN_FEATURES];
static int trained_quantum = 0;

void knn_features(const Process p[], int count, float f[KNN_FEATURES])
{
    float burst = 0, priority = 0, square = 0;
    int first = p[0].arrival_time, last = p[0].arrival_time;

    for (int i = 0; i < count; i++) {
        burst += p[i].burst_time;
        priority += p[i].priority;

        if (p[i].arrival_time < first) first = p[i].arrival_time;
        if (p[i].arrival_time > last)  last = p[i].arrival_time;
    }

    burst /= count;

    for (int i = 0; i < count; i++)
        square += (p[i].burst_time - burst) * (p[i].burst_time - burst);

    f[0] = count;
    f[1] = burst;
    f[2] = sqrtf(square / count);
    f[3] = count > 1 ? (float)(last - first) / (count - 1) : 0;
    f[4] = priority / count;
}

/* On a tie the earlier entry in 'order' wins (simpler algorithm first) */
Algorithm oracle_best(const Process p[], int count, int quantum, GanttChart *chart)
{
    static const Algorithm order[ALGO_COUNT] =
        {ALGO_FCFS, ALGO_SJF, ALGO_PRIORITY, ALGO_RR, ALGO_MLFQ};

    Algorithm best = order[0];
    float best_wait = run_algorithm(best, p, count, quantum, 0, chart).waiting;

    for (int i = 1; i < ALGO_COUNT; i++) {
        float wait = run_algorithm(order[i], p, count, quantum, 0, chart).waiting;

        if (wait < best_wait - 0.0001f) {
            best_wait = wait;
            best = order[i];
        }
    }

    return best;
}

void knn_train(int quantum, GanttChart *chart)
{
    if (quantum == trained_quantum)
        return;

    workload_seed(TRAINING_SEED);

    for (int s = 0; s < KNN_TRAINING_SIZE; s++) {
        Process p[MAX_PROCESSES];
        int count = workload_generate(p, s % 3 == 0 ? LOAD_HEAVY : LOAD_NORMAL);

        knn_features(p, count, data[s].f);
        data[s].label = oracle_best(p, count, quantum, chart);

        for (int j = 0; j < KNN_FEATURES; j++) {
            if (s == 0 || data[s].f[j] < low[j])  low[j] = data[s].f[j];
            if (s == 0 || data[s].f[j] > high[j]) high[j] = data[s].f[j];
        }
    }

    trained_quantum = quantum;
}

Algorithm knn_predict(const Process p[], int count)
{
    float f[KNN_FEATURES];
    float distance[KNN_TRAINING_SIZE];
    int used[KNN_TRAINING_SIZE] = {0};
    float votes[ALGO_COUNT] = {0};

    knn_features(p, count, f);

    /* Squared Euclidean distance on min-max scaled features */
    for (int s = 0; s < KNN_TRAINING_SIZE; s++) {
        distance[s] = 0;

        for (int j = 0; j < KNN_FEATURES; j++) {
            float range = high[j] > low[j] ? high[j] - low[j] : 1;
            float d = (f[j] - data[s].f[j]) / range;
            distance[s] += d * d;
        }
    }

    /* K nearest neighbours; closer ones get a bigger vote */
    for (int k = 0; k < KNN_K; k++) {
        int nearest = -1;

        for (int s = 0; s < KNN_TRAINING_SIZE; s++)
            if (!used[s] && (nearest == -1 || distance[s] < distance[nearest]))
                nearest = s;

        used[nearest] = 1;
        votes[data[nearest].label] += 1.0f / (0.001f + distance[nearest]);
    }

    int best = 0;

    for (int a = 1; a < ALGO_COUNT; a++)
        if (votes[a] > votes[best])
            best = a;

    return (Algorithm)best;
}

Algorithm heuristic_predict(const Process p[], int count)
{
    float f[KNN_FEATURES];
    knn_features(p, count, f);

    /* Similar burst times: order hardly matters, use FCFS. Else SJF. */
    return f[2] < 0.15f * f[1] ? ALGO_FCFS : ALGO_SJF;
}
