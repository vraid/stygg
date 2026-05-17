#include "print.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/syntax.h"
#include "data/atomic.h"
#include "data/read.h"
#include "data/streams.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "data/expressions.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "sequence/types.h"
#include "util/ignore.h"

#include <stdio.h>

static object* print_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream)
    memory_space* stack = mem->stack;
    return alloc_proc_call(stack, print_by_type_obj(def, a->type), args, cont);
}

static object* print_type_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    FILE* file = file_stream_file(stream);
    fprintf(file, type_name(a->type));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_with_type_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "(: ");
    object* closing_call = alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, bracket_closing_obj(def, bracket_round), stream), cont);
    object* closing_cont = alloc_discarding_continuation(stack, closing_call);
    object* next_call = alloc_proc_call(stack, print_by_type_obj(def, a->type), args, closing_cont);
    object* next_cont = alloc_discarding_continuation(stack, next_call);
    object* space_call = alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, alloc_string(stack, " "), stream), next_cont);
    object* space_cont = alloc_discarding_continuation(stack, space_call);
    object* type_call = alloc_proc_call(stack, print_type_obj(def), args, space_cont);
    return type_call;
}

static object* print_expression_with_type_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "(: ");
    object* closing_call = alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, bracket_closing_obj(def, bracket_round), stream), cont);
    object* closing_cont = alloc_discarding_continuation(stack, closing_call);
    object* next_call = alloc_proc_call(stack, print_by_type_obj(def, a->type), args, closing_cont);
    object* next_cont = alloc_discarding_continuation(stack, next_call);
    object* space_call = alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, alloc_string(stack, " "), stream), next_cont);
    object* space_cont = alloc_discarding_continuation(stack, space_call);
    object* type_call = alloc_proc_call(stack, print_by_type_obj(def, type_type_object), alloc_seq_2(stack, def, alloc_typesystem_expression(stack, expression_type(a)), stream), space_cont);
    return type_call;
}

static object* print_type_object(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, obj, stream);
    FILE* file = file_stream_file(stream);
    memory_space* stack = mem->stack;
    type_object* type_obj = to_type_object(obj);
    switch (type_obj->type) {
        case typesystem_none: {
            fprintf(file, "type-none");
            break;
        }
        case typesystem_invalid: {
            fprintf(file, "type-invalid");
            break;
        }
        case typesystem_expression: {
            object* open = alloc_string(stack, "(");
            object* close = alloc_string(stack, ")");
            object* expr_symbol = alloc_symbol(stack, 0, alloc_string(stack, "expression"));
            return alloc_proc_call(
                stack,
                print_sequence_obj(def),
                alloc_seq_4(mem->stack, def, open, close, alloc_seq_2(stack, def, expr_symbol, type_obj->data.type_expression.value), stream),
                cont);
        }
        case typesystem_primitive: {
            fprintf(file, typesystem_primitive_type_name(type_obj->data.type_primitive.type));
            break;
        }
        case typesystem_or: {
            object* values = type_obj->data.type_or.values;
            object* open = alloc_string(stack, "(");
            object* close = alloc_string(stack, ")");
            object* either_symbol = alloc_symbol(stack, 0, alloc_string(stack, "either"));
            return alloc_proc_call(
                stack,
                print_sequence_obj(def),
                alloc_seq_4(mem->stack, def, open, close, alloc_list(stack, either_symbol, values), stream),
                cont);
        }
        default: {
        }
    }
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_c_string(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "%s", string_value(a));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_nothing(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "print not implemented for type: %s\n", type_name(a->type));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_boolean(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), boolean_value(a) ? "true" : "false");
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_string(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "\"%s\"", string_value(a));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_symbol(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "%s", string_value(symbol_name(a)));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_error(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "error: ");
    object* nl_call = alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, alloc_string(stack, "\n"), stream), cont);
    object* nl_cont = alloc_discarding_continuation(stack, nl_call);
    return alloc_proc_call(stack, print_obj(def), alloc_seq_2(mem->stack, def, to_error(a)->message, stream), nl_cont);
}

static object* print_empty(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    fprintf(file_stream_file(stream), "[]");
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_nonempty_sequence(memory* mem, def* def, object* args, object* cont) {
    capture_4(args, open, close, a, stream);
    memory_space* stack = mem->stack;
    object* end_call = alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, close, stream), cont);
    object* end_cont = alloc_discarding_continuation(stack, end_call);

    object* element_call = alloc_proc_call(stack, print_sequence_element_obj(def), alloc_seq_2(mem->stack, def, a, stream), end_cont);
    object* element_cont = alloc_discarding_continuation(stack, element_call);

    return alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, open, stream), element_cont);
}

static object* print_value_sequence(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    object* open = alloc_string(stack, "[");
    object* close = alloc_string(stack, "]");
    return alloc_proc_call(stack, print_sequence_obj(def), alloc_seq_4(mem->stack, def, open, close, a, stream), cont);
}

static object* print_expression(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, expr, stream);
    memory_space* stack = mem->stack;
    object* value = expression_value(expr);
    syntax_type syntax = expression_syntax(expr);
    object* syntax_sym = alloc_symbol(stack, 0, alloc_string(stack, syntax_name(expression_syntax(expr))));
    object* new_value = (syntax == syntax_literal) ? alloc_seq_2(stack, def, syntax_sym, value) : alloc_list(stack, syntax_sym, value);
    object* new_expr = alloc_expression(stack, expression_brackets(expr), syntax, expression_type(expr), new_value);
    return alloc_proc_call(stack, print_expression_by_type_obj(def, type_list), alloc_seq_2(mem->stack, def, new_expr, stream), cont);
}

