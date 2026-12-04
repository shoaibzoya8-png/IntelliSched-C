#ifndef KNN_H
#define KNN_H

#include "process.h"
#include "comparison.h"

#define KNN_K 3
#define KNN_TRAINING_SIZE 50
#define KNN_FEATURE_COUNT 3

typedef struct {
    float process_count;
    float avg_burst_time;
    float avg_priority;
    int algorithm_class;
} TrainingSample;

void knn_recommend(
    Process processes[],
    int count,
    ComparisonResult results[],
    int result_count
);

#endif
