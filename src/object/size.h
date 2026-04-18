#ifndef GUARD_OBJECT_SIZE
#define GUARD_OBJECT_SIZE

#include "core/objects.h"
#include "core/typedef.h"

bytecount expression_size();
bytecount read_entry_size();
bytecount read_table_size();
bytecount boolean_size();
bytecount string_size(index_t length);
bytecount symbol_size();
bytecount index_size();
bytecount array_internal_size(index_t length);
bytecount array_link_size();
bytecount array_element_size();
bytecount list_size();
bytecount set_size();
bytecount binding_size();
bytecount environment_size();
bytecount environment_position_size();
bytecount primitive_proc_size();
bytecount primitive_function_size();
bytecount primitive_syntax_size();
bytecount transform_table_size();
bytecount proc_call_size();
bytecount continuation_size();
bytecount continuation_call_size();
bytecount error_size();
bytecount function_size();
bytecount file_stream_size();
bytecount string_stream_size();
bytecount object_size(object* obj);
bytecount terminate_size();
bytecount type_object_size();

#endif
