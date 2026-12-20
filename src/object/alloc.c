#include "alloc.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/type-names.h"
#include "core/typedef.h"
#include "data/read.h"
#include "memory/types.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "collection/list.h"

#include <stdio.h>
#include <string.h>

object* alloc_object(memory_space* memory, bytecount size) {
    object* obj = (object*)(memory->begin + memory->used);
    memory->used += size;
    return obj;
}

object* alloc_expression(memory_space* memory, syntax_type syntax, object* value) {
    return alloc_expression_with_brackets(memory, bracket_none, syntax, value);
}

object* alloc_expression_with_brackets(memory_space* memory, bracket_type brackets, syntax_type syntax, object* value) {
    object* obj = alloc_object(memory, expression_size());
    init_expression(memory->loc, brackets, syntax, value, (expression*)obj);
    return obj;
}

object* alloc_read_entry(memory_space* memory, char atomic, object* name, object* procedure) {
    object* obj = alloc_object(memory, read_entry_size());
    init_read_entry(memory->loc, atomic, name, procedure, (read_entry*)obj);
    return obj;
}

object* alloc_read_table(memory_space* memory, object* entries) {
    object* obj = alloc_object(memory, read_table_size());
    init_read_table(memory->loc, entries, (read_table*)obj);
    return obj;
}

object* alloc_string_variable(memory_space* memory, uint count, char** values) {
    uint lengths[count];
    index_t length = 0;
    for (uint n = 0; n < count; n++) {
        lengths[n] = strlen(values[n]);
        length += lengths[n];
    }
    
    object* obj = alloc_object(memory, string_size(length));
    string_type* str = (string_type*)obj;
    init_string_base(memory->loc, length, str);
    index_t offset = 0;
    for (uint n = 0; n < count; n++) {
        init_string_data(offset, lengths[n], values[n], str);
        offset += lengths[n];
    }
    return obj;
}

object* alloc_string(memory_space* memory, char* value) {
    char* values[1] = {value};
    return alloc_string_variable(memory, 1, values);
}

object* alloc_string_2(memory_space* memory, char* a, char* b) {
    char* values[2] = {a, b};
    return alloc_string_variable(memory, 2, values);
}

object* alloc_string_3(memory_space* memory, char* a, char* b, char* c) {
    char* values[3] = {a, b, c};
    return alloc_string_variable(memory, 3, values);
}

object* alloc_string_4(memory_space* memory, char* a, char* b, char* c, char* d) {
    char* values[4] = {a, b, c, d};
    return alloc_string_variable(memory, 4, values);
}

object* alloc_string_5(memory_space* memory, char* a, char* b, char* c, char* d, char* e) {
    char* values[5] = {a, b, c, d, e};
    return alloc_string_variable(memory, 5, values);
}

object* alloc_symbol(memory_space* memory, char* value) {
    object* obj = alloc_string(memory, value);
    obj->type = type_symbol;
    return obj;
}

object* alloc_symbol_2(memory_space* memory, char* a, char* b) {
    object* obj = alloc_string_2(memory, a, b);
    obj->type = type_symbol;
    return obj;
}

object* alloc_index(memory_space* memory, index_t value) {
    object* obj = alloc_object(memory, index_size());
    init_index(memory->loc, value, (index_type*)obj);
    return obj;
}

object* alloc_array_uninitialised(memory_space* memory, index_t length) {
    object* obj = alloc_object(memory, array_size(length));
    init_array(memory->loc, length, (array*)obj);
    return obj;
}

object* alloc_array(memory_space* memory, index_t length, object** values) {
    object* obj = alloc_array_uninitialised(memory, length);
    init_array_data(length, values, (array*)obj);
    return obj;
}

object* alloc_array_1(memory_space* space, object* a) {
    object* values[1] = {a};
    return alloc_array(space, 1, values);
}

object* alloc_array_2(memory_space* space, object* a, object* b) {
    object* values[2] = {a, b};
    return alloc_array(space, 2, values);
}

object* alloc_array_3(memory_space* space, object* a, object* b, object* c) {
    object* values[3] = {a, b, c};
    return alloc_array(space, 3, values);
}

object* alloc_array_4(memory_space* space, object* a, object* b, object* c, object* d) {
    object* values[4] = {a, b, c, d};
    return alloc_array(space, 4, values);
}

object* alloc_array_5(memory_space* space, object* a, object* b, object* c, object* d, object* e) {
    object* values[5] = {a, b, c, d, e};
    return alloc_array(space, 5, values);
}

object* alloc_array_with_value(memory_space* memory, index_t length, object* value) {
    object* obj = alloc_array_uninitialised(memory, length);
    init_array_data_uniform(length, value, (array*)obj);
    return obj;
}

object* alloc_array_link(memory_space* memory, index_t start, object* array) {
    object* obj = alloc_object(memory, array_link_size());
    init_array_link(memory->loc, start, array, (array_link*)obj);
    return obj;
}

object* alloc_list(memory_space* memory, object* first, object* rest) {
    object* obj = alloc_object(memory, list_size());
    if (!is_sequence(rest)) {
        printf("error: alloc list on non-sequence: %s\n", type_name(rest->type));
    }
    init_list(memory->loc, first, rest, (list_type*)obj);
    return obj;
}

