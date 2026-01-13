#include "misc.h"

#include "../core/memory.h"

void suppress_warning(void* unused) {
    unused = unused;
}

bytecount bytecount_min(bytecount a, bytecount b) {
    return (a < b) ? a : b;
}

bytecount bytecount_max(bytecount a, bytecount b) {
    return (a < b) ? b : a;
}
