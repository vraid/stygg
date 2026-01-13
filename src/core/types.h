#ifndef GUARD_CORE_TYPES
#define GUARD_CORE_TYPES

#include <stddef.h>
#include <stdio.h>

#include "memory.h"
#include "objects.h"
#include "syntax.h"

struct proc_input;

typedef struct object* (procedure_signature)(struct proc_input* input);

typedef struct syntax {
    object object;
    object* read_type;
    object* value;
} syntax;

typedef struct read_type {
    object object;
    char atomic;
    char opening_bracket;
    char closing_bracket;
    object* opening_string;
    object* closing_string;
    object* eval;
} read_type;

typedef struct read_entry {
    object object;
    char atomic;
    object* name;
    object* procedure;
} read_entry;

typedef struct read_table {
    object object;
    object* whitespace;
    object* bracket_types;
    object* opening_brackets;
    object* closing_brackets;
    char key;
    object* entries;
} read_table;

typedef struct boolean {
    object object;
    char value;
} boolean;

typedef struct string {
    object object;
    bytecount length;
} string;

typedef struct symbol {
    object object;
    char unique;
    object* name;
} symbol;

typedef struct empty {
    object object;
} empty;

typedef struct list {
    object object;
    object* first;
    object* rest;
} list;

typedef struct array_internal {
    object object;
    bytecount length;
} array_internal;

typedef struct array_link {
    object object;
    bytecount start;
    bytecount length;
    object* array;
} array_link;

typedef struct array_element {
    object object;
    bytecount index;
    object* array;
} array_element;

typedef struct binding {
    object object;
    object* name;
    object* value;
} binding;

typedef struct environment {
    object object;
    object* bindings;
} environment;

typedef struct primitive_procedure {
    object object;
    procedure_signature* proc;
} primitive_procedure;

typedef struct primitive_function {
    object object;
    object* procedure;
} primitive_function;

typedef struct primitive_syntax {
    object object;
    object* procedure;
} primitive_syntax;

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
    bytecount position;
	int last_read_char;
} file_stream;

typedef struct string_stream {
    object object;
    object* string;
    bytecount position;
} string_stream;

typedef struct terminate {
    object object;
    int return_code;
} terminate;

typedef struct function_struct {
    primitive_procedure proc;
    primitive_function function;
} function_struct;

typedef struct syntax_struct {
    primitive_procedure proc;
    primitive_syntax syntax;
} syntax_struct;

#endif
