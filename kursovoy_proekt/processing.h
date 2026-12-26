#ifndef PROCESSING_H
#define PROCESSING_H

#include <stdio.h>

int read_line(FILE* in, char* line, int size);
void open_file(const char* name);
void manual_input();
void run_tests();

#endif
