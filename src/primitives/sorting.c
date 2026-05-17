#include "sorting.h"

#include "algorithms/merge-sort.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "logic/ordering.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/array.h"
#include "sequence/generic.h"

static object* sort_mutate_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, seq);
    memory_space* stack = mem->stack;
    memory_space* reserve = mem->reserve;

    index_t length = sequence_length(seq);

    if (length > 0) {
        object** space = (object**)(reserve->begin);
        index_t* offsets = (index_t*)(reserve->begin + (length * sizeof(object*)));

        merge_sort_input input = {array_link_data(seq), space};

        merge_sort(def, length, &input, offsets);
    }

    return alloc_continuation_call(stack, cont, seq);
}

static object* sort_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, seq);
    memory_space* stack = mem->stack;
    
    object* mutate_call = alloc_proc_call(stack, sort_mutate_obj(def), empty_list_obj(def), cont);
    object* mutate_cont = alloc_continuation(stack, mutate_call);
    return alloc_proc_call(stack, copy_to_array_obj(def), args, mutate_cont);
}

static object* remove_adjacent_duplicates_mutate_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, seq);
    
    index_t length = sequence_length(seq);
    if (length > 1) {
        object* internal = array_link_internal(seq);
        object** data = array_internal_data(internal);
        index_t prev = 0;
        for (index_t next = prev+1; next < length; next++) {
            if (compare(def, data[prev], data[next])) {
                if (next > prev+1) {
                    data[prev+1] = data[next];
                }
                prev++;
            }
        }
        index_t new_length = prev+1;
        to_array_internal(internal)->length = new_length;
        to_array_link(seq)->length = new_length;
    }
    return alloc_continuation_call(mem->stack, cont, seq);
}

static object* remove_duplicates_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, seq);
    memory_space* stack = mem->stack;
    
    object* remove_call = alloc_proc_call(stack, remove_duplicates_mutate_obj(def), empty_list_obj(def), cont);
    object* remove_cont = alloc_continuation(stack, remove_call);
    object* sort_call = alloc_proc_call(stack, sort_mutate_obj(def), empty_list_obj(def), remove_cont);
    object* sort_cont = alloc_continuation(stack, sort_call);
    return alloc_proc_call(stack, copy_to_array_obj(def), args, sort_cont);
}

void init_sorting_primitives(sorting_primitive_objects* result) {
    init_primitive_proc(loc_static, &sort_mutate_proc, &result->sort_mutate);
    init_primitive_proc(loc_static, &sort_proc, &result->sort);
    init_primitive_proc(loc_static, &remove_adjacent_duplicates_mutate_proc, &result->remove_duplicates_mutate);
    init_primitive_proc(loc_static, &remove_duplicates_proc, &result->remove_duplicates);
}
