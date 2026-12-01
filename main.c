#include <stdio.h>
#include <locale.h>
#include "data.h"
#include "processing.h"

char file_name[100] = "measurements.txt";

int main(void)
{
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");

    char line[100];
    int choice = -1;

    welcome();

    while (choice != 0)
    {
        printf("\n----------------------------------\n");
        printf("Файл: %s\n", file_name);
        printf("----------------------------------\n");
        printf("1 - Обработать файл\n");
        printf("2 - Выбрать другой файл\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        if (read_line(stdin, line, 100) == 0)
        {
            break;
        }

        sscanf(line, "%d", &choice);

        if (choice == 1)
        {
            open_file(file_name);
        }
        else if (choice == 2)
        {
            printf("Введите имя файла: ");
            read_line(stdin, file_name, 100);
        }
        else if (choice != 0)
        {
            printf("Нет такого пункта!\n");
        }
    }

    printf("Программа завершена.\n");

    return 0;
}
