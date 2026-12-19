/*
 * benchmark.c - сравнение скорости сортировки прямым включением
 * и сортировки слиянием на файлах из папки tests/.
 * Результат печатается на экран и пишется в results.csv.
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "stack.h"
#include "sort.h"
#include "io_utils.h"

/*
 * Замер времени одной сортировки (в секундах).
 * method: 1 - прямое включение, 2 - слияние.
 * Маленькие массивы сортируются очень быстро, и таймер не успевает
 * их измерить. Поэтому сортируем reps раз и берём среднее.
 * Возвращает -1.0 при ошибке.
 */
static double measure(int method, const int *src, int *work, int n)
{
    int reps = 100000 / n;      /* для больших n получится 1 повтор */
    int r;
    clock_t start;
    clock_t end;

    if (reps < 1) {
        reps = 1;
    }

    start = clock();
    for (r = 0; r < reps; r++) {
        memcpy(work, src, n * sizeof(int));     /* каждый раз свежая копия */
        if (method == 1) {
            insertion_sort(work, n);
        } else if (merge_sort(work, n) != 0) {
            return -1.0;
        }
    }
    end = clock();

    if (!is_sorted(work, n)) {
        printf("ОШИБКА: массив не отсортирован!\n");
        return -1.0;
    }
    return (double)(end - start) / CLOCKS_PER_SEC / reps;
}

int main(void)
{
    int sizes[] = {1000, 5000, 10000, 20000, 40000, 70000, 100000};
    int count = sizeof(sizes) / sizeof(sizes[0]);
    char file_name[100];
    FILE *in;
    FILE *csv;
    Stack st;
    int *work;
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

    for (i = 0; i < count; i++) {
        snprintf(file_name, sizeof(file_name), "tests/test_%d.txt", sizes[i]);
        in = fopen(file_name, "r");
        if (in == NULL) {
            printf("Нет файла %s. Сначала выполните: make tests\n", file_name);
            fclose(csv);
            return 1;
        }

        if (stack_init(&st) != 0) {
            printf("Не хватило памяти.\n");
            fclose(in);
            fclose(csv);
            return 1;
        }
        /* читаем числа из файла в стек */
        if (read_series(in, &st) != READ_OK || st.size != sizes[i]) {
            printf("Файл %s повреждён.\n", file_name);
            stack_free(&st);
            fclose(in);
            fclose(csv);
            return 1;
        }
        fclose(in);

        work = malloc(st.size * sizeof(int));
        if (work == NULL) {
            printf("Не хватило памяти.\n");
            stack_free(&st);
            fclose(csv);
            return 1;
        }

        t_insertion = measure(1, st.data, work, st.size);
        t_merge = measure(2, st.data, work, st.size);

        printf("%10d %22.6f %18.6f\n", sizes[i], t_insertion, t_merge);
        fprintf(csv, "%d,%.6f,%.6f\n", sizes[i], t_insertion, t_merge);

        free(work);
        stack_free(&st);
    }

    fclose(csv);
    printf("Результаты записаны в results.csv\n");
    return 0;
}
