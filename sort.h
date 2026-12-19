/* sort.h - сортировки стека целых чисел по возрастанию (от дна к вершине) */
#ifndef SORT_H
#define SORT_H

#include "stack.h"

/*
 * Все сортировки работают строго через операции стека
 * (stack_push, stack_pop, stack_peek, stack_is_empty, stack_size).
 * Возвращают 0 при успехе или -1 при ошибке выделения памяти.
 */
int insertion_sort(Stack *s);
int merge_sort(Stack *s);

#endif
