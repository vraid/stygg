CC = gcc
CFLAGS = -std=gnu99 -Isrc -g -pedantic -Wall -Wextra -Werror

SOURCES = $(wildcard src/*/*.c)
OBJECTS = $(SOURCES:.c=.o)
$(info "sources: ${SOURCES}")
$(info "objects: ${OBJECTS}")

repl: $(OBJECTS) repl-main.c
	$(CC) $(CFLAGS) -o repl $(OBJECTS) ./repl-main.c

test: $(OBJECTS) test-main.c
	$(CC) $(CFLAGS) -o test $(OBJECTS) ./test-main.c

typecheck: $(OBJECTS) typecheck-main.c
	$(CC) $(CFLAGS) -o typecheck-main $(OBJECTS) ./typecheck-main.c

all: repl test typecheck

clean:
	rm -f src/*/*.o repl test typecheck
