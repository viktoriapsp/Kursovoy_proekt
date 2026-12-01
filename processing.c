#include <stdio.h>
#include "data.h"
#include "processing.h"

static int read_record(FILE* in, char* line, int size)
{
    int i;
    int ch;

    if (fgets(line, size, in) == NULL)
        return 0;

    for (i = 0; line[i] != '\0'; i++)
    {
        if (line[i] == '\n')
        {
            line[i] = '\0';
            return 1;
        }
    }

    if (i == size - 1)
    {
        ch = fgetc(in);

        if (ch != '\n' && ch != EOF)
        {
            while (ch != '\n' && ch != EOF)
                ch = fgetc(in);

            return -1;
        }
    }

    return 1;
}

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
        printf("Ошибка: не удалось открыть файл %s\n", name);
        return;
    }

    char line[100];
    char extra;
    double X, Q;

    int count = 0;
    int normal = 0;
    int deviation = 0;
    int invalid = 0;
    int result;

    printf("\nРезультаты измерений:\n");

    while ((result = read_record(in, line, 100)) != 0)
    {
        count++;

        if (result == -1)
        {
            printf("%d) Ошибка: слишком длинная запись\n", count);
            invalid++;
            continue;
        }

        if (sscanf(line, "%lf %c", &X, &extra) != 1)
        {
            printf("%d) Ошибка: некорректная запись\n", count);
            invalid++;
            continue;
        }

        if (is_valid_x(X) == 0)
        {
            printf("%d) X = %.2lf — значение вне диапазона [5; 70]\n",
                   count, X);
            invalid++;
            continue;
        }

        Q = calc_q(X);

        int state = control_q(Q);

        if (state == STATE_NORMA)
            normal++;
        else
            deviation++;

        printf("%d) X = %.2lf  Q = %.2lf  %s\n",
               count, X, Q, state_name(state));
    }

    if (ferror(in))
    {
        printf("\nОшибка чтения файла!\n");
        fclose(in);
        return;
    }

    if (count == 0)
    {
        printf("\nФайл пуст.\n");
    }
    else
    {
        printf("\nКонец файла.\n");
        printf("Всего записей: %d\n", count);
        printf("Обработано нормально: %d\n", normal);
        printf("Отклонений: %d\n", deviation);
        printf("Ошибочных записей: %d\n", invalid);
    }

    fclose(in);
}
