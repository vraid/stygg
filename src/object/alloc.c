#include "alloc.h"

#include <stdio.h>
#include <string.h>

#include "../core/memory.h"
#include "../core/objects.h"
#include "../data/read.h"
#include "../sequence/array.h"
#include "../sequence/generic.h"
#include "casting.h"
#include "size.h"
#include "init.h"

object* alloc_object(memory_space* memory, bytecount size) {
    object* obj = (object*)(memory->begin + memory->used);
    memory->used += size;
    return obj;
}

object* alloc_syntax(memory_space* memory, object* read_type, object* value) {
    object* obj = alloc_object(memory, syntax_size());
    init_syntax(memory->location, read_type, value, to_syntax(obj));
    return obj;
}

object* alloc_read_type(
    memory_space* memory,
    char atomic,
    char opening_bracket,
    char closing_bracket,
    object* eval) {
    char openstr[2] = {opening_bracket, '\0'};
    char closestr[2] = {closing_bracket, '\0'};
    object* opening = alloc_string(memory, openstr);
    object* closing = alloc_string(memory, closestr);
    object* obj = alloc_object(memory, read_type_size());
    init_read_type(memory->location, atomic, opening_bracket, closing_bracket, opening, closing, eval, to_read_type(obj));
    return obj;
}

object* alloc_read_entry(memory_space* memory, char atomic, object* name, object* procedure) {
    object* obj = alloc_object(memory, read_entry_size());
    init_read_entry(memory->location, atomic, name, procedure, to_read_entry(obj));
    return obj;
}

object* alloc_read_table(
    memory_space* memory,
    object* whitespace,
    object* bracket_types,
    char key,
    object* entries) {
    bytecount bracket_count = sequence_length(bracket_types);
    char opening[bracket_count+1];
    char closing[bracket_count+1];
    for (bytecount n = 0; n < bracket_count; n++) {
        object* type = array_nth(n, bracket_types);
        opening[n] = read_type_opening_bracket(type);
        closing[n] = read_type_closing_bracket(type);
    }
    opening[bracket_count] = '\0';
    closing[bracket_count] = '\0';
    object* openstr = alloc_string(memory, opening);
    object* closestr = alloc_string(memory, closing);
    object* obj = alloc_object(memory, read_table_size());
    init_read_table(
        memory->location,
        whitespace,
        bracket_types,
        openstr,
        closestr,
        key,
        entries,
        to_read_table(obj));
    return obj;
}

object* alloc_boolean(memory_space* memory, char value) {
    object* obj = alloc_object(memory, boolean_size());
    init_boolean(memory->location, value, to_boolean(obj));
    return obj;
}

object* alloc_string_variable(memory_space* memory, int count, char** values) {
    int lengths[count];
    bytecount length = 0;
    for (int n = 0; n < count; n++) {
        lengths[n] = strlen(values[n]);
        length += lengths[n];
    }
    
    object* obj = alloc_object(memory, string_size(length));
    string* str = to_string(obj);
    init_string_base(memory->location, length, str);
    bytecount offset = 0;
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
    init_symbol(memory->location, unique, name, to_symbol(obj));
    return obj;
}

object* alloc_array_internal(memory_space* memory, bytecount length, object** values) {
    object* obj = alloc_object(memory, array_internal_size(length));
    init_array_internal(memory->location, length, values, to_array_internal(obj));
    return obj;
}

object* alloc_array_internal_with_value(memory_space* memory, bytecount length, object* value) {
    object* obj = alloc_object(memory, array_internal_size(length));
    init_array_internal_with_value(memory->location, length, value, to_array_internal(obj));
    return obj;
}

object* alloc_array_link(memory_space* memory, bytecount start, bytecount length, object* array) {
    object* obj = alloc_object(memory, array_link_size());
    init_array_link(memory->location, start, length, array, to_array_link(obj));
    return obj;
}

object* alloc_array_element(memory_space* memory, bytecount index, object* array) {
    object* obj = alloc_object(memory, array_element_size());
    init_array_element(memory->location, index, array, to_array_element(obj));
    return obj;
}

object* alloc_offset_array_link(memory_space* memory, bytecount start, object* array) {
    bytecount length = array_internal_length(array) - start;
    return alloc_array_link(memory, start, length, array);
}

object* alloc_array_1(memory_space* memory, object* a) {
    object* values[1] = {a};
    object* arr = alloc_array_internal(memory, 1, values);
    return alloc_array_link(memory, 0, 1, arr);
}

object* alloc_array_2(memory_space* memory, object* a, object* b) {
    object* values[2] = {a, b};
    object* arr = alloc_array_internal(memory, 2, values);
    return alloc_array_link(memory, 0, 2, arr);
}

object* alloc_array_3(memory_space* memory, object* a, object* b, object* c) {
    object* values[3] = {a, b, c};
    object* arr = alloc_array_internal(memory, 3, values);
    return alloc_array_link(memory, 0, 3, arr);
}

object* alloc_array_4(memory_space* memory, object* a, object* b, object* c, object* d) {
    object* values[4] = {a, b, c, d};
    object* arr = alloc_array_internal(memory, 4, values);
    return alloc_array_link(memory, 0, 4, arr);
}

object* alloc_list(memory_space* memory, object* first, object* rest) {
    object* obj = alloc_object(memory, list_size());
    init_list(memory->location, first, rest, to_list(obj));
    return obj;
}

object* alloc_binding(memory_space* memory, object* name, object* value) {
    object* obj = alloc_object(memory, binding_size());
    init_binding(memory->location, name, value, to_binding(obj));
    return obj;
}

object* alloc_environment(memory_space* memory,object* bindings) {
    object* obj = alloc_object(memory, environment_size());
    init_environment(memory->location, bindings, to_environment(obj));
    return obj;
}

object* alloc_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation) {
    object* obj = alloc_object(memory, proc_call_size());
    init_proc_call(memory->location, proc, arguments, continuation, to_proc_call(obj));
    return obj;
}

object* alloc_continuation_base(memory_space* memory, char discarding, object* call) {
    object* obj = alloc_object(memory, continuation_size());
    init_continuation(memory->location, discarding, call, to_continuation(obj));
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
    init_continuation_call(memory->location, continuation, value, to_continuation_call(obj));
    return obj;
}

object* alloc_error(memory_space* memory, object* continuation, object* message) {
    object* obj = alloc_object(memory, error_size());
    init_error(memory->location, continuation, message, to_error(obj));
    return obj;
}

object* alloc_function(memory_space* memory, object* environment, object* parameters, object* body) {
    object* obj = alloc_object(memory, function_size());
    init_function(memory->location, environment, parameters, body, to_function(obj));
    return obj;
}

object* alloc_file_stream(memory_space* memory, FILE* file) {
    object* obj = alloc_object(memory, file_stream_size());
    init_file_stream(memory->location, file, to_file_stream(obj));
    return obj;
}

object* alloc_string_stream(memory_space* memory, object* string) {
    object* obj = alloc_object(memory, string_stream_size());
    init_string_stream(memory->location, string, to_string_stream(obj));
    return obj;
}

object* alloc_terminate(memory_space* memory, int return_code) {
    object* obj = alloc_object(memory, terminate_size());
    init_terminate(memory->location, return_code, to_terminate(obj));
    return obj;
}
