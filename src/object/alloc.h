#ifndef GUARD_OBJECT_ALLOC
#define GUARD_OBJECT_ALLOC

#include "core/objects.h"
#include "core/typedef.h"
#include "core/structs.h"
#include "memory/types.h"

object* alloc_object(memory_space* memory, bytecount size);
object* alloc_expression(memory_space* memory, syntax_type syntax, object* value);
object* alloc_expression_with_brackets(memory_space* memory, bracket_type brackets, syntax_type syntax, object* value);
object* alloc_read_entry(memory_space* memory, char atomic, object* name, object* procedure);
object* alloc_read_table(memory_space* memory, object* entries);
object* alloc_string_variable(memory_space* memory, uint count, char** values);
object* alloc_string(memory_space* memory, char* value);
object* alloc_string_2(memory_space* memory, char* a, char* b);
object* alloc_string_3(memory_space* memory, char* a, char* b, char* c);
object* alloc_string_4(memory_space* memory, char* a, char* b, char* c, char* d);
object* alloc_string_5(memory_space* memory, char* a, char* b, char* c, char* d, char* e);
object* alloc_symbol(memory_space* memory, char* value);
object* alloc_symbol_2(memory_space* memory, char* a, char* b);
object* alloc_index(memory_space* memory, index_t value);
object* alloc_array_uninitialised(memory_space* memory, index_t length);
object* alloc_array(memory_space* memory, index_t length, object** values);
object* alloc_array_1(memory_space* space, object* a);
object* alloc_array_2(memory_space* space, object* a, object* b);
object* alloc_array_3(memory_space* space, object* a, object* b, object* c);
object* alloc_array_4(memory_space* space, object* a, object* b, object* c, object* d);
object* alloc_array_5(memory_space* space, object* a, object* b, object* c, object* d, object* e);
object* alloc_array_with_value(memory_space* memory, index_t length, object* value);
object* alloc_array_link(memory_space* memory, index_t start, object* array);
object* alloc_list(memory_space* memory, object* first, object* rest);
object* alloc_hash_table(memory_space* memory, uint shift, index_t element_count, object* arrays);
object* alloc_assoc(memory_space* memory, object* table);
object* alloc_set(memory_space* memory, object* table);
object* alloc_index_array(memory_space* memory, index_t length, index_t* values);
object* alloc_indices_1(memory_space* memory, index_t a);
object* alloc_indices_2(memory_space* memory, index_t a, index_t b);
object* alloc_environment_position(memory_space* memory, index_t a, index_t b);
object* alloc_lambda(memory_space* memory, object* parameters, object* environment, object* body);
object* alloc_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation, object* on_error);
object* alloc_cont(memory_space* memory, object* call);
object* alloc_cont_insert_at(memory_space* memory, index_t insertion, object* call);
object* alloc_cont_call(memory_space* memory, object* continuation, object* value);
object* alloc_cont_proc_call(memory_space* memory, object* proc, object* arguments, object* continuation, object* on_error);
object* alloc_proc_call_discarding(memory_space* memory, defs* def, object* proc, object* arguments, object* continuation, object* on_error);
object* alloc_cont_proc_call_discarding(memory_space* memory, defs* def, object* proc, object* arguments, object* continuation, object* on_error);
object* alloc_error(memory_space* memory, object* continuation, object* message);
object* alloc_memory_request(memory_space* memory, memory_size requested, object* call);
object* alloc_primitive_function(memory_space* memory, object* name, object* proc, object* type);
object* alloc_file_stream(memory_space* memory, FILE* file);
object* alloc_string_stream(memory_space* memory, object* string);
object* alloc_terminate(memory_space* memory, return_code return_code, object* value);

object* alloc_type_variable_expr(memory_space* memory, object* variable);
object* alloc_type_tag_expr(memory_space* memory, object* tag);
object* alloc_type_constructor_expr(memory_space* memory, object* tag, object* params);
object* alloc_type_scheme_expr(memory_space* memory, object* quantifiers, object* type);

#endif
