#include "let.h"

#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "data/symbols.h"
#include "main/environments.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "typesystem/util.h"
#include "util/ignore.h"

static object* let_normalise_value_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_5(context->args, last, accum, pairs, env, table);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;

    if (is_sequence_end(pairs)) {
        return alloc_cont_call(main, cont, alloc_list(main, last, accum));
    }

    capture_2(env, bindings, shape);
    capture_2(shape, height, width);
    sequence_split split = alloc_sequence_split(main, def, pairs);
    object* pair = split.first;
    capture_2(pair, name, next);
    hash_table* binding_hash = to_hash_table(to_assoc(bindings)->table);
    index_t hash_elements = binding_hash->element_count;
    object* hash_arrays = alloc_array_uninitialised(main, 2);
    object** hash_data = array_data(hash_arrays);
    object* first[2] = {name, alloc_environment_position(main, index_value(height), index_value(width))};
    for (size_t n = 0; n < 2; n++) {
        hash_data[n] = alloc_array_uninitialised(main, hash_elements+1);
        object** data = array_data(hash_data[n]);
        data[0] = first[n];
        copy_hash_table_data_into_array(data, 1, array_nth(n, binding_hash->arrays));
    }
    object* next_bindings = alloc_assoc(main, hash_table_from_arrays(main, mem->reserve, def, hash_arrays));
    object* next_shape = alloc_array_2(main, height, alloc_index(main, index_value(width) + 1));
    object* next_env = alloc_array_2(main, next_bindings, next_shape);

    object* next_cont = alloc_cont_proc_call(main, let_normalise_value_obj(def), alloc_array_4(main, alloc_list(main, last, accum), split.rest, next_env, table), cont, on_error);
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, next, next_env, table), next_cont, on_error);
}

static object* let_normalise_return_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, seq);
    memory_space* main = mem->main;
    object* arr = sequence_reverse(main, mem->reserve, seq);
    return alloc_cont_call(main, context->cont, alloc_expression(main, syntax_let, arr));
}

static object* let_normalise_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;
    object* on_error = context->on_error;
    object* cont = context->cont;

    object* value = expression_value(expr);
    if (sequence_length(value) != 2) {
        return alloc_cont_call(main, on_error, alloc_string(main, "invalid let syntax"));
    }
    capture_2(value, binding_expr, body);
    object* bindings = expression_value(binding_expr);
    if (!is_sequence(bindings)) {
        return alloc_cont_call(main, on_error, alloc_string(main, "invalid let syntax"));
    }
    if (is_sequence_end(bindings)) {
        return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, body, env, table), context->cont, on_error);
    }

    object* names = empty_list_obj(def);
    object* values = empty_list_obj(def);
    sequence_split split = alloc_sequence_split(reserve, def, bindings);
    while (1) {
        object* pair = expression_value(split.first);
        if (!is_sequence(pair) || sequence_length(pair) != 2) {
            return alloc_cont_call(main, on_error, alloc_error(main, cont, alloc_string(main, "invalid let syntax")));
        }
        capture_2(pair, a, b);
        object* name = expression_value(a);
        if (name->type != type_symbol) {
            return alloc_cont_call(main, on_error, alloc_error(main, cont, alloc_string_2(main, "invalid let binding: ", type_name(name->type))));
        }
        names = alloc_list(reserve, name, names);
        values = alloc_list(reserve, b, values);

        if (is_sequence_end(split.rest)) {
            break;
        }
        split = alloc_sequence_split(reserve, def, split.rest);
    }
    values = alloc_list(main, body, values);
    names = sequence_reverse(reserve, reserve, names);
    values = sequence_reverse(reserve, reserve, values);
    sequence_split value_split = alloc_sequence_split(main, def, values);
    object* pairs = sequence_transpose(main, reserve, def, 2, sequence_length(names), alloc_array_2(reserve, names, value_split.rest));
    capture_2(env, env_bindings, shape);
    capture_2(shape, height, width);
    object* new_env = alloc_array_2(main, env_bindings, alloc_array_2(main, alloc_index(main, index_value(height)+1), alloc_index(main, 0)));

    object* syntax_cont = alloc_cont_proc_call(main, let_normalise_return_obj(def), empty_array_obj(def), cont, on_error);
    object* next_cont = alloc_cont_proc_call(main, let_normalise_value_obj(def), alloc_array_4(main, empty_list_obj(def), pairs, new_env, table), syntax_cont, on_error);
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, value_split.first, env, table), next_cont, on_error);
}

