#include "application.h"

#include "collection/destructure.h"
#include "collection/array.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "data/primitives.h"
#include "main/environments.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"

static object* apply_normalise_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (sequence_length(expression_value(expr)) < 1) {
        return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "invalid apply syntax")));
    }
    else {
        return alloc_proc_call(main, normalise_uniform_obj(def), context->args, context->cont, on_error);
    }
}

static object* apply_typecheck_unify_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, seq_subs_var);
    capture_3(seq_subs_var, seq, subs, nextvar);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    sequence_split split = alloc_sequence_split(main, def, seq);
    object* function = split.first;
    object* args = split.rest;
    object* tag = alloc_type_tag_expr(main, alloc_symbol(main, "lambda"));
    object* variable = alloc_type_variable_expr(main, nextvar);
    nextvar = alloc_index(main, index_value(nextvar) + 1);
    object* match = alloc_type_constructor_expr(main, tag, alloc_list(main, variable, args));

    object* order = alloc_array_3(main,
        alloc_indices_2(main, 0, 0),
        alloc_indices_2(main, 0, 1),
        alloc_indices_1(main, 1));
    object* reorder_cont = alloc_cont_proc_call(main, reorder_values_obj(def), alloc_array_1(main, order), context->cont, on_error);
    object* link_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_1(main, nextvar)), reorder_cont, on_error);
    object* substitute_cont = alloc_cont_proc_call(main, substitute_obj(def), alloc_array_1(main, variable), link_cont, on_error);
    return alloc_proc_call(main, unify_obj(def), alloc_array_3(main, subs, function, match), substitute_cont, on_error);
}

static object* apply_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    capture_2(senv, env, env_subs);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* values = expression_value(expr);
    
    object* next_cont = alloc_cont_proc_call(main, apply_typecheck_unify_obj(def), empty_list_obj(def), context->cont, on_error);
    return alloc_proc_call(main, type_inference_map_obj(def), alloc_array_3(main, values, nextvar, senv), next_cont, on_error);
}

static object* apply_call_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, seq, env, table);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;

    sequence_split split = alloc_sequence_split(main, def, seq);
    object* func = split.first;
    object* arguments = split.rest;
    if (func->type == type_primitive_function) {
        return alloc_proc_call(main, primitive_function_procedure(func), arguments, cont, on_error);
    }
    else if (func->type == type_lambda) {
        index_t param_count = sequence_length(to_lambda(func)->parameters);
        if (param_count != sequence_length(arguments)) {
            return alloc_cont_call(main, on_error, alloc_string(main, "arity error"));
        }
        object* body = to_lambda(func)->body;
        object* lambda_env = to_lambda(func)->environment;
        object* new_env = env;
        if (param_count > 0) {
            object* scope = alloc_array_uninitialised(main, param_count);
            copy_into(array_data(scope), 0, arguments);
            new_env = extend_environment_scope(main, lambda_env, scope);
        }
        return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, body, new_env, table), cont, on_error);
    }
    else {
        return alloc_cont_call(main, on_error, alloc_string_2(main, "invalid application: ", type_name(func->type)));
    }
}

static object* apply_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* next_call = alloc_cont_proc_call(main, apply_call_obj(def), alloc_array_2(main, env, table), context->cont, on_error);
    return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), next_call, on_error);
}

void init_application_objects(application_objects* result) {
    init_procedure(loc_static, "eval-apply-call", &apply_call_proc, &result->apply_call);
    init_procedure(loc_static, "typecheck-apply-unify", &apply_typecheck_unify_proc, &result->typecheck_apply_unify);
}

void init_application_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-apply", &apply_normalise_proc, &transforms->normalise.syntax[syntax_apply]);
    init_procedure(loc_static, "typecheck-apply", &apply_typecheck_proc, &transforms->type_infer.syntax[syntax_apply]);
    init_procedure(loc_static, "eval-apply", &apply_eval_proc, &transforms->eval.syntax[syntax_apply]);
}
