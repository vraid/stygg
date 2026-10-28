#include "print.h"

#include "algorithms/merge-sort.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/syntax.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/read.h"
#include "data/streams.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "data/expressions.h"
#include "io/brackets.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "collection/types.h"
#include "util/ignore.h"

#include <stdio.h>

static object* print_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream)
    memory_space* main = mem->main;
    return alloc_proc_call(main, print_by_type_obj(def, a->type), context->args, context->cont);
}

static object* print_c_string(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), "%s", string_value(a));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_nothing(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), "print not implemented for type: %s\n", type_name(a->type));
    return NULL;
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_boolean(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), boolean_value(a) ? "#t" : "#f");
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_string(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), "\"%s\"", string_value(a));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_symbol(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), "%s", string_value(symbol_name(a)));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_primitive_function(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), "%s", string_value(to_primitive_function(a)->name));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_error(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), "error: ");
    object* newline_call = alloc_cont_proc_call_discarding(main, def, print_string_obj(def), alloc_array_2(main, alloc_string(main, "\n"), stream), context->cont);
    return alloc_proc_call(main, print_obj(def), alloc_array_2(main, to_error(a)->message, stream), newline_call);
}

static object* print_empty(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    fprintf(file_stream_file(stream), "[]");
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_tuple(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream)
    memory_space* main = mem->main;
    if (is_sequence_end(a)) {
        fprintf(file_stream_file(stream), "()");
        return alloc_cont_call(main, context->cont, nothing_obj(def));
    }
    else {
        object* open = alloc_string(main, "(");
        object* close = alloc_string(main, ")");
        return alloc_proc_call(main, print_sequence_obj(def), alloc_array_5(main, a, open, close, print_obj(def), stream), context->cont);
    }
}

static object* print_sequence_element(procmem* mem, defs* def, context* context) {
    capture_3(context->args, a, print_element, stream);
    memory_space* main = mem->main;
    sequence_split split = alloc_sequence_split(main, def, a);
    object* return_cont;
    if (is_sequence_end(split.rest)) {
        return_cont = context->cont;
    }
    else {
        object* next_call = alloc_cont_proc_call_discarding(main, def,print_sequence_element_obj(def), alloc_array_3(main, split.rest, print_element, stream), context->cont);
        return_cont = alloc_cont_proc_call_discarding(main, def, print_string_obj(def), alloc_array_2(main, alloc_string(main, " "), stream), next_call);
    }
    return alloc_proc_call(main, print_element, alloc_array_2(main, split.first, stream), return_cont);
}

static object* print_sequence(procmem* mem, defs* def, context* context) {
    capture_5(context->args, seq, open, close, print_element, stream);
    memory_space* main = mem->main;
    object* end_call = alloc_cont_proc_call_discarding(main, def, print_string_obj(def), alloc_array_2(main, close, stream), context->cont);
    object* element_call = alloc_cont_proc_call_discarding(main, def, print_sequence_element_obj(def), alloc_array_3(main, seq, print_element, stream), end_call);

    return alloc_proc_call(main, print_string_obj(def), alloc_array_2(main, open, stream), element_call);
}

static object* print_value_sequence(procmem* mem, defs* def, context* context) {
    capture_2(context->args, seq, stream);
    memory_space* main = mem->main;
    if (is_sequence_end(seq)) {
        fprintf(file_stream_file(stream), "[]");
        return alloc_cont_call(main, context->cont, nothing_obj(def));
    }
    else {
        object* open = alloc_string(main, "[");
        object* close = alloc_string(main, "]");
        return alloc_proc_call(main, print_sequence_obj(def), alloc_array_5(main, seq, open, close, print_obj(def), stream), context->cont);
    }
}

