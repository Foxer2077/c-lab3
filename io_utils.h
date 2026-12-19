/* io_utils.h - функции ввода/вывода рядов чисел через API стека */
#ifndef IO_UTILS_H
#define IO_UTILS_H

#include <stdio.h>
#include "stack.h"

/* Имя файла, в который программа сохраняет ряды */
#define DEFAULT_FILE "result.txt"

/* Коды результата функции read_series */
#define READ_OK         0
#define READ_BAD_NUMBER 1   /* встретили не целое число */
#define READ_NO_MEMORY  2   /* не хватило памяти */

/*
 * Читает одну строку чисел (через пробел) из файла f
 * и кладёт числа в стек s. Для консоли f = stdin.
 */
int read_series(FILE *f, Stack *s);

/*
 * Печатает числа стека (от дна к вершине) в одну строку в файл out,
 * используя только операции стека. Возвращает 0 (успех) или -1 (ошибка памяти).
 */
int print_series(FILE *out, Stack *s);

/*
 * Записывает числа стека одной строкой в файл с именем file_name.
 * mode: "w" - создать файл заново, "a" - дописать в конец.
 * Возвращает 0 (успех) или -1 (ошибка).
 */
int write_series(const char *file_name, Stack *s, const char *mode);

/*
 * Копирует содержимое стека src в стек dst в том же порядке
 * строго через операции стека. Возвращает 0 (успех) или -1 (ошибка памяти).
 */
int stack_copy(Stack *dst, Stack *src);

/* Читает ответ пользователя: возвращает первый символ строки (или EOF) */
int read_answer(void);

#endif
