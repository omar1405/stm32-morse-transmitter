# Host build of the Morse encoder unit tests (no STM32 toolchain needed).
CC     ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -pedantic -O2
SRC    := ../Core/Src/morse.c test_morse.c

test_morse: $(SRC) ../Core/Inc/morse.h
	$(CC) $(CFLAGS) -I../Core/Inc $(SRC) -o $@

.PHONY: test clean
test: test_morse
	./test_morse

clean:
	rm -f test_morse test_morse.exe
