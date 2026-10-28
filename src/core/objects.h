#ifndef GUARD_CORE_OBJECTS
#define GUARD_CORE_OBJECTS

#include "core/typedef.h"
#include "core/types.h"

typedef struct object {
    object_type type;
    object_loc loc;
    struct object* forward_reference;
} object;

typedef struct memory_size {
    bytecount main;
    bytecount reserve;
} memory_size;

#endif
