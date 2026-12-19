# Makefile для лабораторной работы №3 (вариант 2)
#   make        - собрать программы lab3, benchmark и gen_tests
#   make tests  - создать файлы с тестовыми данными (папка tests/)
#   make bench  - замерить скорость сортировок и построить график
#   make clean  - удалить собранные файлы

CC = gcc
CFLAGS = -Wall -Wextra -std=c99

all: lab3 benchmark gen_tests

# основная программа (несколько единиц трансляции)
lab3: main.o stack.o sort.o io_utils.o
	$(CC) $(CFLAGS) -o lab3 main.o stack.o sort.o io_utils.o

# программа для сравнения скорости
benchmark: benchmark.o stack.o sort.o io_utils.o
	$(CC) $(CFLAGS) -o benchmark benchmark.o stack.o sort.o io_utils.o

# генератор тестовых файлов
gen_tests: gen_tests.o
	$(CC) $(CFLAGS) -o gen_tests gen_tests.o

# общее правило: любой .o получается из .c с таким же именем
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# от каких файлов зависит каждый .o (если .h изменился - пересобираем)
main.o: main.c stack.h sort.h io_utils.h
stack.o: stack.c stack.h
sort.o: sort.c sort.h
io_utils.o: io_utils.c io_utils.h stack.h
benchmark.o: benchmark.c stack.h sort.h io_utils.h
gen_tests.o: gen_tests.c

tests: gen_tests
	mkdir -p tests
	./gen_tests

bench: benchmark
	./benchmark
	python3 plot.py

clean:
	rm -f *.o lab3 benchmark gen_tests result.txt

.PHONY: all tests bench clean