static object* let_typecheck_value_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, last_subs_var, seq, senv);
    capture_3(last_subs_var, last, subs, nextvar);
    capture_2(senv, env, env_subs);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;
    object* cont = context->cont;
    object* on_error = context->on_error;

    sequence_split split = alloc_sequence_split(main, def, seq);
    object* new_env = alloc_array_2(main,
        extend_environment_value(main, env, last),
        merge_substitutions(main, reserve, def, alloc_array_2(reserve, subs, env_subs)));

    if (!is_sequence_end(split.rest)) {
        object* next_cont = alloc_cont_proc_call(main, let_typecheck_value_obj(def), alloc_array_2(main, split.rest, new_env), cont, on_error);
        cont = alloc_cont_proc_call(main, typecheck_close_obj(def), alloc_array_1(main, nextvar), next_cont, on_error);
    }
    return alloc_proc_call(main, typecheck_obj(def), alloc_array_3(main, split.first, nextvar, new_env), cont, on_error);
}

static object* let_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    capture_2(senv, env, env_subs);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* new_env = alloc_array_2(main,
        extend_environment_scope(main, env, empty_array_obj(def)),
        env_subs);
    sequence_split split = alloc_sequence_split(main, def, expression_value(expr));
    object* next_cont = alloc_cont_proc_call(main, let_typecheck_value_obj(def), alloc_array_2(main, split.rest, new_env), context->cont, on_error);
    object* close_cont = alloc_cont_proc_call(main, typecheck_close_obj(def), alloc_array_1(main, nextvar), next_cont, on_error);
    return alloc_proc_call(main, typecheck_obj(def), alloc_array_3(main, split.first, nextvar, new_env), close_cont, on_error);
}

static object* let_eval_value_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, last, seq, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (is_sequence_end(seq)) {
        return alloc_cont_call(main, context->cont, last);
    }

    object* new_env = extend_environment_value(main, env, last);

    sequence_split split = alloc_sequence_split(main, def, seq);
    object* next_cont = alloc_cont_proc_call(main, let_eval_value_obj(def), alloc_array_3(main, split.rest, new_env, table), context->cont, on_error);
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, split.first, new_env, table), next_cont, on_error);
}

static object* let_eval_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* new_env = extend_environment_scope(main, env, empty_array_obj(def));    
    sequence_split split = alloc_sequence_split(main, def, expression_value(expr));
    object* next_cont = alloc_cont_proc_call(main, let_eval_value_obj(def), alloc_array_3(main, split.rest, new_env, table), context->cont, on_error);
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, split.first, new_env, table), next_cont, on_error);
}

void init_let_objects(let_objects* result) {
    init_procedure(loc_static, "normalise-let-return", &let_normalise_return_proc, &result->normalise_return);
    init_procedure(loc_static, "normalise-let-value", &let_normalise_value_proc, &result->normalise_value);
    init_procedure(loc_static, "typecheck-let-value", &let_typecheck_value_proc, &result->typecheck_value);
    init_procedure(loc_static, "eval-let-value", &let_eval_value_proc, &result->eval_value);
}

void init_let_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-let", &let_normalise_proc, &transforms->normalise.syntax[syntax_let]);
    init_procedure(loc_static, "typecheck-let", &let_typecheck_proc, &transforms->type_infer.syntax[syntax_let]);
    init_procedure(loc_static, "eval-let", &let_eval_proc, &transforms->eval.syntax[syntax_let]);
}
