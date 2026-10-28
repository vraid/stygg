#include "boolean.h"

#include "collection/destructure.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/transform.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "expressions/normalisation.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "syntax/common.h"

static object* eval_and_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* seq = expression_value(expr);
    return alloc_proc_call(main, and_element_obj(def), alloc_array_4(main, true_obj(def), seq, env, table), context->cont);
}

static object* eval_and_element_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, last, seq, env, table);
    memory_space* main = mem->main;

    if (is_false(last) || is_sequence_end(seq)) {
        return alloc_cont_call(main, context->cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* next_call = alloc_cont_proc_call(main, and_element_obj(def), alloc_array_3(main, split.rest, env, table), context->cont);
        return alloc_proc_call(main, traverse_expression_obj(def), alloc_array_3(main, split.first, env, table), next_call);
    }
}

static object* eval_or_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* seq = expression_value(expr);
    return alloc_proc_call(main, or_element_obj(def), alloc_array_4(main, false_obj(def), seq, env, table), context->cont);
}

static object* eval_or_element_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, last, seq, env, table);
    memory_space* main = mem->main;

    if (!is_false(last) || is_sequence_end(seq)) {
        return alloc_cont_call(main, context->cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* next_call = alloc_cont_proc_call(main, or_element_obj(def), alloc_array_3(main, split.rest, env, table), context->cont);
        return alloc_proc_call(main, traverse_expression_obj(def), alloc_array_3(main, split.first, env, table), next_call);
    }
}

void init_boolean_objects(boolean_objects* result) {
    init_procedure(loc_static, "eval-and-element", &eval_and_element_proc, &result->and_element);
    init_procedure(loc_static, "eval-or-element", &eval_or_element_proc, &result->or_element);
}

void init_boolean_transforms(transform_struct* transforms) {
    init_procedure(loc_static, "normalise-and", &normalise_uniform_proc, &transforms[phase_normal].syntax[syntax_and]);
    init_procedure(loc_static, "normalise-or", &normalise_uniform_proc, &transforms[phase_normal].syntax[syntax_or]);
    init_procedure(loc_static, "eval-and", &eval_and_proc, &transforms[phase_eval].syntax[syntax_and]);
    init_procedure(loc_static, "eval-or", &eval_or_proc, &transforms[phase_eval].syntax[syntax_or]);
}
