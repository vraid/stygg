#ifndef GUARD_CORE_OBJECT
#define GUARD_CORE_OBJECT

typedef enum {
    type_none,
    type_syntax,
    type_read_type,
    type_read_entry,
    type_read_table,
    type_boolean,
    type_string,
    type_symbol,
    type_empty,
    type_list,
    type_array_internal,
    type_array_link,
    type_array_element,
    type_binding,
    type_environment,
    type_primitive_procedure,
    type_primitive_function,
    type_primitive_syntax,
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
    location_none,
    location_stack,
    location_heap,
    location_static,
    location_moved,
    location_count} object_location;

typedef struct object {
    object_type type;
    object_location location;
    struct object* forward_reference;
} object;

#endif
