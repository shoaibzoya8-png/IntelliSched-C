#ifndef GANTT_H
#define GANTT_H

#define MAX_GANTT_SEGMENTS 1000

typedef struct {
    int pid;
    int start_time;
    int end_time;
} GanttSegment;

typedef struct {
    GanttSegment segments[MAX_GANTT_SEGMENTS];
    int count;
} GanttChart;

void initialize_gantt(GanttChart *chart);

void add_gantt_segment(
    GanttChart *chart,
    int pid,
    int start_time,
    int end_time
);

void display_gantt_chart(GanttChart *chart);

#endif
