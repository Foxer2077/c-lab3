all: lab3 benchmark gen_tests

lab3: main.o stack.o sort.o io_utils.o
	gcc -Wall -Wextra -std=c99 -o lab3 main.o stack.o sort.o io_utils.o

benchmark: benchmark.o stack.o sort.o io_utils.o
	gcc -Wall -Wextra -std=c99 -o benchmark benchmark.o stack.o sort.o io_utils.o

gen_tests: gen_tests.o
	gcc -Wall -Wextra -std=c99 -o gen_tests gen_tests.o

%.o: %.c
	gcc -Wall -Wextra -std=c99 -c $< -o $@

tests: gen_tests
	mkdir -p tests
	./gen_tests

bench: benchmark
	./benchmark
	python3 plot.py

clean:
	rm -f *.o lab3 benchmark gen_tests result.txt
