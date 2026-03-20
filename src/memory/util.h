#ifndef GUARD_MEMORY_UTIL
#define GUARD_MEMORY_UTIL

#include "core/typedef.h"
#include "memory/types.h"

bytecount bytecount_min(bytecount a, bytecount b);
bytecount bytecount_max(bytecount a, bytecount b);
char is_heap_alloc(memory_size* mem);

#endif
