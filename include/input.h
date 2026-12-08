#ifndef INPUT_H
#define INPUT_H

/* Both functions keep asking until the input is valid.
   They exit the program cleanly if input ends (Ctrl+D). */
int read_int(const char *prompt, int min, int max);
void read_row(const char *prompt, int values[], int n, int min, int max);

#endif
