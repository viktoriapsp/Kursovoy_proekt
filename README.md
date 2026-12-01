# Мониторинг реактора: расход азота

> Курсовой проект по дисциплине «Основы программирования и алгоритмизации».

## Постановка задачи
Датчик технологической установки работает непрерывно и формирует последовательность показаний расхода азота в реакторе:

* `X(1), X(2),...,X(N)`.

Для оценки текущего состояния технологического процесса каждое измерение `X(i)` преобразуется в индикатор `Q(i)` с помощью индивидуальной кусочной функции `F`:

* `Q(i)=F(X(i))`.

В процессе поступления новых показаний `Q(i)` осуществляется оперативный контроль:

`X(i) → Q(i) → CONTROL → STATE`.

Для оперативного контроля устанавливаются следующие параметры:

* Контрольное значение индикатора `Q0 = 50.00`.
* Допустимое отклонение `ΔQ = 7`.
* Сигнал об отклонении формируется при выполнении условия `|Q(i) - Q0| > ΔQ`.
* Если условие выполняется, фиксируется состояние «ОТКЛОНЕНИЕ». В противном случае фиксируется состояние «НОРМА».

Формируется массив показаний `Q[]` объемом `N = 50` элементов.

Для целей статистического анализа рассматривается участок `Q[16..27]`. Необходимо выполнить расчет следующих статистических показателей для данного участка:

* Минимальное значение.
* Максимальное значение.
* Индексы расположения минимального и максимального значений.

Для подтверждения корректности реализации алгоритма преобразования показаний выполняется проверка на основе контрольных примеров.

## Описание входных данных

В качестве входного параметра используется расход азота в реакторе.

| Параметр | Значение |
|---|---|
| Название | Расход азота |
| Обозначение | X |
| Единица измерения | л/мин |
| Допустимый диапазон датчика | 5–70 |
| Нормальный режим работы | 20–45 |
| Количество измерений | 50 |
| Контрольное значение Q0 | 50.00 |
| Допустимое отклонение ΔQ | 7 |
| Участок статистической обработки | Q[16..27] |

## Математическая модель

Преобразование показания выполняется по индивидуальной кусочной функции:

$$
Q(X)=
\begin{cases}
\dfrac{(X-20)^2}{6}+10, & X<20,\\
3(X-32.5)+50, & 20\leq X\leq45,\\
2\sqrt{X-45+1}+60, & X>45.
\end{cases}
$$

Допустимый диапазон входных значений:

$$5\leq X\leq70.$$

Контроль отклонения выполняется по условию:

$$|Q(i)-Q_0|>\Delta Q.$$

При `Q0 = 50.00` и `ΔQ = 7` нормальному состоянию контроля соответствует диапазон:

$$43\leq Q(i)\leq57.$$

Если значение индикатора выходит за указанный диапазон, фиксируется состояние «ОТКЛОНЕНИЕ».

## Ручная проверка математической модели

Для проверки правильности заданной функции выполним расчеты для трех значений X, принадлежащих разным участкам определения.

**Пример 1: X = 10**

Поскольку `X < 20`, используется первая ветвь функции:

$$
Q(10)=\frac{(10-20)^2}{6}+10
$$

$$
Q(10)=\frac{100}{6}+10
$$

$$
\boxed{Q(10)\approx26.67}
$$

**Пример 2: X = 32.5**

Поскольку `20 ≤ X ≤ 45`, используется вторая ветвь функции:

$$
Q(32.5)=3(32.5-32.5)+50
$$

$$
Q(32.5)=3\cdot0+50
$$

$$
\boxed{Q(32.5)=50.00}
$$

**Пример 3: X = 60**

Поскольку `X > 45`, используется третья ветвь функции:

$$
Q(60)=2\sqrt{60-45+1}+60
$$

$$
Q(60)=2\sqrt{16}+60
$$

$$
\boxed{Q(60)=68.00}
$$

Полученные результаты подтверждают правильность применения всех трех ветвей математической модели.

