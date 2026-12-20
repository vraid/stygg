#include "read.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/typedef.h"
#include "core/types.h"
#include "data/atomic.h"
#include "data/read.h"
#include "data/streams.h"
#include "data/strings.h"
#include "data/expressions.h"
#include "io/brackets.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/array.h"
#include "collection/list.h"
#include "util/ignore.h"

#include <stdio.h>
#include <string.h>

static char is_eof(int c) {
	return c == EOF;
}

static char found_in(char* str, int c) {
	return strchr(str, c) != NULL;
}

static char is_whitespace(int c) {
	return found_in(" ,\n", c);
}

static bracket_type opening_bracket(int c) {
	for (bracket_type type = 0; type < bracket_count; type++) {
		if (bracket_opening_char(type) == c) {
			return type;
		}
	}
	return 0;
}

static bracket_type closing_bracket(int c) {
	for (bracket_type type = 0; type < bracket_count; type++) {
		if (bracket_closing_char(type) == c) {
			return type;
		}
	}
	return 0;
}

static char is_list_delimiter(int c) {
	return (opening_bracket(c) > 0) || (closing_bracket(c) > 0);
}

static char is_quotation_mark(int c) {
	return c == '"';
}

static char is_delimiter(int c) {
	return is_whitespace(c) ||
		is_list_delimiter(c) ||
		is_quotation_mark(c);
}

static char is_escape_char(int c) {
	return c == '\\';
}

static char is_digit(int c) {
	return (c >= '0') && (c <= '9');
}

static void consume_whitespace(object* obj) {
	while (is_whitespace(peek(obj))) {
		get_input(obj);	
	}
}

static char keep_reading(char string, int c, int escapes) {
	if (is_eof(c)) {
		return 0;
	}
	else if (string) {
		return (escapes & 1) || !(is_quotation_mark(c));
	}
	else {
		return !is_delimiter(c);
	}
}

typedef struct input_buffer {
	bytecount size;
	char* data;
} input_buffer;

static void get_string(char string, object* obj, input_buffer* buffer) {
	if (string) get_input(obj);
	bytecount i = 0;
	int c = get_input(obj);
	int escapes = 0;
	while (keep_reading(string, c, escapes)) {
		buffer->data[i] = c;
		i++;
		if (i >= buffer->size) {
			fprintf(stderr, "identifier too long, max %llu characters\n", buffer->size);
		}
		escapes = is_escape_char(c) ? escapes + 1 : 0;
		c = get_input(obj);
	}
	if (!string) unget_input(obj);
	
	buffer->data[i] = 0;
}

static object* read_string(procmem* mem, defs* def, context* context) {
	ignore_1(def);
	capture_1(context->args, string);
    memory_space* main = mem->main;
	
	return alloc_cont_call(main, context->cont, string);
}

static object* read_nonstring(procmem* mem, defs* def, context* context) {
	ignore_1(def);
	capture_1(context->args, string);
    memory_space* main = mem->main;
	
	return alloc_cont_call(main, context->cont, alloc_symbol(main, string_value(string)));
}

static object* read_number(procmem* mem, defs* def, context* context) {
	ignore_1(def);
	capture_1(context->args, string);
    memory_space* main = mem->main;
	
	return alloc_cont_call(main, context->cont, alloc_string(main, "number"));
}

static object* read_atom_type(procmem* mem, defs* def, context* context) {
	capture_3(context->args, proc, stream, table);
    memory_space* main = mem->main;
	
	return alloc_proc_call(main, proc, empty_list_obj(def), context->cont, context->on_error);
}

static object* read_false(procmem* mem, defs* def, context* context) {
	ignore_1(def);
    memory_space* main = mem->main;
	return alloc_cont_call(main, context->cont, false_obj(def));
}

static object* read_true(procmem* mem, defs* def, context* context) {
	ignore_1(def);
    memory_space* main = mem->main;
	return alloc_cont_call(main, context->cont, true_obj(def));
}

static object* assert_is_list(procmem* mem, defs* def, context* context) {
	ignore_1(def);
	capture_1(context->args, stx);
    memory_space* main = mem->main;
	
