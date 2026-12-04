#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;

    int start_time;
    int completion_time;

    int waiting_time;
    int turnaround_time;
    int response_time;

    int remaining_time;

} Process;

void input_processes(Process processes[], int *count);
void display_processes(Process processes[], int count);

#endif