# КП1. Модель и каркас программы

## 1. Алгоритм работы программы

1. Начало работы программы.
2. Ввод значения расхода азота X.
3. Проверка корректности ввода и допустимого диапазона X.
4. Расчёт значения Q по индивидуальной функции.
5. Сравнение Q с контрольным значением Q0.
6. Определение состояния процесса.
7. Вывод значения Q и состояния процесса.
8. Завершение программы.

## 2. Блок-схема преобразования данных

Блок-схема показывает последовательность преобразования входного значения и определения состояния технологического процесса.

**Блок-схема 1 — преобразование данных:**
<img width="212" height="582" alt="image" src="https://github.com/user-attachments/assets/65627de7-c20d-419f-8e44-332c4ddf2d03" />

![Блок-схема преобразования данных](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R5Vpdc5s4FP01zGwfdgYwGHgE7Gyzs900daZpnzqKkQ0NthxZrp3++gohgYTsxMa1iaczHQauvvA5h6urkxq9eLaZZDk0ekPDDA3bLP714iQDUwxm9GEOZrRxYNi2MTCN0DIGluHb7GoWkai8DtjVZ/F+Gf/bKgbZZpaU4wGJvgffLXyfjq7Cx483X72fj0UPeWWx/mzzDwaL9ANKYE4jyaacwrIdPmnyXEY82y0DUyzWserAKPvJX94yeXSVJXCpdCQI5SRbqMExms/hmCgxgDFaq90mKFdXXYAp1AKjMcj16H2WkLSM+rZXx9/DbJqKla1+ULbMgOjMf8kyBQlaSyEdR4EmRojsbK4hj2GeS3zxdQz76vCx1c/EcE6On26jT8dXWJJnAS0dQlmkD9E6zQgcLcC4aFlTIdFYSmY5fbLobTnyB8hXfOQXHoGYwI00/cvvKWkVohkk+Jk+pxJ5DpfmuibaEjCIZQL+zOXc44+Ay2xazbwvdrQPh+9glCf7oIzRap7AYoTZAunJX1/eGXbfsHsbULTTSYIrKZm47DpkV0tLMp7Uam9LPmyGk3DpbuHSb3DZV7msuO6EzKd9yKStIM9hjliyP5zO2xOBbR784didgk13C4JRvtf3k6LZw2rZAuz45v+7Tzf/yZ+PF98WbzS0Dd83gqL/rUmD7EX7U8JmMY14aATOiagKtlD1ynfR65SqJQEEnj7Rje7Cu2Ez07E8FbD8FbLMFcTsavKfbZtSB5bggpBdozrOJ3Gle59HTkJwXye4KqbEMmKj4wQ7fbdDguE8OW21UPPCt6KB2LpY7ftWSgm3WxY44jDR6mGdFbTCY6hUejJR8yQsCm/69JCj8eM2dgjAU0ikKqYF3BjmgGQ/1LftBju7HXaTo7F7unzseu2wezoaO6kGuGwEnXYIKjXQEThWG/Rlo+i2Q1EqT47AkO+Bl4Ag67PDoODjJStIdaloqzCqDrWvyrNjdV8aV5YW8aSt3WL3oTRWVGw7D6yWaK2mFcMVZ8x3H5L763UcutP392H2eeX/+2E7f5ozptlemgHVnQ/2qu0VmGYdl20vXzTUrpf4Vv4g12v5jWYDTHbnjRbVLFguSjon2aY43OwobweSyj1J0BEXdFfH/l6jyHXMDnP88ls2X6z24ofKdlHcNg2XBcQZfWGIm20f64Z2B5QrKTFFjMeemtF036ykOJaot6TE5yu2m23eGm5kuIPGGZd24/OE6gvsSqlVZqxnlrw+XYf6mwenUaOnq9FuqtFR1Wh1LkcqGCqEfRR5nL1R+xGRbt860n30mtx80VQJwZUmlF3eSAhEFZwjSbz1hlyp9hJlV43pSHZFzbo8veYKS+16dHcdj5q+WvnnyEiiy5cS18sSbGShY4rCstVtClTOxKGkRU9bUP9kTiQy/3CROWa3IkMr8mb32kp/VcYa8tTEFSZnR09sxlXWinfoT/yhS9bTb5TrUCisdcp8I/nP7Xjb/d2O8541+pkt6BbVeb/bjamtB62cu2QC6Twj/ogwSdEUzUE+rKORusFJlG4xcAzd+arPE5fg3LwAfEsDWzlQnRn4unK+cOxbGuDN08NZ4a8qyAvHvqV1rpTQZwW+rqouHPm2drtSV54V+j/Vo+cD6v90+gs=)

