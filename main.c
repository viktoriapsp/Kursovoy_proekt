#include <stdio.h>
#include <locale.h>
#include <math.h>

#define MIN_X 5.0
#define MAX_X 70.0
#define LIMIT_1 20.0
#define LIMIT_2 45.0

int read_x(double *x);
int is_valid_x(double x);
double calculate_q(double x);
int determine_state(double q);
void print_state(int state);
void calculate_statistics(const double q_values[], int count);

int main(void)
{
    double x;
    double q;
    int input_status;
    int state;

    setlocale(LC_ALL, "RUS");

    printf("===============================================\n");
    printf("  Мониторинг реактора: расход азота\n");
    printf("  Вариант 33\n");
    printf("===============================================\n");
    printf("Программа вычисляет индикатор Q по значению X.\n");
    printf("Допустимый диапазон X: %.0f - %.0f\n\n", MIN_X, MAX_X);

    printf("Введите значение X: ");
    input_status = read_x(&x);

    if (input_status == 0)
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
    state = determine_state(q);

    printf("\nРезультат расчёта:\n");
    printf("X = %.2f\n", x);
    printf("Q = %.2f\n", q);
    print_state(state);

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
        result = ((x - LIMIT_1) * (x - LIMIT_1)) / 6.0 + 10.0;
    }
    else if (x <= LIMIT_2)
    {
        result = 3.0 * (x - 32.5) + 50.0;
    }
    else
    {
        result = 2.0 * sqrt(x - LIMIT_2 + 1.0) + 60.0;
    }

    return result;
}

int determine_state(double q)
{
    /* Правила определения состояния будут добавлены на этапе КТ2. */
    (void)q;
    return 0;
}

void print_state(int state)
{
    if (state == 0)
    {
        printf("Состояние: заглушка (правила контроля будут реализованы в КТ2).\n");
    }
}

void calculate_statistics(const double q_values[], int count)
{
    /* Статистическая обработка будет добавлена на следующем этапе. */
    (void)q_values;
    (void)count;
}