static object* print_set(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    set_type* set = to_set(a);
    hash_table* table = to_hash_table(set->table);
    index_t element_count = table->element_count;
    if (element_count == 0) {
        fprintf(file_stream_file(stream), "(set)");
        return alloc_cont_call(main, context->cont, nothing_obj(def));
    }
    else {
        memory_size req = {
            array_size(element_count) + mem->default_proc_req,
            array_size(element_count) + element_count * sizeof(index_t)};
        if (memory_insufficient(mem, req)) {
            return alloc_memory_request(main, req, context->call);
        }
        memory_space* reserve = mem->main;

        capture_1(table->arrays, keys);

        object* flattened = alloc_array_uninitialised(main, element_count);
        copy_hash_table_data_into_array(array_data(flattened), 0, keys);

        merge_sort_input sort_input;
        sort_input.initial = array_data(flattened);
        sort_input.empty_space = (object**)(reserve->begin + reserve->used);
        reserve->used += element_count * sizeof(object*);

        index_t* offsets = (index_t*)(reserve->begin + reserve->used);
        reserve->used += element_count * sizeof(index_t);
        merge_sort(def, element_count, &sort_input, offsets);

        object* open = alloc_string(main, "(set ");
        object* close = alloc_string(main, ")");
        return alloc_proc_call(main, print_sequence_obj(def), alloc_array_5(main, flattened, open, close, print_obj(def), stream), context->cont);
    }
}

static object* print_assoc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, a, stream);
    memory_space* main = mem->main;
    assoc_type* assoc = to_assoc(a);
    hash_table* table = to_hash_table(assoc->table);
    index_t element_count = table->element_count;
    if (element_count == 0) {
        fprintf(file_stream_file(stream), "(assoc)");
        return alloc_cont_call(main, context->cont, nothing_obj(def));
    }
    else {
        memory_size req = {
            element_count * array_size(2) + mem->default_proc_req,
            2 * (2 * array_size(element_count) + element_count * sizeof(index_t))};
        if (memory_insufficient(mem, req)) {
            return alloc_memory_request(main, req, context->call);
        }
        memory_space* reserve = mem->reserve;

        object* flattened = alloc_array_uninitialised(reserve, 2);
        object** data = array_data(flattened);
        for (index_t k = 0; k < 2; k++) {
            object* arr = alloc_array_uninitialised(reserve, element_count);
            data[k] = arr;
            copy_hash_table_data_into_array(array_data(arr), 0, array_nth(k, table->arrays));
        }

        merge_sort_input sort_input[2];
        for (index_t k = 0; k < 2; k++) {
            sort_input[k].initial = array_data(array_nth(k, flattened));
            sort_input[k].empty_space = (object**)(reserve->begin + reserve->used);
            reserve->used += element_count * sizeof(object*);
        }

        index_t* offsets = (index_t*)(reserve->begin + reserve->used);
        reserve->used += element_count * sizeof(index_t);
        merge_sort_multiple(def, element_count, 2, sort_input, offsets);

        object* transposed = array_transpose(main, flattened);

        object* open = alloc_string(main, "(assoc ");
        object* close = alloc_string(main, ")");
        return alloc_proc_call(main, print_sequence_obj(def), alloc_array_5(main, transposed, open, close, print_tuple_obj(def), stream), context->cont);
    }
}

static object* print_expression(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, stream);
    memory_space* main = mem->main;
    object* value = expression_value(expr);
    syntax_type syntax = expression_syntax(expr);
    object* syntax_sym = alloc_symbol(main, 0, alloc_string(main, syntax_name(expression_syntax(expr))));
    object* new_value = (syntax == syntax_literal) ? alloc_array_2(main, syntax_sym, value) : alloc_list(main, syntax_sym, value);
    object* new_expr = alloc_expression(main, syntax, new_value);
    return alloc_proc_call(main, print_expression_by_type_obj(def, type_list), alloc_array_2(main, new_expr, stream), context->cont);
}

