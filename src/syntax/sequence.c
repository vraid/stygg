#include "sequence.h"

#include "core/definitions.h"
#include "data/expressions.h"
#include "expressions/normalisation.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "util/ignore.h"

static object* eval_array_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* main = mem->main;

    object* array_call = alloc_cont_proc_call(main, to_array_obj(def), empty_list_obj(def), context->cont);
    return alloc_proc_call(main, traverse_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), array_call);
}

static object* eval_list_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* main = mem->main;

    return alloc_proc_call(main, traverse_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), context->cont);
}

void init_sequence_transforms(transform_struct* transforms) {
    init_procedure(loc_static, "normalise-array", &normalise_uniform_proc, &transforms[phase_normal].syntax[syntax_array]);
    init_procedure(loc_static, "eval-array", &eval_array_proc, &transforms[phase_eval].syntax[syntax_array]);

    init_procedure(loc_static, "normalise-list", &normalise_uniform_proc, &transforms[phase_normal].syntax[syntax_list]);
    init_procedure(loc_static, "eval-list", &eval_list_proc, &transforms[phase_eval].syntax[syntax_list]);
}
