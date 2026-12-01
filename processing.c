#include <stdio.h>
#include "data.h"
#include "processing.h"

int read_line(FILE* in, char* line, int size)
{
    if (fgets(line, size, in) == NULL)
    {
        return 0;
    }

    for (int i = 0; line[i] != '\0'; i++)
    {
        if (line[i] == '\n')
        {
            line[i] = '\0';
        }
    }

    return 1;
}

void open_file(const char* name)
{
    FILE* in = fopen(name, "r");

    if (in == NULL)
    {
        printf("Ошибка: не удалось открыть файл %s\n", name);
        return;
    }

    char line[100];
    char extra;
    double X, Q;
    int count = 0;
    int normal = 0;
    int deviation = 0;

    while (read_line(in, line, 100) == 1)
    {
        if (line[0] == '\0')
        {
            continue;
        }

        count++;

        if (sscanf(line, "%lf %c", &X, &extra) != 1)
        {
            printf("%d) ОШИБКА: некорректная запись\n", count);
            continue;
        }

        if (is_valid_x(X) == 0)
        {
            printf("%d) X = %.2lf — значение вне диапазона\n", count, X);
            continue;
        }

        Q = calc_q(X);
        int state = control_q(Q);

        if (state == STATE_NORMA)
        {
            normal++;
        }
        else
        {
            deviation++;
        }

        printf("%d) X = %.2lf  Q = %.2lf  %s\n",
               count, X, Q, state_name(state));
    }

    if (count == 0)
    {
        printf("Файл пуст\n");
    }
    else
    {
        printf("\nКонец файла. Записей: %d\n", count);
        printf("Нормальных состояний: %d\n", normal);
        printf("Отклонений: %d\n", deviation);
    }

    fclose(in);
}
