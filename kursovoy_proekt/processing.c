
#include <stdio.h>
#include "data.h"
#include "processing.h"
#include "dynamic_array.h"
#include "statistics.h"

int read_line(FILE* in, char* line, int size)
{
    if (fgets(line, size, in) == NULL)
        return 0;

    for (int i = 0; line[i] != '\0'; i++)
    {
        if (line[i] == '\n')
        {
            line[i] = '\0';
            break;
        }
    }

    return 1;
}

int open_file(const char* name, double** q, int* n, int only_alarms)
{
    if (q == NULL || n == NULL || *q != NULL || *n != 0)
        return 0;

    FILE* in = fopen(name, "r");

    if (in == NULL)
    {
        printf("Ошибка открытия файла!\n");
        return 0;
    }

    int capacity = 0;
    int count = 0;
    char line[100];
    char extra;
    double X, Q;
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

        if (add_element(q, n, &capacity, Q) == 0)
        {
            printf("Ошибка выделения памяти!\n");
            free_array(q);
            *n = 0;
            fclose(in);
            return 0;
        }

        if (only_alarms == 0 || state == STATE_OTKLONENIE)
        {
            printf("%d) X = %.2lf  Q = %.2lf  %s\n",
                count, X, Q, state_name(state));
        }
    }

    if (ferror(in))
    {
        printf("Ошибка чтения файла!\n");
        free_array(q);
        *n = 0;
        fclose(in);
        return 0;
    }

    if (count == 0)
        printf("Файл пуст.\n");
    else
        printf("Конец файла. Записей: %d\n", count);

    fclose(in);
    return 1;
}

static void clear_input_line(void)
{
    int symbol;

    while ((symbol = getchar()) != '\n' && symbol != EOF)
    {
    }
}

void manual_input()
{
    double X, Q;

    printf("Введите X: ");

    if (scanf("%lf", &X) != 1)
    {
        printf("Ошибка: введено не число!\n");
        clear_input_line();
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

    clear_input_line();
}

void run_tests()
{
    double tests[] = { 32.5, 30, 30.1666667, 34.8333333, 34.84, 60 };

    printf("\nТестирование математической модели:\n");

    for (int i = 0; i < 6; i++)
    {
        double Q = calc_q(tests[i]);

        printf("X = %.2lf  Q = %.2lf  %s\n",
            tests[i], Q, state_name(control_q(Q)));
    }

    printf("\nТестирование статистических функций:\n");

    double one_value[] = { 42.0 };
    double several_values[] = { 8.0, 3.0, 6.0, 9.0 };
    double same_values[] = { 7.0, 7.0, 7.0 };

    printf("Пустой массив: %s\n",
        find_min_index(NULL, 0, 0, 0) == -1 ? "ОК" : "ОШИБКА");

    printf("Один элемент: %s\n",
        find_min_index(one_value, 1, 0, 0) == 0 &&
        find_max_index(one_value, 1, 0, 0) == 0 &&
        find_min(one_value, 1, 0, 0) == 42.0 &&
        find_max(one_value, 1, 0, 0) == 42.0 ? "ОК" : "ОШИБКА");

    printf("Несколько элементов: %s\n",
        find_min_index(several_values, 4, 0, 3) == 1 &&
        find_max_index(several_values, 4, 0, 3) == 3 ? "ОК" : "ОШИБКА");

    printf("Одинаковые значения: %s\n",
        find_min_index(same_values, 3, 0, 2) == 0 &&
        find_max_index(same_values, 3, 0, 2) == 0 ? "ОК" : "ОШИБКА");

    printf("Некорректные границы: %s\n",
        find_min_index(one_value, 1, 0, 1) == -1 ? "ОК" : "ОШИБКА");

    double* test_array = NULL;
    int test_n = 0;
    int capacity = 0;
    int growth_ok = 1;

    for (int i = 0; i < 50; i++)
    {
        if (add_element(&test_array, &test_n, &capacity, (double)i) == 0)
        {
            growth_ok = 0;
            break;
        }
    }

    printf("Рост динамического массива до 50 элементов: %s\n",
        growth_ok && test_n == 50 && capacity == 80 ? "ОК" : "ОШИБКА");

    free_array(&test_array);
}
