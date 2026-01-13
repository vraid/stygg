#include "casting.h"

#include "../core/objects.h"
#include "../core/types.h"

syntax* to_syntax(object* obj) { return (syntax*)obj; }
read_type* to_read_type(object* obj) { return (read_type*)obj; }
read_entry* to_read_entry(object* obj) { return (read_entry*)obj; }
read_table* to_read_table(object* obj) { return (read_table*)obj; }
boolean* to_boolean(object* obj) { return (boolean*)obj; }
string* to_string(object* obj) { return (string*)obj; }
symbol* to_symbol(object* obj) { return (symbol*)obj; }
list* to_list(object* obj) { return (list*)obj; }
array_internal* to_array_internal(object* obj) { return (array_internal*)obj; }
array_link* to_array_link(object* obj) { return (array_link*)obj; }
array_element* to_array_element(object* obj) { return (array_element*)obj; }
binding* to_binding(object* obj) { return (binding*)obj; }
environment* to_environment(object* obj) { return (environment*)obj; }
primitive_procedure* to_primitiv_procedure(object* obj) { return (primitive_procedure*)obj; }
primitive_function* to_primitive_function(object* obj) { return (primitive_function*)obj; }
primitive_syntax* to_primitive_syntax(object* obj) { return (primitive_syntax*)obj; }
proc_call* to_proc_call(object* obj) { return (proc_call*)obj; }
continuation* to_continuation(object* obj) { return (continuation*)obj; }
continuation_call* to_continuation_call(object* obj) { return (continuation_call*)obj; }
error* to_error(object* obj) { return (error*)obj; }
function* to_function(object* obj) { return (function*)obj; }
file_stream* to_file_stream(object* obj) { return (file_stream*)obj; }
string_stream* to_string_stream(object* obj) { return (string_stream*)obj; }
terminate* to_terminate(object* obj) { return (terminate*)obj; }
