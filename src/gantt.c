#include <stdio.h>
#include "gantt.h"

void initialize_gantt(GanttChart *chart)
{
    chart->count = 0;
}

void add_gantt_segment(GanttChart *chart, int pid, int start_time, int end_time)
{
    /* Same process continuing: extend the last block */
    if (chart->count > 0) {
        GanttSegment *last = &chart->segments[chart->count - 1];

        if (last->pid == pid && last->end_time == start_time) {
            last->end_time = end_time;
            return;
        }
    }

    if (chart->count < MAX_GANTT_SEGMENTS)
        chart->segments[chart->count++] = (GanttSegment){pid, start_time, end_time};
}

static void print_border(int blocks)
{
    for (int i = 0; i < blocks; i++)
        printf("+--------");
    printf("+\n");
}

void display_gantt_chart(const GanttChart *chart)
{
    int shown = chart->count < GANTT_SHOW_LIMIT ? chart->count : GANTT_SHOW_LIMIT;

    printf("\nGantt Chart:\n");

    for (int first = 0; first < shown; first += GANTT_PER_ROW) {
        int n = shown - first < GANTT_PER_ROW ? shown - first : GANTT_PER_ROW;

        print_border(n);

        for (int i = first; i < first + n; i++) {
            if (chart->segments[i].pid == -1)
                printf("| IDLE   ");
            else
                printf("| P%-6d", chart->segments[i].pid);
        }
        printf("|\n");

        print_border(n);

        printf("%-9d", chart->segments[first].start_time);
        for (int i = first; i < first + n; i++)
            printf("%-9d", chart->segments[i].end_time);
        printf("\n");
    }

    if (chart->count > shown)
        printf("... %d more blocks not shown\n", chart->count - shown);
}
