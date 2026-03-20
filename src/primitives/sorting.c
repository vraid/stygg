#include "sorting.h"

#include "algorithms/merge-sort.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "object/alloc.h"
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

    object** space = (object**)(reserve->begin);
    index_t* offsets = (index_t*)(reserve->begin + (length * sizeof(object*)));

    merge_sort(def, length, array_link_data(seq), space, offsets);

    return alloc_continuation_call(stack, cont, seq);
}

static object* sort_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, seq);
    memory_space* stack = mem->stack;
    
    object* mutate_call = alloc_proc_call(stack, sort_mutate_obj(def), empty_obj(def), cont);
    object* mutate_cont = alloc_continuation(stack, mutate_call);
    return alloc_proc_call(stack, copy_to_array_obj(def), args, mutate_cont);
}

void init_sorting_primitives(sorting_primitive_objects* result) {
    init_primitive_proc(loc_static, &sort_mutate_proc, &result->sort_mutate);
    init_primitive_proc(loc_static, &sort_proc, &result->sort);
}
