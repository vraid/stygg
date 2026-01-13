#ifndef GUARD_OBJECT_ALLOC
#define GUARD_OBJECT_ALLOC

#include "../core/memory.h"
#include "../core/objects.h"
#include "../core/types.h"

object* alloc_object(memory_space* memory, bytecount size);
object* alloc_syntax(memory_space* memory, object* read_type, object* value);
object* alloc_read_type(
    memory_space* memory,
    char atomic,
    char opening_bracket,
    char closing_bracket,
    object* eval);
object* alloc_read_entry(memory_space* memory, char atomic, object* name, object* procedure);
object* alloc_read_table(
    memory_space* memory,
    object* whitespace,
    object* bracket_types,
    char key,
    object* entries);
object* alloc_boolean(memory_space* memory, char value);
object* alloc_string_variable(memory_space* memory, int count, char** values);
object* alloc_string(memory_space* memory, char* value);
object* alloc_string_2(memory_space* memory, char* a, char* b);
object* alloc_string_3(memory_space* memory, char* a, char* b, char* c);
object* alloc_string_4(memory_space* memory, char* a, char* b, char* c, char* d);
object* alloc_string_5(memory_space* memory, char* a, char* b, char* c, char* d, char* e);
object* alloc_symbol(memory_space* memory, char unique, object* name);
object* alloc_array_internal(memory_space* memory, bytecount length, object** values);
object* alloc_array_internal_with_value(memory_space* memory, bytecount length, object* value);
object* alloc_array_link(memory_space* memory, bytecount start, bytecount length, object* array);
object* alloc_array_element(memory_space* memory, bytecount index, object* array);
object* alloc_offset_array_link(memory_space* memory, bytecount start, object* array);
object* alloc_array_1(memory_space* memory, object* a);
object* alloc_array_2(memory_space* memory, object* a, object* b);
object* alloc_array_3(memory_space* memory, object* a, object* b, object* c);
object* alloc_array_4(memory_space* memory, object* a, object* b, object* c, object* d);
object* alloc_list(memory_space* memory, object* first, object* rest);
object* alloc_binding(memory_space* memory, object* name, object* value);
object* alloc_environment(memory_space* memory, object* bindings);
object* alloc_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation);
object* alloc_continuation_base(memory_space* memory, char discarding, object* call);
object* alloc_continuation(memory_space* memory, object* call);
object* alloc_discarding_continuation(memory_space* memory, object* call);
object* alloc_continuation_call(memory_space* memory, object* continuation, object* value);
object* alloc_error(memory_space* memory, object* continuation, object* message);
object* alloc_function(memory_space* memory, object* environment, object* parameters, object* body);
object* alloc_file_stream(memory_space* memory, FILE* file);
object* alloc_string_stream(memory_space* memory, object* string);
object* alloc_terminate(memory_space* memory, int return_code);


#endif
