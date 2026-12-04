CC      = gcc
CFLAGS  = -Wall -Wextra -pedantic -g
LDLIBS  = -lm

SRC = main.c src/math_utils.c src/core.c
OBJ = $(SRC:.c=.o)
HDR = $(wildcard include/*.h)

main: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $@ $(LDLIBS)

%.o: %.c $(HDR)
	$(CC) $(CFLAGS) -c $< -o $@

asan: CFLAGS += -fsanitize=address,undefined
asan: clean main

debug: main
	gdb ./main

valgrind: main
	valgrind --leak-check=full ./main

clean:
	rm -f $(OBJ) main

.PHONY: asan debug valgrind clean