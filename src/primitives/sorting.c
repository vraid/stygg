#include "sorting.h"

#include "algorithms/merge-sort.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "logic/ordering.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/array.h"
#include "collection/list.h"

#include <string.h>

static object* sort_mutate_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, arr);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;

    index_t length = array_length(arr);

    if (length > 1) {
        char* space = reserve->begin;
        char* offsets = space + (length * sizeof(object*));

        merge_sort_input input = {array_data(arr), (object**)space};

        merge_sort(def, length, &input, (index_t*)offsets);
    }

    return alloc_cont_call(main, context->cont, arr);
}

static object* sort_proc(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    
    object* mutate_call = alloc_cont_proc_call(main, sort_mutate_obj(def), empty_list_obj(def), context->cont);
    return alloc_proc_call(main, copy_to_array_obj(def), context->args, mutate_call);
}

void remove_adjacent_duplicates_mutate(defs* def, uint array_count, object** arrays) {
    object* first = arrays[0];
    index_t length = array_length(first);
    object** data = array_data(first);
    if (length > 1) {
        index_t new_length = length;
        index_t prev = 0;
        for (index_t next = prev+1; next < length; next++) {
            if (compare(def, data[prev], data[next])) {
                if (next > prev+1) {
                    for (uint n = 0; n < array_count; n++) {
                        object** d = array_data(arrays[n]);
                        for (index_t k = 0; k < next-prev-1; k++) {
                            d[prev+k+1] = d[next+k];
                        }
                    }
                }
                prev++;
            }
            else {
                new_length--;
            }
        }
        for (uint n = 0; n < array_count; n++) {
            to_array(arrays[n])->length = new_length;
        }
    }
}

static object* remove_adjacent_duplicates_mutate_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, arr);
    remove_adjacent_duplicates_mutate(def, array_length(arr), array_data(arr));
    return alloc_cont_call(mem->main, context->cont, arr);
}

static object* remove_duplicates_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, seq);
    memory_space* main = mem->main;
    
    object* remove_call = alloc_cont_proc_call(main, remove_duplicates_mutate_obj(def), empty_list_obj(def), context->cont);
    object* sort_call = alloc_cont_proc_call(main, sort_mutate_obj(def), empty_list_obj(def), remove_call);
    return alloc_proc_call(main, copy_to_array_obj(def), context->args, sort_call);
}

void init_sorting_primitives(sorting_primitive_objects* result) {
    init_procedure(loc_static, "sort-mutate", &sort_mutate_proc, &result->sort_mutate);
    init_procedure(loc_static, "sort", &sort_proc, &result->sort);
    init_procedure(loc_static, "remove-duplicates-mutate", &remove_adjacent_duplicates_mutate_proc, &result->remove_duplicates_mutate);
    init_procedure(loc_static, "remove-duplicates", &remove_duplicates_proc, &result->remove_duplicates);
}
