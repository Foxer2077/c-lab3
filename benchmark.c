/*
 * benchmark.c - сравнение скорости сортировки прямым включением
 * и сортировки слиянием на стеках (файлы из папки tests/).
 * Результат печатается на экран и пишется в results.csv.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "stack.h"
#include "sort.h"
#include "io_utils.h"

/*
 * Проверяет, что стек отсортирован по возрастанию от дна к вершине,
 * строго через операции стека (стек возвращается в исходное состояние).
 */
static int is_sorted(Stack *s)
{
    Stack *tmp;
    int prev;
    int curr;
    int ok = 1;

    if (stack_size(s) <= 1) {
        return 1;
    }

    tmp = stack_create();
    if (tmp == NULL) {
        return 0;
    }

    /* На вершине стека максимум, к дну элементы должны не возрастать */
    stack_pop(s, &prev);
    if (stack_push(tmp, prev) != 0) {
        stack_destroy(tmp);
        return 0;
    }

    while (!stack_is_empty(s)) {
        stack_pop(s, &curr);
        if (curr > prev) {
            ok = 0;
        }
        prev = curr;
        if (stack_push(tmp, curr) != 0) {
            stack_destroy(tmp);
            return 0;
        }
    }

    while (!stack_is_empty(tmp)) {
        stack_pop(tmp, &curr);
        stack_push(s, curr);
    }

    stack_destroy(tmp);
    return ok;
}

/*
 * Замер времени одной сортировки (в секундах).
 * method: 1 - прямое включение, 2 - слияние.
 * Возвращает -1.0 при ошибке.
 */
static double measure(int method, Stack *src)
{
    int n = stack_size(src);
    int reps = (n <= 2000) ? 10 : 1;
    int r;
    clock_t total = 0;
    clock_t start;
    clock_t end;
    Stack *work;

    for (r = 0; r < reps; r++) {
        work = stack_create();
        if (work == NULL || stack_copy(work, src) != 0) {
            stack_destroy(work);
            return -1.0;
        }

        start = clock();
        if (method == 1) {
            if (insertion_sort(work) != 0) {
                stack_destroy(work);
                return -1.0;
            }
        } else {
            if (merge_sort(work) != 0) {
                stack_destroy(work);
                return -1.0;
            }
        }
        end = clock();
        total += (end - start);

        if (r == reps - 1 && !is_sorted(work)) {
            printf("ОШИБКА: стек не отсортирован!\n");
            stack_destroy(work);
            return -1.0;
        }
        stack_destroy(work);
    }

    return (double)total / CLOCKS_PER_SEC / reps;
}

int main(void)
{
    int sizes[] = {1000, 3000, 5000, 10000, 15000, 20000, 30000};
    int count = (int)(sizeof(sizes) / sizeof(sizes[0]));
    char file_name[100];
    FILE *in;
    FILE *csv;
    Stack *st;
    double t_insertion;
    double t_merge;
    int i;

    csv = fopen("results.csv", "w");
    if (csv == NULL) {
        printf("Не удалось создать results.csv\n");
        return 1;
    }
    fprintf(csv, "size,insertion,merge\n");

    printf("%10s %22s %18s\n", "Размер", "Прямое включение, с", "Слияние, с");
    fflush(stdout);

    for (i = 0; i < count; i++) {
        snprintf(file_name, sizeof(file_name), "tests/test_%d.txt", sizes[i]);
        in = fopen(file_name, "r");
        if (in == NULL) {
            printf("Нет файла %s. Сначала выполните: make tests\n", file_name);
            fclose(csv);
            return 1;
        }

        st = stack_create();
        if (st == NULL) {
            printf("Не хватило памяти.\n");
            fclose(in);
            fclose(csv);
            return 1;
        }

        if (read_series(in, st) != READ_OK || stack_size(st) != sizes[i]) {
            printf("Файл %s повреждён.\n", file_name);
            stack_destroy(st);
            fclose(in);
            fclose(csv);
            return 1;
        }
        fclose(in);

        t_insertion = measure(1, st);
        t_merge = measure(2, st);

        if (t_insertion < 0.0 || t_merge < 0.0) {
            printf("Ошибка при замере на размере %d.\n", sizes[i]);
            stack_destroy(st);
            fclose(csv);
            return 1;
        }

        printf("%10d %22.6f %18.6f\n", sizes[i], t_insertion, t_merge);
        fflush(stdout);
        fprintf(csv, "%d,%.6f,%.6f\n", sizes[i], t_insertion, t_merge);

        stack_destroy(st);
    }

    fclose(csv);
    printf("Результаты записаны в results.csv\n");
    return 0;
}
