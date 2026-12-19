/* sort.c - сортировка прямым включением и сортировка слиянием на стеках */
#include <stdlib.h>
#include "sort.h"

/*
 * Сортировка прямым включением на двух стеках.
 * Во вспомогательном стеке sorted элементы поддерживаются по убыванию
 * от дна к вершине (на вершине минимум). После перекладывания обратно в s
 * получаем возрастающий порядок от дна к вершине.
 */
int insertion_sort(Stack *s)
{
    Stack *sorted;
    int x;
    int top;

    if (s == NULL) {
        return -1;
    }
    if (stack_size(s) <= 1) {
        return 0;
    }

    sorted = stack_create();
    if (sorted == NULL) {
        return -1;
    }

    while (!stack_is_empty(s)) {
        stack_pop(s, &x);

        while (!stack_is_empty(sorted) && stack_peek(sorted, &top) == 0 && top < x) {
            stack_pop(sorted, &top);
            if (stack_push(s, top) != 0) {
                stack_destroy(sorted);
                return -1;
            }
        }

        if (stack_push(sorted, x) != 0) {
            stack_destroy(sorted);
            return -1;
        }
    }

    while (!stack_is_empty(sorted)) {
        stack_pop(sorted, &x);
        if (stack_push(s, x) != 0) {
            stack_destroy(sorted);
            return -1;
        }
    }

    stack_destroy(sorted);
    return 0;
}

/*
 * Сортировка слиянием на стеках.
 * Делим стек пополам на left и right, рекурсивно сортируем оба,
 * затем сливаем в промежуточный стек tmp (снимая большую из двух вершин)
 * и перекладываем обратно в s.
 */
int merge_sort(Stack *s)
{
    Stack *left;
    Stack *right;
    Stack *tmp;
    int n;
    int half;
    int i;
    int x;
    int lv;
    int rv;

    if (s == NULL) {
        return -1;
    }
    n = stack_size(s);
    if (n <= 1) {
        return 0;
    }

    left = stack_create();
    right = stack_create();
    if (left == NULL || right == NULL) {
        stack_destroy(left);
        stack_destroy(right);
        return -1;
    }

    half = n / 2;
    for (i = 0; i < half; i++) {
        stack_pop(s, &x);
        if (stack_push(left, x) != 0) {
            stack_destroy(left);
            stack_destroy(right);
            return -1;
        }
    }
    while (!stack_is_empty(s)) {
        stack_pop(s, &x);
        if (stack_push(right, x) != 0) {
            stack_destroy(left);
            stack_destroy(right);
            return -1;
        }
    }

    if (merge_sort(left) != 0 || merge_sort(right) != 0) {
        stack_destroy(left);
        stack_destroy(right);
        return -1;
    }

    tmp = stack_create();
    if (tmp == NULL) {
        stack_destroy(left);
        stack_destroy(right);
        return -1;
    }

    while (!stack_is_empty(left) && !stack_is_empty(right)) {
        stack_peek(left, &lv);
        stack_peek(right, &rv);
        if (lv >= rv) {
            stack_pop(left, &lv);
            if (stack_push(tmp, lv) != 0) {
                stack_destroy(left);
                stack_destroy(right);
                stack_destroy(tmp);
                return -1;
            }
        } else {
            stack_pop(right, &rv);
            if (stack_push(tmp, rv) != 0) {
                stack_destroy(left);
                stack_destroy(right);
                stack_destroy(tmp);
                return -1;
            }
        }
    }

    while (!stack_is_empty(left)) {
        stack_pop(left, &x);
        if (stack_push(tmp, x) != 0) {
            stack_destroy(left);
            stack_destroy(right);
            stack_destroy(tmp);
            return -1;
        }
    }

    while (!stack_is_empty(right)) {
        stack_pop(right, &x);
        if (stack_push(tmp, x) != 0) {
            stack_destroy(left);
            stack_destroy(right);
            stack_destroy(tmp);
            return -1;
        }
    }

    while (!stack_is_empty(tmp)) {
        stack_pop(tmp, &x);
        if (stack_push(s, x) != 0) {
            stack_destroy(left);
            stack_destroy(right);
            stack_destroy(tmp);
            return -1;
        }
    }

    stack_destroy(left);
    stack_destroy(right);
    stack_destroy(tmp);
    return 0;
}
