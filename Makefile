make : main.c
	gcc -Wall -Wextra -fsanitize=address,undefined -g -pedantic main.c src/math_utils.c src/core.c -o main -lm

debug : main.c
	gdb ./main

valgrind: main.c	
	valgrind --leak-check=full ./main