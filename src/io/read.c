#include "read.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/typedef.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/read.h"
#include "data/streams.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "data/expressions.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/array.h"
#include "sequence/generic.h"
#include "sequence/list.h"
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

object* read_string(memory* mem, def* def, object* args, object* cont) {
	ignore_1(def);
	capture_1(args, string);
    memory_space* stack = mem->stack;
	
	return alloc_continuation_call(stack, cont, string);
}

object* read_nonstring(memory* mem, def* def, object* args, object* cont) {
	ignore_1(def);
	capture_1(args, string);
    memory_space* stack = mem->stack;
	
	return alloc_continuation_call(stack, cont, alloc_symbol(stack, 0, string));
}

object* read_integer(memory* mem, def* def, object* args, object* cont) {
	ignore_1(def);
	capture_3(args, num, index, string);
    memory_space* stack = mem->stack;

	return alloc_continuation_call(stack, cont, alloc_string(stack, "integer"));
}

object* read_number(memory* mem, def* def, object* args, object* cont) {
	ignore_1(def);
	capture_1(args, string);
    memory_space* stack = mem->stack;
	
	return alloc_continuation_call(stack, cont, alloc_string(stack, "number"));
}

object* read_atom_type(memory* mem, def* def, object* args, object* cont) {
	capture_3(args, proc, stream, table);
    memory_space* stack = mem->stack;
	
	return alloc_proc_call(stack, proc, empty_list_obj(def), cont);
}

object* read_false(memory* mem, def* def, object* args, object* cont) {
	ignore_2(def, args);
    memory_space* stack = mem->stack;
	return alloc_continuation_call(stack, cont, false_obj(def));
}

object* read_true(memory* mem, def* def, object* args, object* cont) {
	ignore_2(def, args);
    memory_space* stack = mem->stack;
	return alloc_continuation_call(stack, cont, true_obj(def));
}

object* assert_is_list(memory* mem, def* def, object* args, object* cont) {
	capture_1(args, stx);
    memory_space* stack = mem->stack;
	
	object* value = expression_value(stx);
	if (!is_sequence(value)) {
		object* str = alloc_string_2(stack, "expected list, received: ", type_name(value->type));
		return alloc_error(stack, cont, alloc_seq_2(mem->stack, def, str, value));
	}
	else {
		return alloc_continuation_call(stack, cont, value);
	}
}

object* read_list_type(memory* mem, def* def, object* args, object* cont) {
	capture_3(args, proc, stream, table);
    memory_space* stack = mem->stack;
	
	object* next = alloc_proc_call(stack, proc, alloc_seq_1(mem->stack, def, table), cont);
	object* next_cont = alloc_continuation(stack, next);
	object* assertion = alloc_proc_call(stack, assert_is_list_obj(def), empty_list_obj(def), next_cont);
	object* assertion_cont = alloc_continuation(stack, assertion);
	return alloc_proc_call(stack, read_value_obj(def), alloc_seq_2(mem->stack, def, stream, table), assertion_cont);
}

object* read_hashed(memory* mem, def* def, object* args, object* cont) {
	capture_4(args, string, trailing_parenthesis, stream, table);
    memory_space* stack = mem->stack;
	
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
					object* str = alloc_string(stack, "expected parenthesis after read syntax");
					object* ls = alloc_seq_2(mem->stack, def, str, string);
					return alloc_error(stack, cont, ls);
				}
			}
			return alloc_proc_call(stack, proc, alloc_seq_3(mem->stack, def, read_entry_procedure(entry), stream, table), cont);
		}
	}
	return alloc_error(stack, cont, alloc_string_2(stack, "unknown reader form: ", string_value(string)));
}

object* make_expression(memory* mem, def* def, object* args, object* cont) {
	ignore_1(def);
	capture_2(args, stx, template);
    memory_space* stack = mem->stack;
	
	object* obj = alloc_expression(stack, expression_brackets(template), syntax_none, typesystem_none_obj(def), stx);
	return alloc_continuation_call(stack, cont, obj);
}

object* read_value(memory* mem, def* def, object* args, object* cont) {
	capture_2(args, stream, table);
    memory_space* stack = mem->stack;
	
	consume_whitespace(stream);
	
	char c = peek(stream);

	bracket_type bracket = opening_bracket(c);
	char is_list_start = bracket > 0;

	object* syntax_template = alloc_expression(stack, bracket, syntax_none, typesystem_none_obj(def), nothing_obj(def));
	object* syntax_call = alloc_proc_call(stack, make_expression_obj(def), alloc_seq_1(mem->stack, def, syntax_template), cont);
	object* syntax_cont = alloc_continuation(stack, syntax_call);
	
