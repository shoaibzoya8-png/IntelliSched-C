#ifndef KNN_H
#define KNN_H

#include "scheduler.h"

#define KNN_K             5
#define KNN_TRAINING_SIZE 600
#define KNN_FEATURES      5

/* Features: process count, average burst, burst std deviation,
   average gap between arrivals, average priority */
void knn_features(const Process p[], int count, float f[KNN_FEATURES]);

/* Build training data for the given RR quantum (fixed seed) */
void knn_train(int quantum, GanttChart *chart);

Algorithm knn_predict(const Process p[], int count);

/* Simple hand-written rule, used as the non-AI baseline */
Algorithm heuristic_predict(const Process p[], int count);

/* Upper bound: tries all algorithms and returns the best waiting time */
Algorithm oracle_best(const Process p[], int count, int quantum, GanttChart *chart);

#endif
