#ifndef GANTT_H
#define GANTT_H

/* Worst case: 100 processes x 1000 burst with quantum 1, plus idle gaps */
#define MAX_GANTT_SEGMENTS 101000
#define GANTT_SHOW_LIMIT   80
#define GANTT_PER_ROW      8

typedef struct {
    int pid;            /* -1 means CPU idle */
    int start_time;
    int end_time;
} GanttSegment;

typedef struct {
    GanttSegment segments[MAX_GANTT_SEGMENTS];
    int count;
} GanttChart;

void initialize_gantt(GanttChart *chart);
void add_gantt_segment(GanttChart *chart, int pid, int start_time, int end_time);
void display_gantt_chart(const GanttChart *chart);

#endif
