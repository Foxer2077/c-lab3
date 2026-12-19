/*
 * main.c - лабораторная работа №3, вариант 2
 * Стек + сортировка прямым включением.
 *
 * Здесь только ввод/вывод. Вся логика (стек, сортировки, чтение
 * и запись рядов) лежит в других файлах (stack.c, sort.c, io_utils.c).
 *
 * Запуск:
 *   ./lab3                  - ввод чисел с клавиатуры (с повтором работы)
 *   ./lab3 --file имя_файла - показать ряды, сохранённые в файле
 */
#include <stdio.h>
#include <string.h>
#include "stack.h"
#include "sort.h"
#include "io_utils.h"

/* Режим --file: показываем из файла исходный и отсортированный ряды */
static int show_file(const char *file_name)
{
    Stack original;     /* 1-я строка файла: исходный ряд */
    Stack sorted;       /* 2-я строка файла: отсортированный ряд */
    FILE *f;
    int code1;
    int code2;
    int result = 0;

    f = fopen(file_name, "r");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл \"%s\".\n", file_name);
        return 1;
    }

    if (stack_init(&original) != 0) {
        printf("Ошибка: не хватило памяти.\n");
        fclose(f);
        return 1;
    }
    if (stack_init(&sorted) != 0) {
        printf("Ошибка: не хватило памяти.\n");
        stack_free(&original);
        fclose(f);
        return 1;
    }

    code1 = read_series(f, &original);
    code2 = read_series(f, &sorted);
    fclose(f);

    if (code1 != READ_OK || code2 != READ_OK) {
        printf("Ошибка: в файле должны быть только целые числа.\n");
        result = 1;
    } else if (stack_is_empty(&original)) {
        printf("В файле нет рядов. Сначала запустите программу без аргументов.\n");
        result = 1;
    } else {
        printf("Предыдущий введённый ряд: ");
        print_series(stdout, &original);
        printf("Отсортированный ряд:      ");
        print_series(stdout, &sorted);
    }

    stack_free(&original);
    stack_free(&sorted);
    return result;
}

/* Основная работа: запись в файл, сортировка, запись результата */
static void work_with_stack(Stack *st)
{
    printf("Исходный ряд:        ");
    print_series(stdout, st);

    /* Записываем исходный ряд в файл ("w" - файл создаётся заново) */
    if (write_series(DEFAULT_FILE, st, "w") != 0) {
        printf("Ошибка: не удалось записать файл %s.\n", DEFAULT_FILE);
        return;
    }

    /* Сортируем числа стека прямым включением */
    insertion_sort(st->data, st->size);
    printf("Отсортированный ряд: ");
    print_series(stdout, st);

    /* Дописываем отсортированный ряд в конец того же файла ("a") */
    if (write_series(DEFAULT_FILE, st, "a") != 0) {
        printf("Ошибка: не удалось дописать файл %s.\n", DEFAULT_FILE);
        return;
    }
    printf("Оба ряда записаны в файл %s.\n", DEFAULT_FILE);
}

/* Один проход программы: ввод ряда, создание стека, работа с ним */
static void run_once(void)
{
    Stack st;
    int code;

    if (stack_init(&st) != 0) {
        printf("Ошибка: не хватило памяти.\n");
        return;
    }

    printf("Введите целые числа через пробел и нажмите Enter:\n");
    code = read_series(stdin, &st);

    if (code == READ_BAD_NUMBER) {
        printf("Ошибка: нужно вводить только целые числа "
               "(от -2147483648 до 2147483647).\n");
    } else if (code == READ_NO_MEMORY) {
        printf("Ошибка: не хватило памяти.\n");
    } else if (stack_is_empty(&st)) {
        printf("Вы не ввели ни одного числа.\n");
    } else {
        work_with_stack(&st);
    }

    stack_free(&st);
}

/* Спрашиваем, повторить ли работу. Возвращает 1 (повторить) или 0 (выйти) */
static int ask_repeat(void)
{
    int answer;

    while (1) {
        printf("\nПовторить работу? (y - да, n - нет): ");
        fflush(stdout);     /* чтобы вопрос сразу появился на экране */
        answer = read_answer();

        if (answer == 'y' || answer == 'Y') {
            return 1;
        }
        /* EOF - ввод закончился, выходим, чтобы программа не зависла */
        if (answer == 'n' || answer == 'N' || answer == EOF) {
            return 0;
        }
        printf("Нужно ввести y или n.\n");
    }
}

int main(int argc, char *argv[])
{
    int again = 1;

    /* Запуск без аргументов: обычная работа с повтором */
    if (argc == 1) {
        while (again) {
            run_once();
            again = ask_repeat();
        }
        return 0;
    }

    /* Запуск с --file имя_файла: повтор не предлагаем */
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return show_file(argv[2]);
    }

    printf("Использование:\n");
    printf("  %s                   - ввод чисел с клавиатуры\n", argv[0]);
    printf("  %s --file имя_файла  - показать ряды из файла\n", argv[0]);
    return 1;
}
