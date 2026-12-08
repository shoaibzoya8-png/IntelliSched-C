#include "workload.h"

static unsigned int state = 1;

void workload_seed(unsigned int seed)
{
    state = seed;
}

static int random_between(int low, int high)
{
    state = state * 1103515245u + 12345u;
    return low + (int)((state >> 16) % (unsigned int)(high - low + 1));
}

int workload_generate(Process p[], LoadType type)
{
    int count     = type == LOAD_HEAVY ? random_between(40, 100) : random_between(3, 10);
    int max_burst = type == LOAD_HEAVY ? 100 : 20;
    int spread    = random_between(0, count * 5);   /* arrivals: bunched or spread out */
    int uniform   = random_between(0, 3) == 0;      /* sometimes similar burst times */
    int base      = random_between(2, max_burst - 2);

    for (int i = 0; i < count; i++) {
        p[i] = (Process){0};
        p[i].pid = i + 1;
        p[i].arrival_time = random_between(0, spread);
        p[i].burst_time = uniform ? random_between(base - 1, base + 1)
                                  : random_between(1, max_burst);
        p[i].priority = random_between(1, 5);
    }

    return count;
}
