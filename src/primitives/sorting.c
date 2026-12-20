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

static object* sort_mutate_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, arr);
    memory_space* main = mem->main;

    array_sort_mutate(mem->reserve, def, arr);

    return alloc_cont_call(main, context->cont, arr);
}

static object* sort_proc(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    
    object* mutate_call = alloc_cont_proc_call(main, sort_mutate_obj(def), empty_list_obj(def), context->cont, on_error);
    return alloc_proc_call(main, copy_to_array_obj(def), context->args, mutate_call, on_error);
}

static object* remove_adjacent_duplicates_mutate_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, arr);
    object* arrs[1] = {arr};
    remove_adjacent_duplicates_mutate(def, 1, arrs);
    return alloc_cont_call(mem->main, context->cont, arr);
}

static object* remove_duplicates_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, seq);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    
    object* remove_call = alloc_cont_proc_call(main, remove_duplicates_mutate_obj(def), empty_list_obj(def), context->cont, on_error);
    object* sort_call = alloc_cont_proc_call(main, sort_mutate_obj(def), empty_list_obj(def), remove_call, on_error);
    return alloc_proc_call(main, copy_to_array_obj(def), context->args, sort_call, on_error);
}

void init_sorting_primitives(sorting_primitive_objects* result) {
    init_procedure(loc_static, "sort-mutate", &sort_mutate_proc, &result->sort_mutate);
    init_procedure(loc_static, "sort", &sort_proc, &result->sort);
    init_procedure(loc_static, "remove-duplicates-mutate", &remove_adjacent_duplicates_mutate_proc, &result->remove_duplicates_mutate);
    init_procedure(loc_static, "remove-duplicates", &remove_duplicates_proc, &result->remove_duplicates);
}
