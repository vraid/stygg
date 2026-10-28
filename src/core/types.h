#ifndef GUARD_CORE_TYPES
#define GUARD_CORE_TYPES

typedef enum {
    type_none,
    type_expression,
    type_read_entry,
    type_read_table,
    type_boolean,
    type_string,
    type_symbol,
    type_empty_list,
    type_index,
    type_list,
    type_array,
    type_array_link,
    type_array_element,
    type_hash_table,
    type_set,
    type_assoc,
    type_environment,
    type_environment_position,
    type_memory_request,
    type_primitive_proc,
    type_primitive_function,
    type_primitive_syntax,
    type_transform_table,
    type_proc_call,
    type_continuation,
    type_continuation_call,
    type_error,
    type_lambda,
    type_file_stream,
    type_string_stream,
    type_terminate,
    type_count} object_type;

typedef enum {
    loc_none,
    loc_stack,
    loc_heap,
    loc_static,
    loc_moved,
    loc_count} object_loc;

typedef enum {
	syntax_none,
	syntax_aux,
	syntax_literal,
	syntax_variable,
	// exposed to user from here down
	syntax_symbol,
    syntax_apply,
	syntax_let,
	syntax_lambda,
	syntax_if,
	syntax_and,
	syntax_or,
	syntax_array,
	syntax_list,
	syntax_assoc,
	syntax_set,
	syntax_count} syntax_type;

typedef enum {
    phase_none,
    phase_normal,
    phase_typecheck,
    phase_eval,
    phase_count} phase_type;

typedef enum {
    bracket_none,
    bracket_round,
    bracket_square,
    bracket_curly,
    bracket_count} bracket_type;

typedef enum {
    return_code_none,
    return_code_value,
    return_code_terminate,
    return_code_count} return_code;

typedef enum {
    typesystem_primitive_none,
    typesystem_primitive_boolean,
    typesystem_primitive_string,
    typesystem_primitive_symbol,
    typesystem_primitive_type_count
} typesystem_primitive_type;

typedef enum {
    typesystem_none,
    typesystem_invalid,
    typesystem_primitive,
    typesystem_expression,
    typesystem_or,
    typesystem_type_count} typesystem_type;

typedef enum {
    logical_type_none,
    logical_type_boolean,
    logical_type_string,
    logical_type_symbol,
    logical_type_list,
    logical_type_array,
    logical_type_hash_table,
    logical_type_set,
    logical_type_assoc,
    logical_type_type,
    logical_type_count} logical_type;

#endif
