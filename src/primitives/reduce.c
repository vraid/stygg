#include "reduce.h"

#include "core/definitions.h"
#include "core/structs.h"
#include "core/types.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"

static object* reduce_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, accum, seq, proc, args);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;

    if (is_sequence_end(seq)) {
        return alloc_cont_call(main, cont, accum);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* next_call = alloc_cont_proc_call(main, reduce_obj(def), alloc_array_3(main, split.rest, proc, args), cont, on_error);
        return alloc_proc_call(main, proc, alloc_array_3(main, accum, split.first, args), next_call, on_error);
    }
}

void init_reduce_primitives(reduce_primitive_objects* result) {
    init_procedure(loc_static, "reduce", &reduce_proc, &result->reduce);
}
