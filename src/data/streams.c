#include "streams.h"

#include "data/strings.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"
#include "object/casting.h"

#include <stdio.h>

FILE* file_stream_file(object* obj) {
    return to_file_stream(obj)->file;
}

index_t file_stream_position(object* obj) {
	return to_file_stream(obj)->position;
}

int file_stream_last_read_char(object* obj) {
	return to_file_stream(obj)->last_read_char;
}

object* string_stream_string(object* obj) {
	return to_string_stream(obj)->string;
}

index_t string_stream_position(object* obj) {
	return to_string_stream(obj)->position;
}

int file_stream_get_input(file_stream* obj) {
	int c = getc(obj->file);
	obj->position += 1;
	obj->last_read_char = c;
	return c;
}

void file_stream_unget_input(file_stream* obj) {
	obj->position -= 1;
	ungetc(obj->last_read_char, obj->file);
}

int string_stream_get_input(string_stream* obj) {
	index_t n = obj->position;
	object* str = obj->string;
	obj->position += 1;
	char stream_end = (n >= string_length(str));
	return stream_end ? EOF : string_value(str)[n];
}

void string_stream_unget_input(string_stream* obj) {
	obj->position -= 1;
}

int get_input(object* obj) {
	switch (obj->type) {
		case type_file_stream:
			return file_stream_get_input(to_file_stream(obj));
			break;
		case type_string_stream:
			return string_stream_get_input(to_string_stream(obj));
			break;
		default:
			printf("error: not a stream (%s)\n", type_name(obj->type));
			return EOF;
	}
}

void unget_input(object* obj) {
	switch (obj->type) {
		case type_file_stream:
			file_stream_unget_input(to_file_stream(obj));
			break;
		case type_string_stream:
			string_stream_unget_input(to_string_stream(obj));
			break;
		default:
			printf("error: not a stream (%s)\n", type_name(obj->type));
	}
}

int peek(object* obj) {
	int c = get_input(obj);
	unget_input(obj);
	return c;
}

long stream_position(object* obj) {
	switch (obj->type) {
		case type_file_stream:
			return file_stream_position(obj);
		case type_string_stream:
			return string_stream_position(obj);
		default:
			printf("error: not a stream (%s)\n", type_name(obj->type));
			return 0;
	}
}
