#include "list.h"

#include "core/definitions.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "expressions/normalisation.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "util/ignore.h"

static object* normalise_link_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (sequence_length(expression_value(expr)) != 2) {
        return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "invalid link syntax")));
    }
    else {
        return alloc_proc_call(main, normalise_uniform_obj(def), context->args, context->cont, on_error);
    }
}

static object* eval_link_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* make_call = alloc_cont_proc_call(main, link_make_obj(def), empty_list_obj(def), context->cont, context->on_error);
    return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), make_call, context->on_error);
}

static object* eval_link_make_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, arr);
    capture_2(arr, first, rest);
    memory_space* main = mem->main;
    
    return alloc_cont_call(main, context->cont, alloc_list(main, first, rest));
}

void init_list_objects(list_objects* result) {
    init_procedure(loc_static, "eval-link-make", &eval_link_make_proc, &result->make);
}

void init_list_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-link", &normalise_link_proc, &transforms->normalise.syntax[syntax_link]);
    init_procedure(loc_static, "eval-link", &eval_link_proc, &transforms->eval.syntax[syntax_link]);
}
