#include "util.h"

#include "core/typedef.h"
#include "util/ignore.h"

bytecount bytecount_min(bytecount a, bytecount b) {
    return (a < b) ? a : b;
}

bytecount bytecount_max(bytecount a, bytecount b) {
    return (a < b) ? b : a;
}

bytecount remaining_memory(memory_space* space) {
    return space->size - space->used - space->buffer;
}

char memory_insufficient(procmem* mem, memory_size req) {
    return
        remaining_memory(mem->main) < req.main ||
        remaining_memory(mem->reserve) < req.reserve;
}

memory_size memory_req(procmem* mem, bytecount req) {
    ignore_1(mem);
    memory_size result = {req, 0};
    return result;
}

memory_size memory_req_default_stack(procmem* mem, bytecount req) {
    return memory_req(mem, req + mem->default_proc_req);
}
