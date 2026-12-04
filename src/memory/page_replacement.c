#include <stdio.h>
#include "memory.h"

#define MAX_PAGES 100
#define MAX_FRAMES 20

static int find_page(int frames[], int count, int page) {
    for (int i = 0; i < count; i++)
        if (frames[i] == page)
            return i;

    return -1;
}

static void print_frames(int frames[], int count) {
    for (int i = 0; i < count; i++) {
        if (frames[i] == -1)
            printf("- ");
        else
            printf("%d ", frames[i]);
    }
}

static int fifo(int pages[], int n, int f) {
    int frames[MAX_FRAMES];
    int next = 0, faults = 0;

    for (int i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nFIFO PAGE REPLACEMENT\n");

    for (int i = 0; i < n; i++) {
        if (find_page(frames, f, pages[i]) == -1) {
            frames[next] = pages[i];
            next = (next + 1) % f;
            faults++;
            printf("Page %d: FAULT | ", pages[i]);
        } else {
            printf("Page %d: HIT | ", pages[i]);
        }

        print_frames(frames, f);
        printf("\n");
    }

    return faults;
}

static int lru(int pages[], int n, int f) {
    int frames[MAX_FRAMES];
    int recent[MAX_FRAMES] = {0};
    int faults = 0;

    for (int i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nLRU PAGE REPLACEMENT\n");

    for (int i = 0; i < n; i++) {
        int pos = find_page(frames, f, pages[i]);

        if (pos == -1) {
            int victim = 0;

            for (int j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    victim = j;
                    break;
                }

                if (recent[j] < recent[victim])
                    victim = j;
            }

            frames[victim] = pages[i];
            faults++;

            printf("Page %d: FAULT | ", pages[i]);
        } else {
            printf("Page %d: HIT | ", pages[i]);
        }

        pos = find_page(frames, f, pages[i]);
        recent[pos] = i + 1;

        print_frames(frames, f);
        printf("\n");
    }

    return faults;
}

static int optimal(int pages[], int n, int f) {
    int frames[MAX_FRAMES];
    int faults = 0;

    for (int i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nOPTIMAL PAGE REPLACEMENT\n");

    for (int i = 0; i < n; i++) {
        if (find_page(frames, f, pages[i]) == -1) {
            int victim = -1;
            int farthest = -1;

            for (int j = 0; j < f; j++) {
                if (frames[j] == -1) {
                    victim = j;
                    break;
                }

                int k;

                for (k = i + 1; k < n; k++)
                    if (pages[k] == frames[j])
                        break;

                if (k > farthest) {
                    farthest = k;
                    victim = j;
                }
            }

            frames[victim] = pages[i];
            faults++;

            printf("Page %d: FAULT | ", pages[i]);
        } else {
            printf("Page %d: HIT | ", pages[i]);
        }

        print_frames(frames, f);
        printf("\n");
    }

    return faults;
}

static int clock_replace(int pages[], int n, int f) {

    int frames[MAX_FRAMES];
    int use_bit[MAX_FRAMES] = {0};

    int hand = 0;
    int faults = 0;

    for (int i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nCLOCK PAGE REPLACEMENT\n");

    for (int i = 0; i < n; i++) {

        int pos = find_page(frames, f, pages[i]);

        if (pos != -1) {

            use_bit[pos] = 1;
            printf("Page %d: HIT | ", pages[i]);

        } else {

            while (frames[hand] != -1 && use_bit[hand] == 1) {
                use_bit[hand] = 0;
                hand = (hand + 1) % f;
            }

            frames[hand] = pages[i];
            use_bit[hand] = 1;

            hand = (hand + 1) % f;

            faults++;

            printf("Page %d: FAULT | ", pages[i]);
        }

        print_frames(frames, f);
        printf("\n");
    }

    return faults;
}

void memory_menu(void) {
    int pages[MAX_PAGES];
    int n, f;

    printf("\n========== MEMORY MANAGEMENT ==========\n");

    printf("Number of page references (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PAGES) {
        printf("Invalid input!\n");
        return;
    }

    printf("Enter page reference string:\n");

    for (int i = 0; i < n; i++) {
        if (scanf("%d", &pages[i]) != 1 || pages[i] < 0) {
            printf("Invalid page reference!\n");
            return;
        }
    }

    printf("Number of frames (1-20): ");

    if (scanf("%d", &f) != 1 || f < 1 || f > MAX_FRAMES) {
        printf("Invalid frame count!\n");
        return;
    }

    int a = fifo(pages, n, f);
    int b = lru(pages, n, f);
    int c = optimal(pages, n, f);
    int d = clock_replace(pages, n, f);

    printf("\n========== PAGE FAULT COMPARISON ==========\n");

    printf("FIFO:    %d faults\n", a);
    printf("LRU:     %d faults\n", b);
    printf("Optimal: %d faults\n", c);
    printf("Clock:   %d faults\n", d);
}
