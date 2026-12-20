#include "lambda.h"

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
#include "util/ignore.h"

static object* lambda_normalise_return_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, expr, parameters);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, alloc_expression(main, syntax_lambda, alloc_array_2(main, parameters, expr)));
}

static object* lambda_normalise_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;
    object* on_error = context->on_error;
    object* cont = context->cont;

    object* value = expression_value(expr);
    if (sequence_length(value) != 2) {
        return alloc_cont_call(main, on_error, alloc_string(main, "invalid lambda syntax"));
    }
    capture_2(value, parameter_expr, body);
    object* parameters = expression_value(parameter_expr);
    if (!is_sequence(parameters)) {
        return alloc_cont_call(main, on_error, alloc_string(main, "invalid lambda syntax"));
    }

    object* names = empty_list_obj(def);
    index_t param_count = sequence_length(parameters);
    object* new_env = env;
    if (param_count > 0) {
        sequence_split split = alloc_sequence_split(reserve, def, parameters);
        while (1) {
            object* name = expression_value(split.first);
            if (name->type != type_symbol) {
                return alloc_cont_call(main, on_error, alloc_error(main, cont, alloc_string_2(main, "invalid lambda parameter: ", type_name(name->type))));
            }
            names = alloc_list(reserve, name, names);

            if (is_sequence_end(split.rest)) {
                break;
            }
            split = alloc_sequence_split(reserve, def, split.rest);
        }
        names = sequence_reverse(main, reserve, names);
        object* set_hash = hash_table_from_arrays(reserve, reserve, def, alloc_array_1(reserve, names));
        if (to_hash_table(set_hash)->element_count < param_count) {
            return alloc_cont_call(main, on_error, alloc_string(main, "duplicate names in lambda parameters"));
        }

        capture_2(env, bindings, shape);
        capture_2(shape, height, width);

        object* positions = alloc_array_uninitialised(main, param_count);
        object** pos_data = array_data(positions);
        for (index_t n = 0; n < param_count; n++) {
            pos_data[n] = alloc_environment_position(main, index_value(height)+1, n);
        }

        hash_table* binding_hash = to_hash_table(to_assoc(bindings)->table);
        index_t hash_elements = binding_hash->element_count;
        object* hash_arrays = alloc_array_uninitialised(main, 2);
        object** hash_data = array_data(hash_arrays);
        object* param_arrs[2] = {names, positions};
        for (size_t n = 0; n < 2; n++) {
            hash_data[n] = alloc_array_uninitialised(main, param_count + hash_elements);
            object** data = array_data(hash_data[n]);
            copy_into(data, 0, param_arrs[n]);
            copy_hash_table_data_into_array(data, param_count, array_nth(n, binding_hash->arrays));
        }

        object* new_bindings = alloc_assoc(main, hash_table_from_arrays(main, mem->reserve, def, hash_arrays));
        object* new_shape = alloc_array_2(main, height + 1, alloc_index(main, param_count));
        new_env = alloc_array_2(main, new_bindings, new_shape);
    }

    object* syntax_cont = alloc_cont_proc_call(main, lambda_normalise_return_obj(def), alloc_array_1(main, names), cont, on_error);
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, body, new_env, table), syntax_cont, on_error);
}

static object* lambda_typecheck_make_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr_subs_var, parameters, senv);
    capture_3(expr_subs_var, expr, subs, nextvar);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    hash_table* hash = to_hash_table(subs);

    index_t param_count = sequence_length(parameters);
    object* substituted = alloc_array_uninitialised(main, param_count);
    object** param_data = array_data(substituted);
    for (index_t n = 0; n < param_count; n++) {
        object* param = sequence_nth(n, parameters);
        hash_lookup_result lookup = hash_lookup(def, hash, param);
        param_data[n] = hash_get_fallback(hash, param, lookup);
    }

    object* tag = alloc_type_tag_expr(main, alloc_symbol(main, "lambda"));
    return alloc_proc_call(main, make_type_constructor_poly_obj(def), alloc_array_2(main, alloc_array_3(main, alloc_list(main, expr, substituted), subs, nextvar), tag), context->cont, on_error);
}

static object* lambda_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    capture_2(senv, env, env_subs);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    capture_2(expression_value(expr), parameter_arr, body);
    index_t param_count = sequence_length(parameter_arr);
    object* new_env = env;
    object* parameters = empty_array_obj(def);
    if (param_count > 0) {
        parameters = alloc_array_uninitialised(main, param_count);
        object** param_data = array_data(parameters);
        for (index_t n = 0; n < param_count; n++) {
            param_data[n] = alloc_type_variable_expr(main, nextvar);
            nextvar = alloc_index(main, index_value(nextvar) + 1);
        }

        new_env = alloc_array_2(main,
            extend_environment_scope(main, env, parameters),
            env_subs);
    }
    
    object* make_cont = alloc_cont_proc_call(main, lambda_typecheck_make_obj(def), alloc_array_2(main, parameters, new_env), context->cont, on_error);
    return alloc_proc_call(main, typecheck_obj(def), alloc_array_3(main, body, nextvar, new_env), make_cont, on_error);
}

static object* lambda_eval_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    capture_2(expression_value(expr), parameters, body);
    return alloc_cont_call(main, context->cont, alloc_lambda(main, parameters, env, body));
}

void init_lambda_objects(lambda_objects* result) {
    init_procedure(loc_static, "normalise-lambda-return", &lambda_normalise_return_proc, &result->normalise_return);
    init_procedure(loc_static, "typecheck-lambda-make", &lambda_typecheck_make_proc, &result->typecheck_make);
}

void init_lambda_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-lambda", &lambda_normalise_proc, &transforms->normalise.syntax[syntax_lambda]);
    init_procedure(loc_static, "typecheck-lambda", &lambda_typecheck_proc, &transforms->type_infer.syntax[syntax_lambda]);
    init_procedure(loc_static, "eval-lambda", &lambda_eval_proc, &transforms->eval.syntax[syntax_lambda]);
}
