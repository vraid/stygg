#include "alloc.h"

#include "core/objects.h"
#include "core/typedef.h"
#include "data/read.h"
#include "memory/types.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "sequence/array.h"
#include "sequence/generic.h"

#include <stdio.h>
#include <string.h>

object* alloc_object(memory_space* memory, bytecount size) {
    object* obj = (object*)(memory->begin + memory->used);
    memory->used += size;
    return obj;
}

object* alloc_expression(memory_space* memory, bracket_type brackets, syntax_type syntax, object* type, object* value) {
    object* obj = alloc_object(memory, expression_size());
    init_expression(memory->loc, brackets, syntax, type, value, (expression*)obj);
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

object* alloc_string_variable(memory_space* memory, int count, char** values) {
    int lengths[count];
    index_t length = 0;
    for (int n = 0; n < count; n++) {
        lengths[n] = strlen(values[n]);
        length += lengths[n];
    }
    
    object* obj = alloc_object(memory, string_size(length));
    string_type* str = (string_type*)obj;
    init_string_base(memory->loc, length, str);
    index_t offset = 0;
    for (int n = 0; n < count; n++) {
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

object* alloc_symbol(memory_space* memory, char unique, object* name) {
    object* obj = alloc_object(memory, symbol_size());
    init_symbol(memory->loc, unique, name, (symbol_type*)obj);
    return obj;
}

object* alloc_index(memory_space* memory, index_t value) {
    object* obj = alloc_object(memory, index_size());
    init_index(memory->loc, value, (index_type*)obj);
    return obj;
}

static object* alloc_array_internal_uninitialized(memory_space* memory, index_t length) {
    object* obj = alloc_object(memory, array_internal_size(length));
    return obj;
}

object* alloc_array_internal(memory_space* memory, index_t length, object** values) {
    object* obj = alloc_array_internal_uninitialized(memory, length);
    init_array_internal(memory->loc, length, values, (array_internal*)obj);
    return obj;
}

object* alloc_array_internal_with_value(memory_space* memory, index_t length, object* value) {
    object* obj = alloc_array_internal_uninitialized(memory, length);
    init_array_internal_with_value(memory->loc, length, value, (array_internal*)obj);
    return obj;
}

object* alloc_array_link(memory_space* memory, index_t start, index_t length, object* array) {
    object* obj = alloc_object(memory, array_link_size());
    init_array_link(memory->loc, start, length, array, (array_link*)obj);
    return obj;
}

object* alloc_array_element(memory_space* memory, index_t index, object* array) {
    object* obj = alloc_object(memory, array_element_size());
    init_array_element(memory->loc, index, array, (array_element*)obj);
    return obj;
}

object* alloc_offset_array_link(memory_space* memory, index_t start, object* array) {
    index_t length = array_internal_length(array) - start;
    return alloc_array_link(memory, start, length, array);
}

object* alloc_list(memory_space* memory, object* first, object* rest) {
    object* obj = alloc_object(memory, list_size());
    if (!is_sequence(rest)) {
        printf("error: alloc list on non-sequence rest\n");
    }
    init_list(memory->loc, first, rest, (list_type*)obj);
    return obj;
}

object* alloc_set(memory_space* memory, object* array) {
    object* obj = alloc_object(memory, set_size());
    init_set(memory->loc, array, (set_type*)obj);
    return obj;
}

object* alloc_binding(memory_space* memory, object* name, object* value) {
    object* obj = alloc_object(memory, binding_size());
    init_binding(memory->loc, name, value, (binding*)obj);
    return obj;
}

object* alloc_environment(memory_space* memory, object* bindings) {
    object* obj = alloc_object(memory, environment_size());
    init_environment(memory->loc, bindings, (environment*)obj);
    return obj;
}

object* alloc_environment_position(memory_space* memory, int index) {
    object* obj = alloc_object(memory, environment_position_size());
    init_environment_position(memory->loc, index, (environment_position*)obj);
    return obj;
}

object* alloc_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation) {
    object* obj = alloc_object(memory, proc_call_size());
    init_proc_call(memory->loc, proc, arguments, continuation, (proc_call*)obj);
    return obj;
}

object* alloc_continuation_base(memory_space* memory, char discarding, object* call) {
    object* obj = alloc_object(memory, continuation_size());
    init_continuation(memory->loc, discarding, call, (continuation*)obj);
    return obj;
}

object* alloc_continuation(memory_space* memory, object* call) {
    return alloc_continuation_base(memory, 0, call);
}

object* alloc_discarding_continuation(memory_space* memory, object* call) {
    return alloc_continuation_base(memory, 1, call);
}

object* alloc_continuation_call(memory_space* memory, object* continuation, object* value) {
    object* obj = alloc_object(memory, continuation_call_size());
    char discarding = to_continuation(continuation)->discarding;
    if (discarding != (value->type == type_none)) {
        fprintf(stdout, discarding ? "error: discarding cont called with value\n" : "error: non-discarding cont called without value\n");
    }
    init_continuation_call(memory->loc, continuation, value, (continuation_call*)obj);
    return obj;
}

object* alloc_error(memory_space* memory, object* continuation, object* message) {
    object* obj = alloc_object(memory, error_size());
    init_error(memory->loc, continuation, message, (error*)obj);
    return obj;
}

object* alloc_primitive_function(memory_space* memory, object* proc) {
    object* obj = alloc_object(memory, primitive_function_size());
    init_primitive_function(memory->loc, proc, (primitive_function*)obj);
    return obj;
}

object* alloc_function(memory_space* memory, object* environment, object* parameters, object* body) {
    object* obj = alloc_object(memory, function_size());
    init_function(memory->loc, environment, parameters, body, (function*)obj);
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

object* alloc_typesystem_expression(memory_space* memory, object* value) {
    object* obj = alloc_object(memory, type_object_size());
    init_typesystem_expression(memory->loc, value, (type_object*)obj);
    return obj;
}

object* alloc_typesystem_primitive(memory_space* memory, typesystem_primitive_type type) {
    object* obj = alloc_object(memory, type_object_size());
    init_typesystem_primitive(memory->loc, type, (type_object*)obj);
    return obj;
}

object* alloc_typesystem_or(memory_space* memory, object* values) {
    object* obj = alloc_object(memory, type_object_size());
    init_typesystem_or(memory->loc, values, (type_object*)obj);
    return obj;
}
