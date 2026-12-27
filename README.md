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

[Открыть блок-схему расчёта Q](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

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
```

### Блок-схема обработки файла

<img width="951" height="2402" alt="image" src="https://github.com/user-attachments/assets/223155eb-e64d-45ac-9c92-3beb0df1c73d" />

[Блок-схема обработки файла](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R7V1dc5s6Gv4te+GZ9MycjgBj8KXtJNvu9iuT7knPlUe1FZsGgwO4Sc6vXyEkJASOXcW2BE0m4wEhJNDzvB96haSeM1k93gYh6jkXPTDq2SD/dybzAC4SuMInEVzhi+c92+6dg97I6p1bPd8mvyBPGRe/5+TXJ+mDIv1PK7/JBsG8uB9m4x/DH1Zys7y+HN19+fy3989dnkOsmdW/evx3AtfLj/EchThl/lgUYbueWxQ6fypSLBfQlEXCKrJ4wnXwD316C9DUTTBHaSVjFsdhFqyribM4itAsq6TBJIkfqtlu47Ba6xouUC3hegbDeupNMM+WRapvezz9HQoWS1azNRgWV1aQZaZvki7hPH4QkuoNyZozieNs62Xe5hMUhgJgtJ6effnr95avmaAoe3lxaQaTrF4krSXNnljz4tswkvhk/LAMMnS9hrP8ygNmE05bZqsQn1n4EKbrAt7b4BHhWsZplsR3aBKHcUKKcgD5w1ewfIRC+iX5y9PjKGvMj9Mp8aw+Pi8e8icMN4IkDc+Z9GCJ8QRJGpPfC3oTSjL0KLzs8y0niA+KVyhLnvD5UqCTS0F44NSzBjSNVtNnkkIlzKGnkBJ/UZa8L5o4DwX0l3GfLdHsbh/ck2W8+r5Jd+N+HJidJpjv8em/yCH49L8PH3r2AN/+CHHWSL5yDKyHdaxtUMXaGVaxtmydYAdRsJeMJ/Emmucyew504d0o1n/ckxcrUc2zlJD/EZUXAb/5wJAP6pBbviTeoAp5eY8WyOM1itoMecBRvc3f5Yy4S/aEvPHgfpOb3XHCD9+cDPddou5oxx3Dab5i3466qL+dS2NUeF8/rknSEpFutNrEOSs6OIUrZlOHLP/t5+9NT3EGn/V68K9Ffkc0hSt+IbvNshSdp6KGMr3oPF2SGvBBX/AJh4JnCISyE5RtkqhXcuLQ/PPr/LOGVf55rsQ/Tyf/fsIkbTP5ZhA/RZA9lVYFVL2IGX7ubNtFxtbnmSv2NRwhw1g4tgUuA0bI4haXFYJTHHYjPp4ITAbCMSvwVPwsuzhMPw7cCj8HQCc/EwTbYPUauZk/+zQMInSW27/cxclPiiMLgDeUloSZ1tFMogUaMLclzBkvKOae1j4sWq2zp7aCTiB2sUS75yK+hdZxhvkt7qRyapAv5A914k51dSuMUaObS19gTP6PEo1y6+7FjmiUBWydmKbpDEa3LRBmuwnQ4unPuNrmHdOe7Ya3JMWdiak0F1zlT/1NOkePWQJ16n3Hrcq/Z7+tWnvLsnyNdPkO50Vjt0IJqHSHnJHogE7s3ojkGp1XXEBbHCRyyWkZ9S66PVbFB8XljI8VImvQOVKIrHQXShI5LuOVpl5NGLTWbQzSKXn+6ePZtxPpiiZXwa5iLLuIlt44KFYUj7+XlvjGlIJdUw3kFh5YKVIuhWNPKJwNoxmmMmytYZAZDGdtptMV1RM2yN9kep9rjkqoI81ghngmXF4Shzjf1Zvjja3UWbBzOK2vNdgA5601GvjRpyhEK/zYZ/eF11nEHLgWYU4oD5nlua4MDkNYrm46tDw0f5sgNIVJAp/O7iWFUBteLa/czsI4zWNW0h3Hjp03OCG12LlsNVxLJ0EwXhnajyAGdm7jKHyawhAmq1RUAUAOkPtCT8Mnr8VNCbnj+uvo68X089f/fvj86eLT+4vj6RC7TpF6l1bq0A5cnRRZJ8F+MS18FYYhCmPyGaFJSmTn+B6NclzViUPJMs0H+c/I4bHG8xs8Tkl3OEOJGD7QGekY7UOK9nycdySb0PD5nQRrvy/BOtRrErDHELfBJDRCWTx9YfrNGZXIR8s0QpoP4736gUb7gZghOsONZMCSTApoqdyLX0kwKhgk/5ZWF46gu0oXnfbiHNIkfDii6WMquwwsFp+yFKMQZNTimMHE3erAl/ky0KoNonmb2NLYN1QbxBqOanFml05wsnd8o/eWsmsofm11WRvvcumdhK6F1jot9eSvpQauUdwjJrslnkqzB7rL6bBOp2V2fFnB9Y6m4FMUpMt9sG5PL/IZ/XGi3uVO0B2toCOKLprXJk3WGRBvkhn7kIVPBxSJgUu5pqdxki3jRRzB8IKnjqtqguf5EMdrSpofKMueKLRwk8VVSmFjOMongeLT72E8uyuSLoNwD92yhUrFa+AXWiD6wuWkNwU+JCiEWfCz2pp6sLXVsBWm/L0A21NjxueuyUqA+Qitx9P5nfAUzVHzzF2X9hWOjOs+ZbMaRnlIRChnHQdRlv5aKfxpv8Qk1s9MB//ykg9F7Es8tQrsPlCqgdC8aIv9kCFSUYJzTBnqq8kQ1y7aRaguKmwOZ7u1m6uGDJ/AaigyxSzLdmMzUMeGTTI1EB0+V62zLoPXSeAqk1xfnYO8ME9aVcBVs9zHLt9gz8BXExWuRAwUFDbbsd1KbKiGDJ/qaSAywpzEzhofFurqFHDiBxmvpicvTB6y8FhE80CmpzYkAtyu2R5LMQwraBEDRWWkVb8ZIx+O5DoNncO6ZnL5lmIFJsuHYijbbPkQ5qdrtST7EOWF+KmGrnkLGYgfn4vecnQUg6LiXHwD4anM/X511YgrNfDf+lVjYQ38w3prDVWwqZjdsUeKwWrDJUaY5t7dTqliLFtoGwOR49PXu+5JKEa0zYaPTxfvrtwpxld50xiIG53g3XJkFOOr5ex2M4F5HSCq+mXy0gguC6sdyvE7UAUGu3026J6kiHPOO2t8bMX4qtg4BmInTAbvLnSKoT/DodsSGz+abaJK+k/wFgy8Z+apG2OvalFtjw0nvobN95YdxbCroFdMFZ2WKzXFiGslpNl1aASVBYZtUFlDaaD64LHVWgUdVFmKkVUeAOu6WJgtAvKKa6WVPZQIyBV0UAQUI9QjY/l/is8QjRGBQ/mVe1eg+L2VyRKgGOQXv80zVAy2RiW702FXDPQbDp60Jk/Hh9lsxTEBqZVMxbFcT6WzUsgWtOoggMJyOB2XQuclnwWXjWQghuWyMr+FR2hJS8jajloo02CPzVGM0ovC/MpTzTz1fgOeqn6IzNfBMpCmfK2MNtg7kieJ8/2tajkYFxK4Xn6M56haCrk6D2CxvF3lAku1AdkAunQJRtaWbTH9ynqDPMUTXAhxR1kgbA5brillCftyApYCarvNMpeSE9F3v89v3j9MRu7i3c0o+Gvj/+djM34ELd4cNlgkrJCSuhKX8xx0AaU8kVa92ARzlFYyZnEcZsG6mjiLo6hYtUugQ07VarbbOKw/xvUMhrJcLdCNuNgy4OnvKhuJ0gsrWC6dReVtCedETnp0e4ftvNpCqh1KYW8d13Bvg/Z4SXHpVFhY61iLsD3nOov7goHKjmDFTSdYMI014LbttYFGjzydBtF6sxc+mLbr/FBek3ONkgA/MErka1/4hV2QNiN4KSimsbCmaqnRykXw/OpeTxMBektQfL6wUmfeIlc9d0y2Ia0vyy9oOnEz40aVWmpGXrKwqVSdh/UnHx6HjV6djbUdZfpVNlra6YgJg4mwDyN/aYnOZopdCAv2irtR94Xj8S66+exSSQRXKLC01KBpv3WhtvHLDHLJ2jbSTu/mZsRKZYff5r3GuXwjmPfXX99PriUK8KWEn9nFchsFJS30EqewuOrKBBU18UjgolersC4yRyJZ00btO0imd++0dBpvMmNt7XPb19S0o8eMcam1Jlv4d0ELFPl0QLpeMIYpq0xD9J+r2ezirroOH92A5YxlYCTvfKDXMCkvZzw9zILGzwd4erXAjdCfaEPk5pmGV4z/VjpUJ2547jm3vO0VY5py7+GkzV96kC1ve9WlE0QX+qQNz72qlre86hT8il950qanXkMb2v2gMXp6A/mqgKT8Hw==)

---
---

## 9. Контрольная точка 4 — статистическая обработка последовательности

На четвёртом этапе реализован динамический массив для хранения рассчитанных значений Q и отдельный модуль статистической обработки.

Функция `open_file()` получает адрес указателя на массив `q` и адрес счётчика `n`. После успешного чтения и проверки очередного значения X программа рассчитывает Q, добавляет его в динамический массив и увеличивает `n`. Некорректные строки и значения X вне допустимого диапазона в массив не попадают.

Начальная ёмкость динамического массива составляет 10 элементов. Когда места не хватает, функция `add_element()` увеличивает ёмкость в два раза. Перед повторной обработкой файла и при завершении программы память освобождается функцией `free_array()`.

Для статистического анализа используется часть последовательности **Q[16..27]**. В языке C ей соответствуют индексы от 15 до 26, поскольку нумерация массива начинается с нуля.

Статистические функции получают указатель на массив, фактическое количество элементов `n` и границы анализируемого участка. Перед обращением к элементам они проверяют указатель, количество элементов и границы. Если данные отсутствуют или диапазон выходит за пределы массива, функции поиска индексов возвращают `-1`. Главное меню проверяет этот результат и сообщает, если статистику рассчитать нельзя.

Для выполнения статистической обработки реализованы функции:
- `find_min` — поиск минимального значения;
- `find_max` — поиск максимального значения;
- `find_min_index` — поиск индекса минимального элемента;
- `find_max_index` — поиск индекса максимального элемента.

### Проверки статистических функций

В пункте 5 главного меню добавлены проверки:
- пустого массива;
- массива из одного элемента;
- массива из нескольких элементов;
- массива с одинаковыми значениями;
- некорректных границ анализируемого участка;
- увеличения динамического массива при добавлении 50 элементов.

Эти проверки запускаются вместе с тестами математической модели.


### Результаты статистической обработки

~~~text
Статистика для Q[16..27]:
Минимум: 48.50 (элемент 16)
Максимум: 87.50 (элемент 22)
~~~

Полученные результаты показывают, что минимальное значение в рассматриваемой последовательности равно 48.50, а максимальное — 87.50.

### Блок-схема статистической обработки

<img width="542" height="922" alt="image" src="https://github.com/user-attachments/assets/0450c559-9b28-44ae-92d6-9ec137d57421" />

[Блок-схема статистической обработки](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

### Результат работы статистического модуля

<img width="251" height="47" alt="Снимок экрана 2026-12-27 133753" src="https://github.com/user-attachments/assets/944a9eda-9b09-4195-b62f-10753e112847" />

---

## 10. Проверка работы программы

Дополнительно были проверены ручной ввод и обработка некорректных данных.

### Ручной ввод

При вводе значения X = 32.5 программа рассчитывает Q = 50.00 и определяет состояние системы как «НОРМА».

<img width="197" height="72" alt="Снимок экрана 2026-12-27 133919" src="https://github.com/user-attachments/assets/5e07848b-cd77-4d50-80cc-65cf310f000f" />

### Проверка некорректных данных

Проверена реакция программы на следующие значения:
- `71` — значение X выходит за допустимый диапазон;
- `abc` — введено некорректное значение вместо числа.

В обоих случаях программа должна сообщать об ошибке ввода.

<img width="383" height="53" alt="Снимок экрана 2026-12-27 134033" src="https://github.com/user-attachments/assets/1c181a7d-63c2-4ffe-875f-a9922de691c6" />
<img width="212" height="42" alt="Снимок экрана 2026-12-27 134116" src="https://github.com/user-attachments/assets/0159b154-ccba-48d6-894f-a695f555b880" />

Также проверена обработка пустого файла и файла с некорректными записями. Программа сообщает об ошибках и продолжает работу без аварийного завершения.

---

## 11. Работа программы

Главное меню предоставляет пользователю доступ ко всем основным функциям программы:

- обработка файла;
- выбор другого файла;
- переключение режима отображения результатов;
- ручной ввод значения X;
- запуск тестов;
- выход из программы.

<img width="462" height="362" alt="Снимок экрана 2026-12-27 125954" src="https://github.com/user-attachments/assets/b655bfa1-398f-4a66-ab88-e604e35cd1d7" />

---

## 12. Вывод

В ходе выполнения курсового проекта была разработана программа для мониторинга расхода азота в реакторе.

Реализованы расчёт выходного параметра по кусочно-заданной функции, обработка измерений из текстового файла, ручной ввод данных, проверка корректности значений и определение состояния системы.

Также реализованы динамический массив и отдельный модуль статистической обработки, позволяющий находить минимальное и максимальное значения заданного участка последовательности.

Проведено тестирование основных функций программы. Полученные результаты соответствуют математической модели и заданным условиям.
