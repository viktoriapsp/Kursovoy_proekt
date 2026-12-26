#include <stdio.h>
#include "data.h"
#include "processing.h"

extern int only_alarms;

int read_line(FILE* in, char* line, int size)
{
    if (fgets(line, size, in) == NULL)
        return 0;

    for (int i = 0; line[i] != '\0'; i++)
    {
        if (line[i] == '\n')
            line[i] = '\0';
    }

    return 1;
}

void open_file(const char* name)
{
    FILE* in = fopen(name, "r");

    if (in == NULL)
    {
        printf("Ошибка открытия файла!\n");
        return;
    }

    char line[100];
    char extra;
    double X, Q;
    int count = 0;
    int state;

    printf("\nРезультаты обработки:\n");

    while (read_line(in, line, 100) == 1)
    {
        if (line[0] == '\0')
            continue;

        count++;

        if (sscanf(line, "%lf %c", &X, &extra) != 1)
        {
            printf("%d) Ошибка: это не число\n", count);
            continue;
        }

        if (is_valid_x(X) == 0)
        {
            printf("%d) X = %.2lf — вне диапазона\n", count, X);
            continue;
        }

        Q = calc_q(X);
        state = control_q(Q);

        if (only_alarms == 0 || state == STATE_OTKLONENIE)
        {
            printf("%d) X = %.2lf  Q = %.2lf  %s\n",
                   count, X, Q, state_name(state));
        }
    }

    if (count == 0)
        printf("Файл пуст.\n");
    else
        printf("Конец файла. Записей: %d\n", count);

    fclose(in);
}

void manual_input()
{
    double X, Q;

    printf("Введите X: ");

    if (scanf("%lf", &X) != 1)
    {
        printf("Ошибка: введено не число!\n");
        while (getchar() != '\n');
        return;
    }

    if (is_valid_x(X) == 0)
    {
        printf("Ошибка: X вне диапазона [5; 70]\n");
    }
    else
    {
        Q = calc_q(X);

        printf("Q = %.2lf\n", Q);
        printf("Состояние: %s\n", state_name(control_q(Q)));
    }

    while (getchar() != '\n');
}

void run_tests()
{
    double tests[] = {32.5, 30, 30.1666667, 34.8333333, 34.84, 60};

    printf("\nТестирование программы:\n");

    for (int i = 0; i < 6; i++)
    {
        double Q = calc_q(tests[i]);

        printf("X = %.2lf  Q = %.2lf  %s\n",
               tests[i], Q, state_name(control_q(Q)));
    }
}
