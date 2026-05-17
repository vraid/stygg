#ifndef GUARD_CORE_OBJECTS
#define GUARD_CORE_OBJECTS

typedef enum {
    type_none,
    type_expression,
    type_type_object,
    type_read_entry,
    type_read_table,
    type_boolean,
    type_string,
    type_symbol,
    type_empty_list,
    type_index,
    type_list,
    type_array_internal,
    type_array_link,
    type_array_element,
    type_set,
    type_binding,
    type_environment,
    type_environment_position,
    type_primitive_proc,
    type_primitive_function,
    type_primitive_syntax,
    type_transform_table,
    type_proc_call,
    type_continuation,
    type_continuation_call,
    type_error,
    type_function,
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

typedef struct object {
    object_type type;
    object_loc loc;
    struct object* forward_reference;
} object;

#endif