	object* value = expression_value(stx);
	if (!is_sequence(value)) {
		object* str = alloc_string_2(main, "expected list, received: ", type_name(value->type));
		return alloc_cont_call(main, context->on_error, alloc_error(main, context->cont, alloc_array_2(main, str, value)));
	}
	else {
		return alloc_cont_call(main, context->cont, value);
	}
}

static object* read_list_type(procmem* mem, defs* def, context* context) {
	capture_3(context->args, proc, stream, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
	
	object* next = alloc_cont_proc_call(main, proc, alloc_array_1(main, table), context->cont, on_error);
	object* assertion = alloc_cont_proc_call(main, assert_is_list_obj(def), empty_list_obj(def), next, on_error);
	return alloc_proc_call(main, read_value_obj(def), alloc_array_2(main, stream, table), assertion, on_error);
}

static object* read_hashed(procmem* mem, defs* def, context* context) {
	capture_4(context->args, string, trailing_parenthesis, stream, table);
    memory_space* main = mem->main;
	object* on_error = context->on_error;
	
	char* str = string_value(string)+1;
	object* entries = read_table_entries(table);
	index_t entry_count = sequence_length(entries);
	
	for (index_t n = 0; n < entry_count; n++) {
		object* entry = array_nth(n, entries);
		if (!strcmp(str, string_value(read_entry_name(entry)))) {
			object* proc;
			if (read_entry_atomic(entry)) {
				proc = read_atom_type_obj(def);
			}
			else {
				proc = read_list_type_obj(def);
				if (is_false(trailing_parenthesis)) {
					object* str = alloc_string(main, "expected parenthesis after read syntax");
					object* ls = alloc_array_2(main, str, string);
					return alloc_cont_call(main, on_error, alloc_error(main, context->cont, ls));
				}
			}
			return alloc_proc_call(main, proc, alloc_array_3(main, read_entry_procedure(entry), stream, table), context->cont, on_error);
		}
	}
	return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string_2(main, "unknown reader form: ", string_value(string))));
}

static object* make_expression(procmem* mem, defs* def, context* context) {
	ignore_1(def);
	capture_2(context->args, stx, template);
    memory_space* main = mem->main;
	
	object* obj = alloc_expression_with_brackets(main, expression_brackets(template), syntax_none, stx);
	return alloc_cont_call(main, context->cont, obj);
}

static object* read_value(procmem* mem, defs* def, context* context) {
	capture_2(context->args, stream, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
	
	consume_whitespace(stream);
	
	char c = peek(stream);

	bracket_type bracket = opening_bracket(c);
	char is_list_start = bracket > 0;

	object* syntax_template = alloc_expression_with_brackets(main, bracket, syntax_none, nothing_obj(def));
	object* syntax_call = alloc_cont_proc_call(main, make_expression_obj(def), alloc_array_1(main, syntax_template), context->cont, on_error);
	
	if (is_eof(c)) {
		return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "unexpected end of file")));
	}
	else if (closing_bracket(c) > 0) {
		get_input(stream);
		char str[2] = {c, 0};
		return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string_2(main, "unexpected closing bracket: ", str)));
	}
	else if (is_list_start) {
		get_input(stream);
		return alloc_proc_call(main, read_list_start_obj(def), alloc_list(main, syntax_template, context->args), syntax_call, on_error);
	}
	else {
		int buffer_size = 1024;
		char buffer_data[buffer_size];
		input_buffer buffer = {buffer_size, buffer_data};

		char q = is_quotation_mark(c);
		get_string(q, stream, &buffer);
		object* str = alloc_string(main, buffer.data);
		
		object* primitive;
		object* primitive_args = alloc_list(main, str, empty_list_obj(def));
		if (q) {
			primitive = read_string_obj(def);
		}
		else if (c == '#') {
			primitive = read_hashed_obj(def);
			primitive_args = alloc_array_4(main, str, boolean_obj(def, peek(stream) == '('), stream, table);
		}
		else if (is_digit(c) || ((c == '-') && (strlen(buffer.data) > 1))) {
			primitive = read_number_obj(def);
		}
		else {
			primitive = read_nonstring_obj(def);
		}
		return alloc_proc_call(main, primitive, primitive_args, syntax_call, on_error);
	}
}

