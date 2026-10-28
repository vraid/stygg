#ifndef GUARD_CORE_STRUCTS
#define GUARD_CORE_STRUCTS

#include "core/objects.h"
#include "core/syntax.h"
#include "core/typedef.h"
#include "core/types.h"

#include <stddef.h>
#include <stdio.h>

struct procmem;

// only a type placeholder, never instantiated
typedef struct defs {
    char placeholder;
} defs;

typedef struct context {
    object* call;
    object* args;
    object* cont;
} context;

typedef int (compare_func)(defs*, object*, object*);

typedef object* (procedure_signature)(struct procmem*, defs*, context*);

typedef struct expression {
    object object;
    bracket_type brackets;
    syntax_type syntax;
    object* value;
} expression;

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

typedef struct array {
    object object;
    index_t length;
} array;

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

typedef struct hash_table {
    object object;
    uint shift;
    index_t element_count;
    object* arrays;
} hash_table;

typedef struct set_type {
    object object;
    object* table;
} set_type;

typedef struct assoc_type {
    object object;
    object* table;
} assoc_type;

typedef struct environment {
    object object;
    object* values;
    object* bindings;
} environment;

typedef struct environment_position {
    object object;
    index_t a;
    index_t b;
} environment_position;

typedef struct memory_request {
    object object;
    memory_size requested;
    object* call;
} memory_request;

typedef struct primitive_proc {
    object object;
    char* name;
    procedure_signature* proc;
} primitive_proc;

typedef struct primitive_function {
    object object;
    object* name;
    object* type;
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

typedef struct lambda {
    object object;
    object* environment;
    object* parameters;
    object* body;
} lambda;

typedef struct file_stream {
    object object;
    FILE* file;
    index_t position;
	int last_read_char;
} file_stream;

typedef struct string_stream {
    object object;
    object* string;
    index_t position;
} string_stream;

typedef struct terminate {
    object object;
    return_code return_code;
    object* value;
} terminate;

#endif
