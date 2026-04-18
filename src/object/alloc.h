#ifndef GUARD_OBJECT_ALLOC
#define GUARD_OBJECT_ALLOC

#include "core/objects.h"
#include "core/typedef.h"
#include "core/structs.h"
#include "memory/types.h"

object* alloc_object(memory_space* memory, bytecount size);
object* alloc_expression(memory_space* memory, bracket_type brackets, syntax_type syntax, object* type, object* value);
object* alloc_read_entry(memory_space* memory, char atomic, object* name, object* procedure);
object* alloc_read_table(memory_space* memory, object* entries);
object* alloc_string_variable(memory_space* memory, int count, char** values);
object* alloc_string(memory_space* memory, char* value);
object* alloc_string_2(memory_space* memory, char* a, char* b);
object* alloc_string_3(memory_space* memory, char* a, char* b, char* c);
object* alloc_string_4(memory_space* memory, char* a, char* b, char* c, char* d);
object* alloc_string_5(memory_space* memory, char* a, char* b, char* c, char* d, char* e);
object* alloc_symbol(memory_space* memory, char unique, object* name);
object* alloc_index(memory_space* memory, index_t value);
object* alloc_array_internal_uninitialized(memory_space* memory, index_t length);
object* alloc_array_internal(memory_space* memory, index_t length, object** values);
object* alloc_array_internal_with_value(memory_space* memory, index_t length, object* value);
object* alloc_array_link(memory_space* memory, index_t start, index_t length, object* array);
object* alloc_array_element(memory_space* memory, index_t index, object* array);
object* alloc_offset_array_link(memory_space* memory, index_t start, object* array);
object* alloc_list(memory_space* memory, object* first, object* rest);
object* alloc_set(memory_space* memory, object* array);
object* alloc_binding(memory_space* memory, object* name, object* value);
object* alloc_environment(memory_space* memory, object* bindings);
object* alloc_environment_position(memory_space* memory, int index);
object* alloc_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation);
object* alloc_continuation_base(memory_space* memory, char discarding, object* call);
object* alloc_continuation(memory_space* memory, object* call);
object* alloc_discarding_continuation(memory_space* memory, object* call);
object* alloc_continuation_call(memory_space* memory, object* continuation, object* value);
object* alloc_error(memory_space* memory, object* continuation, object* message);
object* alloc_primitive_function(memory_space* memory, object* proc);
object* alloc_function(memory_space* memory, object* environment, object* parameters, object* body);
object* alloc_file_stream(memory_space* memory, FILE* file);
object* alloc_string_stream(memory_space* memory, object* string);
object* alloc_terminate(memory_space* memory, return_code return_code, object* value);
object* alloc_typesystem_primitive(memory_space* memory, typesystem_primitive_type type);
object* alloc_typesystem_or(memory_space* memory, object* values);

#endif