static object* print_expression_nothing(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, stream);
    memory_space* main = mem->main;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), "print not implemented for type: %s\n", type_name(a->type));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_expression_boolean(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, stream);
    memory_space* main = mem->main;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), boolean_value(a) ? "#t" : "#f");
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_expression_string(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, stream);
    memory_space* main = mem->main;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), "\"%s\"", string_value(a));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_expression_symbol(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, stream);
    memory_space* main = mem->main;
    object* a = expression_value(expr);
    fprintf(file_stream_file(stream), "%s", string_value(symbol_name(a)));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_expression_empty(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, stream);
    memory_space* main = mem->main;
    bracket_type brackets = expression_brackets(expr);
    fprintf(file_stream_file(stream), "%c%c", bracket_opening_char(brackets), bracket_closing_char(brackets));
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* print_expression_sequence(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, stream);
    memory_space* main = mem->main;
    object* seq = expression_value(expr);
    bracket_type brackets = expression_brackets(expr);
    object* open = bracket_opening_obj(def, brackets);
    object* close = bracket_closing_obj(def, brackets);
    return alloc_proc_call(main, print_sequence_obj(def), alloc_array_5(main, seq, open, close, print_obj(def), stream), context->cont);
}

static void init_print_by_type(print_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_procedure(loc_static, "print-nothing", &print_nothing, &result->by_type[type]);
    }
    init_procedure(loc_static, "print-expression", &print_expression, &result->by_type[type_expression]);
    init_procedure(loc_static, "print-boolean", &print_boolean, &result->by_type[type_boolean]);
    init_procedure(loc_static, "print-string", &print_string, &result->by_type[type_string]);
    init_procedure(loc_static, "print-symbol", &print_symbol, &result->by_type[type_symbol]);
    init_procedure(loc_static, "print-function", &print_primitive_function, &result->by_type[type_primitive_function]);
    init_procedure(loc_static, "print-error", &print_error, &result->by_type[type_error]);
    init_procedure(loc_static, "print-empty", &print_empty, &result->by_type[type_empty_list]);
    init_procedure(loc_static, "print-list", &print_value_sequence, &result->by_type[type_list]);
    init_procedure(loc_static, "print-array", &print_value_sequence, &result->by_type[type_array]);
    init_procedure(loc_static, "print-array-link", &print_value_sequence, &result->by_type[type_array_link]);
    init_procedure(loc_static, "print-set", &print_set, &result->by_type[type_set]);
    init_procedure(loc_static, "print-assoc", &print_assoc, &result->by_type[type_assoc]);
}

static void init_print_expression_by_type(print_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_procedure(loc_static, "print-expression-nothing", &print_expression_nothing, &result->syntax_by_type[type]);
    }
    init_procedure(loc_static, "print-expression-boolean", &print_expression_boolean, &result->syntax_by_type[type_boolean]);
    init_procedure(loc_static, "print-expression-string", &print_expression_string, &result->syntax_by_type[type_string]);
    init_procedure(loc_static, "print-expression-symbol", &print_expression_symbol, &result->syntax_by_type[type_symbol]);
    init_procedure(loc_static, "print-expression-empty", &print_expression_empty, &result->syntax_by_type[type_empty_list]);
    init_procedure(loc_static, "print-expression-sequence", &print_expression_sequence, &result->syntax_by_type[type_list]);
}

void init_print_objects(print_objects* result) {
    for (bracket_type type = 0; type < bracket_count; type++) {
        char open[2] = {bracket_opening_char(type), '\0'};
        char close[2] = {bracket_closing_char(type), '\0'};
        init_string(loc_static, 1, open, (string_type*)&result->opening_bracket[type]);
        init_string(loc_static, 1, close, (string_type*)&result->closing_bracket[type]);
    }
    init_procedure(loc_static, "print", &print_proc, &result->print);
    init_procedure(loc_static, "print_c_string", &print_c_string, &result->string);
    init_procedure(loc_static, "print-sequence", &print_sequence, &result->sequence);
    init_procedure(loc_static, "print-sequence-element", &print_sequence_element, &result->sequence_element);
    init_procedure(loc_static, "print-tuple", &print_tuple, &result->tuple);
    init_print_by_type(result);
    init_print_expression_by_type(result);
}
