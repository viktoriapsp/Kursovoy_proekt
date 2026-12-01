#include <stdio.h>
#include <locale.h>
#include <math.h>

#define MIN_X 5.0
#define MAX_X 70.0
#define LIMIT_1 20.0
#define LIMIT_2 45.0
#define CENTER_X 32.5
#define DIVISOR_FIRST 6.0
#define ADD_FIRST 10.0
#define COEFF_SECOND 3.0
#define ADD_SECOND 50.0
#define COEFF_THIRD 2.0
#define ADD_THIRD 60.0
#define OFFSET_THIRD 1.0

int read_x(double *x);
int is_valid_x(double x);
double calculate_q(double x);
int determine_state(double q);

int main(void)
{
    double x;
    double q;

    setlocale(LC_ALL, "RUS");

    printf("Мониторинг реактора: расход азота\n");
    printf("Вариант 33\n");
    printf("Допустимый диапазон X: %.0f - %.0f\n", MIN_X, MAX_X);

    printf("Введите значение X: ");

    if (read_x(&x) == 0)
    {
        printf("Ошибка ввода: необходимо ввести вещественное число.\n");
        return 1;
    }

    if (is_valid_x(x) == 0)
    {
        printf("Ошибка: значение X должно находиться в диапазоне от %.0f до %.0f.\n",
            MIN_X, MAX_X);
        return 1;
    }

    q = calculate_q(x);

    printf("\nРезультат расчёта:\n");
    printf("X = %.2f\n", x);
    printf("Q = %.2f\n", q);

    return 0;
}

int read_x(double *x)
{
    if (scanf("%lf", x) == 1)
    {
        return 1;
    }

    return 0;
}

int is_valid_x(double x)
{
    if (x >= MIN_X && x <= MAX_X)
    {
        return 1;
    }

    return 0;
}

double calculate_q(double x)
{
    double result;

    if (x < LIMIT_1)
    {
        result = ((x - LIMIT_1) * (x - LIMIT_1)) / DIVISOR_FIRST + ADD_FIRST;
    }
    else if (x <= LIMIT_2)
    {
        result = COEFF_SECOND * (x - CENTER_X) + ADD_SECOND;
    }
    else
    {
        result = COEFF_THIRD * sqrt(x - LIMIT_2 + OFFSET_THIRD) + ADD_THIRD;
    }

    return result;
}

int determine_state(double q)
{
    (void)q;
    return 0;
}
