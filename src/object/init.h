#ifndef GUARD_OBJECT_INIT
#define GUARD_OBJECT_INIT

#include "core/objects.h"
#include "core/structs.h"
#include "memory/types.h"

void init_object(object_loc loc, object_type type, object* obj);
void init_expression(object_loc loc, bracket_type brackets, syntax_type syntax, object* type, object* value, expression* obj);
void init_read_entry(object_loc loc, char atomic, object* name, object* procedure, read_entry* obj);
void init_read_table(object_loc loc, object* entries, read_table* obj);
void init_boolean(object_loc loc, char value, boolean* obj);
void init_string_base(object_loc loc, index_t length, string_type* obj);
void init_string_data(index_t position, index_t length, char* value, string_type* obj);
void init_string(object_loc loc, index_t length, char* value, string_type* obj);
void init_symbol(object_loc loc, char unique, object* name, symbol_type* obj);
void init_index(object_loc loc, index_t value, index_type* obj);
void init_empty_list(object_loc loc, empty_list_type* obj);
void init_array_internal(object_loc loc, index_t length, object** values, array_internal* obj);
void init_array_internal_with_value(object_loc loc, index_t length, object* value, array_internal* obj);
void init_array_link(object_loc loc, index_t start, index_t length, object* array, array_link* obj);
void init_array_element(object_loc loc, index_t index, object* array, array_element* obj);
void init_list(object_loc loc, object* first, object* rest, list_type* obj);
void init_set(object_loc loc, object* array, set_type* obj);
void init_binding(object_loc loc, object* name, object* value, binding* obj);
void init_environment(object_loc loc, object* bindings, environment* obj);
void init_environment_position(object_loc loc, int index, environment_position* obj);
void init_primitive_proc(object_loc loc, procedure_signature* proc, primitive_proc* obj);
void init_primitive_proc_with_memory_req(
    object_loc loc,
    procedure_signature* proc,
    memory_req_signature* memory_req,
    primitive_proc* obj);
void init_primitive_function(object_loc loc, object* proc, primitive_function* obj);
void init_primitive_syntax(object_loc loc, syntax_type type, primitive_syntax* obj);
void init_transform_table(object_loc loc, phase_type phase, transform_table* obj);
void init_proc_call(object_loc loc, object* proc, object* arguments, object* continuation, proc_call* obj);
void init_continuation(object_loc loc, char discarding, object* call, continuation* obj);
void init_continuation_call(object_loc loc, object* continuation, object* value, continuation_call* obj);
void init_error(object_loc loc, object* continuation, object* message, error* obj);
void init_function(object_loc loc, object* environment, object* parameters, object* body, function* obj);
void init_file_stream(object_loc loc, FILE* file, file_stream* obj);
void init_string_stream(object_loc loc, object* string, string_stream* obj);
void init_terminate(object_loc loc, return_code return_code, object* value, terminate* obj);
void init_type_object(object_loc loc, type_object* obj);
void init_typesystem_expression(object_loc loc, object* value, type_object* obj);
void init_typesystem_primitive(object_loc loc, typesystem_primitive_type type, type_object* obj);
void init_typesystem_or(object_loc loc, object* values, type_object* obj);

#endif
