#ifndef GUARD_OBJECT_INIT
#define GUARD_OBJECT_INIT

#include "../core/memory.h"
#include "../core/objects.h"
#include "../core/types.h"

void init_object(object_location location, object_type type, object* obj);
void init_syntax(object_location location, object* read_type, object* value, syntax* obj);
void init_read_type(
    object_location location, 
    char atomic,
    char opening_bracket,
    char closing_bracket,
    object* opening_string,
    object* closing_string,
    object* eval,
    read_type* obj);
void init_read_entry(object_location location, char atomic, object* name, object* procedure, read_entry* obj);
void init_read_table(
    object_location location, 
    object* whitespace,
    object* bracket_types,
    object* opening_brackets,
    object* closing_brackets,
    char key,
    object* entries,
    read_table* obj);
void init_boolean(object_location location, char value, boolean* obj);
void init_string_base(object_location location, bytecount length, string* obj);
void init_string_data(bytecount position, bytecount length, char* value, string* obj);
void init_string(object_location location, bytecount length, char* value, string* obj);
void init_symbol(object_location location, char unique, object* name, symbol* obj);
void init_empty(object_location location, empty* obj);
void init_array_internal(object_location location, bytecount length, object** values, array_internal* obj);
void init_array_internal_with_value(object_location location, bytecount length, object* value, array_internal* obj);
void init_array_link(object_location location, bytecount start, bytecount length, object* array, array_link* obj);
void init_array_element(object_location location, bytecount index, object* array, array_element* obj);
void init_list(object_location location, object* first, object* rest, list* obj);
void init_binding(object_location location, object* name, object* value, binding* obj);
void init_environment(object_location location, object* bindings, environment* obj);
void init_primitive_procedure(object_location location, procedure_signature* proc, primitive_procedure* obj);
void init_primitive_function(object_location location, object* proc, primitive_function* obj);
void init_primitive_syntax(object_location location, object* proc, primitive_syntax* obj);
void init_primitive_syntax_and_procedure(object_location location, procedure_signature* proc, syntax_struct* obj);
void init_primitive_function_and_procedure(object_location location, procedure_signature* proc, function_struct* obj);
void init_proc_call(object_location location, object* proc, object* arguments, object* continuation, proc_call* obj);
void init_continuation(object_location location, char discarding, object* call, continuation* obj);
void init_continuation_call(object_location location, object* continuation, object* value, continuation_call* obj);
void init_error(object_location location, object* continuation, object* message, error* obj);
void init_function(object_location location, object* environment, object* parameters, object* body, function* obj);
void init_file_stream(object_location location, FILE* file, file_stream* obj);
void init_string_stream(object_location location, object* string, string_stream* obj);
void init_terminate(object_location location, int return_code, terminate* obj);

#endif
