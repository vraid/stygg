#include "size.h"

#include "../core/memory.h"
#include "../core/objects.h"
#include "../core/types.h"
#include "casting.h"

bytecount syntax_size() { return sizeof(syntax); }
bytecount read_type_size() { return sizeof(read_type); }
bytecount read_entry_size() { return sizeof(read_entry); }
bytecount read_table_size() { return sizeof(read_table); }
bytecount boolean_size() { return sizeof(boolean); }
bytecount string_size(bytecount length) { return sizeof(string) + sizeof(char) * (length + 1); }
bytecount symbol_size() { return sizeof(symbol); }
bytecount array_internal_size(bytecount length) { return sizeof(array_internal) + sizeof(object*) * length; }
bytecount array_link_size() { return sizeof(array_link); }
bytecount array_element_size() { return sizeof(array_element); }
bytecount list_size() { return sizeof(list); }
bytecount binding_size() { return sizeof(binding); }
bytecount environment_size() { return sizeof(environment); }
bytecount primitive_procedure_size() { return sizeof(primitive_procedure); }
bytecount primitive_function_size() { return sizeof(primitive_function); }
bytecount primitive_syntax_size() { return sizeof(primitive_syntax); }
bytecount proc_call_size() { return sizeof(proc_call); }
bytecount continuation_size() { return sizeof(continuation); }
bytecount continuation_call_size() { return sizeof(continuation_call); }
bytecount error_size() { return sizeof(error); }
bytecount function_size() { return sizeof(function); }
bytecount file_stream_size() { return sizeof(file_stream); }
bytecount string_stream_size() { return sizeof(string_stream); }
bytecount terminate_size() { return sizeof(terminate); }

bytecount object_size(object* obj) {
    switch (obj->type) {
        case type_syntax: return syntax_size();
        case type_read_type: return read_type_size();
        case type_read_entry: return read_entry_size();
        case type_read_table: return read_table_size();
        case type_boolean: return boolean_size();
        case type_string: return string_size(to_string(obj)->length);
        case type_symbol: return symbol_size();
        case type_array_internal: return array_internal_size(to_array_internal(obj)->length);
        case type_array_link: return array_link_size();
        case type_array_element: return array_element_size();
        case type_list: return list_size();
        case type_binding: return binding_size();
        case type_environment: return environment_size();
        case type_primitive_procedure: return primitive_procedure_size();
        case type_primitive_function: return primitive_function_size();
        case type_primitive_syntax: return primitive_syntax_size();
        case type_proc_call: return proc_call_size();
        case type_continuation: return continuation_size();
        case type_continuation_call: return continuation_call_size();
        case type_error: return error_size();
        case type_function: return function_size();
        case type_file_stream: return file_stream_size();
        case type_string_stream: return string_stream_size();
        case type_terminate: return terminate_size();
        case type_empty:
        case type_none:
        case type_count: {}
    }
    return sizeof(object);
}
