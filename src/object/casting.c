#include "casting.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"

#include <stdio.h>

void check_type(object_type expected, object* obj) {
    if (obj->type != expected) {
        printf("casting error: expected %s, got %s\n", type_name(expected), type_name(obj->type));
    }
}

expression* to_expression(object* obj) {
    check_type(type_expression, obj);
    return (expression*)obj;
}

read_entry* to_read_entry(object* obj) {
    check_type(type_read_entry, obj);
    return (read_entry*)obj;
}

read_table* to_read_table(object* obj) {
    check_type(type_read_table, obj);
    return (read_table*)obj;
}

boolean* to_boolean(object* obj) {
    check_type(type_boolean, obj);
    return (boolean*)obj;
}

string_type* to_string(object* obj) {
    check_type(type_string, obj);
    return (string_type*)obj;
}

symbol_type* to_symbol(object* obj) {
    check_type(type_symbol, obj);
    return (symbol_type*)obj;
}

index_type* to_index(object* obj) {
    check_type(type_index, obj);
    return (index_type*)obj;
}

list_type* to_list(object* obj) {
    check_type(type_list, obj);
    return (list_type*)obj;
}

array* to_array(object* obj) {
    check_type(type_array, obj);
    return (array*)obj;
}

array_link* to_array_link(object* obj) {
    check_type(type_array_link, obj);
    return (array_link*)obj;
}

array_element* to_array_element(object* obj) {
    check_type(type_array_element, obj);
    return (array_element*)obj;
}

hash_table* to_hash_table(object* obj) {
    check_type(type_hash_table, obj);
    return (hash_table*)obj;
}

set_type* to_set(object* obj) {
    check_type(type_set, obj);
    return (set_type*)obj;
}

assoc_type* to_assoc(object* obj) {
    check_type(type_assoc, obj);
    return (assoc_type*)obj;
}

environment* to_environment(object* obj) {
    check_type(type_environment, obj);
    return (environment*)obj;
}

environment_position* to_environment_position(object* obj) {
    check_type(type_environment_position, obj);
    return (environment_position*)obj;
}

memory_request* to_memory_request(object* obj) {
    check_type(type_memory_request, obj);
    return (memory_request*)obj;
}

primitive_proc* to_primitive_proc(object* obj) {
    check_type(type_primitive_proc, obj);
    return (primitive_proc*)obj;
}

primitive_function* to_primitive_function(object* obj) {
    check_type(type_primitive_function, obj);
    return (primitive_function*)obj;
}

primitive_syntax* to_primitive_syntax(object* obj) {
    check_type(type_primitive_syntax, obj);
    return (primitive_syntax*)obj;
}

transform_table* to_transform_table(object* obj) {
    check_type(type_transform_table, obj);
    return (transform_table*)obj;
}

proc_call* to_proc_call(object* obj) {
    check_type(type_proc_call, obj);
    return (proc_call*)obj;
}

continuation* to_continuation(object* obj) {
    check_type(type_continuation, obj);
    return (continuation*)obj;
}

continuation_call* to_continuation_call(object* obj) {
    check_type(type_continuation_call, obj);
    return (continuation_call*)obj;
}

error* to_error(object* obj) {
    check_type(type_error, obj);
    return (error*)obj;
}

lambda* to_lambda(object* obj) {
    check_type(type_lambda, obj);
    return (lambda*)obj;
}

file_stream* to_file_stream(object* obj) {
    check_type(type_file_stream, obj);
    return (file_stream*)obj;
}

string_stream* to_string_stream(object* obj) {
    check_type(type_string_stream, obj);
    return (string_stream*)obj;
}

terminate* to_terminate(object* obj) {
    check_type(type_terminate, obj);
    return (terminate*)obj;
}
