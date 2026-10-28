#include "sets.h"

#include "algorithms/hash-joaat.h"
#include "algorithms/merge-sort.h"
#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "collection/set.h"
#include "core/definitions.h"
#include "logic/ordering.h"
#include "memory/handling.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "util/ignore.h"

#include <stdint.h>
#include <string.h>

static object* set_contains_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, set, key, fallback);

    char found = in_set(def, set, key);
    return alloc_cont_call(mem->main, context->cont, boolean_obj(def, found));
}

static object* set_make_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, values);
    memory_space* main = mem->main;

    index_t element_count = sequence_length(values);
    if (element_count == 0) {
        return alloc_cont_call(main, context->cont, empty_set_obj(def));
    }

    memory_size req = hash_table_memory_size(1, element_count);
    if (memory_insufficient(mem, req)) {
        return alloc_memory_request(main, req, context->call);
    }
    object* arrays = alloc_array_1(main, values);
    object* table = hash_table_from_arrays(main, mem->reserve, def, arrays);
    object* set = alloc_set(main, table);
    return alloc_cont_call(main, context->cont, set);
}

void init_set_primitives(set_primitive_objects* result) {
    init_procedure(loc_static, "set-make", &set_make_proc, &result->make);
    init_procedure(loc_static, "set-contains?", &set_contains_proc, &result->contains);
}
