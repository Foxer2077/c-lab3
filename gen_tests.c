/*
 * gen_tests.c - создаёт файлы с тестовыми данными разных размеров.
 * Файлы лежат в папке tests/ (test_1000.txt, test_3000.txt, ...).
 * В каждом файле одна строка со случайными числами через пробел.
 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int sizes[] = {1000, 3000, 5000, 10000, 15000, 20000, 30000};
    int count = (int)(sizeof(sizes) / sizeof(sizes[0]));
    char file_name[100];
    FILE *f;
    int i;
    int j;

    srand(12345);   /* одно и то же число - файлы каждый раз одинаковые */

    for (i = 0; i < count; i++) {
        snprintf(file_name, sizeof(file_name), "tests/test_%d.txt", sizes[i]);
        f = fopen(file_name, "w");
        if (f == NULL) {
            printf("Не удалось создать %s (есть ли папка tests?)\n", file_name);
            return 1;
        }
        for (j = 0; j < sizes[i]; j++) {
            if (j > 0) {
                fprintf(f, " ");
            }
            fprintf(f, "%d", rand() % 1000000);
        }
        fprintf(f, "\n");
        fclose(f);
        printf("Создан файл %s\n", file_name);
    }
    return 0;
}
