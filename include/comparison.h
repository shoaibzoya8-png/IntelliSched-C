#ifndef COMPARISON_H
#define COMPARISON_H

#include "process.h"

#define MAX_ALGORITHMS 5

typedef struct {
    char algorithm_name[30];
    float avg_waiting_time;
    float avg_turnaround_time;
    float avg_response_time;
} ComparisonResult;

void record_comparison(
    Process processes[],
    int count,
    const char *name,
    ComparisonResult results[],
    int *result_count
);

void display_comparison(
    ComparisonResult results[],
    int result_count
);

void recommend_best_algorithm(
    ComparisonResult results[],
    int result_count
);

#endif
