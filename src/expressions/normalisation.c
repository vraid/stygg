#include "normalisation.h"

#include "collection/array.h"
#include "collection/assoc.h"
#include "collection/destructure.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/expressions.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "main/environments.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "util/ignore.h"

static object* normalise_expression_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);

    object* a = expression_value(expr);

    return alloc_proc_call(mem->main, normalise_by_type_obj(def, a->type), context->args, context->cont, context->on_error);
}

object* normalise_uniform_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* syntax_call = alloc_cont_proc_call(main, make_syntax_obj(def), alloc_array_1(main, expr), context->cont, on_error);
    return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), syntax_call, on_error);
}

static object* normalise_literal_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* new_expr = alloc_expression(main, syntax_literal, expression_value(expr));
    return alloc_cont_call(main, context->cont, new_expr);
}

static object* normalise_symbol_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    capture_2(env, bindings, shape);
    memory_space* main = mem->main;
    
    object* name = expression_value(expr);
    object* value = assoc_get(def, bindings, name, nothing_obj(def));
    if (value == nothing_obj(def)) {
        return alloc_cont_call(main, context->on_error, alloc_error(main, context->cont, alloc_string_2(main, "not found in environment: ", symbol_value(name))));
    }
    else {
        char variable = value->type == type_environment_position;
        return alloc_cont_call(main, context->cont, alloc_expression(main, variable ? syntax_variable : syntax_literal, value));
    }
}

static object* normalise_empty_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    bracket_type brackets = expression_brackets(expr);

    if (brackets == bracket_round) {
        return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "invalid syntax: ()")));
    }
    else if (brackets == bracket_square) {
        object* new_expr = alloc_expression(main, syntax_array, empty_list_obj(def));
        return alloc_cont_call(main, context->cont, new_expr);
    }
    else {
        return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "disallowed brackets")));
    }
}

static object* normalise_list_syntax_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* a = expression_value(expr);
    sequence_split split = alloc_sequence_split(main, def, a);

    object* initial_call = alloc_cont_proc_call(main, normalise_list_initial_obj(def), context->args, context->cont, on_error);
    return alloc_proc_call(main, transform_accept_any_obj(def), alloc_array_3(main, split.first, env, table), initial_call, on_error);
}

static object* normalise_list_array_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* new_expr = alloc_expression(main, syntax_array, expression_value(expr));
    object* syntax_call = alloc_cont_proc_call(main, make_syntax_obj(def), alloc_array_1(main, new_expr), context->cont, on_error);
    return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), syntax_call, on_error);
}

static object* normalise_list_uninitialised_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    memory_space* main = mem->main;
    return alloc_cont_call(main, context->on_error, alloc_error(main, context->cont, alloc_string(main, "disallowed brackets")));
}

static object* normalise_list_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);

    return alloc_proc_call(mem->main, normalise_list_by_bracket_type_obj(def, expression_brackets(expr)), context->args, context->cont, context->on_error);
}

static object* normalise_list_initial_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, initial, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* a = expression_value(initial);

    if (a->type == type_primitive_syntax) {
        syntax_type syntax = to_primitive_syntax(a)->type;
        object* seq = expression_value(expr);
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* new_expr = alloc_expression(main, syntax, split.rest);
        return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, new_expr, env, table), context->cont, on_error);
    }
    else {
        object* new_expr = alloc_expression(main, syntax_apply, expression_value(expr));
        object* syntax_call = alloc_cont_proc_call(main, make_syntax_obj(def), alloc_array_1(main, new_expr), context->cont, on_error);
        return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), syntax_call, on_error);
    }
}

void init_normalisation_objects(normalisation_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_procedure(loc_static, "normalise-literal", &normalise_literal_proc, &result->by_type[type]);
    }
    for (bracket_type type = 0; type < bracket_count; type++) {
        init_procedure(loc_static, "normalise-list-uninitialised", &normalise_list_uninitialised_proc, &result->list_by_bracket_type[type]);
    }
    init_procedure(loc_static, "normalise-list-syntax", &normalise_list_syntax_proc, &result->list_by_bracket_type[bracket_round]);
    init_procedure(loc_static, "normalise-list-array", &normalise_list_array_proc, &result->list_by_bracket_type[bracket_square]);
    init_procedure(loc_static, "normalise-symbol", &normalise_symbol_proc, &result->by_type[type_symbol]);
    init_procedure(loc_static, "normalise-empty", &normalise_empty_proc, &result->by_type[type_empty_list]);
    init_procedure(loc_static, "normalise-list", &normalise_list_proc, &result->by_type[type_list]);
    init_procedure(loc_static, "normalise-array", &normalise_list_proc, &result->by_type[type_array]);
    init_procedure(loc_static, "normalise-list-initial", &normalise_list_initial_proc, &result->list_initial);
    init_procedure(loc_static, "normalise-uniform", &normalise_uniform_proc, &result->uniform);
}

void init_normalisation_transforms(syntax_transform* transforms) {
    init_procedure(loc_static, "normalise-expression", &normalise_expression_proc, &transforms->syntax[syntax_none]);
}
