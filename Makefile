make : main.c
	gcc -Wall -Wextra -pedantic main.c src/math_utils.c -o main -lm