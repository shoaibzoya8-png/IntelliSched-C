#ifndef AI_SCHEDULER_H
#define AI_SCHEDULER_H

#include "process.h"
#include "comparison.h"

void ai_scheduler_recommend(
    Process processes[],
    int count,
    ComparisonResult results[],
    int result_count
);

#endif
