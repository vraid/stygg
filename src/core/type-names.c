#include "types.h"

static char* type_names[type_count];
static char* syntax_names[syntax_count];
static char* phase_names[phase_count];
static char* typesystem_primitive_type_names[typesystem_primitive_type_count];

char* type_name(object_type type) { return type_names[type]; }
char* syntax_name(syntax_type type) { return syntax_names[type]; }
char* phase_name(phase_type type) { return phase_names[type]; }
char* typesystem_primitive_type_name(typesystem_primitive_type type) { return typesystem_primitive_type_names[type]; }

void init_type_names() {
    for (object_type type = 0; type < type_count; type++) {
        type_names[type] = "unknown";
    }
    type_names[type_none] = "void";
    type_names[type_array] = "array";
    type_names[type_array_element] = "array-element";
    type_names[type_array_link] = "array-link";
    type_names[type_assoc] = "assoc";
    type_names[type_boolean] = "boolean";
    type_names[type_continuation] = "continuation";
    type_names[type_continuation_call] = "continuation-call";
    type_names[type_empty_list] = "empty-list";
    type_names[type_environment] = "environment";
    type_names[type_environment_position] = "environment-position";
    type_names[type_error] = "error";
    type_names[type_expression] = "expression";
    type_names[type_file_stream] = "file-stream";
    type_names[type_lambda] = "lambda";
    type_names[type_hash_table] = "hash-table";
    type_names[type_list] = "list";
    type_names[type_memory_request] = "memory-request";
    type_names[type_primitive_function] = "function";
    type_names[type_primitive_proc] = "procedure";
    type_names[type_primitive_syntax] = "syntax";
    type_names[type_proc_call] = "procedure-call";
    type_names[type_read_entry] = "read-entry";
    type_names[type_read_table] = "read-table";
    type_names[type_set] = "set";
    type_names[type_string] = "string";
    type_names[type_string_stream] = "string-stream";
    type_names[type_symbol] = "symbol";
    type_names[type_terminate] = "terminate";
    type_names[type_transform_table] = "transform-table";
}

void init_syntax_names() {
	for (syntax_type type = 0; type < syntax_count; type++) {
		syntax_names[type] = "";
	}
	syntax_names[syntax_and] = "and";
	syntax_names[syntax_apply] = "apply";
	syntax_names[syntax_array] = "array";
    syntax_names[syntax_assoc] = "assoc";
    syntax_names[syntax_aux] = "aux";
	syntax_names[syntax_if] = "if";
	syntax_names[syntax_lambda] = "lambda";
	syntax_names[syntax_let] = "let";
	syntax_names[syntax_list] = "list";
    syntax_names[syntax_literal] = "literal";
	syntax_names[syntax_or] = "or";
    syntax_names[syntax_set] = "set";
    syntax_names[syntax_symbol] = "symbol";
}

void init_phase_names() {
	for (phase_type phase = 0; phase < phase_count; phase++) {
		phase_names[phase] = "";
	}
	phase_names[phase_eval] = "eval";
	phase_names[phase_none] = "none";
	phase_names[phase_normal] = "normalise";
	phase_names[phase_typecheck] = "typecheck";
}

void init_typesystem_primitive_type_names() {
    for (typesystem_primitive_type type = 0; type < typesystem_primitive_type_count; type++) {
        typesystem_primitive_type_names[type] = "";
    }
    char** names = typesystem_primitive_type_names;
    names[typesystem_primitive_none] = "type-primitive-undefined";
    names[typesystem_primitive_boolean] = "boolean";
    names[typesystem_primitive_string] = "string";
    names[typesystem_primitive_symbol] = "symbol";
}
