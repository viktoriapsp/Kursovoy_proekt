# Курсовой проект
## Мониторинг реактора: расход азота

**Вариант 33**

---

## Содержание

1. [Постановка задачи](#1-постановка-задачи)
2. [Входные и выходные данные](#2-входные-и-выходные-данные)
3. [Математическая модель](#3-математическая-модель)
4. [Ручная проверка](#4-ручная-проверка)
5. [Структура проекта](#5-структура-проекта)
6. [Контрольная точка 1 — модель и каркас программы](#6-контрольная-точка-1--модель-и-каркас-программы)
7. [Контрольная точка 2 — расчёт и базовый контроль](#7-контрольная-точка-2--расчёт-и-базовый-контроль)
8. [Контрольная точка 3 — обработка файла](#8-контрольная-точка-3--обработка-файла)
9. [Контрольная точка 4 — статистическая обработка](#9-контрольная-точка-4--статистическая-обработка)
10. [Дополнительная проверка](#10-дополнительная-проверка)
11. [Главное меню программы](#11-главное-меню-программы)
12. [Вывод](#12-вывод)

---

## 1. Постановка задачи

Разработать программу для мониторинга расхода азота в реакторе.

Программа должна выполнять расчёт выходного параметра Q в зависимости от входного параметра X, определять состояние системы, обрабатывать измерения из текстового файла и выполнять статистическую обработку полученных результатов.

Основные возможности программы:
- расчёт выходного параметра Q;
- проверка допустимости входных значений;
- определение состояния системы;
- чтение измерений из текстового файла;
- обработка нескольких измерений;
- ручной ввод значений;
- сохранение результатов в динамический массив;
- поиск минимального и максимального значений на заданном участке последовательности.

Допустимый диапазон входного параметра X составляет от 5 до 70. Нормальным считается значение Q, отличающееся от 50 не более чем на 7.

## 2. Входные и выходные данные

### Входные данные

| Данные | Описание |
|---|---|
| X | Входное значение расхода азота |
| `measurements.txt` | Текстовый файл с последовательностью измерений |
| Ручной ввод | Значение X, введённое пользователем |

### Выходные данные

| Данные | Описание |
|---|---|
| Q | Рассчитанное значение выходного параметра |
| Состояние | Результат проверки: «НОРМА» или «ОТКЛОНЕНИЕ» |
| Статистика | Минимальное и максимальное значения выбранного участка |
| Сообщения | Информация о результатах работы и обнаруженных ошибках |

Перед выполнением расчёта программа проверяет корректность введённых данных и допустимость значения X.

## 3. Математическая модель

Для расчёта выходного параметра Q используется кусочно-заданная функция. Способ вычисления зависит от значения входного параметра X.

| Диапазон X | Способ расчёта |
|---|---|
| От 5 до значений меньше 20 | Из разности X и 20 вычисляется квадрат, результат делится на 6, затем прибавляется 10 |
| От 20 до 45 включительно | Из X вычитается 32,5, результат умножается на 3, затем прибавляется 50 |
| Больше 45 до 70 включительно | Из X вычитается 44, вычисляется квадратный корень, результат умножается на 2, затем прибавляется 60 |

После вычисления Q определяется состояние системы.

| Условие | Состояние |
|---|---|
| Q находится в диапазоне от 43 до 57 включительно | НОРМА |
| Q меньше 43 или больше 57 | ОТКЛОНЕНИЕ |

Для определения состояния программа сравнивает абсолютную разность рассчитанного значения Q и нормального значения 50 с допустимым отклонением 7.

## 4. Ручная проверка

Для проверки правильности математической модели рассмотрим несколько значений входного параметра.

**Пример 1. X = 32,5**

Значение попадает во второй диапазон. Из 32,5 вычитается 32,5, результат умножается на 3, после чего прибавляется 50.

Получаем Q = 50.

**Результат: НОРМА.**

**Пример 2. X = 30**

Используется второй способ расчёта. Из 30 вычитается 32,5, результат умножается на 3, после чего прибавляется 50.

Получаем Q = 42,5.

**Результат: ОТКЛОНЕНИЕ.**

**Пример 3. X = 60**

Используется третий способ расчёта. Из 60 вычитается 44, затем вычисляется квадратный корень из полученного значения. Результат умножается на 2, после чего прибавляется 60.

Получаем Q = 68.

**Результат: ОТКЛОНЕНИЕ.**

## 5. Структура проекта

Программа разделена на отдельные модули, каждый из которых отвечает за определённую часть работы.

| Файл | Назначение |
|---|---|
| `main.c` | Главное меню и управление выполнением программы |
| `data.c`, `data.h` | Математическая модель и проверка значений |
| `processing.c`, `processing.h` | Обработка входных измерений |
| `dynamic_array.c`, `dynamic_array.h` | Работа с динамическим массивом |
| `statistics.c`, `statistics.h` | Статистическая обработка результатов |

Разделение программы на модули упрощает работу с исходным кодом и позволяет отдельно проверять основные части проекта.

## 6. Контрольная точка 1 — модель и каркас программы

На первом этапе была разработана математическая модель задачи и создана основа программы.

В рамках контрольной точки:
- определён допустимый диапазон входного параметра X;
- задана кусочная функция расчёта Q;
- определён нормальный диапазон выходного параметра;
- подготовлена структура исходных файлов;
- создано главное меню программы.

### Блок-схема общего алгоритма программы

<img width="640" height="852" alt="image" src="https://github.com/user-attachments/assets/20c46742-4076-469e-9ee3-5b1754270d01" />

[Открыть блок-схему общего алгоритма](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

## 7. Контрольная точка 2 — расчёт и базовый контроль

На втором этапе реализован расчёт выходного параметра Q по математической модели.

После вычисления программа проверяет полученное значение и определяет состояние системы. Для этого используются две отдельные проверки: допустимость входного значения X и соответствие рассчитанного Q нормальному диапазону.

Для проверки расчётов использованы следующие значения:

| X | Q | Результат |
|---:|---:|---|
| 32.50 | 50.00 | НОРМА |
| 30.00 | 42.50 | ОТКЛОНЕНИЕ |
| 30.17 | 43.00 | НОРМА |
| 34.83 | 57.00 | НОРМА |
| 34.84 | 57.02 | ОТКЛОНЕНИЕ |
| 60.00 | 68.00 | ОТКЛОНЕНИЕ |

Результаты тестирования соответствуют условиям математической модели.

### Блок-схема расчёта выходного параметра

<img width="882" height="962" alt="image" src="https://github.com/user-attachments/assets/834b7fd3-4726-4152-b41b-8b994113c9e4" />

[Открыть блок-схему расчёта Q](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R7Vtbb6M4FP41SDMrNcIGc3kkl+50pdF2lGo7fapocBOmJGSJM0nn168BG2yc5kJDSKYrVQgfX3O+75xjm1PN6E3Xz2GENWOg6Z4G9fTP6AWhP078KS3M/Cmt7GsQan1d84DWB5oDs6eeSrr5s589nUxu5fIrkHaCehjk/X3S/eH+AMn9ZHjtvdz+/WD/eklbiDPz+afrPxN/PvkaBziikmCdDwFM18gHDV5ziWPDXDBO+DygFAzDX2zxQGfSZRjghdSQxHFEwrksHMWzGR4RSeYnSbySmz3HkTzr3B9jRTAc+ZEqvQ8DMmG/Atql/AsOxxM+M7DcvGbq88bslywmfhCvBJGqR67NJI7Jm9Wlyns4igS82DwavD68b/EzEzwj7x9uQfyEqEOyWRbklauXdqNI0kJ3NQkJHs79UVqzomSisgmZRrQE6Ku/mOfwPodrTGfp5kP99KOlQHe3zylOaW0LdO9mzwHrhBOC18KStv8+geM4nmKSvNLyRAAdMVWtSoIAk8nYNKbByswMeNFn9BwXI++rc9qGqf1gdMLZfLkXOrTWjyIcxZlv2YnRZkhy34MYAOnTFDxQLnHTlaYv1wJ+orvqZU8kOTOof9egpUFj7dPJP6F0jAHUHFfzzLxSKtv652bgt5ACP7Rk+A1bhh/ANvGnvjLYYPAq/skknj4tFzWQz5QPrYhklXq6jutmtO9uML6K9k0oa79d66OxZbSf9uPlLEh9HaX+4Qh8y6anb/qnFIyrDAVqAfofqij9xVC3OvmqU8CA3tGbwctR8YJ2BS8ZLhO0Chc1FnhCY8kgM9E52UvLAFB72Q+AI9mLkdmBZCYG7KDPhXGgkxoHksExbCSBY+ltg2OcEhxYgLP4NyEFQKbZ0UuArDa9l8UBOwuAEkyWyax5hPg8+rdmFI/UTdauPbYD21Q8ngX7aP3YByBP2FX3hU2z1RAsG6LJDlhcs1VYGAQ4UM79KkzxMhlh5UQrokdHGbJinJBJPI5nfjQopV3ZqgQ8KT+89H6CFp+iePSSitYh+Z627CBWeigaU/0IVWnxgY2ZL4oub4xJ5XxXA9wERz4Jf8q6aQcpWA8p4XR79kgVJ7HLRsqoh5RwDm0eKQEnAZr9kSpPbVWXa7J7ioZh3GdsPgPVgv8qjDOPwxlZHDZKudrbtLdWOHRQ2YFCXt5NM4Vy+UL3U1vG0EJzTfLZvAA+H8HzwM187kt3bRfvnFB9MGHTYG6BbAvQ9L2/Fpr1XyWYT+CfmCe4oucseByPpXgZBGUvg6rHqBws1quO+1Gn5FO8dXLLDajGlKd0XtYZ851xGhwhGBtn4LzOJiTbjmwsJvrdQrJdk9Xltq3VkCxxOmunsrq8qrnsgOvUh+pUDuiw3VNWKCNuVpJDbrMwMiPXOxBchDdS4ii/Nf1tvJFbn+JG+xQHH8kb8W9Xh2IlXpyfmT9SwWKXzZeAVNbmjQQnbsJlKpmc5UZreaLboelvRVYJFBLfgCKxhe0jyN49oW/6lVy4XwdKmgrgtcWwXnn4KknpoKfg/mbV89D4y70X/rN0/vq6GT8ls05Jm1MS2NrLo9uZNufywFBNm3N4RZk1x03yI2XNPf6fN8cVyL9283QFfrDRW4wli8e9M+cobefpazWDbo6TkC4YJ9W627KiXprdteCYuhmOhuzRxKTfTALF1DpdcIhAaMZdZ/phF3U11BdS7lgzNo4nL+Atl1p4xnLk7MUWVqhvXbnbDBttlY2wysZKZhJonY6UMJQI+zDyfZ/3M4oNeIpmEfWQkM+JBOS30M3hVQURkDBgEamLofQq4UyB4rUDcsHaS6Rd0acl2tEolZ8Vm+Xc8M67uxne3fSGFQqwlOKuAJcjOK7tFKx4ofdsCh2W2VwhqOiJPYGLtjKhajINkWxT2tIOkpmtpi0tHuMlOdtYW/Cv8Fg8sR3qine0eTAuvFbvDf4N2IAin45I10qqfQ2XeSb+D7Ucdj9ualcVmMru3Go3MNXO7Xo8RXaXptzaCOeJS7i52aJ4WFfxp0jW2qz4cud84bqvmXxVPT2cVP3FDvLCdV8zUUjaQp9U8eWu6sI1XzOrR95XnlT1H/WOnnUo/2n9Pw==)

### Результат тестирования

<img width="421" height="185" alt="Снимок экрана 2026-12-27 133617" src="https://github.com/user-attachments/assets/3956140d-d67e-414c-b5fa-2cb375afc697" />

## 8. Контрольная точка 3 — обработка файла

На третьем этапе реализована работа с текстовыми файлами.

Программа считывает измерения из файла `measurements.txt`, проверяет корректность каждой записи и выполняет расчёт выходного параметра Q.

Для каждой корректной записи выводятся порядковый номер измерения, входное значение X, рассчитанное значение Q и состояние системы.

Также предусмотрены выбор другого файла, переключение режима отображения результатов и обработка некорректных записей.

### Результаты обработки файла

Ниже приведён результат обработки 50 измерений из файла `measurements.txt`.

```text
Результаты обработки:
1) X = 32.50  Q = 50.00  НОРМА
2) X = 30.00  Q = 42.50  ОТКЛОНЕНИЕ
3) X = 30.17  Q = 43.00  НОРМА
4) X = 34.83  Q = 57.00  НОРМА
5) X = 34.84  Q = 57.02  ОТКЛОНЕНИЕ
6) X = 60.00  Q = 68.00  ОТКЛОНЕНИЕ
7) X = 5.00  Q = 47.50  НОРМА
8) X = 10.00  Q = 26.67  ОТКЛОНЕНИЕ
9) X = 15.00  Q = 14.17  ОТКЛОНЕНИЕ
10) X = 19.90  Q = 10.00  ОТКЛОНЕНИЕ
11) X = 20.00  Q = 12.50  ОТКЛОНЕНИЕ
12) X = 25.00  Q = 27.50  ОТКЛОНЕНИЕ
13) X = 29.00  Q = 39.50  ОТКЛОНЕНИЕ
14) X = 30.50  Q = 44.00  НОРМА
15) X = 31.00  Q = 45.50  НОРМА
16) X = 32.00  Q = 48.50  НОРМА
17) X = 33.00  Q = 51.50  НОРМА
18) X = 34.00  Q = 54.50  НОРМА
19) X = 35.00  Q = 57.50  ОТКЛОНЕНИЕ
20) X = 36.00  Q = 60.50  ОТКЛОНЕНИЕ
21) X = 40.00  Q = 72.50  ОТКЛОНЕНИЕ
22) X = 45.00  Q = 87.50  ОТКЛОНЕНИЕ
23) X = 45.10  Q = 62.10  ОТКЛОНЕНИЕ
24) X = 50.00  Q = 64.90  ОТКЛОНЕНИЕ
25) X = 55.00  Q = 66.63  ОТКЛОНЕНИЕ
26) X = 60.00  Q = 68.00  ОТКЛОНЕНИЕ
27) X = 65.00  Q = 69.17  ОТКЛОНЕНИЕ
28) X = 70.00  Q = 70.20  ОТКЛОНЕНИЕ
29) X = 22.00  Q = 18.50  ОТКЛОНЕНИЕ
30) X = 24.00  Q = 24.50  ОТКЛОНЕНИЕ
31) X = 26.00  Q = 30.50  ОТКЛОНЕНИЕ
32) X = 28.00  Q = 36.50  ОТКЛОНЕНИЕ
33) X = 30.00  Q = 42.50  ОТКЛОНЕНИЕ
34) X = 32.00  Q = 48.50  НОРМА
35) X = 34.00  Q = 54.50  НОРМА
36) X = 36.00  Q = 60.50  ОТКЛОНЕНИЕ
37) X = 38.00  Q = 66.50  ОТКЛОНЕНИЕ
38) X = 40.00  Q = 72.50  ОТКЛОНЕНИЕ
39) X = 42.00  Q = 78.50  ОТКЛОНЕНИЕ
40) X = 44.00  Q = 84.50  ОТКЛОНЕНИЕ
41) X = 46.00  Q = 62.83  ОТКЛОНЕНИЕ
42) X = 48.00  Q = 64.00  ОТКЛОНЕНИЕ
43) X = 52.00  Q = 65.66  ОТКЛОНЕНИЕ
44) X = 56.00  Q = 66.93  ОТКЛОНЕНИЕ
45) X = 58.00  Q = 67.48  ОТКЛОНЕНИЕ
46) X = 62.00  Q = 68.49  ОТКЛОНЕНИЕ
47) X = 64.00  Q = 68.94  ОТКЛОНЕНИЕ
48) X = 66.00  Q = 69.38  ОТКЛОНЕНИЕ
49) X = 68.00  Q = 69.80  ОТКЛОНЕНИЕ
50) X = 70.00  Q = 70.20  ОТКЛОНЕНИЕ
Конец файла. Записей: 50
