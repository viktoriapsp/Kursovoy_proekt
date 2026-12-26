#ifndef DATA_H
#define DATA_H

#define X_MIN 5.0
#define X_MAX 70.0
#define Q0 50.0
#define DELTA 7.0

#define STATE_NORMA 0
#define STATE_OTKLONENIE 1

void welcome();
double calc_q(double X);
int is_valid_x(double X);
int control_q(double Q);
const char* state_name(int state);

#endif
