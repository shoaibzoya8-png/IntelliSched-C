#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "input.h"

static void read_line(char *line, int size)
{
    if (fgets(line, size, stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }

    /* Line too long: throw away the rest and treat it as invalid */
    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        line[0] = '\0';
    }
}

/* Read exactly n integers (each within min..max) from one line */
static int parse_row(const char *line, int values[], int n, int min, int max)
{
    const char *p = line;

    for (int i = 0; i < n; i++) {
        char *end;
        long v = strtol(p, &end, 10);

        if (end == p || v < min || v > max)
            return 0;

        values[i] = (int)v;
        p = end;
    }

    while (isspace((unsigned char)*p))
        p++;

    return *p == '\0';
}

void read_row(const char *prompt, int values[], int n, int min, int max)
{
    char line[1024];

    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        read_line(line, sizeof(line));

        if (parse_row(line, values, n, min, max))
            return;

        printf("Invalid input! Enter %d number(s) from %d to %d.\n", n, min, max);
    }
}

int read_int(const char *prompt, int min, int max)
{
    int value;
    read_row(prompt, &value, 1, min, max);
    return value;
}
