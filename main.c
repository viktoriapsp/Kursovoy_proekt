
#include <stdio.h>
#include <math.h>

#define X_MIN 5.0
#define X_MAX 70.0
#define Q0 50.0
#define DELTA_Q 7.0

int read_x(double *x);
int check_x(double x);
double calculate_q(double x);
int determine_state(double q);
void print_result(double q, int state);

int main(void)
{
    double x, q;
    int state;

    printf("Мониторинг реактора: расход азота\n");
    printf("Введите расход азота X (от 5 до 70 л/мин): ");

    if (read_x(&x) == 0)
    {
        printf("Ошибка ввода.\n");
        return 1;
    }

    if (check_x(x) == 0)
    {
        printf("Ошибка: X должен быть от 5 до 70.\n");
        return 1;
    }

    q = calculate_q(x);
    state = determine_state(q);
    print_result(q, state);

    return 0;
}

int read_x(double *x)
{
    return scanf("%lf", x) == 1;
}

int check_x(double x)
{
    return x >= X_MIN && x <= X_MAX;
}

double calculate_q(double x)
{
    if (x < 20.0)
        return (x - 20.0) * (x - 20.0) / 6.0 + 10.0;

    if (x <= 45.0)
        return 3.0 * (x - 32.5) + 50.0;

    return 2.0 * sqrt(x - 45.0 + 1.0) + 60.0;
}

int determine_state(double q)
{
    return fabs(q - Q0) > DELTA_Q;
}

void print_result(double q, int state)
{
    printf("Q = %.2f\n", q);

    if (state == 1)
        printf("Состояние: ОТКЛОНЕНИЕ\n");
    else
        printf("Состояние: НОРМА\n");
}
