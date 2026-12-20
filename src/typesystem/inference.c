#include "inference.h"

#include "collection/destructure.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"
#include "collection/array.h"
#include "collection/list.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "typesystem/util.h"
#include "util/ignore.h"

static object* type_inference_close_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr_subs_var, firstvar);
    capture_3(expr_subs_var, expr, subs, nextvar);
    memory_space* main = mem->main;
    return alloc_proc_call(main, type_closure_obj(def), alloc_array_2(main, alloc_array_3(main, expr, subs, nextvar), firstvar), context->cont, context->on_error);
}

static object* type_inference_principal_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, env);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* nextvar = alloc_index(main, 0);
    object* return_cont = alloc_cont_proc_call(main, return_nth_obj(def), alloc_array_1(main, alloc_indices_1(main, 0)), context->cont, on_error);
    object* closure_cont = alloc_cont_proc_call(main, type_closure_obj(def), alloc_array_1(main, nextvar), return_cont, on_error);
    object* type_infer_args = alloc_array_3(main, expr, nextvar, alloc_array_2(main, env, empty_hash_table_obj(def, 2)));
    return alloc_proc_call(main, typecheck_obj(def), type_infer_args, closure_cont, on_error);
}

static object* type_inference_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, env);
    memory_space* main = mem->main;
    object* table = type_inference_transform_table_obj(def);
    return alloc_proc_call(main, to_transform_table(table)->syntax[to_expression(expr)->syntax], context->args, context->cont, context->on_error);
}

static object* type_inference_return_expression_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, env);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* return_cont = alloc_cont_proc_call_discarding(main, def, identity_obj(def), alloc_array_1(main, expr), context->cont, on_error);
    return alloc_proc_call(main, typecheck_principal_obj(def), context->args, return_cont, on_error);
}

static object* type_inference_return_type_proc(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    return alloc_proc_call(main, typecheck_principal_obj(def), context->args, context->cont, context->on_error);
}

static object* type_inference_uninitialised_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    ignore_1(def);
    memory_space* main = mem->main;
    return alloc_cont_call(main, context->on_error, alloc_error(main, context->cont, alloc_string_2(main, "uninitialised type inference: ", syntax_name(to_expression(expr)->syntax))));
}

static object* type_inference_identity_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    ignore_1(def);
    memory_space* main = mem->main;
    return alloc_cont_call(main, context->cont, alloc_array_2(main, expr, nextvar));
}

static object* type_inference_merge_substitutions_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr_var_subs, initial);
    capture_3(expr_var_subs, expr, nextvar, subs);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;

    object* full_subs = merge_substitutions(main, reserve, def, alloc_array_2(reserve, subs, initial));
    return alloc_cont_call(main, context->cont, alloc_array_3(main, expr, full_subs, nextvar));
}

static object* type_inference_with_substitution_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, expr, subs, nextvar, senv);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* merge_cont = alloc_cont_proc_call(main, typecheck_merge_substitutions_obj(def), alloc_array_1(main, subs), context->cont, on_error);
    object* typecheck_cont = alloc_cont_proc_call(main, typecheck_obj(def), alloc_array_2(main, nextvar, senv), merge_cont, on_error);
    return alloc_proc_call(main, substitute_perform_obj(def), alloc_array_2(main, subs, expr), typecheck_cont, on_error);
}

static object* type_inference_unify_reduce_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, seq_subs_var, variable);
    capture_3(seq_subs_var, seq, subs, nextvar);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* order = alloc_array_3(main,
        alloc_indices_2(main, 0, 0),
        alloc_indices_2(main, 0, 1),
        alloc_indices_1(main, 1));
    object* reorder_cont = alloc_cont_proc_call(main, reorder_values_obj(def), alloc_array_1(main, order), context->cont, on_error);
    object* link_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_1(main, nextvar)), reorder_cont, on_error);
    object* substitute_cont = alloc_cont_proc_call(main, substitute_obj(def), alloc_array_1(main, variable), link_cont, on_error);
    return alloc_proc_call(main, unify_reduce_obj(def), alloc_array_3(main, subs, variable, seq), substitute_cont, on_error);
}