	if (is_eof(c)) {
		return alloc_error(stack, cont, alloc_string(stack, "unexpected end of file"));
	}
	else if (closing_bracket(c) > 0) {
		get_input(stream);
		char str[2] = {c, 0};
		return alloc_error(stack, cont, alloc_string_2(stack, "unexpected closing bracket: ", str));
	}
	else if (is_list_start) {
		get_input(stream);
		return alloc_proc_call(stack, read_list_start_obj(def), alloc_list(stack, syntax_template, args), syntax_cont);
	}
	else {
		int buffer_size = 1024;
		char buffer_data[buffer_size];
		input_buffer buffer = {buffer_size, buffer_data};

		char q = is_quotation_mark(c);
		get_string(q, stream, &buffer);
		object* str = alloc_string(stack, buffer.data);
		
		object* primitive;
		object* primitive_args = alloc_list(stack, str, empty_list_obj(def));
		if (q) {
			primitive = read_string_obj(def);
		}
		else if (c == '#') {
			primitive = read_hashed_obj(def);
			primitive_args = alloc_seq_4(mem->stack, def, str, boolean_obj(def, peek(stream) == '('), stream, table);
		}
		else if (is_digit(c) || ((c == '-') && (strlen(buffer.data) > 1))) {
			primitive = read_number_obj(def);
		}
		else {
			primitive = read_nonstring_obj(def);
		}
		return alloc_proc_call(stack, primitive, primitive_args, syntax_cont);
	}
}

static object* bracket_mismatch_error(memory* mem, def* def, object* cont, bracket_type opening, bracket_type closing) {
    memory_space* stack = mem->stack;
	object* string = alloc_string_3(
		stack,
		"mismatching brackets: ",
		string_value(bracket_opening_obj(def, opening)),
		string_value(bracket_closing_obj(def, closing)));
	return alloc_error(stack, cont, string);
}

object* read_list(memory* mem, def* def, object* args, object* cont) {
	capture_4(args, last, expr, stream, table);
    memory_space* stack = mem->stack;
	
	consume_whitespace(stream);
	char c = peek(stream);

	bracket_type opening = expression_brackets(expr);
	bracket_type closing = closing_bracket(c);

	if (closing > 0) {
		if (closing != opening) {
			return bracket_mismatch_error(mem, def, cont, opening, closing);
		}
		else {
			get_input(stream);
			return alloc_continuation_call(stack, cont, last);
		}
	}
	else {
		object* next_call = alloc_proc_call(stack, read_list_obj(def), alloc_seq_3(mem->stack, def, expr, stream, table), cont);
		object* next_cont = alloc_continuation(stack, next_call);
		object* link_call = alloc_proc_call(stack, link_obj(def), alloc_list(stack, last, empty_list_obj(def)), next_cont);
		object* link_cont = alloc_continuation(stack, link_call);
		return alloc_proc_call(stack, read_value_obj(def), alloc_seq_2(mem->stack, def, stream, table), link_cont);
	}
}

object* read_list_start(memory* mem, def* def, object* args, object* cont) {
	capture_3(args, expr, stream, table);
    memory_space* stack = mem->stack;
	
	consume_whitespace(stream);
	char c = peek(stream);

	bracket_type opening = expression_brackets(expr);
	bracket_type closing = closing_bracket(c);

	if (closing > 0) {
		if (closing != opening) {
			return bracket_mismatch_error(mem, def, cont, opening, closing);
		}
		else {
			get_input(stream);
			return alloc_continuation_call(stack, cont, empty_list_obj(def));
		}
	}
	else {
		object* array_call = alloc_proc_call(stack, reverse_to_array_obj(def), empty_list_obj(def), cont);
		object* array_cont = alloc_continuation(stack, array_call);
		return alloc_proc_call(stack, read_list_obj(def), alloc_seq_4(mem->stack, def, empty_list_obj(def), expr, stream, table), array_cont);
	}
}

object* read_proc(memory* mem, def* def, object* args, object* cont) {
	capture_2(args, stream, table);
    memory_space* stack = mem->stack;
	return alloc_proc_call(stack, read_value_obj(def), args, cont);
}

object* read_no_eval(memory* mem, def* def, object* args, object* cont) {
	ignore_2(def, args);
    memory_space* stack = mem->stack;
	return alloc_error(stack, cont, alloc_string(stack, "eval called through atomic read type"));
}

void init_read_objects(read_objects* result) {
    init_file_stream(loc_static, stdin, &result->stdin);
	init_primitive_proc(loc_static, read_no_eval, &result->no_eval);
    init_primitive_proc(loc_static, read_proc, &result->read);
	init_primitive_proc(loc_static, read_value, &result->value);
	init_primitive_proc(loc_static, read_string, &result->string);
	init_primitive_proc(loc_static, read_nonstring, &result->nonstring);
	init_primitive_proc(loc_static, read_number, &result->number);
	init_primitive_proc(loc_static, read_list, &result->list);
	init_primitive_proc(loc_static, read_list_start, &result->list_start);
	init_primitive_proc(loc_static, read_hashed, &result->hashed);
	init_primitive_proc(loc_static, read_atom_type, &result->atom_type);
	init_primitive_proc(loc_static, read_list_type, &result->list_type);
	init_primitive_proc(loc_static, make_expression, &result->make_expression);
	init_primitive_proc(loc_static, assert_is_list, &result->assert_is_list);
	init_primitive_proc(loc_static, read_false, &result->read_false);
	init_primitive_proc(loc_static, read_true, &result->read_true);
}
