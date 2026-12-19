/* stack.h - стек целых чисел (на основе динамического массива) */
#ifndef STACK_H
#define STACK_H

/*
 * Стек хранит числа в массиве data.
 * Дно стека - это data[0], вершина стека - это data[size - 1].
 * Когда место в массиве заканчивается, массив увеличивается в 2 раза.
 */
typedef struct {
    int *data;      /* массив с числами */
    int size;       /* сколько чисел лежит в стеке сейчас */
    int capacity;   /* сколько чисел помещается в массив */
} Stack;

/* Функции, которые могут не получиться, возвращают 0 (успех) или -1 (ошибка) */
int stack_init(Stack *s);               /* создать пустой стек */
void stack_free(Stack *s);              /* освободить память */
int stack_push(Stack *s, int value);    /* положить число на вершину */
int stack_pop(Stack *s, int *value);    /* снять число с вершины */
int stack_is_empty(const Stack *s);     /* 1 - стек пустой, 0 - нет */

#endif