static object* bracket_mismatch_error(memory_space* main, defs* def, object* cont, bracket_type opening, bracket_type closing) {
	object* string = alloc_string_3(
		main,
		"mismatching brackets: ",
		string_value(bracket_opening_obj(def, opening)),
		string_value(bracket_closing_obj(def, closing)));
	return alloc_error(main, cont, string);
}

static object* read_list(procmem* mem, defs* def, context* context) {
	capture_4(context->args, last, expr, stream, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
	
	consume_whitespace(stream);
	char c = peek(stream);

	bracket_type opening = expression_brackets(expr);
	bracket_type closing = closing_bracket(c);

	if (closing > 0) {
		if (closing != opening) {
			return alloc_cont_call(main, on_error, bracket_mismatch_error(main, def, context->cont, opening, closing));
		}
		else {
			get_input(stream);
			return alloc_cont_call(main, context->cont, last);
		}
	}
	else {
		object* next_call = alloc_cont_proc_call(main, read_list_obj(def), alloc_array_3(main, expr, stream, table), context->cont, on_error);
		object* link_call = alloc_cont_proc_call(main, link_obj(def), alloc_list(main, last, empty_list_obj(def)), next_call, on_error);
		return alloc_proc_call(main, read_value_obj(def), alloc_array_2(main, stream, table), link_call, on_error);
	}
}

static object* read_list_start(procmem* mem, defs* def, context* context) {
	capture_3(context->args, expr, stream, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
	
	consume_whitespace(stream);
	char c = peek(stream);

	bracket_type opening = expression_brackets(expr);
	bracket_type closing = closing_bracket(c);

	if (closing > 0) {
		if (closing != opening) {
			return alloc_cont_call(main, on_error, bracket_mismatch_error(main, def, context->cont, opening, closing));
		}
		else {
			get_input(stream);
			return alloc_cont_call(main, context->cont, empty_list_obj(def));
		}
	}
	else {
		object* array_call = alloc_cont_proc_call(main, reverse_to_array_obj(def), empty_list_obj(def), context->cont, on_error);
		return alloc_proc_call(main, read_list_obj(def), alloc_array_4(main, empty_list_obj(def), expr, stream, table), array_call, on_error);
	}
}

static object* read_proc(procmem* mem, defs* def, context* context) {
	capture_2(context->args, stream, table);
    memory_space* main = mem->main;
	return alloc_proc_call(main, read_value_obj(def), context->args, context->cont, context->on_error);
}

static object* read_no_eval(procmem* mem, defs* def, context* context) {
	ignore_1(def);
    memory_space* main = mem->main;
	return alloc_cont_call(main, context->on_error, alloc_error(main, context->cont, alloc_string(main, "eval called through atomic read type")));
}

void init_read_objects(read_objects* result) {
	init_procedure(loc_static, "read-no-eval", &read_no_eval, &result->no_eval);
    init_procedure(loc_static, "read", &read_proc, &result->read);
	init_procedure(loc_static, "read-value", &read_value, &result->value);
	init_procedure(loc_static, "read-string", &read_string, &result->string);
	init_procedure(loc_static, "read-nonstring", &read_nonstring, &result->nonstring);
	init_procedure(loc_static, "read-number", &read_number, &result->number);
	init_procedure(loc_static, "read-list", &read_list, &result->list);
	init_procedure(loc_static, "read-list-start", &read_list_start, &result->list_start);
	init_procedure(loc_static, "read-hashed", &read_hashed, &result->hashed);
	init_procedure(loc_static, "read-atom-type", &read_atom_type, &result->atom_type);
	init_procedure(loc_static, "read-list-type", &read_list_type, &result->list_type);
	init_procedure(loc_static, "read-make-expression", &make_expression, &result->make_expression);
	init_procedure(loc_static, "read-assert-is-list", &assert_is_list, &result->assert_is_list);
	init_procedure(loc_static, "read-false", &read_false, &result->read_false);
	init_procedure(loc_static, "read-true", &read_true, &result->read_true);
}
