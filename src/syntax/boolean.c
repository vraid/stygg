#include "boolean.h"

#include "collection/destructure.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/transforms.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "expressions/normalisation.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"

static object* and_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* seq = expression_value(expr);
    return alloc_proc_call(main, and_element_obj(def), alloc_array_4(main, true_obj(def), seq, env, table), context->cont, context->on_error);
}

static object* and_eval_element_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, last, seq, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (is_false(last) || is_sequence_end(seq)) {
        return alloc_cont_call(main, context->cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* next_call = alloc_cont_proc_call(main, and_element_obj(def), alloc_array_3(main, split.rest, env, table), context->cont, on_error);
        return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, split.first, env, table), next_call, on_error);
    }
}

static object* or_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* seq = expression_value(expr);
    return alloc_proc_call(main, or_element_obj(def), alloc_array_4(main, false_obj(def), seq, env, table), context->cont, context->on_error);
}

static object* or_eval_element_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, last, seq, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (!is_false(last) || is_sequence_end(seq)) {
        return alloc_cont_call(main, context->cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* next_call = alloc_cont_proc_call(main, or_element_obj(def), alloc_array_3(main, split.rest, env, table), context->cont, on_error);
        return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, split.first, env, table), next_call, on_error);
    }
}

void init_boolean_objects(boolean_objects* result) {
    init_procedure(loc_static, "eval-and-element", &and_eval_element_proc, &result->and_element);
    init_procedure(loc_static, "eval-or-element", &or_eval_element_proc, &result->or_element);
}

void init_boolean_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-and", &normalise_uniform_proc, &transforms->normalise.syntax[syntax_and]);
    init_procedure(loc_static, "normalise-or", &normalise_uniform_proc, &transforms->normalise.syntax[syntax_or]);
    init_procedure(loc_static, "eval-and", &and_eval_proc, &transforms->eval.syntax[syntax_and]);
    init_procedure(loc_static, "eval-or", &or_eval_proc, &transforms->eval.syntax[syntax_or]);
}
