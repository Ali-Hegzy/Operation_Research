CC      = gcc
CFLAGS  = -Wall -Wextra -pedantic -g
LDLIBS  = -lm

LIB_SRC = src/math_utils.c src/core.c
LIB_OBJ = $(LIB_SRC:.c=.o)
HDR     = $(wildcard include/*.h)

main: main.o $(LIB_OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

test_lp: tests/test_lp.o $(LIB_OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

test: test_lp
	./test_lp

%.o: %.c $(HDR)
	$(CC) $(CFLAGS) -c $< -o $@

asan: CFLAGS += -fsanitize=address,undefined
asan: clean main

debug: main
	gdb ./main

valgrind: main
	valgrind --leak-check=full ./main

clean:
	rm -f main.o tests/*.o $(LIB_OBJ) main test_lp

.PHONY: test asan debug valgrind clean