static object* type_inference_uniform_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* value = expression_value(expr);
    object* variable = alloc_type_variable_expr(main, nextvar);
    nextvar = alloc_index(main, index_value(nextvar) + 1);

    object* next_cont = alloc_cont_proc_call(main, typecheck_unify_reduce_obj(def), alloc_array_1(main, variable), context->cont, on_error);
    return alloc_proc_call(main, type_inference_map_obj(def), alloc_array_3(main, value, nextvar, senv), next_cont, on_error);
}

static object* type_inference_map_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, arr, nextvar, senv);
    capture_2(senv, env, subs);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;

    if (is_sequence_end(arr)) {
        return alloc_cont_call(main, cont, alloc_array_3(main, arr, subs, nextvar));
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, arr);
        object* first = split.first;
        object* next_cont = alloc_cont_proc_call(main, type_inference_map_element_obj(def), alloc_array_4(main, split.rest, empty_array_obj(def), subs, env), cont, on_error);
        return alloc_proc_call(main, typecheck_obj(def), alloc_array_3(main, first, nextvar, senv), next_cont, on_error);
    }
}

static object* type_inference_map_element_proc(procmem* mem, defs* def, context* context) {
    capture_5(context->args, expr_subs_var, seq, accum, accsubs, env);
    capture_3(expr_subs_var, expr, subs, nextvar);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;
    object* cont = context->cont;
    object* on_error = context->on_error;

    accum = alloc_list(main, expr, accum);
    accsubs = merge_substitutions(main, reserve, def, alloc_array_2(reserve, subs, accsubs));
    if (is_sequence_end(seq)) {
        object* arr = alloc_array_uninitialised(reserve, sequence_length(accum));
        copy_into(array_data(arr), 0, accum);
        object* reversed = array_reverse(main, arr);
        return alloc_cont_call(main, cont, alloc_array_3(main, reversed, accsubs, nextvar));
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* first = split.first;
        object* next_cont = alloc_cont_proc_call(main, type_inference_map_element_obj(def), alloc_array_4(main, split.rest, accum, accsubs, env), cont, on_error);
        return alloc_proc_call(main, typecheck_obj(def), alloc_array_3(main, first, nextvar, alloc_array_2(main, env, accsubs)), next_cont, on_error);
    }
}

void init_type_inference_objects(inference_objects* result) {
    init_procedure(loc_static, "typecheck", &type_inference_proc, &result->infer);
    init_procedure(loc_static, "typecheck-principal", &type_inference_principal_proc, &result->principal);
    init_procedure(loc_static, "typecheck-close", &type_inference_close_proc, &result->close);
    init_procedure(loc_static, "typecheck-continue", &type_inference_return_expression_proc, &result->infer_return_expression);
    init_procedure(loc_static, "typecheck-return", &type_inference_return_type_proc, &result->infer_return_type);
    init_procedure(loc_static, "typecheck-with-substitution", &type_inference_with_substitution_proc, &result->with_substitution);
    init_procedure(loc_static, "typecheck-merge-substitutions", &type_inference_merge_substitutions_proc, &result->merge_substitutions);
    init_procedure(loc_static, "typecheck-map", &type_inference_map_proc, &result->map);
    init_procedure(loc_static, "typecheck-map-element", &type_inference_map_element_proc, &result->map_element);
    init_procedure(loc_static, "typecheck-uniform", &type_inference_uniform_proc, &result->uniform);
    init_procedure(loc_static, "typecheck-unify-reduce", &type_inference_unify_reduce_proc, &result->unify_reduce);
}

void init_inference_transforms(syntax_transform* transforms) {
    for (syntax_type type = syntax_none; type < syntax_count; type++) {
        init_procedure(loc_static, "typecheck-default", &type_inference_uninitialised_proc, &transforms->syntax[type]);
    }
    init_procedure(loc_static, "typecheck-identity", &type_inference_identity_proc, &transforms->syntax[syntax_type_variable]);
}
