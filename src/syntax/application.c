#include "application.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/expressions.h"
#include "data/primitives.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/array.h"
#include "collection/list.h"
#include "syntax/common.h"

static object* apply_call_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, seq, env, table);
    memory_space* main = mem->main;

    sequence_split split = alloc_sequence_split(main, def, seq);
    object* func = split.first;
    if (func->type != type_primitive_function) {
        printf("expected %s, got %s in apply\n", type_name(type_primitive_function), type_name(func->type));
    }
    return alloc_proc_call(main, primitive_function_procedure(func), split.rest, context->cont);
}

static object* apply_normalise_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    if (sequence_length(expression_value(expr)) < 1) {
        return alloc_error(main, context->cont, alloc_string(main, "invalid apply syntax"));
    }
    else {
        return alloc_proc_call(main, normalise_uniform_obj(def), context->args, context->cont);
    }
}

static object* apply_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* next_call = alloc_cont_proc_call(main, apply_call_obj(def), alloc_array_2(main, env, table), context->cont);
    return alloc_proc_call(main, traverse_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), next_call);
}

void init_application_objects(application_objects* result) {
    init_procedure(loc_static, "eval-apply-call", &apply_call_proc, &result->apply_call);
}

void init_application_transforms(transform_struct* transforms) {
    init_procedure(loc_static, "normalise-apply", &apply_normalise_proc, &transforms[phase_normal].syntax[syntax_apply]);
    init_procedure(loc_static, "eval-apply", &apply_eval_proc, &transforms[phase_eval].syntax[syntax_apply]);
}
