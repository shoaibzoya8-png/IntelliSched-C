#ifndef NONPREEMPTIVE_H
#define NONPREEMPTIVE_H

#include "scheduler.h"

/* Returns non-zero if process a should run before process b */
typedef int (*Before)(const Process *a, const Process *b);

void run_nonpreemptive(Process p[], int count, GanttChart *chart, Before before);

#endif
