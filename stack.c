/* stack.c - реализация стека на основе динамического массива */
#include <stdlib.h>
#include "stack.h"

#define START_CAPACITY 16

struct Stack {
    int *data;      /* динамический массив элементов */
    int size;       /* текущее количество элементов */
    int capacity;   /* выделенная ёмкость массива */
};

Stack *stack_create(void)
{
    Stack *s = malloc(sizeof(Stack));
    if (s == NULL) {
        return NULL;
    }

    s->data = malloc(START_CAPACITY * sizeof(int));
    if (s->data == NULL) {
        free(s);
        return NULL;
    }

    s->size = 0;
    s->capacity = START_CAPACITY;
    return s;
}

void stack_destroy(Stack *s)
{
    if (s == NULL) {
        return;
    }
    free(s->data);
    s->data = NULL;
    s->size = 0;
    s->capacity = 0;
    free(s);
}

int stack_push(Stack *s, int value)
{
    int *new_data;
    int new_capacity;

    if (s == NULL) {
        return -1;
    }

    if (s->size == s->capacity) {
        new_capacity = s->capacity * 2;
        new_data = realloc(s->data, (size_t)new_capacity * sizeof(int));
        if (new_data == NULL) {
            return -1;
        }
        s->data = new_data;
        s->capacity = new_capacity;
    }

    s->data[s->size] = value;
    s->size++;
    return 0;
}

int stack_pop(Stack *s, int *value)
{
    if (s == NULL || value == NULL || s->size == 0) {
        return -1;
    }
    s->size--;
    *value = s->data[s->size];
    return 0;
}

int stack_peek(const Stack *s, int *value)
{
    if (s == NULL || value == NULL || s->size == 0) {
        return -1;
    }
    *value = s->data[s->size - 1];
    return 0;
}

int stack_is_empty(const Stack *s)
{
    return (s == NULL || s->size == 0);
}

int stack_size(const Stack *s)
{
    if (s == NULL) {
        return 0;
    }
    return s->size;
}
