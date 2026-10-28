#include "conditional.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "util/ignore.h"

static object* normalise_if_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    if (sequence_length(expression_value(expr)) != 3) {
        return alloc_error(main, context->cont, alloc_string(main, "invalid if syntax"));
    }
    else {
        return alloc_proc_call(main, normalise_uniform_obj(def), context->args, context->cont);
    }
}

static object* eval_if_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* main = mem->main;

    object* eval_call = alloc_cont_proc_call(main, traverse_expression_obj(def), alloc_array_2(main, env, table), context->cont);
    object* return_call = alloc_cont_proc_call(main, if_return_obj(def), alloc_array_3(main, a, b, table), eval_call);
    return alloc_proc_call(main, traverse_expression_obj(def), alloc_array_3(main, cond, env, table), return_call);
}

static object* eval_if_return_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_4(context->args, res, a, b, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, is_false(res) ? b : a);
}

void init_conditional_objects(conditional_objects* result) {
    init_procedure(loc_static, "eval-if-return", &eval_if_return_proc, &result->if_return);
}

void init_conditional_transforms(transform_struct* transforms) {
    init_procedure(loc_static, "normalise-if", &normalise_if_proc, &transforms[phase_normal].syntax[syntax_if]);
    init_procedure(loc_static, "eval-if", &eval_if_proc, &transforms[phase_eval].syntax[syntax_if]);
}
