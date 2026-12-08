#ifndef REAL_EXEC_H
#define REAL_EXEC_H

#include "process.h"
#include "gantt.h"

#define TICK_MS        50    /* 1 time unit = 50 ms of real time */
#define MAX_REAL_UNITS 600   /* at most about 30 seconds per run */
#define MAX_REAL_PROCS 20

/* Create one real child process per entry and dispatch them in the order
   given by the Gantt chart. Returns 1 on success, 0 on failure. */
int run_real(const Process p[], int count, const GanttChart *chart);

#endif
