#include "array.h"

#include "core/definitions.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "expressions/normalisation.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/list.h"

static object* array_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* array_call = alloc_cont_proc_call(main, to_array_obj(def), empty_list_obj(def), context->cont, on_error);
    return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), array_call, on_error);
}

static object* array_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* tag = alloc_type_tag_expr(main, alloc_symbol(main, "array"));
    object* make_cont = alloc_cont_proc_call(main, make_type_constructor_mono_obj(def), alloc_array_1(main, tag), context->cont, on_error);
    return alloc_proc_call(main, typecheck_uniform_obj(def), context->args, make_cont, context->on_error);
}

void init_array_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-array", &normalise_uniform_proc, &transforms->normalise.syntax[syntax_array]);
    init_procedure(loc_static, "eval-array", &array_eval_proc, &transforms->eval.syntax[syntax_array]);
    init_procedure(loc_static, "typecheck-array", &array_typecheck_proc, &transforms->type_infer.syntax[syntax_array]);
}
