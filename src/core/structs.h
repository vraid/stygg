#ifndef GUARD_CORE_STRUCTS
#define GUARD_CORE_STRUCTS

#include "core/objects.h"
#include "core/syntax.h"
#include "core/typedef.h"
#include "core/types.h"

#include <stddef.h>
#include <stdio.h>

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

struct def;
struct memory;
struct memory_size;

typedef object* (procedure_signature)(struct memory*, struct def*, object*, object*);
typedef struct memory_size (memory_req_signature)(struct memory*, struct def*, object*);

typedef struct expression {
    object object;
    bracket_type brackets;
    syntax_type syntax;
    object* type;
    object* value;
} expression;

typedef struct type_object {
    object object;
    typesystem_type type;
    union {
        struct {
            object* value;
        } type_expression;
        struct {
            typesystem_primitive_type type;
        } type_primitive;
        struct {
            object* values;
        } type_or;
    } data;
} type_object;

typedef struct read_entry {
    object object;
    char atomic;
    object* name;
    object* procedure;
} read_entry;

typedef struct read_table {
    object object;
    object* entries;
} read_table;

typedef struct boolean {
    object object;
    char value;
} boolean;

typedef struct string_type {
    object object;
    index_t length;
} string_type;

typedef struct symbol_type {
    object object;
    char unique;
    object* name;
} symbol_type;

typedef struct empty_list_type {
    object object;
} empty_list_type;

typedef struct index_type {
    object object;
    index_t value;
} index_type;

typedef struct list_type {
    object object;
    object* first;
    object* rest;
} list_type;

typedef struct array_internal {
    object object;
    index_t length;
} array_internal;

typedef struct array_link {
    object object;
    index_t start;
    index_t length;
    object* array;
} array_link;

typedef struct array_element {
    object object;
    index_t index;
    object* array;
} array_element;

typedef struct set_type {
    object object;
    object* array;
} set_type;

typedef struct binding {
    object object;
    object* name;
    object* value;
} binding;

typedef struct environment {
    object object;
    object* bindings;
} environment;

typedef struct environment_position {
    object object;
    int index;
} environment_position;

typedef struct primitive_proc {
    object object;
    procedure_signature* proc;
    memory_req_signature* memory_req;
} primitive_proc;

typedef struct primitive_function {
    object object;
    object* procedure;
} primitive_function;

typedef struct primitive_syntax {
    object object;
    syntax_type type;
} primitive_syntax;

typedef struct transform_table {
    object object;
    phase_type phase;
    object* syntax[syntax_count];
} transform_table;

typedef struct proc_call {
    object object;
    object* proc;
    object* arguments;
    object* continuation;
} proc_call;

typedef struct continuation {
    object object;
    char discarding;
    object* call;
} continuation;

typedef struct continuation_call {
    object object;
    object* continuation;
    object* value;
} continuation_call;

typedef struct error {
    object object;
    object* continuation;
    object* message;
} error;

typedef struct function {
    object object;
    object* environment;
    object* parameters;
    object* body;
} function;

typedef struct file_stream {
    object object;
    FILE* file;
    size_t position;
	int last_read_char;
} file_stream;

typedef struct string_stream {
    object object;
    object* string;
    size_t position;
} string_stream;

typedef struct terminate {
    object object;
    return_code return_code;
    object* value;
} terminate;

#endif
