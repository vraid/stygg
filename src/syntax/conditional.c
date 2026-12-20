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

static object* if_normalise_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (sequence_length(expression_value(expr)) != 3) {
        return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "invalid if syntax")));
    }
    else {
        return alloc_proc_call(main, normalise_uniform_obj(def), context->args, context->cont, on_error);
    }
}

static object* if_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* main = mem->main;
    object* aux = alloc_expression(main, syntax_aux, alloc_array_2(main, a, b));
    return alloc_proc_call(main, typecheck_uniform_obj(def), alloc_array_3(main, aux, nextvar, senv), context->cont, context->on_error);
}

static object* if_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* eval_call = alloc_cont_proc_call(main, transform_expression_obj(def), alloc_array_2(main, env, table), context->cont, on_error);
    object* return_call = alloc_cont_proc_call(main, if_return_obj(def), alloc_array_3(main, a, b, table), eval_call, on_error);
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, cond, env, table), return_call, on_error);
}

static object* if_eval_return_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_4(context->args, res, a, b, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, is_false(res) ? b : a);
}

void init_conditional_objects(conditional_objects* result) {
    init_procedure(loc_static, "eval-if-return", &if_eval_return_proc, &result->if_return);
}

void init_conditional_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-if", &if_normalise_proc, &transforms->normalise.syntax[syntax_if]);
    init_procedure(loc_static, "typecheck-if", &if_typecheck_proc, &transforms->type_infer.syntax[syntax_if]);
    init_procedure(loc_static, "eval-if", &if_eval_proc, &transforms->eval.syntax[syntax_if]);
}
