/* stack.h - стек целых чисел (непрозрачный тип, работа только через API) */
#ifndef STACK_H
#define STACK_H

/*
 * Структура Stack определена только внутри stack.c.
 * Внешний код не может обращаться к её полям напрямую — только через функции ниже.
 */
typedef struct Stack Stack;

/* Создание и уничтожение стека */
Stack *stack_create(void);
void stack_destroy(Stack *s);

/* Базовые операции стека: возвращают 0 (успех) или -1 (ошибка) */
int stack_push(Stack *s, int value);
int stack_pop(Stack *s, int *value);
int stack_peek(const Stack *s, int *value);

/* Проверка состояния стека */
int stack_is_empty(const Stack *s);
int stack_size(const Stack *s);

#endif
