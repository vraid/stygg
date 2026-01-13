CC = gcc
FLAGS = -std=gnu99 -Iinclude
CFLAGS = -g -pedantic -Wall -Wextra -Werror

SOURCES = $(wildcard src/*/*.c)
OBJECTS = $(SOURCES:.c=.o)
$(info "sources: ${SOURCES}")
$(info "objects: ${OBJECTS}")

repl: $(OBJECTS) repl-main.c
	$(CC) $(CFLAGS) -o repl $(OBJECTS) ./repl-main.c

test: $(OBJECTS) test-main.c
	$(CC) $(CFLAGS) -o test $(OBJECTS) ./test-main.c

all: repl test

clean:
	rm -f src/*/*.o repl test
