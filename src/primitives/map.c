#include "map.h"

#include "core/definitions.h"
#include "core/structs.h"
#include "core/types.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"

static object* map_sequence_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, seq, proc, args);
    memory_space* main = mem->main;

    return alloc_proc_call(main, map_element_obj(def), alloc_array_4(main, empty_list_obj(def), seq, proc, args), context->cont, context->on_error);
}

static object* map_element_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, accum, source, proc, args);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;

    if (is_sequence_end(source)) {
        return alloc_proc_call(main, reverse_to_array_obj(def), alloc_array_1(main, accum), cont, on_error);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, source);
        object* next_call = alloc_cont_proc_call(main, map_element_obj(def), alloc_array_3(main, split.rest, proc, args), cont, on_error);
        object* link_call = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, accum), next_call, on_error);
        return alloc_proc_call(main, proc, alloc_list(main, split.first, args), link_call, on_error);
    }
}

void init_map_primitives(map_primitive_objects* result) {
    init_procedure(loc_static, "map-sequence", &map_sequence_proc, &result->sequence);
    init_procedure(loc_static, "map-element", &map_element_proc, &result->element);
}
