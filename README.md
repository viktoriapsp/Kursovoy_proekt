# Мониторинг реактора: расход азота

> Курсовой проект по дисциплине «Основы программирования и алгоритмизации».  
> Вариант 33. Язык программирования: C.

## 1. Постановка задачи

Программа получает одно вещественное показание расхода азота (X) в реакторе. Допустимая область входных значений: (X \in [5; 70]).

Для оценки показания вычисляется индикатор (Q(X)) по заданной кусочной функции:

- при (5 \le X < 20) используется первая ветвь;
- при (20 \le X \le 45) используется вторая ветвь;
- при (45 < X \le 70) используется третья ветвь.

Если введённое значение не входит в допустимый диапазон, программа сообщает об ошибке. Контрольный пример: при (X=32.50) ожидаемое значение индикатора (Q) равно (50.00).

## 2. Входные и выходные данные

| Обозначение | Тип | Назначение | Допустимые значения |
|:--|:--|:--|:--|
| (X) | `double` | Входное значение расхода азота | ([5;70]) |
| (Q) | `double` | Результат преобразования | Вычисляется по функции (Q(X)) |

Пользователь вводит одно вещественное значение (X). До выполнения расчёта программа проверяет корректность ввода и принадлежность значения допустимому диапазону.

## 3. Математическая модель

Расход азота \(Q(X)\) вычисляется в зависимости от значения параметра \(X\).

При \(5 \le X < 20\):

$$
Q(X)=\frac{(X-20)^2}{6}+10
$$

При \(20 \le X \le 45\):

$$
Q(X)=3(X-32.5)+50
$$

При \(45 < X \le 70\):

$$
Q(X)=2\sqrt{X-45+1}+60
$$

где:
- \(X\) — входное значение параметра, допустимый диапазон от 5 до 70;
- \(Q(X)\) — вычисленное значение расхода азота.

Если значение \(X\) не входит в диапазон [5; 70], программа сообщает об ошибке.
## 4. Ручная проверка математической модели

Проверим вычисления для трёх значений, каждое из которых относится к отдельной ветви функции.

**Пример 1.** (X=10), первая ветвь:

$$
Q(10)=\dfrac{(10-20)^2}{6}+10
=\dfrac{100}{6}+10
\approx26.67.
$$

**Пример 2.** (X=32.5), вторая ветвь:

$$
Q(32.5)=3(32.5-32.5)+50=50.
$$

**Пример 3.** (X=60), третья ветвь:

$$
Q(60)=2\sqrt{60-45+1}+60
=2\sqrt{16}+60
=2\cdot4+60=68.
$$

| № | Входное значение (X) | Ветвь функции | Результат (Q) |
|:--:|:--:|:--|:--:|
| 1 | 10 | Первая | 26.67 |
| 2 | 32.5 | Вторая | 50.00 |
| 3 | 60 | Третья | 68.00 |

Дополнительно проверяются граничные значения: при (X=5) и (X=70) программа должна выполнять расчёт, а при (X=4) — сообщать о выходе за допустимый диапазон.

## 5. Алгоритм работы программы

1. Начало программы.
2. Вывод приглашения для ввода значения (X).
3. Считывание значения (X).
4. Проверка успешности ввода.
5. Проверка условия (5\le X\le70).
6. Если ввод некорректен или значение выходит за диапазон, вывод сообщения об ошибке и завершение программы.
7. Если значение допустимо, вызов функции `calculate_q`.
8. Вычисление (Q) по соответствующей ветви кусочной функции.
9. Вывод значений (X) и (Q).
10. Конец программы.

## 6. Структура программы

| Функция | Назначение |
|:--|:--|
| `read_x` | Считывает значение (X); возвращает 1 при успешном вводе и 0 при ошибке |
| `is_valid_x` | Проверяет, входит ли (X) в диапазон от 5 до 70 включительно |
| `calculate_q` | Вычисляет (Q) по заданной кусочной функции |
| `determine_state` | Заготовка функции определения состояния; будет реализована на следующем этапе после задания критериев контроля |
| `main` | Организует ввод, проверку данных, вызов расчёта и вывод результата |

## 7. Блок-схема

<img width="577" height="982" alt="image" src="https://github.com/user-attachments/assets/a3033c9a-2012-4eba-901b-401133c6b4ef" />

[Ссылка на блок-схему 1](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)


## 8. Реализация программы (КТ1)

Программа написана на языке C. 

В программе используются отдельные функции для ввода значения, проверки допустимого диапазона и вычисления индикатора. Функция `determine_state` добавлена как заглушка: критерии определения состояния в исходных замечаниях не заданы, поэтому она пока не выполняет классификацию.

## 9. Проверка контрольного примера

Для контрольного примера используется значение (X=32.5).

По второй ветви функции:

$$
Q(32.5)=3(32.5-32.5)+50=50.00.
$$

Ожидаемый результат: (Q=50.00).

Пример ввода и вывода программы:

```text
Введите значение X: 32.5

Результат расчёта:
X = 32.50
Q = 50.00
```

## 10. Информация о разработчике

- **Студент:** Страхова Виктория Викторовна
- **Группа:** бИЦТ-261
- **Вариант:** 33
- **Язык программирования:** C
