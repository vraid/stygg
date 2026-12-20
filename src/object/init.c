#include "init.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "collection/array.h"
#include "collection/index-array.h"

#include <string.h>

void init_object(object_loc loc, object_type type, object* obj) {
    obj->loc = loc;
    obj->type = type;
    obj->forward_reference = NULL;
}

void init_expression(object_loc loc, bracket_type brackets, syntax_type syntax, object* value, expression* obj) {
    init_object(loc, type_expression, (object*)obj);
    obj->brackets = brackets;
    obj->syntax = syntax;
    obj->value = value;
}

void init_read_entry(object_loc loc, char atomic, object* name, object* procedure, read_entry* obj) {
    init_object(loc, type_read_entry, (object*)obj);
    obj->atomic = atomic;
    obj->name = name;
    obj->procedure = procedure;
}

void init_read_table(object_loc loc, object* entries, read_table* obj) {
    init_object(loc, type_read_table, (object*)obj);
    obj->entries = entries;
}

void init_boolean(object_loc loc, char value, boolean* obj) {
    init_object(loc, type_boolean, (object*)obj);
    obj->value = value;
}

void init_string_base(object_loc loc, index_t length, string_type* obj) {
    init_object(loc, type_string, (object*)obj);
    obj->length = length;
    char* data = (char*)obj + sizeof(string_type);
    data[length] = '\0';
}

void init_string_data(index_t position, index_t length, char* value, string_type* obj) {
    char* data = (char*)obj + sizeof(string_type) + position;
    memcpy(data, value, length);
}

void init_string(object_loc loc, index_t length, char* value, string_type* obj) {
    init_string_base(loc, length, obj);
    init_string_data(0, length, value, obj);
}

void init_symbol(object_loc loc, index_t length, char* value, symbol_type* obj) {
    init_string(loc, length, value, (string_type*)obj);
    obj->object.type = type_symbol;
}

void init_index(object_loc loc, index_t value, index_type* obj) {
    init_object(loc, type_index, (object*)obj);
    obj->value = value;
}

void init_empty_list(object_loc loc, empty_list_type* obj) {
    init_object(loc, type_empty_list, (object*)obj);
}

void init_array(object_loc loc, index_t length, array* obj) {
    init_object(loc, type_array, (object*)obj);
    obj->length = length;
}

void init_array_data(index_t length, object** values, array* obj) {
    memcpy(array_data((object*)obj), values, length * sizeof(object*));
}

void init_array_data_uniform(index_t length, object* value, array* obj) {
    object** data = array_data((object*)obj);
    for (index_t n = 0; n < length; n++) {
        data[n] = value;
    }
}

void init_index_array_data(index_t length, index_t* values, index_array* obj) {
    memcpy(index_array_data((object*)obj), values, length * sizeof(index_t));
}

void init_array_link(object_loc loc, index_t start, object* array, array_link* obj) {
    init_object(loc, type_array_link, (object*)obj);
    obj->start = start;
    obj->length = array_length(array) - start;
    obj->array = array;
}

void init_array_element(object_loc loc, index_t index, object* array, array_element* obj) {
    init_object(loc, type_array_element, (object*)obj);
    obj->index = index;
    obj->array = array;
}

void init_list(object_loc loc, object* first, object* rest, list_type* obj) {
    init_object(loc, type_list, (object*)obj);
    obj->first = first;
    obj->rest = rest;
}

void init_hash_table(object_loc loc, uint shift, index_t element_count, object* arrays, hash_table* obj) {
    init_object(loc, type_hash_table, (object*)obj);
    obj->shift = shift;
    obj->element_count = element_count;
    obj->arrays = arrays;
}

void init_assoc(object_loc loc, object* table, assoc_type* obj) {
    init_object(loc, type_assoc, (object*)obj);
    obj->table = table;
}

void init_set(object_loc loc, object* table, set_type* obj) {
    init_object(loc, type_set, (object*)obj);
    obj->table = table;
}

void init_index_array(object_loc loc, index_t length, index_array* obj) {
    init_object(loc, type_index_array, (object*)obj);
    obj->length = length;
    memset(((char*)obj) + sizeof(index_array), 0, length * sizeof(index_t));
}

void init_environment_position(object_loc loc, index_t a, index_t b, environment_position* obj) {
    init_object(loc, type_environment_position, (object*)obj);
    obj->a = a;
    obj->b = b;
}

void init_memory_request(object_loc loc, memory_size requested, object* call, memory_request* obj) {
    init_object(loc, type_memory_request, (object*)obj);
    obj->requested = requested;
    obj->call = call;
}

void init_lambda(object_loc loc, object* parameters, object* environment, object* body, lambda* obj) {
    init_object(loc, type_lambda, (object*)obj);
    obj->parameters = parameters;
    obj->environment = environment;
    obj->body = body;
}

void init_procedure(object_loc loc, char* name, procedure_signature* proc, primitive_proc* obj) {
    init_object(loc, type_primitive_proc, (object*)obj);
    obj->name = name;
    obj->proc = proc;
}

void init_function(object_loc loc, object* name, object* proc, object* type, primitive_function* obj) {
    init_object(loc, type_primitive_function, (object*)obj);
    obj->name = name;
    obj->procedure = proc;
    obj->type = type;
}

void init_syntax(object_loc loc, syntax_type type, primitive_syntax* obj) {
    init_object(loc, type_primitive_syntax, (object*)obj);
    obj->type = type;
}

void init_transform_table(object_loc loc, char* name, transform_table* obj) {
    init_object(loc, type_transform_table, (object*)obj);
    obj->name = name;
}

void init_procedure_call(object_loc loc, object* proc, object* arguments, object* continuation, object* on_error, proc_call* obj) {
    init_object(loc, type_proc_call, (object*)obj);
    obj->proc = proc;
    obj->arguments = arguments;
    obj->continuation = continuation;
    obj->on_error = on_error;
}

void init_cont_insert_at(object_loc loc, index_t insertion, object* call, continuation* obj) {
    init_object(loc, type_continuation, (object*)obj);
    obj->insertion = insertion;
    obj->call = call;
}

void init_cont(object_loc loc, object* call, continuation* obj) {
    init_cont_insert_at(loc, 0, call, obj);
}

void init_cont_call(object_loc loc, object* continuation, object* value, continuation_call* obj) {
    init_object(loc, type_continuation_call, (object*)obj);
    obj->continuation = continuation;
    obj->value = value;
}

void init_error(object_loc loc, object* continuation, object* message, error* obj) {
    init_object(loc, type_error, (object*)obj);
    obj->continuation = continuation;
    obj->message = message;
}

void init_file_stream(object_loc loc, FILE* file, file_stream* obj) {
    init_object(loc, type_file_stream, (object*)obj);
    obj->file = file;
    obj->position = 0;
    obj->last_read_char = 0;
}

void init_string_stream(object_loc loc, object* string, string_stream* obj) {
    init_object(loc, type_string_stream, (object*)obj);
    obj->string = string;
    obj->position = 0;
}

void init_terminate(object_loc loc, return_code return_code, object* value, terminate* obj) {
    init_object(loc, type_terminate, (object*)obj);
    obj->return_code = return_code;
    obj->value = value;
}
