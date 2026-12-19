/* stack.c - реализация стека */
#include <stdlib.h>
#include "stack.h"

#define START_CAPACITY 16   /* сколько чисел помещается в новый стек */

int stack_init(Stack *s)
{
    s->data = malloc(START_CAPACITY * sizeof(int));
    if (s->data == NULL) {
        s->size = 0;
        s->capacity = 0;
        return -1;      /* память не выделилась */
    }
    s->size = 0;
    s->capacity = START_CAPACITY;
    return 0;
}

void stack_free(Stack *s)
{
    free(s->data);
    s->data = NULL;     /* чтобы случайно не использовать после free */
    s->size = 0;
    s->capacity = 0;
}

int stack_push(Stack *s, int value)
{
    int *new_data;

    /* если место закончилось - увеличиваем массив в 2 раза */
    if (s->size == s->capacity) {
        new_data = realloc(s->data, s->capacity * 2 * sizeof(int));
        if (new_data == NULL) {
            return -1;  /* старый массив при этом остался целым */
        }
        s->data = new_data;
        s->capacity = s->capacity * 2;
    }

    s->data[s->size] = value;   /* кладём число на вершину */
    s->size++;
    return 0;
}

int stack_pop(Stack *s, int *value)
{
    if (s->size == 0) {
        return -1;      /* снимать нечего */
    }
    s->size--;
    *value = s->data[s->size];
    return 0;
}

int stack_is_empty(const Stack *s)
{
    return s->size == 0;
}
