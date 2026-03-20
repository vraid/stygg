#include "util.h"

#include "core/typedef.h"

bytecount bytecount_min(bytecount a, bytecount b) {
    return (a < b) ? a : b;
}

bytecount bytecount_max(bytecount a, bytecount b) {
    return (a < b) ? b : a;
}

char is_heap_alloc(memory_size* mem) {
    return mem->heap > 0;
}
