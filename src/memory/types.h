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
    bytecount buffer;
    char* begin;
} memory_space;

typedef struct memory_resize {
    char limit_hit;
    bytecount last_used;
} memory_resize;

typedef struct memory {
    memory_traverse** transform_table;
    memory_space* stack;
    memory_space* heap;
    memory_space* reserve;
    bytecount default_proc_req;
    memory_resize resize;
} memory;

typedef struct procmem {
    memory_space* main;
    memory_space* reserve;
    bytecount default_proc_req;
} procmem;

#endif
