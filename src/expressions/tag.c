#include "tag.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/expressions.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "main/environments.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "util/ignore.h"

static object* tag_expression_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);

    object* a = expression_value(expr);

    return alloc_proc_call(mem->stack, tag_by_type_obj(def, a->type), args, cont);
}

static object* tag_literal_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    
    memory_space* stack = mem->stack;

    object* new_expr = alloc_expression(stack, bracket_round, syntax_literal, expression_type(expr), expression_value(expr));
    return alloc_continuation_call(stack, cont, new_expr);
}

static object* tag_symbol_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);

    memory_space* stack = mem->stack;
    object* a = expression_value(expr);

    object* lookup = find_in_environment(def, env, symbol_name(a));
    if (lookup->type == type_none) {
        return alloc_error(stack, cont, alloc_string_2(stack, "not found in environment: ", string_value(symbol_name(a))));
    }
    else {
        object* new_expr = alloc_expression(stack, expression_brackets(expr), syntax_symbol, expression_type(expr), lookup);
        return alloc_continuation_call(stack, cont, new_expr);
    }
}

static object* tag_empty_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    
    memory_space* stack = mem->stack;
    bracket_type brackets = expression_brackets(expr);

    if (brackets == bracket_round) {
        return alloc_error(stack, cont, alloc_string(stack, "invalid syntax: ()"));
    }
    else if (brackets == bracket_square) {
        object* new_expr = alloc_expression(stack, bracket_round, syntax_array, expression_type(expr), empty_list_obj(def));
        return alloc_continuation_call(stack, cont, new_expr);
    }
    else {
        return alloc_error(stack, cont, alloc_string(stack, "disallowed brackets"));
    }
}

static object* tag_list_syntax_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    
    memory_space* stack = mem->stack;
    object* a = expression_value(expr);
    sequence_split split = alloc_sequence_split(stack, def, a);

    object* initial_call = alloc_proc_call(stack, tag_list_initial_obj(def), args, cont);
    object* initial_cont = alloc_continuation(stack, initial_call);
    return alloc_proc_call(stack, traverse_accept_any_obj(def), alloc_seq_3(mem->stack, def, split.first, env, table), initial_cont);
}

static object* tag_list_array_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);

    memory_space* stack = mem->stack;

    object* new_expr = alloc_expression(stack, bracket_round, syntax_array, expression_type(expr), expression_value(expr));
    object* syntax_call = alloc_proc_call(stack, traverse_make_syntax_obj(def), alloc_seq_1(mem->stack, def, new_expr), cont);
    object* syntax_cont = alloc_continuation(stack, syntax_call);
    return alloc_proc_call(stack, traverse_sequence_obj(def), alloc_seq_3(mem->stack, def, expression_value(expr), env, table), syntax_cont);
}

static object* tag_list_uninitialized_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_2(def, args);
    memory_space* stack = mem->stack;
    return alloc_error(stack, cont, alloc_string(stack, "disallowed brackets"));
}

static object* tag_list_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);

    return alloc_proc_call(mem->stack, tag_list_by_bracket_type_obj(def, expression_brackets(expr)), args, cont);
}

static object* tag_list_initial_proc(memory* mem, def* def, object* args, object* cont) {
    capture_4(args, initial, expr, env, table);

    memory_space* stack = mem->stack;

    object* a = expression_value(initial);

    if (a->type == type_primitive_syntax) {
        object* seq = expression_value(expr);
        sequence_split split = alloc_sequence_split(stack, def, seq);
        object* new_expr = alloc_expression(stack, expression_brackets(expr), to_primitive_syntax(a)->type, expression_type(expr), expression_value(expr));
        object* syntax_call = alloc_proc_call(stack, traverse_make_syntax_obj(def), alloc_seq_1(mem->stack, def, new_expr), cont);
        object* syntax_cont = alloc_continuation(stack, syntax_call);
        return alloc_proc_call(stack, traverse_sequence_obj(def), alloc_seq_3(mem->stack, def, split.rest, env, table), syntax_cont);
    }
    else {
        object* new_expr = alloc_expression(stack, expression_brackets(expr), syntax_apply, expression_type(expr), expression_value(expr));
        object* syntax_call = alloc_proc_call(stack, traverse_make_syntax_obj(def), alloc_seq_1(mem->stack, def, new_expr), cont);
        object* syntax_cont = alloc_continuation(stack, syntax_call);
        return alloc_proc_call(stack, traverse_sequence_obj(def), alloc_seq_3(mem->stack, def, expression_value(expr), env, table), syntax_cont);
    }
}

void init_tag_objects(tag_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_proc(loc_static, tag_literal_proc, &result->by_type[type]);
    }
    for (bracket_type type = 0; type < bracket_count; type++) {
        init_primitive_proc(loc_static, tag_list_uninitialized_proc, &result->list_by_bracket_type[type]);
    }
    init_primitive_proc(loc_static, tag_list_syntax_proc, &result->list_by_bracket_type[bracket_round]);
    init_primitive_proc(loc_static, tag_list_array_proc, &result->list_by_bracket_type[bracket_square]);
    init_primitive_proc(loc_static, tag_symbol_proc, &result->by_type[type_symbol]);
    init_primitive_proc(loc_static, tag_empty_proc, &result->by_type[type_empty_list]);
    init_primitive_proc(loc_static, tag_list_proc, &result->by_type[type_list]);
    init_primitive_proc(loc_static, tag_list_proc, &result->by_type[type_array_link]);
    init_primitive_proc(loc_static, tag_list_initial_proc, &result->list_initial);
}

void init_tag_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, tag_expression_proc, &transforms->syntax[syntax_none]);
}
