#include "assoc.h"

#include "algorithms/hash-joaat.h"
#include "algorithms/merge-sort.h"
#include "collection/array.h"
#include "collection/assoc.h"
#include "collection/destructure.h"
#include "collection/hash-table.h"
#include "collection/list.h"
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

static object* assoc_get_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, assoc, key, fallback);

    object* result = assoc_get(def, assoc, key, fallback);
    return alloc_cont_call(mem->main, context->cont, result);
}

static object* assoc_make_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, keys, values);

    memory_space* main = mem->main;

    index_t element_count = array_length(keys);
    if (element_count == 0) {
        return alloc_cont_call(main, context->cont, empty_assoc_obj(def));
    }

    memory_size req = hash_table_memory_size(2, element_count);
    if (memory_insufficient(mem, req)) {
        return alloc_memory_request(main, req, context->call);
    }
    object* arrays = alloc_array_2(main, keys, values);
    object* table = hash_table_from_arrays(main, mem->reserve, def, arrays);
    object* assoc = alloc_assoc(main, table);
    return alloc_cont_call(main, context->cont, assoc);
}

static object* assoc_merge_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, arr);

    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;

    index_t length = array_length(arr);
    if (length == 0) {
        return alloc_cont_call(main, context->cont, empty_assoc_obj(def));
    }
    else {
        index_t element_count = 0;
        for (index_t n = 0; n < length; n++) {
            element_count += to_hash_table(to_assoc(array_nth(n, arr))->table)->element_count;
        }
        memory_size hash_req = hash_table_memory_size(2, element_count);
        memory_size req = memory_req_default_stack(mem, 2 * array_size(element_count) + hash_req.main);
        if (memory_insufficient(mem, req)) {
            return alloc_memory_request(main, req, context->call);
        }

        object* stacked_arrays = alloc_array_uninitialised(reserve, length);
        object** stacked_data = array_data(stacked_arrays);
        for (index_t n = 0; n < length; n++) {
            stacked_data[n] = to_hash_table(to_assoc(array_nth(n, arr))->table)->arrays;
        }
        object* transposed = array_transpose(reserve, stacked_arrays);

        object* arrays = alloc_array_uninitialised(reserve, length);
        object** arr_data = array_data(arrays);
        for (index_t n = 0; n < length; n++) {
            object* arr = alloc_array_uninitialised(reserve, element_count);
            object** data = array_data(arr);
            copy_hash_table_data_into_array(data, 0, array_nth(n, transposed));
            arr_data[n] = arr;
        }
        
        object* table = hash_table_from_arrays(main, reserve, def, arrays);
        object* assoc = alloc_assoc(main, table);
        return alloc_cont_call(main, context->cont, assoc);
    }
}

void init_assoc_primitives(assoc_primitive_objects* result) {
    init_procedure(loc_static, "assoc-get", &assoc_get_proc, &result->get);
    init_procedure(loc_static, "assoc-make", &assoc_make_proc, &result->make);
    init_procedure(loc_static, "assoc-merge", &assoc_merge_proc, &result->merge);
}
