#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#include "knn.h"
#include "scheduler.h"

#define FEATURE_COUNT KNN_FEATURE_COUNT

// Algorithm classes:
// 0 = FCFS
// 1 = SJF
// 2 = Round Robin
// 3 = Priority
// 4 = MLFQ

static const char *algorithm_names[] = {
    "FCFS",
    "SJF",
    "Round Robin",
    "Priority",
    "MLFQ"
};

static TrainingSample training_data[KNN_TRAINING_SIZE];

static int silence_stdout(void)
{
    fflush(stdout);

    int saved_stdout = dup(STDOUT_FILENO);
    int devnull = open("/dev/null", O_WRONLY);

    if (saved_stdout < 0 || devnull < 0) {
        if (saved_stdout >= 0)
            close(saved_stdout);

        if (devnull >= 0)
            close(devnull);

        return -1;
    }

    if (dup2(devnull, STDOUT_FILENO) < 0) {
        close(saved_stdout);
        close(devnull);
        return -1;
    }

    close(devnull);
    return saved_stdout;
}

static void restore_stdout(int saved_stdout)
{
    if (saved_stdout >= 0) {
        fflush(stdout);
        dup2(saved_stdout, STDOUT_FILENO);
        close(saved_stdout);
    }
}

static float average_waiting_time(Process processes[], int count)
{
    float total = 0;

    for (int i = 0; i < count; i++) {
        total += processes[i].waiting_time;
    }

    return total / count;
}

static int evaluate_workload(Process original[], int count)
{
    Process copies[5][MAX_PROCESSES];
    float averages[5];

    for (int i = 0; i < 5; i++) {
        memcpy(copies[i], original, count * sizeof(Process));
    }

    int saved_stdout = silence_stdout();

    GanttChart chart;

    initialize_gantt(&chart);
    fcfs_schedule(copies[0], count, &chart);

    sjf_schedule(copies[1], count);

    round_robin(copies[2], count, 2);

    priority_schedule(copies[3], count);

    initialize_gantt(&chart);
    mlfq_schedule(copies[4], count, &chart);

    restore_stdout(saved_stdout);

    for (int i = 0; i < 5; i++) {
        averages[i] = average_waiting_time(copies[i], count);
    }

    int best_algorithm = 0;
    float best_waiting = averages[0];

    int tie_count = 1;
    static int tie_breaker = 0;

    for (int i = 1; i < 5; i++) {

        if (averages[i] < best_waiting - 0.0001f) {

            best_waiting = averages[i];
            best_algorithm = i;
            tie_count = 1;

        }
        else if (averages[i] - best_waiting < 0.0001f &&
                 best_waiting - averages[i] < 0.0001f) {

            tie_count++;

            if (tie_breaker % tie_count == 0) {
                best_algorithm = i;
            }
        }
    }

    tie_breaker++;

    return best_algorithm;
}

static void generate_training_data(void)
{
    int class_counts[5] = {0};

    for (int sample = 0; sample < KNN_TRAINING_SIZE; sample++) {

        Process workload[MAX_PROCESSES] = {0};

        int count = 2 + (sample % 5);

        float total_burst = 0;
        float total_priority = 0;

        for (int p = 0; p < count; p++) {

            workload[p].pid = p + 1;

            workload[p].arrival_time =
                (sample * 3 + p * 2) % 7;

            workload[p].burst_time =
                1 + ((sample * 7 + p * 3) % 10);

            workload[p].priority =
                1 + ((sample + p * 2) % 5);

            total_burst += workload[p].burst_time;
            total_priority += workload[p].priority;
        }

        training_data[sample].process_count = count;

        training_data[sample].avg_burst_time =
            total_burst / count;

        training_data[sample].avg_priority =
            total_priority / count;

        training_data[sample].algorithm_class =
            evaluate_workload(workload, count);

        class_counts[training_data[sample].algorithm_class]++;
    }

    printf("\n========== KNN TRAINING DISTRIBUTION ==========\n");

    for (int i = 0; i < 5; i++) {

        printf("%-12s : %d samples\n",
               algorithm_names[i],
               class_counts[i]);
    }

    printf("===============================================\n");
}

void knn_recommend(
    Process processes[],
    int count,
    ComparisonResult results[],
    int result_count
)
{
    if (count <= 0 || result_count <= 0) {
        printf("\nKNN: Insufficient data.\n");
        return;
    }

    if (KNN_K <= 0 || KNN_K > KNN_TRAINING_SIZE) {
        printf("\nKNN: Invalid K value.\n");
        return;
    }

    generate_training_data();

    float avg_burst = 0;
    float avg_priority = 0;

    for (int i = 0; i < count; i++) {

        avg_burst += processes[i].burst_time;
        avg_priority += processes[i].priority;
    }

    avg_burst /= count;
    avg_priority /= count;

    float distances[KNN_TRAINING_SIZE];

    // Calculate normalized squared Euclidean distances

    for (int i = 0; i < KNN_TRAINING_SIZE; i++) {

        float d1 =
            (count - training_data[i].process_count) / 5.0f;

        float d2 =
            (avg_burst - training_data[i].avg_burst_time) / 10.0f;

        float d3 =
            (avg_priority - training_data[i].avg_priority) / 4.0f;

        distances[i] =
            d1 * d1 +
            d2 * d2 +
            d3 * d3;
    }

    // Distance-weighted voting

    float weighted_votes[5] = {0};

    // Find K nearest neighbors

    int selected[KNN_K];

    for (int k = 0; k < KNN_K; k++) {

        int nearest = -1;
        float min_distance = 999999.0f;

        for (int i = 0; i < KNN_TRAINING_SIZE; i++) {

            int already_selected = 0;

            for (int j = 0; j < k; j++) {

                if (selected[j] == i) {
                    already_selected = 1;
                    break;
                }
            }

            if (!already_selected &&
                distances[i] < min_distance) {

                min_distance = distances[i];
                nearest = i;
            }
        }

        if (nearest < 0) {
            printf("\nKNN: Unable to find nearest neighbor.\n");
            return;
        }

        selected[k] = nearest;

        int algorithm =
            training_data[nearest].algorithm_class;

        // Closer samples receive higher voting weight

        weighted_votes[algorithm] +=
            1.0f / (1.0f + distances[nearest]);
    }

    // Select class with highest weighted vote

    int best_class = 0;

    float best_weight = weighted_votes[0];

    for (int i = 1; i < 5; i++) {

        if (weighted_votes[i] > best_weight) {

            best_weight = weighted_votes[i];
            best_class = i;
        }
    }

    // Find predicted algorithm in comparison results

    int found = 0;

    printf("\n========== KNN MACHINE LEARNING ==========\n");

    printf("Processes analyzed: %d\n", count);

    printf("Average Burst Time: %.2f\n", avg_burst);

    printf("Average Priority: %.2f\n", avg_priority);

    for (int i = 0; i < result_count; i++) {

        if (strcmp(
                results[i].algorithm_name,
                algorithm_names[best_class]
            ) == 0) {

            printf("KNN Recommended Algorithm: %s\n",
                   results[i].algorithm_name);

            printf("Average Waiting Time: %.2f\n",
                   results[i].avg_waiting_time);

            found = 1;
            break;
        }
    }

    if (!found) {

        printf("Predicted Algorithm: %s\n",
               algorithm_names[best_class]);

        printf("Algorithm result not found.\n");
    }

    printf("==========================================\n");
}

