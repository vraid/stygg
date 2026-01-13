#include "read.h"

#include <stdio.h>
#include <string.h>

#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/objects.h"
#include "../core/types.h"
#include "../data/atomic.h"
#include "../data/read.h"
#include "../data/streams.h"
#include "../data/strings.h"
#include "../data/symbols.h"
#include "../data/syntax.h"
#include "../object/alloc.h"
#include "../object/casting.h"
#include "../object/init.h"
#include "../sequence/array.h"
#include "../sequence/destructure.h"
#include "../sequence/generic.h"
#include "../sequence/list.h"

static char is_eof(int c) {
	return c == EOF;
}

static char found_in(char* str, int c) {
	return strchr(str, c) != NULL;
}

static char index_in(char* str, int c) {
	return strchr(str, c) - str;
}

static char is_whitespace(object* table, int c) {
	return found_in(string_value(read_table_whitespace(table)), c);
}

static char is_opening_bracket(object* table, int c) {
	return found_in(string_value(read_table_opening_brackets(table)), c);
}

static char is_closing_bracket(object* table, int c) {
	return found_in(string_value(read_table_closing_brackets(table)), c);
}

static char is_list_delimiter(object* table, int c) {
	return is_opening_bracket(table, c) || is_closing_bracket(table, c);
}

static char is_quotation_mark(int c) {
	return c == '"';
}

static char is_delimiter(object* table, int c) {
	return is_whitespace(table, c) ||
		is_list_delimiter(table, c) ||
		is_quotation_mark(c);
}

static char is_escape_char(int c) {
	return c == '\\';
}

static char is_digit(int c) {
	return (c >= '0') && (c <= '9');
}

static void consume_whitespace(object* table, object* obj) {
	while (is_whitespace(table, peek(obj))) {
		get_input(obj);	
	}
}

static char keep_reading(object* table, char string, int c, int escapes) {
	if (is_eof(c)) {
		return 0;
	}
	else if (string) {
		return (escapes & 1) || !(is_quotation_mark(c));
	}
	else {
		return !is_delimiter(table, c);
	}
}

typedef struct input_buffer {
	bytecount size;
	char* data;
} input_buffer;

