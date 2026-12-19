/* sort.c - сортировка прямым включением и сортировка слиянием */
#include <stdlib.h>
#include "sort.h"

/* ---------- Сортировка прямым включением ---------- */
/*
 * Идея: левая часть массива уже отсортирована.
 * Берём следующее число (key) и вставляем его в нужное место
 * левой части, сдвигая большие числа на 1 вправо.
 * Сложность: O(n^2).
 */
void insertion_sort(int *a, int n)
{
    int i;
    int j;
    int key;

    for (i = 1; i < n; i++) {
        key = a[i];
        j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];    /* сдвигаем число вправо */
            j--;
        }
        a[j + 1] = key;         /* вставляем число на своё место */
    }
}

/* ---------- Сортировка слиянием ---------- */
/*
 * Идея: делим массив пополам, сортируем каждую половину (рекурсивно),
 * потом сливаем две отсортированные половины в одну.
 * Сложность: O(n log n), но нужен дополнительный массив tmp.
 */

/* Сортирует часть массива a от индекса left до индекса right (включительно) */
static void merge_part(int *a, int *tmp, int left, int right)
{
    int mid;
    int i;
    int j;
    int k;

    if (left >= right) {
        return;     /* в куске 0 или 1 число - он уже отсортирован */
    }

    mid = left + (right - left) / 2;
    merge_part(a, tmp, left, mid);          /* левая половина */
    merge_part(a, tmp, mid + 1, right);     /* правая половина */

    /* сливаем две половины в массив tmp */
    i = left;
    j = mid + 1;
    k = left;
    while (i <= mid && j <= right) {
        if (a[i] <= a[j]) {     /* "<=" делает сортировку устойчивой */
            tmp[k] = a[i];
            i++;
        } else {
            tmp[k] = a[j];
            j++;
        }
        k++;
    }
    while (i <= mid) {      /* остатки левой половины */
        tmp[k] = a[i];
        i++;
        k++;
    }
    while (j <= right) {    /* остатки правой половины */
        tmp[k] = a[j];
        j++;
        k++;
    }

    /* копируем результат обратно в a */
    for (k = left; k <= right; k++) {
        a[k] = tmp[k];
    }
}

int merge_sort(int *a, int n)
{
    int *tmp;

    if (n < 2) {
        return 0;       /* сортировать нечего */
    }

    tmp = malloc(n * sizeof(int));
    if (tmp == NULL) {
        return -1;
    }
    merge_part(a, tmp, 0, n - 1);
    free(tmp);
    return 0;
}

/* ---------- Проверка результата ---------- */
int is_sorted(const int *a, int n)
{
    int i;

    for (i = 1; i < n; i++) {
        if (a[i - 1] > a[i]) {
            return 0;
        }
    }
    return 1;
}
