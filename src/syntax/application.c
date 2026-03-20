#include "application.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "data/expressions.h"
#include "data/primitives.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/array.h"
#include "sequence/generic.h"
#include "syntax/common.h"

static object* apply_call_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, seq, env, table);
    memory_space* stack = mem->stack;

    sequence_split split = alloc_sequence_split(stack, def, seq);
    object* func = split.first;
    switch (func->type) {
        case type_primitive_function: {
            object* proc = primitive_function_procedure(func);
            return primitive_proc_proc(proc)(mem, def, split.rest, cont);
        }
        default: {
            printf("error: apply not implemented for %s\n", type_name(func->type));
            return terminate_obj(def);
        }
    }
}

static object* apply_eval_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    object* next_call = alloc_proc_call(stack, apply_call_obj(def), alloc_seq_2(mem->stack, def, env, table), cont);
    object* next_cont = alloc_continuation(stack, next_call);
    return alloc_proc_call(stack, traverse_sequence_obj(def), alloc_seq_3(mem->stack, def, expression_value(expr), env, table), next_cont);
}

void init_application_objects(application_objects* result) {
    init_primitive_proc(loc_static, &apply_call_proc, &result->apply_call);
}

void init_application_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, &expression_identity_proc, &transforms[phase_validate].syntax[syntax_apply]);
    init_primitive_proc(loc_static, &apply_eval_proc, &transforms[phase_eval].syntax[syntax_apply]);
}
