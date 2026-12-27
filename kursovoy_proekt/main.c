
#include <stdio.h>
#include <locale.h>
#include "data.h"
#include "processing.h"
#include "statistics.h"
#include "dynamic_array.h"

char file_name[100] = "measurements.txt";
int only_alarms = 0;

int main(void)
{
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");

    char line[100];
    int choice = -1;

    double* q = NULL;
    int n = 0;

    welcome();

    while (choice != 0)
    {
        printf("\nФайл: %s\n", file_name);
        printf("------------------------------\n");
        printf("1 - Обработать файл\n");
        printf("2 - Выбрать другой файл\n");
        printf("3 - Все записи / только отклонения\n");
        printf("4 - Ввести X вручную\n");
        printf("5 - Запустить тесты\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        if (read_line(stdin, line, 100) == 0)
            break;

        if (sscanf(line, "%d", &choice) != 1)
            choice = -1;

        if (choice == 1)
        {
            free_array(&q);
            n = 0;

            if (open_file(file_name, &q, &n, only_alarms) == 0)
            {
                printf("Не удалось обработать файл.\n");
            }
            else
            {
                int min_index = find_min_index(q, n, 15, 26);
                int max_index = find_max_index(q, n, 15, 26);

                if (min_index == -1 || max_index == -1)
                {
                    printf("Недостаточно данных для статистики Q[16..27].\n");
                }
                else
                {
                    printf("\nСтатистика для Q[16..27]:\n");
                    printf("Минимум: %.2lf (элемент %d)\n",
                        find_min(q, n, 15, 26), min_index + 1);
                    printf("Максимум: %.2lf (элемент %d)\n",
                        find_max(q, n, 15, 26), max_index + 1);
                }
            }
        }
        else if (choice == 2)
        {
            printf("Имя файла: ");
            read_line(stdin, file_name, 100);
        }
        else if (choice == 3)
        {
            only_alarms = !only_alarms;
            printf("Режим вывода изменён.\n");
        }
        else if (choice == 4)
        {
            manual_input();
        }
        else if (choice == 5)
        {
            run_tests();
        }
        else if (choice != 0)
        {
            printf("Нет такого пункта!\n");
        }
    }

    free_array(&q);

    printf("Программа завершена.\n");

    return 0;
}