static void get_string(object* table, char string, object* obj, input_buffer* buffer) {
	if (string) get_input(obj);
	bytecount i = 0;
	int c = get_input(obj);
	int escapes = 0;
	while (keep_reading(table, string, c, escapes)) {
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

object* read_string(proc_input* input) {
	object* string;
	destructure_1(input->args, &string);
	
	return alloc_continuation_call(input->stack, input->cont, string);
}

object* read_nonstring(proc_input* input) {
	object* string;
	destructure_1(input->args, &string);
	
	return alloc_continuation_call(input->stack, input->cont, alloc_symbol(input->stack, 0, string));
}

object* read_integer(proc_input* input) {
	object* num;
	object* index;
	object* string;
	destructure_3(input->args, &num, &index, &string);

	return alloc_continuation_call(input->stack, input->cont, alloc_string(input->stack, "integer"));
}

object* read_number(proc_input* input) {
	object* string;
	destructure_1(input->args, &string);
	
	return alloc_continuation_call(input->stack, input->cont, alloc_string(input->stack, "number"));
}

object* read_atom_type(proc_input* input) {
	object* proc;
	object* stream;
	object* table;
	destructure_3(input->args, &proc, &stream, &table);
	
	return alloc_proc_call(input->stack, proc, empty_obj(input->def), input->cont);
}

object* read_false(proc_input* input) {
	return alloc_continuation_call(input->stack, input->cont, false_obj(input->def));
}

object* read_true(proc_input* input) {
	return alloc_continuation_call(input->stack, input->cont, true_obj(input->def));
}

object* assert_is_list(proc_input* input) {
	object* stx;
	destructure_1(input->args, &stx);
	
	object* value = syntax_value(stx);
	if (!is_sequence(value)) {
		object* str = alloc_string_2(input->stack, "expected list, received: ", type_name(value->type));
		return alloc_error(input->stack, input->cont, alloc_array_2(input->stack, str, value));
	}
	else {
		return alloc_continuation_call(input->stack, input->cont, value);
	}
}

object* read_list_type(proc_input* input) {
	object* proc;
	object* stream;
	object* table;
	destructure_3(input->args, &proc, &stream, &table);
	
	object* next = alloc_proc_call(input->stack, proc, alloc_array_1(input->stack, table), input->cont);
	object* next_cont = alloc_continuation(input->stack, next);
	object* assertion = alloc_proc_call(input->stack, assert_is_list_obj(input->def), empty_obj(input->def), next_cont);
	object* assertion_cont = alloc_continuation(input->stack, assertion);
	return alloc_proc_call(input->stack, read_value_obj(input->def), alloc_array_2(input->stack, stream, table), assertion_cont);
}

object* read_hashed(proc_input* input) {
	object* string;
	object* trailing_parenthesis;
	object* stream;
	object* table;
	destructure_4(input->args, &string, &trailing_parenthesis, &stream, &table);
	
	char* str = string_value(string)+1;
	object* entries = read_table_entries(table);
	bytecount entry_count = sequence_length(entries);
	
	for (bytecount n = 0; n < entry_count; n++) {
		object* entry = array_nth(n, entries);
		if (!strcmp(str, string_value(read_entry_name(entry)))) {
			object* proc;
			if (read_entry_atomic(entry)) {
				proc = read_atom_type_obj(input->def);
			}
			else {
				proc = read_list_type_obj(input->def);
				if (is_false(trailing_parenthesis)) {
					object* str = alloc_string(input->stack, "expected parenthesis after read syntax");
					object* ls = alloc_array_2(input->stack, str, string);
					return alloc_error(input->stack, input->cont, ls);
				}
			}
			return alloc_proc_call(input->stack, proc, alloc_array_3(input->stack, read_entry_procedure(entry), stream, table), input->cont);
		}
	}
	return alloc_error(input->stack, input->cont, alloc_string_2(input->stack, "unknown reader form: ", string_value(string)));
}

object* make_syntax(proc_input* input) {
	object* stx;
	object* template;
	destructure_2(input->args, &stx, &template);
	
	object* obj = alloc_syntax(input->stack, syntax_read_type(template), stx);
	return alloc_continuation_call(input->stack, input->cont, obj);
}

object* read_value(proc_input* input) {
	object* stream;
	object* table;
	destructure_2(input->args, &stream, &table);
	
	consume_whitespace(table, stream);
	
	char c = peek(stream);

	char* opening_brackets = string_value(read_table_opening_brackets(table));
	object* bracket_types = read_table_bracket_types(table);
	char is_list_start = found_in(opening_brackets, c);
	object* read_type = is_list_start ? array_nth(index_in(opening_brackets, c), bracket_types) : read_atomic_type_obj(input->def);

	object* syntax_template = alloc_syntax(input->stack, read_type, nothing_obj(input->def));
	object* syntax_call = alloc_proc_call(input->stack, make_syntax_obj(input->def), alloc_array_1(input->stack, syntax_template), input->cont);
	object* syntax_cont = alloc_continuation(input->stack, syntax_call);
	
	if (is_eof(c)) {
		return alloc_error(input->stack, input->cont, alloc_string(input->stack, "unexpected end of file"));
	}
	else if (is_closing_bracket(table, c)) {
		get_input(stream);
		char str[2] = {c, 0};
		return alloc_error(input->stack, input->cont, alloc_string_2(input->stack, "unexpected closing bracket: ", str));
	}
	else if (is_list_start) {
		get_input(stream);
		return alloc_proc_call(input->stack, read_list_start_obj(input->def), alloc_list(input->stack, read_type, input->args), syntax_cont);
	}
	else {
		int buffer_size = 1024;
		char buffer_data[buffer_size];
		input_buffer buffer = {buffer_size, buffer_data};

		char q = is_quotation_mark(c);
		get_string(table, q, stream, &buffer);
		object* str = alloc_string(input->stack, buffer.data);
		
		object* primitive;
		object* primitive_args = alloc_list(input->stack, str, empty_obj(input->def));
		if (q) {
			primitive = read_string_obj(input->def);
		}
		else if (c == to_read_table(table)->key) {
			primitive = read_hashed_obj(input->def);
			primitive_args = alloc_array_4(input->stack, str, boolean_obj(input->def, peek(stream) == '('), stream, table);
		}
		else if (is_digit(c) || ((c == '-') && (strlen(buffer.data) > 1))) {
			primitive = read_number_obj(input->def);
		}
		else {
			primitive = read_nonstring_obj(input->def);
		}
		return alloc_proc_call(input->stack, primitive, primitive_args, syntax_cont);
	}
}

static object* bracket_mismatch_error(memory_space* stack, object* cont, object* read_type, char c) {
	char closing[2] = {c, '\0'};
	return alloc_error(stack, cont, alloc_string_3(stack, "mismatching brackets: ", string_value(read_type_opening_string(read_type)), closing));
}

object* read_list(proc_input* input) {
	object* last;
	object* read_type;
	object* stream;
	object* table;
	destructure_4(input->args, &last, &read_type, &stream, &table);
	
	consume_whitespace(table, stream);
	char c = peek(stream);

	if (is_closing_bracket(table, c)) {
		if (c != read_type_closing_bracket(read_type)) {
			return bracket_mismatch_error(input->stack, input->cont, read_type, c);
		}
		else {
			get_input(stream);
			return alloc_continuation_call(input->stack, input->cont, last);
		}
	}
	else {
		object* next_call = alloc_proc_call(input->stack, read_list_obj(input->def), alloc_array_3(input->stack, read_type, stream, table), input->cont);
		object* next_cont = alloc_continuation(input->stack, next_call);
		object* link_call = alloc_proc_call(input->stack, link_obj(input->def), alloc_list(input->stack, last, empty_obj(input->def)), next_cont);
		object* link_cont = alloc_continuation(input->stack, link_call);
		return alloc_proc_call(input->stack, read_value_obj(input->def), alloc_array_2(input->stack, stream, table), link_cont);
	}
}

object* read_list_start(proc_input* input) {
	object* read_type;
	object* stream;
	object* table;
	destructure_3(input->args, &read_type, &stream, &table);
	
	consume_whitespace(table, stream);
	char c = peek(stream);

	if (is_closing_bracket(table, c)) {
		if (c != read_type_closing_bracket(read_type)) {
			return bracket_mismatch_error(input->stack, input->cont, read_type, c);
		}
		else {
			get_input(stream);
			return alloc_continuation_call(input->stack, input->cont, empty_obj(input->def));
		}
	}
	else {
		object* array_call = alloc_proc_call(input->stack, reverse_to_array_obj(input->def), empty_obj(input->def), input->cont);
		object* array_cont = alloc_continuation(input->stack, array_call);
		return alloc_proc_call(input->stack, read_list_obj(input->def), alloc_array_4(input->stack, empty_obj(input->def), read_type, stream, table), array_cont);
	}
}

object* read_proc(proc_input* input) {
	object* stream;
	object* table;
	destructure_2(input->args, &stream, &table);
	
	return alloc_proc_call(input->stack, read_value_obj(input->def), input->args, input->cont);
}

object* read_no_eval(proc_input* input) {
	return alloc_error(input->stack, input->cont, alloc_string(input->stack, "eval called through atomic read type"));
}

void init_read_objects(read_objects* result) {
    init_file_stream(location_static, stdin, &result->stdin);
	init_string(location_static, 0, "", &result->nullstr);
	init_read_type(location_static, 1, '0', '0', (object*)&result->nullstr, (object*)&result->nullstr, (object*)&result->no_eval, &result->atomic_type);
	init_primitive_procedure(location_static, read_no_eval, &result->no_eval);
    init_primitive_procedure(location_static, read_proc, &result->read);
	init_primitive_procedure(location_static, read_value, &result->value);
	init_primitive_procedure(location_static, read_string, &result->string);
	init_primitive_procedure(location_static, read_nonstring, &result->nonstring);
	init_primitive_procedure(location_static, read_number, &result->number);
	init_primitive_procedure(location_static, read_list, &result->list);
	init_primitive_procedure(location_static, read_list_start, &result->list_start);
	init_primitive_procedure(location_static, read_hashed, &result->hashed);
	init_primitive_procedure(location_static, read_atom_type, &result->atom_type);
	init_primitive_procedure(location_static, read_list_type, &result->list_type);
	init_primitive_procedure(location_static, make_syntax, &result->make_syntax);
	init_primitive_procedure(location_static, assert_is_list, &result->assert_is_list);
	init_primitive_procedure(location_static, read_false, &result->read_false);
	init_primitive_procedure(location_static, read_true, &result->read_true);
}
