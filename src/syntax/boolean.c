#include "boolean.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "syntax/common.h"

static object* is_false_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, a);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, boolean_obj(def, is_false(a)));
}

static object* is_true_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, a);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, boolean_obj(def, is_true(a)));
}

static object* eval_and_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    object* seq = expression_value(expr);
    return alloc_proc_call(stack, and_element_obj(def), alloc_seq_4(mem->stack, def, true_obj(def), seq, env, table), cont);
}

static object* eval_and_element_proc(memory* mem, def* def, object* args, object* cont) {
    capture_4(args, last, seq, env, table);
    memory_space* stack = mem->stack;

    if (is_false(last) || is_sequence_end(seq)) {
        return alloc_continuation_call(stack, cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(stack, def, seq);
        object* next_call = alloc_proc_call(stack, and_element_obj(def), alloc_seq_3(mem->stack, def, split.rest, env, table), cont);
        object* next_cont = alloc_continuation(stack, next_call);
        return alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_3(mem->stack, def, split.first, env, table), next_cont);
    }
}

static object* eval_or_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    object* seq = expression_value(expr);
    return alloc_proc_call(stack, or_element_obj(def), alloc_seq_4(mem->stack, def, false_obj(def), seq, env, table), cont);
}

static object* eval_or_element_proc(memory* mem, def* def, object* args, object* cont) {
    capture_4(args, last, seq, env, table);
    memory_space* stack = mem->stack;

    if (!is_false(last) || is_sequence_end(seq)) {
        return alloc_continuation_call(stack, cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(stack, def, seq);
        object* next_call = alloc_proc_call(stack, or_element_obj(def), alloc_seq_3(mem->stack, def, split.rest, env, table), cont);
        object* next_cont = alloc_continuation(stack, next_call);
        return alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_3(mem->stack, def, split.first, env, table), next_cont);
    }
}

void init_boolean_objects(boolean_objects* result) {
    init_boolean(loc_static, 0, &result->false);
    init_boolean(loc_static, 1, &result->true);
    init_primitive_proc(loc_static, is_false_proc, &result->is_false);
    init_primitive_proc(loc_static, is_true_proc, &result->is_true);
    init_primitive_proc(loc_static, eval_and_element_proc, &result->and_element);
    init_primitive_proc(loc_static, eval_or_element_proc, &result->or_element);
}

void init_boolean_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, expression_identity_proc, &transforms[phase_validate].syntax[syntax_and]);
    init_primitive_proc(loc_static, expression_identity_proc, &transforms[phase_validate].syntax[syntax_or]);
    init_primitive_proc(loc_static, eval_and_proc, &transforms[phase_eval].syntax[syntax_and]);
    init_primitive_proc(loc_static, eval_or_proc, &transforms[phase_eval].syntax[syntax_or]);
}
