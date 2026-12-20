#include "size.h"

#include "core/objects.h"
#include "core/typedef.h"
#include "core/structs.h"
#include "memory/types.h"
#include "object/casting.h"

bytecount expression_size() { return sizeof(expression); }
bytecount read_entry_size() { return sizeof(read_entry); }
bytecount read_table_size() { return sizeof(read_table); }
bytecount boolean_size() { return sizeof(boolean); }
bytecount string_size(index_t length) { return sizeof(string_type) + sizeof(char) * (length + 1); }
bytecount symbol_size(index_t length) { return sizeof(symbol_type) + sizeof(char) * (length + 1); }
bytecount index_size() { return sizeof(index_type); }
bytecount array_size(index_t length) { return sizeof(array) + sizeof(object*) * length; }
bytecount array_link_size() { return sizeof(array_link); }
bytecount array_element_size() { return sizeof(array_element); }
bytecount list_size() { return sizeof(list_type); }
bytecount hash_table_size() { return sizeof(hash_table); }
bytecount assoc_size() { return sizeof(assoc_type); }
bytecount set_size() { return sizeof(set_type); }
bytecount index_array_size(index_t length) { return sizeof(index_array) + sizeof(index_t) * length; }
bytecount environment_position_size() { return sizeof(environment_position); }
bytecount memory_request_size() { return sizeof(memory_request); }
bytecount proc_size() { return sizeof(primitive_proc); }
bytecount function_size() { return sizeof(primitive_function); }
bytecount syntax_size() { return sizeof(primitive_syntax); }
bytecount transform_table_size() { return sizeof(transform_table); }
bytecount proc_call_size() { return sizeof(proc_call); }
bytecount continuation_size() { return sizeof(continuation); }
bytecount continuation_call_size() { return sizeof(continuation_call); }
bytecount error_size() { return sizeof(error); }
bytecount lambda_size() { return sizeof(lambda); }
bytecount file_stream_size() { return sizeof(file_stream); }
bytecount string_stream_size() { return sizeof(string_stream); }
bytecount terminate_size() { return sizeof(terminate); }

bytecount object_size(object* obj) {
    switch (obj->type) {
        case type_expression: return expression_size();
        case type_read_entry: return read_entry_size();
        case type_read_table: return read_table_size();
        case type_boolean: return boolean_size();
        case type_string: return string_size(to_string(obj)->length);
        case type_symbol: return symbol_size(to_symbol(obj)->length);
        case type_index: return index_size();
        case type_array: return array_size(to_array(obj)->length);
        case type_array_link: return array_link_size();
        case type_array_element: return array_element_size();
        case type_list: return list_size();
        case type_hash_table: return hash_table_size();
        case type_assoc: return assoc_size();
        case type_set: return set_size();
        case type_index_array: return index_array_size(to_index_array(obj)->length);
        case type_environment_position: return environment_position_size();
        case type_memory_request: return memory_request_size();
        case type_primitive_proc: return proc_size();
        case type_primitive_function: return function_size();
        case type_primitive_syntax: return syntax_size();
        case type_transform_table: return transform_table_size();
        case type_proc_call: return proc_call_size();
        case type_continuation: return continuation_size();
        case type_continuation_call: return continuation_call_size();
        case type_error: return error_size();
        case type_lambda: return lambda_size();
        case type_file_stream: return file_stream_size();
        case type_string_stream: return string_stream_size();
        case type_terminate: return terminate_size();
        case type_empty_list:
        case type_none:
        case type_count: {}
    }
    return sizeof(object);
}
