#ifndef GUARD_OBJECT_CASTING
#define GUARD_OBJECT_CASTING

#include "core/objects.h"
#include "core/structs.h"

expression* to_expression(object* obj);
read_entry* to_read_entry(object* obj);
read_table* to_read_table(object* obj);
boolean* to_boolean(object* obj);
string_type* to_string(object* obj);
symbol_type* to_symbol(object* obj);
index_type* to_index(object* obj);
list_type* to_list(object* obj);
array* to_array(object* obj);
array_link* to_array_link(object* obj);
array_element* to_array_element(object* obj);
hash_table* to_hash_table(object* obj);
set_type* to_set(object* obj);
assoc_type* to_assoc(object* obj);
environment* to_environment(object* obj);
environment_position* to_environment_position(object* obj);
memory_request* to_memory_request(object* obj);
primitive_proc* to_primitive_proc(object* obj);
primitive_function* to_primitive_function(object* obj);
primitive_syntax* to_primitive_syntax(object* obj);
transform_table* to_transform_table(object* obj);
proc_call* to_proc_call(object* obj);
continuation* to_continuation(object* obj);
continuation_call* to_continuation_call(object* obj);
error* to_error(object* obj);
lambda* to_lambda(object* obj);
file_stream* to_file_stream(object* obj);
string_stream* to_string_stream(object* obj);
terminate* to_terminate(object* obj);

#endif
