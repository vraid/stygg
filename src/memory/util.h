#ifndef GUARD_MEMORY_UTIL
#define GUARD_MEMORY_UTIL

#include "core/typedef.h"
#include "memory/types.h"

bytecount bytecount_min(bytecount a, bytecount b);
bytecount bytecount_max(bytecount a, bytecount b);
bytecount remaining_memory(memory_space* space);
char memory_insufficient(procmem* mem, memory_size req);

memory_size memory_req(procmem* mem, bytecount req);
memory_size memory_req_default_stack(procmem* mem, bytecount req);

#endif
