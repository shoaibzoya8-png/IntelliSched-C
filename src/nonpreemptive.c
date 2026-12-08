#include "nonpreemptive.h"

void run_nonpreemptive(Process p[], int count, GanttChart *chart, Before before)
{
    int time = 0;

    for (int done = 0; done < count; done++) {
        int best = -1;
        int next_arrival = -1;

        for (int i = 0; i < count; i++) {
            if (p[i].start_time != -1)
                continue;   /* already finished */

            if (p[i].arrival_time <= time) {
                if (best == -1 || before(&p[i], &p[best]))
                    best = i;
            } else if (next_arrival == -1 || p[i].arrival_time < next_arrival) {
                next_arrival = p[i].arrival_time;
            }
        }

        /* Nothing has arrived: jump straight to the next arrival */
        if (best == -1) {
            add_gantt_segment(chart, -1, time, next_arrival);
            time = next_arrival;
            done--;
            continue;
        }

        p[best].start_time = time;
        time += p[best].burst_time;
        p[best].completion_time = time;
        add_gantt_segment(chart, p[best].pid, p[best].start_time, time);
    }
}