static object* print_expression_nothing(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, expr, stream);
    memory_space* stack = mem->stack;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), "print not implemented for type: %s\n", type_name(a->type));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_expression_boolean(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, expr, stream);
    memory_space* stack = mem->stack;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), boolean_value(a) ? "true" : "false");
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_expression_string(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, expr, stream);
    memory_space* stack = mem->stack;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), "\"%s\"", string_value(a));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_expression_symbol(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, expr, stream);
    memory_space* stack = mem->stack;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), "%s", string_value(symbol_name(a)));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_expression_empty(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, expr, stream);
    memory_space* stack = mem->stack;
    bracket_type brackets = expression_brackets(expr);
    fprintf(file_stream_file(stream), "%c%c", bracket_opening_char(brackets), bracket_closing_char(brackets));
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* print_expression_sequence(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, expr, stream);
    memory_space* stack = mem->stack;
    object* a = expression_value(expr);
    bracket_type brackets = expression_brackets(expr);
    object* open = bracket_opening_obj(def, brackets);
    object* close = bracket_closing_obj(def, brackets);
    return alloc_proc_call(stack, print_sequence_obj(def), alloc_seq_4(mem->stack, def, open, close, a, stream), cont);
}

static object* print_sequence_element(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, a, stream);
    memory_space* stack = mem->stack;
    sequence_split split = alloc_sequence_split(stack, def, a);
    object* return_cont;
    if (is_sequence_end(split.rest)) {
        return_cont = cont;
    }
    else {
        object* next_call = alloc_proc_call(stack, print_sequence_element_obj(def), alloc_seq_2(mem->stack, def, split.rest, stream), cont);
        object* next_cont = alloc_discarding_continuation(stack, next_call);
        object* space_call = alloc_proc_call(stack, print_string_obj(def), alloc_seq_2(mem->stack, def, alloc_string(stack, " "), stream), next_cont);
        return_cont = alloc_discarding_continuation(stack, space_call);
    }
    return alloc_proc_call(stack, print_obj(def), alloc_seq_2(mem->stack, def, split.first, stream), return_cont);
}

static void init_print_by_type(print_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_proc(loc_static, &print_nothing, &result->by_type[type]);
    }
    init_primitive_proc(loc_static, &print_expression, &result->by_type[type_expression]);
    init_primitive_proc(loc_static, &print_type_object, &result->by_type[type_type_object]);
    init_primitive_proc(loc_static, &print_boolean, &result->by_type[type_boolean]);
    init_primitive_proc(loc_static, &print_string, &result->by_type[type_string]);
    init_primitive_proc(loc_static, &print_symbol, &result->by_type[type_symbol]);
    init_primitive_proc(loc_static, &print_error, &result->by_type[type_error]);
    init_primitive_proc(loc_static, &print_empty, &result->by_type[type_empty_list]);
    init_primitive_proc(loc_static, &print_value_sequence, &result->by_type[type_list]);
    init_primitive_proc(loc_static, &print_value_sequence, &result->by_type[type_array_link]);
}

static void init_print_expression_by_type(print_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_proc(loc_static, &print_expression_nothing, &result->syntax_by_type[type]);
    }
    init_primitive_proc(loc_static, &print_expression_boolean, &result->syntax_by_type[type_boolean]);
    init_primitive_proc(loc_static, &print_expression_string, &result->syntax_by_type[type_string]);
    init_primitive_proc(loc_static, &print_expression_symbol, &result->syntax_by_type[type_symbol]);
    init_primitive_proc(loc_static, &print_expression_empty, &result->syntax_by_type[type_empty_list]);
    init_primitive_proc(loc_static, &print_expression_sequence, &result->syntax_by_type[type_list]);
    init_primitive_proc(loc_static, &print_expression_sequence, &result->syntax_by_type[type_array_link]);
}

void init_print_objects(print_objects* result) {
    init_file_stream(loc_static, stdout, &result->stdout);
    for (bracket_type type = 0; type < bracket_count; type++) {
        char open[2] = {bracket_opening_char(type), '\0'};
        char close[2] = {bracket_closing_char(type), '\0'};
        init_string(loc_static, 1, open, (string_type*)&result->opening_bracket[type]);
        init_string(loc_static, 1, close, (string_type*)&result->closing_bracket[type]);
    }
    init_primitive_proc(loc_static, &print_proc, &result->print);
    init_primitive_proc(loc_static, &print_type_proc, &result->print_type);
    init_primitive_proc(loc_static, &print_with_type_proc, &result->print_with_type);
    init_primitive_proc(loc_static, &print_expression_with_type_proc, &result->print_expression_with_type);
    init_primitive_proc(loc_static, &print_c_string, &result->string);
    init_primitive_proc(loc_static, &print_nonempty_sequence, &result->sequence);
    init_primitive_proc(loc_static, &print_sequence_element, &result->sequence_element);
    init_print_by_type(result);
    init_print_expression_by_type(result);
}
