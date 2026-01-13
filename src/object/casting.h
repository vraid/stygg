#ifndef GUARD_OBJECT_CASTING
#define GUARD_OBJECT_CASTING

#include "../core/objects.h"
#include "../core/types.h"

syntax* to_syntax(object* obj);
read_type* to_read_type(object* obj);
read_entry* to_read_entry(object* obj);
read_table* to_read_table(object* obj);
boolean* to_boolean(object* obj);
string* to_string(object* obj);
symbol* to_symbol(object* obj);
list* to_list(object* obj);
array_internal* to_array_internal(object* obj);
array_link* to_array_link(object* obj);
array_element* to_array_element(object* obj);
binding* to_binding(object* obj);
environment* to_environment(object* obj);
primitive_procedure* to_primitiv_procedure(object* obj);
primitive_function* to_primitive_function(object* obj);
primitive_syntax* to_primitive_syntax(object* obj);
proc_call* to_proc_call(object* obj);
continuation* to_continuation(object* obj);
continuation_call* to_continuation_call(object* obj);
error* to_error(object* obj);
function* to_function(object* obj);
file_stream* to_file_stream(object* obj);
string_stream* to_string_stream(object* obj);
terminate* to_terminate(object* obj);

#endif
