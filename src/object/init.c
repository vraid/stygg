#include "init.h"

#include <string.h>

#include "../core/input.h"
#include "../core/objects.h"
#include "../core/types.h"
#include "../sequence/array.h"

void init_object(object_location location, object_type type, object* obj) {
    obj->location = location;
    obj->type = type;
    obj->forward_reference = NULL;
}

void init_syntax(object_location location, object* read_type, object* value, syntax* obj) {
    init_object(location, type_syntax, (object*)obj);
    obj->read_type = read_type;
    obj->value = value;
}

void init_read_type(
    object_location location, 
    char atomic,
    char opening_bracket,
    char closing_bracket,
    object* opening_string,
    object* closing_string,
    object* eval,
    read_type* obj) {
    init_object(location, type_read_type, (object*)obj);
    obj->atomic = atomic;
    obj->opening_bracket = opening_bracket;
    obj->closing_bracket = closing_bracket;
    obj->opening_string = opening_string;
    obj->closing_string = closing_string;
    obj->eval = eval;
}

void init_read_entry(object_location location, char atomic, object* name, object* procedure, read_entry* obj) {
    init_object(location, type_read_entry, (object*)obj);
    obj->atomic = atomic;
    obj->name = name;
    obj->procedure = procedure;
}

void init_read_table(
    object_location location, 
    object* whitespace,
    object* bracket_types,
    object* opening_brackets,
    object* closing_brackets,
    char key,
    object* entries,
    read_table* obj) {
    init_object(location, type_read_table, (object*)obj);
    obj->whitespace = whitespace;
    obj->bracket_types = bracket_types,
    obj->opening_brackets = opening_brackets;
    obj->closing_brackets = closing_brackets;
    obj->key = key;
    obj->entries = entries;
}

void init_boolean(object_location location, char value, boolean* obj) {
    init_object(location, type_boolean, (object*)obj);
    obj->value = value;
}

void init_string_base(object_location location, bytecount length, string* obj) {
    init_object(location, type_string, (object*)obj);
    obj->length = length;
    char* data = (char*)obj + sizeof(string);
    data[obj->length] = '\0';
}

void init_string_data(bytecount position, bytecount length, char* value, string* obj) {
    char* data = (char*)obj + sizeof(string) + position;
    memcpy(data, value, length);
}

void init_string(object_location location, bytecount length, char* value, string* obj) {
    init_string_base(location, length, obj);
    init_string_data(0, length, value, obj);
}

void init_symbol(object_location location, char unique, object* name, symbol* obj) {
    init_object(location, type_symbol, (object*)obj);
    obj->unique = unique;
    obj->name = name;
}

void init_empty(object_location location, empty* obj) {
    init_object(location, type_empty, (object*)obj);
}

void init_array_internal(object_location location, bytecount length, object** values, array_internal* obj) {
    init_object(location, type_array_internal, (object*)obj);
    obj->length = length;
    memcpy(array_internal_data((object*)obj), values, length * sizeof(object*));
}

void init_array_internal_with_value(object_location location, bytecount length, object* value, array_internal* obj) {
    init_object(location, type_array_internal, (object*)obj);
    obj->length = length;
    object** data = array_internal_data((object*)obj);
    for (bytecount n = 0; n < length; n++) {
        data[n] = value;
    }
}

void init_array_link(object_location location, bytecount start, bytecount length, object* array, array_link* obj) {
    init_object(location, type_array_link, (object*)obj);
    obj->start = start;
    obj->length = length;
    obj->array = array;
}

void init_array_element(object_location location, bytecount index, object* array, array_element* obj) {
    init_object(location, type_array_element, (object*)obj);
    obj->index = index;
    obj->array = array;
}

void init_list(object_location location, object* first, object* rest, list* obj) {
    init_object(location, type_list, (object*)obj);
    obj->first = first;
    obj->rest = rest;
}

void init_binding(object_location location, object* name, object* value, binding* obj) {
    init_object(location, type_binding, (object*)obj);
    obj->name = name;
    obj->value = value;
}

void init_environment(object_location location, object* bindings, environment* obj) {
    init_object(location, type_environment, (object*)obj);
    obj->bindings = bindings;
}

void init_primitive_procedure(object_location location, procedure_signature* proc, primitive_procedure* obj) {
    init_object(location, type_primitive_procedure, (object*)obj);
    obj->proc = proc;
}

void init_primitive_function(object_location location, object* proc, primitive_function* obj) {
    init_object(location, type_primitive_function, (object*)obj);
    obj->procedure = proc;
}

void init_primitive_syntax(object_location location, object* proc, primitive_syntax* obj) {
    init_object(location, type_primitive_syntax, (object*)obj);
    obj->procedure = proc;
}

void init_primitive_syntax_and_procedure(object_location location, procedure_signature* proc, syntax_struct* obj) {
    init_primitive_procedure(location, proc, &obj->proc);
    init_primitive_syntax(location, (object*)&obj->proc, &obj->syntax);
}

void init_primitive_function_and_procedure(object_location location, procedure_signature* proc, function_struct* obj) {
    init_primitive_procedure(location, proc, &obj->proc);
    init_primitive_function(location, (object*)&obj->proc, &obj->function);
}

void init_proc_call(object_location location, object* proc, object* arguments, object* continuation, proc_call* obj) {
    init_object(location, type_proc_call, (object*)obj);
    obj->proc = proc;
    obj->arguments = arguments;
    obj->continuation = continuation;
}

void init_continuation(object_location location, char discarding, object* call, continuation* obj) {
    init_object(location, type_continuation, (object*)obj);
    obj->discarding = discarding;
    obj->call = call;
}

void init_continuation_call(object_location location, object* continuation, object* value, continuation_call* obj) {
    init_object(location, type_continuation_call, (object*)obj);
    obj->continuation = continuation;
    obj->value = value;
}

void init_error(object_location location, object* continuation, object* message, error* obj) {
    init_object(location, type_error, (object*)obj);
    obj->continuation = continuation;
    obj->message = message;
}

void init_function(object_location location, object* environment, object* parameters, object* body, function* obj) {
    init_object(location, type_function, (object*)obj);
    obj->environment = environment;
    obj->parameters = parameters;
    obj->body = body;
}

void init_file_stream(object_location location, FILE* file, file_stream* obj) {
    init_object(location, type_file_stream, (object*)obj);
    obj->file = file;
    obj->position = 0;
    obj->last_read_char = 0;
}

void init_string_stream(object_location location, object* string, string_stream* obj) {
    init_object(location, type_string_stream, (object*)obj);
    obj->string = string;
    obj->position = 0;
}

void init_terminate(object_location location, int return_code, terminate* obj) {
    init_object(location, type_terminate, (object*)obj);
    obj->return_code = return_code;
}
