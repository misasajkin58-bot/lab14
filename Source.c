#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 100       // максимальный размер массива

// ---------- Задание 1: функции работы с массивом ----------

// заполнение массива случайными значениями из интервала [-10; 10]
double* full_elements(double *ptr_array, int n) {
    for (int i = 0; i < n; i++)
        ptr_array[i] = (rand() % 201 - 100) / 10.0;
    return ptr_array;
}

// печать элементов массива, возвращает число напечатанных элементов
int put_elements(double *ptr_array, int n) {
    for (int i = 0; i < n; i++)
        printf("%7.1f", ptr_array[i]);
    printf("\n");
    return n;
}

// обработка элементов массива: отрицательные элементы заменяются нулями
double* calc_elements(double *ptr_array, int n) {
    for (int i = 0; i < n; i++)
        if (ptr_array[i] < 0)
            ptr_array[i] = 0;
    return ptr_array;
}

// ввод элементов массива с клавиатуры
void input_elements(double *ptr_array, int n) {
    printf("Введите %d элементов массива через пробел: ", n);
    for (int i = 0; i < n; i++)
        scanf("%lf", &ptr_array[i]);
}

// ввод размера массива с проверкой
int input_size() {
    int size;

    printf("Введите размер массива (1..%d) > ", N);
    if (scanf("%d", &size) != 1 || size < 1 || size > N)
        return 0;
    return size;
}

void Task1() {
    double array[N];
    int size = input_size();

    printf("\nЗадание 1\n");
    if (size == 0) {
        printf("Неверный размер массива\n");
        return;
    }

    full_elements(array, size);
    printf("Исходный массив:\n");
    put_elements(array, size);

    calc_elements(array, size);
    printf("После обработки (отрицательные заменены нулями):\n");
    put_elements(array, size);
}

// ---------- Задание 2: дополнительные функции ----------

// сумма элементов от индекса begin до индекса end включительно
double sum_elements(double *ptr_array, int begin, int end) {
    double sum = 0;

    for (int i = begin; i <= end; i++)
        sum += ptr_array[i];
    return sum;
}

// индекс первого элемента, равного element, или -1, если такого нет
int find_element(double *ptr_array, int n, double element) {
    for (int i = 0; i < n; i++)
        if (ptr_array[i] == element)
            return i;
    return -1;
}

void Task2() {
    double array[N], a;
    int size = input_size(), begin, end;

    printf("\nЗадание 2\n");
    if (size == 0) {
        printf("Неверный размер массива\n");
        return;
    }

    full_elements(array, size);
    put_elements(array, size);

    printf("Введите begin и end (0..%d) > ", size - 1);
    scanf("%d %d", &begin, &end);
    if (begin < 0 || end >= size || begin > end)
        printf("Неверные границы\n");
    else
        printf("Сумма элементов с %d по %d = %g\n", begin, end, sum_elements(array, begin, end));

    printf("Введите искомое значение > ");
    scanf("%lf", &a);
    int index = find_element(array, size, a);
    if (index == -1)
        printf("Элемента %g в массиве нет (-1)\n", a);
    else
        printf("Элемент %g найден, индекс = %d\n", a, index);
}

// ---------- Задание 3: максимум на чётных/нечётных позициях ----------
// type = 0 - чётные индексы (0, 2, 4...), type = 1 - нечётные (1, 3, 5...)
double max_by_parity(double *ptr_array, int n, int type) {
    double max = ptr_array[type];

    for (int i = type; i < n; i += 2)
        if (ptr_array[i] > max)
            max = ptr_array[i];
    return max;
}

void Task3() {
    double array[N];
    int size = input_size(), type;

    printf("\nЗадание 3\n");
    if (size == 0) {
        printf("Неверный размер массива\n");
        return;
    }

    full_elements(array, size);
    put_elements(array, size);

    printf("Позиции (0 - чётные, 1 - нечётные) > ");
    scanf("%d", &type);
    if (type != 0 && type != 1)
        printf("Параметр type должен быть 0 или 1\n");
    else if (type >= size)
        printf("В массиве нет элементов на таких позициях\n");
    else
        printf("Максимум на %s позициях = %g\n",
            type == 0 ? "чётных" : "нечётных", max_by_parity(array, size, type));
}

// ---------- Задание 4 (ДЗ), вариант 22 ----------
// Сумма значений, меньших A, стоящих на чётных/нечётных позициях.
// type = 0 - чётные индексы (0, 2, 4...), type = 1 - нечётные (1, 3, 5...)
double sum_less(double *ptr_array, int n, double A, int type) {
    double sum = 0;

    for (int i = type; i < n; i += 2)
        if (ptr_array[i] < A)
            sum += ptr_array[i];
    return sum;
}

void DZ() {
    double array[N], A;
    int size = input_size(), type;

    printf("\nЗадание 4 (ДЗ). Сумма значений, меньших A, на чётных/нечётных позициях\n");
    if (size == 0) {
        printf("Неверный размер массива\n");
        return;
    }

    input_elements(array, size);

    printf("Введите A > ");
    scanf("%lf", &A);
    printf("Позиции (0 - чётные, 1 - нечётные) > ");
    scanf("%d", &type);
    if (type != 0 && type != 1) {
        printf("Параметр type должен быть 0 или 1\n");
        return;
    }

    printf("Сумма значений < %g на %s позициях = %g\n",
        A, type == 0 ? "чётных" : "нечётных", sum_less(array, size, A, type));
}

int main() {
    int n;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    setlocale(LC_CTYPE, "RU");
    srand((unsigned)time(NULL));

    do {
        printf("\nПрактическая работа №14");
        printf("\n1 - Задание 1");
        printf("\n2 - Задание 2");
        printf("\n3 - Задание 3");
        printf("\n4 - Задание 4 (ДЗ)");
        printf("\n0 - выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &n) != 1)
            return 1;

        switch (n) {
        case 1: Task1(); break;
        case 2: Task2(); break;
        case 3: Task3(); break;
        case 4: DZ(); break;
        case 0: printf("Выход\n"); break;
        default: printf("Нет такого пункта\n");
        }

    } while (n != 0);

    return 0;
}
