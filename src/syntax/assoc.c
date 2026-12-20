#include "assoc.h"

#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/init.h"
#include "object/size.h"
#include "typesystem/util.h"
#include "util/ignore.h"

static object* assoc_pair_normalise_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;

    object* pair = expression_value(expr);
    if (!is_sequence(pair) || sequence_length(pair) != 2) {
        return alloc_cont_call(main, on_error, alloc_error(main, cont, alloc_string(main, "invalid assoc syntax")));
    }
    return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, pair, env, table), cont, on_error);
}

static object* assoc_normalise_to_arrays_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, pairs, env, table);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;
    object* cont = context->cont;

    index_t length = sequence_length(pairs);
    memory_size req = memory_req_default_stack(mem, 2 * array_size(length));
    if (memory_insufficient(mem, req)) {
        return alloc_memory_request(main, req, context->call);
    }
    object* keys = alloc_array_uninitialised(main, length);
    object* values = alloc_array_uninitialised(main, length);
    object** key_data = array_data(keys);
    object** value_data = array_data(values);
    for (index_t n = 0; n < length; n++) {
        sequence_split split = alloc_sequence_split(reserve, def, pairs);
        destructure_2(split.first, key_data+n, value_data+n);
        pairs = split.rest;
    }
    object* key_expr = alloc_expression(main, syntax_aux, keys);
    object* value_expr = alloc_expression(main, syntax_aux, values);
    return alloc_cont_call(main, cont, alloc_expression(main, syntax_assoc, alloc_array_2(main, key_expr, value_expr)));
}

static object* assoc_normalise_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* pairs = expression_value(expr);
    if (!is_sequence(pairs)) {
        return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "invalid assoc syntax")));
    }
    object* array_cont = alloc_cont_proc_call(main, assoc_normalise_to_arrays_obj(def), alloc_array_2(main, env, table), context->cont, on_error);
    return alloc_proc_call(main, map_sequence_obj(def), alloc_array_3(main, pairs, assoc_normalise_pair_obj(def), alloc_array_2(main, env, table)), array_cont, on_error);
}

static object* assoc_typecheck_make_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, type_subs_var, key_type);
    capture_3(type_subs_var, value_type, subs, nextvar);
    memory_space* main = mem->main;
    object* tag = alloc_type_tag_expr(main, alloc_symbol(main, "assoc"));
    return alloc_proc_call(main, make_type_constructor_poly_obj(def), alloc_array_2(main, alloc_array_3(main, alloc_array_2(main, key_type, value_type), subs, nextvar), tag), context->cont, context->on_error);
}

static object* assoc_typecheck_values_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, type_subs_var, expr, senv);
    capture_3(type_subs_var, key_type, subs, nextvar);
    capture_2(senv, env, env_subs);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;
    object* on_error = context->on_error;

    object* new_env = alloc_array_2(main,
        env,
        merge_substitutions(main, reserve, def, alloc_array_2(reserve, subs, env_subs)));

    object* make_cont = alloc_cont_proc_call(main, assoc_typecheck_make_obj(def), alloc_array_1(main, key_type), context->cont, on_error);
    return alloc_proc_call(main, typecheck_uniform_obj(def), alloc_array_3(main, expr, nextvar, new_env), make_cont, on_error);
}

static object* assoc_typecheck_keys_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    memory_space* main = mem->main;
    return alloc_proc_call(main, typecheck_uniform_obj(def), context->args, context->cont, context->on_error);
}

static object* assoc_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    capture_2(expression_value(expr), keys, values);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* value_cont = alloc_cont_proc_call(main, assoc_typecheck_values_obj(def), alloc_array_2(main, values, senv), context->cont, on_error);
    return alloc_proc_call(main, assoc_typecheck_keys_obj(def), alloc_array_3(main, keys, nextvar, senv), value_cont, context->on_error);
}

static object* assoc_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    capture_2(expression_value(expr), key_aux, value_aux);
    object* make_call = alloc_cont_proc_call(main, call_obj(def), alloc_array_1(main, assoc_make_obj(def)), context->cont, on_error);
    object* key_expr = alloc_expression(main, syntax_array, expression_value(key_aux));
    object* value_expr = alloc_expression(main, syntax_array, expression_value(value_aux));
    object* array_expr = alloc_expression(main, syntax_array, alloc_array_2(main, key_expr, value_expr));
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, array_expr, env, table), make_call, on_error);
}

void init_assoc_objects(assoc_objects* result) {
    init_procedure(loc_static, "normalise-assoc-pair", &assoc_pair_normalise_proc, &result->normalise_pair);
    init_procedure(loc_static, "normalise-assoc-to-arrays", &assoc_normalise_to_arrays_proc, &result->normalise_to_arrays);
    init_procedure(loc_static, "typecheck-assoc-keys", &assoc_typecheck_keys_proc, &result->typecheck_keys);
    init_procedure(loc_static, "typecheck-assoc-values", &assoc_typecheck_values_proc, &result->typecheck_values);
    init_procedure(loc_static, "typecheck-assoc-make", &assoc_typecheck_make_proc, &result->typecheck_make);
}

void init_assoc_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-assoc", &assoc_normalise_proc, &transforms->normalise.syntax[syntax_assoc]);
    init_procedure(loc_static, "typecheck-assoc", &assoc_typecheck_proc, &transforms->type_infer.syntax[syntax_assoc]);
    init_procedure(loc_static, "eval-assoc", &assoc_eval_proc, &transforms->eval.syntax[syntax_assoc]);
}
