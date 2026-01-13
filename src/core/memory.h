#ifndef GUARD_CORE_MEMORY
#define GUARD_CORE_MEMORY

#include "objects.h"

typedef unsigned long long bytecount;

typedef struct memory_space {
    object_location location;
    bytecount used;
    bytecount size;
    char* begin;
} memory_space;

typedef struct memory {
    memory_space* stack;
    memory_space* heap;
    memory_space* reserve;
    char resize_limit_hit;
} memory;

typedef struct memory_size {
    bytecount stack;
    bytecount heap;
} memory_size;

#endif
