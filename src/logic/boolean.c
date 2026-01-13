#include "boolean.h"

#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/objects.h"
#include "../core/types.h"
#include "../data/atomic.h"
#include "../object/alloc.h"
#include "../object/init.h"
#include "../sequence/destructure.h"
#include "../sequence/generic.h"

static object* is_false_proc(proc_input* input) {
    object* a;
    destructure_1(input->args, &a);

    return alloc_continuation_call(input->stack, input->cont, boolean_obj(input->def, is_false(a)));
}

static object* is_true_proc(proc_input* input) {
    object* a;
    destructure_1(input->args, &a);

    return alloc_continuation_call(input->stack, input->cont, boolean_obj(input->def, is_true(a)));
}

static object* and_proc(proc_input* input) {
    object* seq;
    object* env;
    destructure_2(input->args, &seq, &env);

    return alloc_proc_call(input->stack, and_element_obj(input->def), alloc_array_3(input->stack, true_obj(input->def), seq, env), input->cont);
}

static object* and_element_proc(proc_input* input) {
    object* last;
    object* seq;
    object* env;
    destructure_3(input->args, &last, &seq, &env);

    if (is_false(last) || is_sequence_end(seq)) {
        return alloc_continuation_call(input->stack, input->cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(input->stack, input->def, seq);
        object* next_call = alloc_proc_call(input->stack, and_element_obj(input->def), alloc_array_2(input->stack, split.rest, env), input->cont);
        object* next_cont = alloc_continuation(input->stack, next_call);
        return alloc_proc_call(input->stack, eval_obj(input->def), alloc_array_2(input->stack, split.first, env), next_cont);
    }
}

static object* or_proc(proc_input* input) {
    object* seq;
    object* env;
    destructure_2(input->args, &seq, &env);

    return alloc_proc_call(input->stack, or_element_obj(input->def), alloc_array_3(input->stack, false_obj(input->def), seq, env), input->cont);
}

static object* or_element_proc(proc_input* input) {
    object* last;
    object* seq;
    object* env;
    destructure_3(input->args, &last, &seq, &env);

    if (!is_false(last) || is_sequence_end(seq)) {
        return alloc_continuation_call(input->stack, input->cont, last);
    }
    else {
        sequence_split split = alloc_sequence_split(input->stack, input->def, seq);
        object* next_call = alloc_proc_call(input->stack, or_element_obj(input->def), alloc_array_2(input->stack, split.rest, env), input->cont);
        object* next_cont = alloc_continuation(input->stack, next_call);
        return alloc_proc_call(input->stack, eval_obj(input->def), alloc_array_2(input->stack, split.first, env), next_cont);
    }
}

void init_boolean_objects(boolean_objects* result) {
    init_boolean(location_static, 0, &result->false);
    init_boolean(location_static, 1, &result->true);
    init_primitive_function_and_procedure(location_static, is_false_proc, &result->is_false);
    init_primitive_function_and_procedure(location_static, is_true_proc, &result->is_true);
    init_primitive_syntax_and_procedure(location_static, and_proc, &result->and_syntax);
    init_primitive_syntax_and_procedure(location_static, or_proc, &result->or_syntax);
    init_primitive_procedure(location_static, and_element_proc, &result->and_element);
    init_primitive_procedure(location_static, or_element_proc, &result->or_element);
}