object* alloc_hash_table(memory_space* memory, uint shift, index_t element_count, object* arrays) {
    object* obj = alloc_object(memory, hash_table_size());
    init_hash_table(memory->loc, shift, element_count, arrays, (hash_table*)obj);
    return obj;
}

object* alloc_assoc(memory_space* memory, object* table) {
    object* obj = alloc_object(memory, assoc_size());
    init_assoc(memory->loc, table, (assoc_type*)obj);
    return obj;
}

object* alloc_set(memory_space* memory, object* table) {
    object* obj = alloc_object(memory, set_size());
    init_set(memory->loc, table, (set_type*)obj);
    return obj;
}

object* alloc_index_array(memory_space* memory, index_t length, index_t* values) {
    object* obj = alloc_object(memory, index_array_size(length));
    init_index_array(memory->loc, length, (index_array*)obj);
    init_index_array_data(length, values, (index_array*)obj);
    return obj;
}

object* alloc_indices_1(memory_space* memory, index_t a) {
    index_t values[1] = {a};
    return alloc_index_array(memory, 1, values);
}

object* alloc_indices_2(memory_space* memory, index_t a, index_t b) {
    index_t values[2] = {a, b};
    return alloc_index_array(memory, 2, values);
}

object* alloc_environment_position(memory_space* memory, index_t a, index_t b) {
    object* obj = alloc_object(memory, environment_position_size());
    init_environment_position(memory->loc, a, b, (environment_position*)obj);
    return obj;
}

object* alloc_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation, object* on_error) {
    object* obj = alloc_object(memory, proc_call_size());
    init_procedure_call(memory->loc, proc, arguments, continuation, on_error, (proc_call*)obj);
    return obj;
}

object* alloc_cont_insert_at(memory_space* memory, index_t insertion, object* call) {
    object* obj = alloc_object(memory, continuation_size());
    init_cont_insert_at(memory->loc, insertion, call, (continuation*)obj);
    return obj;
}

object* alloc_cont(memory_space* memory, object* call) {
    return alloc_cont_insert_at(memory, 0, call);
}

object* alloc_cont_call(memory_space* memory, object* continuation, object* value) {
    object* obj = alloc_object(memory, continuation_call_size());
    init_cont_call(memory->loc, continuation, value, (continuation_call*)obj);
    return obj;
}

object* alloc_cont_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation, object* on_error) {
    return alloc_cont(memory, alloc_proc_call(memory, proc, arguments, continuation, on_error));
}

object* alloc_proc_call_discarding(memory_space* memory, defs* def, object* proc, object* arguments, object* continuation, object* on_error) {
    return alloc_proc_call(memory, call_discarding_obj(def), alloc_array_2(memory, proc, arguments), continuation, on_error);
}

object* alloc_cont_proc_call_discarding(memory_space* memory, defs* def, object* proc, object* arguments, object* continuation, object* on_error) {
    return alloc_cont(memory, alloc_proc_call_discarding(memory, def, proc, arguments, continuation, on_error));
}

object* alloc_error(memory_space* memory, object* continuation, object* message) {
    object* obj = alloc_object(memory, error_size());
    init_error(memory->loc, continuation, message, (error*)obj);
    return obj;
}

object* alloc_memory_request(memory_space* memory, memory_size requested, object* call) {
    object* obj = alloc_object(memory, memory_request_size());
    init_memory_request(memory->loc, requested, call, (memory_request*)obj);
    return obj;
}

object* alloc_lambda(memory_space* memory, object* parameters, object* environment, object* body) {
    object* obj = alloc_object(memory, lambda_size());
    init_lambda(memory->loc, parameters, environment, body, (lambda*)obj);
    return obj;
}

object* alloc_primitive_function(memory_space* memory, object* name, object* proc, object* type) {
    object* obj = alloc_object(memory, function_size());
    init_function(memory->loc, name, proc, type, (primitive_function*)obj);
    return obj;
}

object* alloc_file_stream(memory_space* memory, FILE* file) {
    object* obj = alloc_object(memory, file_stream_size());
    init_file_stream(memory->loc, file, (file_stream*)obj);
    return obj;
}

object* alloc_string_stream(memory_space* memory, object* string) {
    object* obj = alloc_object(memory, string_stream_size());
    init_string_stream(memory->loc, string, (string_stream*)obj);
    return obj;
}

object* alloc_terminate(memory_space* memory, return_code return_code, object* value) {
    object* obj = alloc_object(memory, terminate_size());
    init_terminate(memory->loc, return_code, value, (terminate*)obj);
    return obj;
}

object* alloc_type_variable_expr(memory_space* memory, object* variable) {
    return alloc_expression(memory, syntax_type_variable, alloc_array_1(memory, variable));
}

object* alloc_type_tag_expr(memory_space* memory, object* tag) {
    return alloc_expression(memory, syntax_type_tag, alloc_array_1(memory, tag));
}

object* alloc_type_constructor_expr(memory_space* memory, object* tag, object* params) {
    return alloc_expression(memory, syntax_type_constructor, alloc_array_2(memory, tag, alloc_expression(memory, syntax_aux, params)));
}

object* alloc_type_scheme_expr(memory_space* memory, object* quantifiers, object* type) {
    return alloc_expression(memory, syntax_type_scheme, alloc_array_2(memory, alloc_expression(memory, syntax_aux, quantifiers), type));
}
