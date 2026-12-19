/* io_utils.c - ввод и вывод рядов чисел */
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

    /* *end != '\0' значит, что в слове есть лишние символы (например "12abc") */
    if (*end != '\0' || errno != 0 || value > INT_MAX || value < INT_MIN) {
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
    int len = 0;            /* сколько символов в текущем слове */
    int result = READ_OK;
    int code;
    int c;

    /* Читаем строку по одному символу. Слова разделены пробелами. */
    while (1) {
        c = fgetc(f);

        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == EOF) {
            /* слово закончилось - превращаем его в число */
            if (len > 0) {
                word[len] = '\0';
                code = add_word(s, word);
                if (code != READ_OK && result == READ_OK) {
                    result = code;
                }
                len = 0;
            }
            /* конец строки или конец файла - заканчиваем чтение */
            if (c == '\n' || c == EOF) {
                break;
            }
        } else {
            if (len < MAX_WORD_LEN - 1) {
                word[len] = (char)c;
                len++;
            } else {
                result = READ_BAD_NUMBER;   /* слово слишком длинное */
            }
        }
    }
    return result;
}

void print_series(FILE *out, const Stack *s)
{
    int i;

    for (i = 0; i < s->size; i++) {
        if (i > 0) {
            fprintf(out, " ");
        }
        fprintf(out, "%d", s->data[i]);
    }
    fprintf(out, "\n");
}

int write_series(const char *file_name, const Stack *s, const char *mode)
{
    FILE *f;

    f = fopen(file_name, mode);
    if (f == NULL) {
        return -1;
    }
    print_series(f, s);
    if (fclose(f) != 0) {
        return -1;
    }
    return 0;
}

int read_answer(void)
{
    int first;
    int c;

    first = fgetc(stdin);
    c = first;
    /* выбрасываем остаток строки, чтобы он не мешал дальше */
    while (c != '\n' && c != EOF) {
        c = fgetc(stdin);
    }
    return first;
}
