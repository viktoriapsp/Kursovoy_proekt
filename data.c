#include <stdio.h>
#include <math.h>
#include "data.h"

void welcome()
{
    printf("\n");
    printf("============================================\n");
    printf("   Мониторинг реактора: расход азота\n");
    printf("--------------------------------------------\n");
    printf("   Математическая модель: Q = f(X)\n");
    printf("--------------------------------------------\n");
    printf("   Допустимый диапазон X: %.0f - %.0f\n",
           X_MIN, X_MAX);
    printf("============================================\n");
}

double calc_q(double X)
{
    if (X < 20.0)
    {
        return (X - 20.0) * (X - 20.0) / 6.0 + 10.0;
    }
    else if (X <= 45.0)
    {
        return 3.0 * (X - 32.5) + 50.0;
    }
    else
    {
        return 2.0 * sqrt(X - 44.0) + 60.0;
    }
}

int is_valid_x(double X)
{
    return X >= X_MIN && X <= X_MAX;
}

int control_q(double Q)
{
    if (fabs(Q - Q0) <= DELTA)
    {
        return STATE_NORMA;
    }

    return STATE_OTKLONENIE;
}

const char* state_name(int state)
{
    if (state == STATE_NORMA)
    {
        return "НОРМА";
    }

    return "ОТКЛОНЕНИЕ";
}
