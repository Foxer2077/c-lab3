/* io_utils.c - ввод и вывод рядов чисел строго через операции стека */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include "io_utils.h"

#define MAX_WORD_LEN 32     /* максимальная длина одного числа в символах */

/* Превращает слово в число и кладёт его в стек */
static int add_word(Stack *s, const char *word)
{
    char *end;
    long value;

    errno = 0;
    value = strtol(word, &end, 10);

    if (end == word || *end != '\0' || errno != 0 || value > INT_MAX || value < INT_MIN) {
        return READ_BAD_NUMBER;
    }
    if (stack_push(s, (int)value) != 0) {
        return READ_NO_MEMORY;
    }
    return READ_OK;
}

int read_series(FILE *f, Stack *s)
{
    char word[MAX_WORD_LEN];
    int len = 0;
    int result = READ_OK;
    int code;
    int c;

    while (1) {
        c = fgetc(f);

        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == EOF) {
            if (len > 0) {
                word[len] = '\0';
                code = add_word(s, word);
                if (code != READ_OK && result == READ_OK) {
                    result = code;
                }
                len = 0;
            }
            if (c == '\n' || c == EOF) {
                break;
            }
        } else {
            if (len < MAX_WORD_LEN - 1) {
                word[len] = (char)c;
                len++;
            } else {
                result = READ_BAD_NUMBER;
            }
        }
    }
    return result;
}

int print_series(FILE *out, Stack *s)
{
    Stack *tmp;
    int x;
    int first = 1;

    tmp = stack_create();
    if (tmp == NULL) {
        return -1;
    }

    /* Перекладываем в tmp: на вершине tmp окажется дно s */
    while (!stack_is_empty(s)) {
        stack_pop(s, &x);
        if (stack_push(tmp, x) != 0) {
            stack_destroy(tmp);
            return -1;
        }
    }

    /* Печатаем элементы в исходном порядке и возвращаем их обратно в s */
    while (!stack_is_empty(tmp)) {
        stack_pop(tmp, &x);
        if (!first) {
            fprintf(out, " ");
        }
        fprintf(out, "%d", x);
        first = 0;
        if (stack_push(s, x) != 0) {
            stack_destroy(tmp);
            return -1;
        }
    }
    fprintf(out, "\n");

    stack_destroy(tmp);
    return 0;
}

int write_series(const char *file_name, Stack *s, const char *mode)
{
    FILE *f;
    int status;

    f = fopen(file_name, mode);
    if (f == NULL) {
        return -1;
    }
    status = print_series(f, s);
    if (fclose(f) != 0 || status != 0) {
        return -1;
    }
    return 0;
}

int stack_copy(Stack *dst, Stack *src)
{
    Stack *tmp;
    int x;

    tmp = stack_create();
    if (tmp == NULL) {
        return -1;
    }

    while (!stack_is_empty(src)) {
        stack_pop(src, &x);
        if (stack_push(tmp, x) != 0) {
            stack_destroy(tmp);
            return -1;
        }
    }

    while (!stack_is_empty(tmp)) {
        stack_pop(tmp, &x);
        if (stack_push(src, x) != 0 || stack_push(dst, x) != 0) {
            stack_destroy(tmp);
            return -1;
        }
    }

    stack_destroy(tmp);
    return 0;
}

int read_answer(void)
{
    int first = EOF;
    int c;

    while ((c = fgetc(stdin)) != EOF) {
        if (c == '\n') {
            break;
        }
        if (first == EOF && c != ' ' && c != '\t' && c != '\r') {
            first = c;
        }
    }
    return first;
}
