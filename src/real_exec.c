#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/prctl.h>

#include "real_exec.h"

/* Message a child sends to the parent through the pipe */
typedef struct {
    int index;
    long cpu_ms;
} Report;

static volatile sig_atomic_t interrupted = 0;

static void on_interrupt(int sig)
{
    (void)sig;
    interrupted = 1;    /* only set a flag; cleanup happens in the parent */
}

static long clock_ms(clockid_t id)
{
    struct timespec t;
    clock_gettime(id, &t);
    return t.tv_sec * 1000L + t.tv_nsec / 1000000L;
}

static void sleep_ms(long ms)
{
    struct timespec t = {ms / 1000, (ms % 1000) * 1000000L};

    while (nanosleep(&t, &t) == -1 && errno == EINTR && !interrupted)
        ;
}

/* Child: wait to be dispatched, use the CPU for its burst, report, exit */
static void child_work(int index, int burst, int write_fd, pid_t parent)
{
    signal(SIGINT, SIG_IGN);

    /* If the parent dies, the kernel kills this child (no orphans) */
    prctl(PR_SET_PDEATHSIG, SIGKILL);
    if (getppid() != parent)
        _exit(1);

    raise(SIGSTOP);

    /* CPU time only advances while this process is actually running */
    while (clock_ms(CLOCK_PROCESS_CPUTIME_ID) < (long)burst * TICK_MS)
        ;

    Report r = {index, clock_ms(CLOCK_PROCESS_CPUTIME_ID)};

    if (write(write_fd, &r, sizeof(r)) != (ssize_t)sizeof(r))
        _exit(1);

    _exit(0);
}

static int index_of(const Process p[], int count, int pid)
{
    for (int i = 0; i < count; i++)
        if (p[i].pid == pid)
            return i;

    return -1;
}

static int is_last_segment(const GanttChart *chart, int s)
{
    for (int t = s + 1; t < chart->count; t++)
        if (chart->segments[t].pid == chart->segments[s].pid)
            return 0;

    return 1;
}

/* Kill and reap every child that is still alive */
static void kill_all(pid_t child[], int count)
{
    for (int i = 0; i < count; i++) {
        if (child[i] > 0) {
            kill(child[i], SIGKILL);
            waitpid(child[i], NULL, 0);
            child[i] = 0;
        }
    }
}

/* Run all segments. Returns 0 if interrupted or a child failed. */
static int dispatch(const Process p[], int count, const GanttChart *chart,
                    pid_t child[], long first_run[], long finished[])
{
    long begin = clock_ms(CLOCK_MONOTONIC);

    for (int s = 0; s < chart->count && !interrupted; s++) {
        const GanttSegment *seg = &chart->segments[s];
        long slice = (long)(seg->end_time - seg->start_time) * TICK_MS;

        if (seg->pid == -1) {           /* CPU idle */
            sleep_ms(slice);
            continue;
        }

        int i = index_of(p, count, seg->pid);

        if (i < 0 || child[i] <= 0)
            continue;

        long now = clock_ms(CLOCK_MONOTONIC) - begin;

        if (first_run[i] < 0)
            first_run[i] = now;

        printf("t=%6ld ms  run  P%d (Linux PID %d)\n", now, seg->pid, (int)child[i]);
        fflush(stdout);

        if (kill(child[i], SIGCONT) == -1) {          /* context switch in */
            perror("SIGCONT");
            return 0;
        }

        int status = 0;
        pid_t done = 0;

        if (is_last_segment(chart, s)) {
            done = waitpid(child[i], &status, 0);     /* let it finish */
        } else {
            sleep_ms(slice);
            done = waitpid(child[i], &status, WNOHANG);

            if (done == 0) {                          /* time slice over */
                kill(child[i], SIGSTOP);              /* preempt */
                done = waitpid(child[i], &status, WUNTRACED);

                if (done > 0 && WIFSTOPPED(status))
                    done = 0;                         /* still alive */
            }
        }

        if (done == -1)
            return 0;

        if (done > 0) {
            finished[i] = clock_ms(CLOCK_MONOTONIC) - begin;
            child[i] = 0;

            if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) {
                printf("P%d ended abnormally.\n", seg->pid);
                return 0;
            }
        }
    }

    return !interrupted;
}

int run_real(const Process p[], int count, const GanttChart *chart)
{
    if (count < 1 || count > MAX_REAL_PROCS) {
        printf("Real mode supports 1 to %d processes.\n", MAX_REAL_PROCS);
        return 0;
    }

    if (chart->count == 0 || chart->segments[chart->count - 1].end_time > MAX_REAL_UNITS) {
        printf("Schedule too long for real mode (limit %d time units).\n", MAX_REAL_UNITS);
        return 0;
    }

    int fd[2];

    if (pipe(fd) == -1) {
        perror("pipe");
        return 0;
    }

    pid_t child[MAX_REAL_PROCS] = {0};
    long first_run[MAX_REAL_PROCS];
    long finished[MAX_REAL_PROCS] = {0};
    long cpu[MAX_REAL_PROCS] = {0};
    pid_t parent = getpid();
    int ok = 1;

    struct sigaction action, old_action;
    memset(&action, 0, sizeof(action));
    action.sa_handler = on_interrupt;
    action.sa_flags = 0;    /* no SA_RESTART: Ctrl+C must interrupt waitpid() */
    interrupted = 0;
    sigaction(SIGINT, &action, &old_action);

    fflush(stdout);     /* otherwise children copy buffered output */

    for (int i = 0; i < count && ok; i++) {
        first_run[i] = -1;
        pid_t pid = fork();

        if (pid == -1) {
            perror("fork");
            ok = 0;
        } else if (pid == 0) {
            close(fd[0]);
            child_work(i, p[i].burst_time, fd[1], parent);
        } else {
            child[i] = pid;

            if (waitpid(pid, NULL, WUNTRACED) == -1) {   /* wait until stopped */
                perror("waitpid");
                ok = 0;
            }
        }
    }

    close(fd[1]);       /* parent only reads */

    if (ok)
        ok = dispatch(p, count, chart, child, first_run, finished);

    kill_all(child, count);
    sigaction(SIGINT, &old_action, NULL);

    Report r;

    while (read(fd[0], &r, sizeof(r)) == (ssize_t)sizeof(r))
        if (r.index >= 0 && r.index < count)
            cpu[r.index] = r.cpu_ms;

    close(fd[0]);

    if (!ok) {
        printf("\nRun stopped. All child processes were cleaned up.\n");
        return 0;
    }

    printf("\n%-6s %-12s %-14s %-14s %-14s\n",
           "PID", "CPU used", "First run", "Completion", "Waiting");

    double total = 0;

    for (int i = 0; i < count; i++) {
        /* Arrival is simulated: arrival_time units after the run starts */
        long wait = finished[i] - (long)p[i].arrival_time * TICK_MS - cpu[i];

        if (wait < 0)
            wait = 0;

        total += wait;
        printf("P%-5d %-12ld %-14ld %-14ld %-14ld\n",
               p[i].pid, cpu[i], first_run[i], finished[i], wait);
    }

    printf("(all times in ms)\nMeasured average waiting: %.1f ms\n", total / count);
    return 1;
}
