#include "init.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "sequence/array.h"
#include "util/ignore.h"

#include <string.h>

static memory_size default_proc_memory_req(memory* mem, def* def, object* args) {
    ignore_2(mem, args);
    return default_memory_req(def);
}

void init_object(object_loc loc, object_type type, object* obj) {
    obj->loc = loc;
    obj->type = type;
    obj->forward_reference = NULL;
}

void init_expression(object_loc loc, bracket_type brackets, syntax_type syntax, object* type, object* value, expression* obj) {
    init_object(loc, type_expression, (object*)obj);
    obj->brackets = brackets;
    obj->syntax = syntax;
    obj->type = type;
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
    data[obj->length] = '\0';
}

void init_string_data(index_t position, index_t length, char* value, string_type* obj) {
    char* data = (char*)obj + sizeof(string_type) + position;
    memcpy(data, value, length);
}

void init_string(object_loc loc, index_t length, char* value, string_type* obj) {
    init_string_base(loc, length, obj);
    init_string_data(0, length, value, obj);
}

void init_symbol(object_loc loc, char unique, object* name, symbol_type* obj) {
    init_object(loc, type_symbol, (object*)obj);
    obj->unique = unique;
    obj->name = name;
}

void init_index(object_loc loc, index_t value, index_type* obj) {
    init_object(loc, type_index, (object*)obj);
    obj->value = value;
}

void init_empty_list(object_loc loc, empty_list_type* obj) {
    init_object(loc, type_empty_list, (object*)obj);
}

void init_array_internal(object_loc loc, index_t length, object** values, array_internal* obj) {
    init_object(loc, type_array_internal, (object*)obj);
    obj->length = length;
    memcpy(array_internal_data((object*)obj), values, length * sizeof(object*));
}

void init_array_internal_with_value(object_loc loc, index_t length, object* value, array_internal* obj) {
    init_object(loc, type_array_internal, (object*)obj);
    obj->length = length;
    object** data = array_internal_data((object*)obj);
    for (index_t n = 0; n < length; n++) {
        data[n] = value;
    }
}

void init_array_link(object_loc loc, index_t start, index_t length, object* array, array_link* obj) {
    init_object(loc, type_array_link, (object*)obj);
    obj->start = start;
    obj->length = length;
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

void init_set(object_loc loc, object* array, set_type* obj) {
    init_object(loc, type_set, (object*)obj);
    obj->array = array;
}

void init_binding(object_loc loc, object* name, object* value, binding* obj) {
    init_object(loc, type_binding, (object*)obj);
    obj->name = name;
    obj->value = value;
}

void init_environment(object_loc loc, object* bindings, environment* obj) {
    init_object(loc, type_environment, (object*)obj);
    obj->bindings = bindings;
}

void init_environment_position(object_loc loc, int index, environment_position* obj) {
    init_object(loc, type_environment_position, (object*)obj);
    obj->index = index;
}

void init_primitive_proc(object_loc loc, procedure_signature* proc, primitive_proc* obj) {
    init_object(loc, type_primitive_proc, (object*)obj);
    obj->proc = proc;
    obj->memory_req = &default_proc_memory_req;
}

void init_primitive_proc_with_memory_req(
    object_loc loc,
    procedure_signature* proc,
    memory_req_signature* memory_req,
    primitive_proc* obj)
{
    init_primitive_proc(loc, proc, obj);
    obj->memory_req = memory_req;
}

void init_primitive_function(object_loc loc, object* proc, primitive_function* obj) {
    init_object(loc, type_primitive_function, (object*)obj);
    obj->procedure = proc;
}

void init_primitive_syntax(object_loc loc, syntax_type type, primitive_syntax* obj) {
    init_object(loc, type_primitive_syntax, (object*)obj);
    obj->type = type;
}

void init_transform_table(object_loc loc, phase_type phase, transform_table* obj) {
    init_object(loc, type_transform_table, (object*)obj);
    obj->phase = phase;
}

void init_proc_call(object_loc loc, object* proc, object* arguments, object* continuation, proc_call* obj) {
    init_object(loc, type_proc_call, (object*)obj);
    obj->proc = proc;
    obj->arguments = arguments;
    obj->continuation = continuation;
}

void init_continuation(object_loc loc, char discarding, object* call, continuation* obj) {
    init_object(loc, type_continuation, (object*)obj);
    obj->discarding = discarding;
    obj->call = call;
}

void init_continuation_call(object_loc loc, object* continuation, object* value, continuation_call* obj) {
    init_object(loc, type_continuation_call, (object*)obj);
    obj->continuation = continuation;
    obj->value = value;
}

void init_error(object_loc loc, object* continuation, object* message, error* obj) {
    init_object(loc, type_error, (object*)obj);
    obj->continuation = continuation;
    obj->message = message;
}

void init_function(object_loc loc, object* environment, object* parameters, object* body, function* obj) {
    init_object(loc, type_function, (object*)obj);
    obj->environment = environment;
    obj->parameters = parameters;
    obj->body = body;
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

void init_type_object(object_loc loc, type_object* obj) {
    init_object(loc, type_type_object, (object*)obj);
}

void init_typesystem_expression(object_loc loc, object* value, type_object* obj) {
    init_type_object(loc, obj);
    obj->type = typesystem_expression;
    obj->data.type_expression.value = value;
}

void init_typesystem_primitive(object_loc loc, typesystem_primitive_type type, type_object* obj) {
    init_type_object(loc, obj);
    obj->type = typesystem_primitive;
    obj->data.type_primitive.type = type;
}

void init_typesystem_or(object_loc loc, object* values, type_object* obj) {
    init_type_object(loc, obj);
    obj->type = typesystem_or;
    obj->data.type_or.values = values;
}
