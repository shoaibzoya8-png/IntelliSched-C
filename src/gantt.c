#include <stdio.h>
#include "gantt.h"

void initialize_gantt(GanttChart *chart) {
    chart->count = 0;
}

void add_gantt_segment(
    GanttChart *chart,
    int pid,
    int start_time,
    int end_time
) {
    if (chart->count >= MAX_GANTT_SEGMENTS) {
        printf("Gantt Chart capacity reached!\n");
        return;
    }

    GanttSegment *segment = &chart->segments[chart->count];

    segment->pid = pid;
    segment->start_time = start_time;
    segment->end_time = end_time;

    chart->count++;
}

void display_gantt_chart(GanttChart *chart) {

    if (chart->count == 0) {
        printf("\nNo execution data available.\n");
        return;
    }

    printf("\n========== GANTT CHART ==========\n\n");

    for (int i = 0; i < chart->count; i++) {
        printf("+--------");
    }

    printf("+\n");

    for (int i = 0; i < chart->count; i++) {
        if (chart->segments[i].pid == -1) {
            printf("| IDLE   ");
        } else {
            printf("| P%-6d", chart->segments[i].pid);
        }
    }

    printf("|\n");

    for (int i = 0; i < chart->count; i++) {
        printf("+--------");
    }

    printf("+\n");

    printf("%-8d", chart->segments[0].start_time);

    for (int i = 0; i < chart->count; i++) {
        printf("%-8d", chart->segments[i].end_time);
    }

    printf("\n");
}
