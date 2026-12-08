#ifndef EVALUATION_H
#define EVALUATION_H

#include "gantt.h"

/* Compare classical, heuristic, KNN and oracle; writes results.csv */
int run_evaluation(int quantum, const char *csv_path, GanttChart *chart);

#endif
