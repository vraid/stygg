#include "eval.h"

#include "environments.h"
#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/objects.h"
#include "../data/primitives.h"
#include "../data/read.h"
#include "../data/strings.h"
#include "../data/symbols.h"
#include "../data/syntax.h"
#include "../object/alloc.h"
#include "../object/casting.h"
#include "../object/init.h"
#include "../sequence/destructure.h"
#include "../sequence/generic.h"
#include "../sequence/types.h"
#include "../util/misc.h"

static object* eval_proc(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    object* reject_call = alloc_proc_call(input->stack, reject_syntax_obj(input->def), empty_obj(input->def), input->cont);
    object* reject_cont = alloc_continuation(input->stack, reject_call);
    return alloc_proc_call(input->stack, eval_any_obj(input->def), input->args, reject_cont);
}

static object* eval_any_proc(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    return alloc_proc_call(input->stack, eval_by_type_obj(input->def, a->type), input->args, input->cont);
}

static object* reject_syntax_proc(proc_input* input) {
    object* a;
    destructure_1(input->args, &a);
    if (a->type == type_primitive_syntax) {
        return alloc_error(input->stack, input->cont, alloc_string(input->stack, "syntax in non-initial position"));
    }
    return alloc_continuation_call(input->stack, input->cont, a);
}

static object* eval_identity(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    return alloc_continuation_call(input->stack, input->cont, a);
}

static object* eval_syntax(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);
    object* value = syntax_value(a);
    object* type = syntax_read_type(a);

    object* proc = is_sequence(value) ? read_type_eval(type) : eval_syntax_atom_obj(input->def);
    return alloc_proc_call(input->stack, proc, alloc_array_2(input->stack, value, env), input->cont);
}

static object* eval_syntax_atom(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    return alloc_proc_call(input->stack, eval_syntax_by_type_obj(input->def, a->type), alloc_array_2(input->stack, a, env), input->cont);
}

static object* eval_syntax_identity(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);
    
    return alloc_continuation_call(input->stack, input->cont, a);
}

static object* eval_syntax_symbol(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    object* name = symbol_name(a);
    object* found = find_in_environment(input->def, env, name);
    switch (found->type) {
        case type_none: {
            return alloc_error(input->stack, input->cont, alloc_string_2(input->stack, "not found in environment: ", string_value(name)));
        }
        default: {
            return alloc_continuation_call(input->stack, input->cont, found);
        }
    }
}

static object* eval_syntax_list(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    if (is_sequence_end(a)) {
        return alloc_error(input->stack, input->cont, alloc_string(input->stack, "empty list in syntax"));
    }
    else {
        sequence_split split = alloc_sequence_split(input->stack, input->def, a);
        object* dispatch_call = alloc_proc_call(input->stack, eval_syntax_list_initial_dispatch_obj(input->def), alloc_array_2(input->stack, split.rest, env), input->cont);
        object* dispatch_cont = alloc_continuation(input->stack, dispatch_call);
        return alloc_proc_call(input->stack, eval_any_obj(input->def), alloc_array_2(input->stack, split.first, env), dispatch_cont);
    }
}

static object* eval_syntax_list_initial_dispatch(proc_input* input) {
    object* a;
    object* rest;
    object* env;
    destructure_3(input->args, &a, &rest, &env);

    return alloc_proc_call(input->stack, eval_syntax_list_initial_by_type(input->def, a->type), input->args, input->cont);
}

static object* eval_syntax_list_initial_error(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    return alloc_error(input->stack, input->cont, alloc_string_2(input->stack, "non-allowed list-initial type: ", type_name(a->type)));
}

static object* eval_syntax_list_initial_primitive_function(proc_input* input) {
    object* a;
    object* rest;
    object* env;
    destructure_3(input->args, &a, &rest, &env);

    object* next_call = alloc_proc_call(input->stack, primitive_function_procedure(a), empty_obj(input->def), input->cont);
    object* next_cont = alloc_continuation(input->stack, next_call);
    return alloc_proc_call(input->stack, eval_sequence_obj(input->def), alloc_array_2(input->stack, rest, env), next_cont);
}

static object* eval_syntax_list_initial_primitive_syntax(proc_input* input) {
    object* a;
    object* rest;
    object* env;
    destructure_3(input->args, &a, &rest, &env);

    return alloc_proc_call(input->stack, primitive_syntax_procedure(a), alloc_array_2(input->stack, rest, env), input->cont);
}

static object* eval_sequence(proc_input* input) {
    object* a;
    object* env;
    destructure_2(input->args, &a, &env);

    object* array_call = alloc_proc_call(input->stack, reverse_to_array_obj(input->def), empty_obj(input->def), input->cont);
    object* array_cont = alloc_continuation(input->stack, array_call);
    return alloc_proc_call(input->stack, eval_sequence_element_obj(input->def), alloc_array_3(input->stack, empty_obj(input->def), a, env), array_cont);
}

static object* eval_sequence_element(proc_input* input) {
    object* accum;
    object* source;
    object* env;
    destructure_3(input->args, &accum, &source, &env);


    if (is_sequence_end(source)) {
        return alloc_continuation_call(input->stack, input->cont, accum);
    }
    else {
        sequence_split source_split = alloc_sequence_split(input->stack, input->def, source);
        object* next_call = alloc_proc_call(input->stack, eval_sequence_element_obj(input->def), alloc_array_2(input->stack, source_split.rest, env), input->cont);
        object* next_cont = alloc_continuation(input->stack, next_call);
        object* link_call = alloc_proc_call(input->stack, link_obj(input->def), alloc_array_1(input->stack, accum), next_cont);
        object* link_cont = alloc_continuation(input->stack, link_call);
        return alloc_proc_call(input->stack, eval_obj(input->def), alloc_array_2(input->stack, source_split.first, env), link_cont);
    }
}

static void init_eval_by_type(eval_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_procedure(location_static, eval_identity, &result->by_type[type]);
    }
    init_primitive_procedure(location_static, eval_syntax, &result->by_type[type_syntax]);
}

static void init_eval_syntax_by_type(eval_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_procedure(location_static, eval_syntax_identity, &result->syntax_by_type[type]);
    }
    init_primitive_procedure(location_static, eval_syntax_symbol, &result->syntax_by_type[type_symbol]);
}

static void init_eval_syntax_list_initial_by_type(eval_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_procedure(location_static, eval_syntax_list_initial_error, &result->syntax_list_initial_by_type[type]);
    }
    init_primitive_procedure(location_static, eval_syntax_list_initial_primitive_function, &result->syntax_list_initial_by_type[type_primitive_function]);
    init_primitive_procedure(location_static, eval_syntax_list_initial_primitive_syntax, &result->syntax_list_initial_by_type[type_primitive_syntax]);
}

void init_eval_objects(eval_objects* result) {
    init_primitive_procedure(location_static, eval_proc, &result->eval);
    init_primitive_procedure(location_static, eval_any_proc, &result->eval_any);
    init_primitive_procedure(location_static, reject_syntax_proc, &result->reject_syntax);
    init_primitive_procedure(location_static, eval_syntax_atom, &result->syntax_atom);
    init_primitive_procedure(location_static, eval_syntax_list, &result->syntax_list);
    init_primitive_procedure(location_static, eval_syntax_list_initial_dispatch, &result->syntax_list_initial_dispatch);
    init_primitive_procedure(location_static, eval_sequence, &result->sequence);
    init_primitive_procedure(location_static, eval_sequence_element, &result->sequence_element);
    init_eval_by_type(result);
    init_eval_syntax_by_type(result);
    init_eval_syntax_list_initial_by_type(result);
}
