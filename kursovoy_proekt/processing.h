#ifndef PROCESSING_H
#define PROCESSING_H

#include <stdio.h>

int read_line(FILE* in, char* line, int size);
int open_file(const char* name, double** q, int* n, int only_alarms);
void manual_input(void);
void run_tests(void);

#endif