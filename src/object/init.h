#ifndef GUARD_OBJECT_INIT
#define GUARD_OBJECT_INIT

#include "core/objects.h"
#include "core/structs.h"
#include "core/typedef.h"
#include "memory/types.h"

void init_object(object_loc loc, object_type type, object* obj);
void init_expression(object_loc loc, bracket_type brackets, syntax_type syntax, object* value, expression* obj);
void init_read_entry(object_loc loc, char atomic, object* name, object* procedure, read_entry* obj);
void init_read_table(object_loc loc, object* entries, read_table* obj);
void init_boolean(object_loc loc, char value, boolean* obj);
void init_string_base(object_loc loc, index_t length, string_type* obj);
void init_string_data(index_t position, index_t length, char* value, string_type* obj);
void init_string(object_loc loc, index_t length, char* value, string_type* obj);
void init_symbol(object_loc loc, index_t length, char* value, symbol_type* obj);
void init_index(object_loc loc, index_t value, index_type* obj);
void init_empty_list(object_loc loc, empty_list_type* obj);
void init_array(object_loc loc, index_t length, array* obj);
void init_array_data(index_t length, object** values, array* obj);
void init_array_data_uniform(index_t length, object* value, array* obj);
void init_index_array_data(index_t length, index_t* values, index_array* obj);
void init_array_link(object_loc loc, index_t start, object* array, array_link* obj);
void init_array_element(object_loc loc, index_t index, object* array, array_element* obj);
void init_list(object_loc loc, object* first, object* rest, list_type* obj);
void init_hash_table(object_loc loc, uint shift, index_t element_count, object* arrays, hash_table* obj);
void init_assoc(object_loc loc, object* table, assoc_type* obj);
void init_set(object_loc loc, object* table, set_type* obj);
void init_index_array(object_loc loc, index_t length, index_array* obj);
void init_environment_position(object_loc loc, index_t a, index_t b, environment_position* obj);
void init_memory_request(object_loc loc, memory_size requested, object* call, memory_request* obj);
void init_lambda(object_loc loc, object* parameters, object* environment, object* body, lambda* obj);
void init_procedure(object_loc loc, char* name, procedure_signature* proc, primitive_proc* obj);
void init_function(object_loc loc, object* name, object* proc, object* type, primitive_function* obj);
void init_syntax(object_loc loc, syntax_type type, primitive_syntax* obj);
void init_transform_table(object_loc loc, char* name, transform_table* obj);
void init_procedure_call(object_loc loc, object* proc, object* arguments, object* continuation, object* on_error, proc_call* obj);
void init_cont_insert_at(object_loc loc, index_t insertion, object* call, continuation* obj);
void init_cont(object_loc loc, object* call, continuation* obj);
void init_cont_call(object_loc loc, object* continuation, object* value, continuation_call* obj);
void init_error(object_loc loc, object* continuation, object* message, error* obj);
void init_file_stream(object_loc loc, FILE* file, file_stream* obj);
void init_string_stream(object_loc loc, object* string, string_stream* obj);
void init_terminate(object_loc loc, return_code return_code, object* value, terminate* obj);

#endif
