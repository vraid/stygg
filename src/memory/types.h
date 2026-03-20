#ifndef GUARD_MEMORY
#define GUARD_MEMORY

#include "core/objects.h"
#include "core/typedef.h"

struct memory_space;

typedef void (memory_traverse)(struct memory_space*, object*, object_loc);

typedef struct memory_space {
    object_loc loc;
    bytecount used;
    bytecount size;
    char* begin;
} memory_space;

typedef struct memory {
    memory_traverse** traverse_table;
    memory_space* stack;
    memory_space* heap;
    memory_space* reserve;
    object* heap_mutations;
    char resize_limit_hit;
} memory;

typedef struct memory_size {
    bytecount stack;
    bytecount heap;
    bytecount reserve;
} memory_size;

#endif