`X → f(X) → Q → CONTROL → STATE`

## 3. Блок-схема статистической обработки

Блок-схема показывает выбор заданного участка массива Q[] для последующего статистического анализа.

**Блок-схема 2 — статистическая обработка:**
<img width="202" height="472" alt="image" src="https://github.com/user-attachments/assets/bf52395b-48fe-43bc-a4fe-7062af617c7c" />

![Блок-схема статистической обработки](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R5VpRb5s6FP41PN4JTAjkEUiy9UrT3VWqVXuqvOAGVgIROEu6Xz8T23CM0zYhTWg2qbLwMbbJ+T6fc/yphh0utw9JSgx7Ypi+gczqzw6jBC8KvGSdDC/Z4NhAyBibhm8ZY8vw0K41K0vA2/Gu9Xb2Ibf/Y1WTkJlEfD6mwY/RD6u4i2dT//HLf9/cX4/VG3Bnuf9y+7HAq/hzHpGUWaItX8JCA7Fo9MQtLnK4YVHIfazGMEt+iY+3TGFdJxEplRdpnqc0WanGeZ5lZE4VGy6KfKO+9pCn6q4rvCCaYTbHqW69SyIac6uH3Mb+iSSLWO5sDUd8ZInly+KXlDGO8g0w6X6U3izynD473Lg8JGkK8BL7GGh6/Nz6ZxYko6cvV1JcUH1JsUtJn6R72TSGJOsEmzihZLbC82pkw8jEbDFdpqxnsUc+8ydO14Ddo7FkNGOxC9gd7NqJmEQKSrbgC17+OYDSJF8SWjyxfgwwHggGbxo+WNJbcpuR6AvW26KLBRsX9cqHupi9I7x8NBjsGOCnQ8BgozhNSZrvQsnxkPxvOIHhsKehgewtrl6pQAoBSJZsefBh7c4BTZejyKc4IGo5atRi7eg86Do6ushsoeuo6Nbo9wJvklFSMBQOQbjI11lEqolm1yPHUwk/YJY4ZhwmBcexzDstHJF2Sk3Al4pB1vDDBxZenfF58B2aR+OLZM7qBV8WS2lS0mRenh/h2a1/ezO7vQln+w+xp53CcIetLZ5RKFkQApx97dC3Zqlb8aLE0fjE2gGIBT4IKMF5uOIeHwtsu0+ukCy6QNb15bGvcXFEHfle8u3A6RUF4XESabWljkq+LuZEq5ogWFnkV4Us631P8/njPoTYxAWhrXTfwe0FSVmw+al+dT8+RN18CIqdE3wIc+p1u9Hu5ka1qDjBk2r2um5fDjofayWBn+BNEd+vwY27d565yIr5QDJQ1Qw2KgWNY2WO+qaBgMBhaRYXpC1LlhP13Gm1W5PjLE09gYUvUqYrCornfI/ubjah7yw+3fnJ17X37+f9+GkKiiaPaEJFf3rJq/LISBZJbXnEkwONOiIPzN+kjty/vT6CyxWH8yHZVuX/exJMZIn8QgFntws4s8dAX94n2Wp9ED6MtqvqsS2drEiRsA8mRXvsSzPQrfiegsAUyGsUjGitC1p9j3pNhhHxy9yv4rDXkAki3QTQZm9IrSNjszIQeHQeXkzgcXU2ojYbByobrd7peFGJh2M71dQ3ePsOXqPbKTIQ2C04LSHXrL1G2tVzeqJdVbj2KjrVWmMNlwcC18sUbEWhU4rCWpBSCQojsQ+46Gob6kfmTCTzjifZwOyXZPmavttcC7VuBNAeSIbB6OgCTZNTNnyGfxOxIOTTG9J1IhnWOWS+k/jn9Jx231pNPbBGv7C82qE6H/abmDrrq/fPKKxsnZno5gWN80We4XTSWAM1wQFI9wg4hq6BNfeJa1BuXnB8R1FWuVBd2PF/iJBbdlVy27eHi7q/riCv3PddlV9YQl/U8U1VdeWed7p6HtaVF3X936rRiwnNPyf+Bg==)

`Q[] → Q[16..27] → STATISTICS`

## 4. Структура программы

Для реализации программы предусмотрены следующие функции:

| Функция | Назначение |
|---|---|
| `main()` | Управление последовательностью выполнения программы |
| `read_x()` | Ввод значения X |
| `check_x()` | Проверка допустимого диапазона X |
| `calculate_q()` | Расчёт значения Q |
| `determine_state()` | Определение состояния процесса |
| `print_result()` | Вывод результата |
| `calculate_statistics()` | Статистическая обработка массива Q[] |

## 5. Программная реализация

На данном этапе реализованы ввод и проверка значения X, расчёт индикатора Q, определение состояния процесса. Функция статистической обработки подготовлена в виде заглушки для следующего этапа.

**Файл `main.c`:**

```c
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
void calculate_statistics(const double q[]);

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
        printf("Ошибка: X должен находиться в диапазоне от 5 до 70.\n");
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
    printf("Значение Q: %.2f\n", q);

    if (state == 1)
        printf("Состояние: ОТКЛОНЕНИЕ\n");
    else
        printf("Состояние: НОРМА\n");
}

void calculate_statistics(const double q[])
{
    /* Статистическая обработка будет реализована на следующем этапе */
}
```

### Вывод программы

Для проверки работы программы выполнены три запуска с различными значениями входного параметра X.

**Тест 1. X = 10**

```text
Мониторинг реактора: расход азота
Введите расход азота X (от 5 до 70 л/мин): 10
Значение Q: 26.67
Состояние: ОТКЛОНЕНИЕ
```

**Тест 2. X = 32.5**

```text
Мониторинг реактора: расход азота
Введите расход азота X (от 5 до 70 л/мин): 32.5
Значение Q: 50.00
Состояние: НОРМА
```

**Тест 3. X = 60**

```text
Мониторинг реактора: расход азота
Введите расход азота X (от 5 до 70 л/мин): 60
Значение Q: 68.00
Состояние: ОТКЛОНЕНИЕ
```

## 6. Результат выполнения КП1

В результате выполнения КП1 подготовлен каркас программы на языке C. Реализованы основные функции ввода, проверки, преобразования данных и определения состояния процесса. Подготовлена структура для дальнейшей реализации статистической обработки массива.

# КТ2. Расчёт Q и базовый контроль

## Цель работы

Реализовать отдельную функцию расчёта показателя Q по формуле варианта №33, выполнить проверку входного значения X, реализовать правило базового контроля и определить состояние процесса.

## Реализация расчёта Q

Для расчёта показателя Q реализована отдельная функция `calculate_q(double x)`.

Расчёт выполняется по кусочно-заданной формуле варианта №33:

\[
Q(X)=
\begin{cases}
\dfrac{(X-20)^2}{6}+10, & X<20,\\[6pt]
3(X-32{,}5)+50, & 20\leq X\leq45,\\[6pt]
2\sqrt{X-45+1}+60, & X>45.
\end{cases}
\]

В зависимости от значения X выбирается соответствующая ветвь формулы.

## Проверка входных данных

Перед расчётом Q выполняется проверка входного значения X с помощью функции `check_x(double x)`.

Допустимый диапазон входного значения:

\[
5\leq X\leq70.
\]

Дополнительно проверяется, что введённое значение является конечным числом.

Если X выходит за допустимый диапазон или введено некорректное значение, программа выводит сообщение об ошибке и завершает работу без выполнения расчёта.

## Базовый контроль

Для определения состояния процесса используется функция `determine_state(double q)`.

Параметры базового контроля:

- Номинальное значение показателя: \(Q_0=50\).
- Допустимое отклонение: \(\Delta Q=7\).

Условие определения состояния:

\[
|Q-Q_0|>\Delta Q.
\]

Если условие выполняется, программа определяет состояние «ОТКЛОНЕНИЕ».

Если условие не выполняется, программа определяет состояние «НОРМА».

Таким образом, возможные состояния процесса задаются следующим образом:

\[
STATE=
\begin{cases}
\text{ОТКЛОНЕНИЕ}, & Q<43 \text{ или } Q>57,\\
\text{НОРМА}, & 43\leq Q\leq57.
\end{cases}
\]

В программе используются два состояния: `NORMAL` и `DEVIATION`.

## Реализация программы

Для реализации расчёта и базового контроля программа разделена на отдельные функции.

| Функция | Назначение |
|---|---|
| `main()` | Управление последовательностью выполнения программы |
| `read_x()` | Ввод значения X |
| `check_x()` | Проверка допустимого диапазона X |
| `calculate_q()` | Расчёт показателя Q |
| `determine_state()` | Определение состояния процесса |
| `print_result()` | Вывод результатов расчёта |

Полный исходный код программы (`main.c`):

```c
#include <stdio.h>
#include <math.h>

#define X_MIN 5.0
#define X_MAX 70.0
#define Q0 50.0
#define DELTA_Q 7.0

typedef enum
{
    NORMAL,
    DEVIATION
} State;

int read_x(double *x);
int check_x(double x);
double calculate_q(double x);
State determine_state(double q);
void print_result(double x, double q, State state);

int main(void)
{
    double x;
    double q;
    State state;

    printf("Мониторинг реактора: расход азота\n");
    printf("Введите расход азота X (от %.0f до %.0f л/мин): ",
           X_MIN, X_MAX);

    if (read_x(&x) == 0)
    {
        printf("Ошибка: некорректный ввод.\n");
        return 1;
    }

    if (check_x(x) == 0)
    {
        printf("Ошибка: X должен находиться в диапазоне от %.0f до %.0f.\n",
               X_MIN, X_MAX);
        return 1;
    }

    q = calculate_q(x);
    state = determine_state(q);

    print_result(x, q, state);

    return 0;
}

int read_x(double *x)
{
    return scanf("%lf", x) == 1;
}

int check_x(double x)
{
    return isfinite(x) && x >= X_MIN && x <= X_MAX;
}

double calculate_q(double x)
{
    if (x < 20.0)
    {
        return (x - 20.0) * (x - 20.0) / 6.0 + 10.0;
    }
    else if (x <= 45.0)
    {
        return 3.0 * (x - 32.5) + 50.0;
    }
    else
    {
        return 2.0 * sqrt(x - 45.0 + 1.0) + 60.0;
    }
}

State determine_state(double q)
{
    if (fabs(q - Q0) > DELTA_Q)
    {
        return DEVIATION;
    }

    return NORMAL;
}

void print_result(double x, double q, State state)
{
    printf("\nРезультат расчёта:\n");
    printf("X = %.2f л/мин\n", x);
    printf("Q = %.2f\n", q);

    if (state == DEVIATION)
    {
        printf("Состояние: ОТКЛОНЕНИЕ\n");
    }
    else
    {
        printf("Состояние: НОРМА\n");
    }
}
```

## Результаты тестирования

Для проверки программы использованы три тестовых значения: нормальное значение, значение с нарушением допустимой границы и граничное значение.

| № | Входное значение X | Расчёт Q | Ожидаемое состояние |
|---|---:|---:|---|
| 1 | 32,5 | 50,00 | НОРМА |
| 2 | 30 | 42,50 | ОТКЛОНЕНИЕ |
| 3 | 30,1666667 | 43,00 | НОРМА |

### Проверка №1. Нормальное значение

При \(X=32{,}5\):

\[
Q=3(32{,}5-32{,}5)+50=50.
\]

\[
|50-50|=0\leq7.
\]

Результат: **НОРМА**.

### Проверка №2. Нарушение границы

При \(X=30\):

\[
Q=3(30-32{,}5)+50=42{,}5.
\]

\[
|42{,}5-50|=7{,}5>7.
\]

Результат: **ОТКЛОНЕНИЕ**.

### Проверка №3. Граничное значение

Для проверки нижней границы нормального диапазона используем:

\[
X=\frac{181}{6}\approx30{,}1667.
\]

Расчёт показателя:

\[
Q=3\left(\frac{181}{6}-32{,}5\right)+50=43.
\]

Проверка условия контроля:

\[
|43-50|=7.
\]

Поскольку условие отклонения является строгим (\(>7\)), равенство допустимой границе не считается нарушением.

Результат: **НОРМА**.

## Вывод программы

**Тест 1. Нормальное значение (X = 32.5)**

```text
Мониторинг реактора: расход азота
Введите расход азота X (от 5 до 70 л/мин): 32.5

Результат расчёта:
X = 32.50 л/мин
Q = 50.00
Состояние: НОРМА
```

**Тест 2. Нарушение границы (X = 30)**

```text
Мониторинг реактора: расход азота
Введите расход азота X (от 5 до 70 л/мин): 30

Результат расчёта:
X = 30.00 л/мин
Q = 42.50
Состояние: ОТКЛОНЕНИЕ
```

**Тест 3. Граничное значение (X = 181/6)**

```text
Мониторинг реактора: расход азота
Введите расход азота X (от 5 до 70 л/мин): 30.166666666666668

Результат расчёта:
X = 30.17 л/мин
Q = 43.00
Состояние: НОРМА
```


## Сравнение с ручными расчётами

Для проверки правильности работы программы результаты вычисления показателя Q были сравнены с результатами ручных расчётов.

| № | X | Q (ручной расчёт) | Q (программа) | Состояние |
|---|---:|---:|---:|---|
| 1 | 32,5 | 50,00 | 50,00 | НОРМА |
| 2 | 30 | 42,50 | 42,50 | ОТКЛОНЕНИЕ |
| 3 | \(\frac{181}{6}\) | 43,00 | 43,00 | НОРМА |

Во всех трёх случаях значения показателя Q, полученные программным способом, совпадают с результатами ручных вычислений.

Также совпадают результаты определения состояния процесса:
- при \(Q=50\) программа определяет состояние «НОРМА»;
- при \(Q=42{,}5\) программа определяет состояние «ОТКЛОНЕНИЕ»;
- при \(Q=43\) программа определяет состояние «НОРМА», поскольку равенство допустимой границе не является нарушением.

Таким образом, расчёт показателя Q и правило базового контроля реализованы правильно. Расхождений между ручными расчётами и результатами программы не обнаружено.

## Вывод

В ходе выполнения КТ2 реализована отдельная функция расчёта показателя Q по формуле варианта №33, добавлена проверка входного значения X и реализовано правило базового контроля.

Программа определяет состояние процесса по рассчитанному значению Q и выводит входное значение X, показатель Q и состояние процесса.

Проведено тестирование на нормальном, выходящем за допустимую границу и граничном значениях. Результаты программы совпадают с ручными расчётами.
```

да господи вот тебе код ридми кт2 просто переделай его немного убери повторы если они есть и скажи соответсвует терь оно дорожной карте кт2 и примерам кт2 моих кентов
