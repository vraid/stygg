#ifndef GUARD_DATA_STREAMS
#define GUARD_DATA_STREAMS

#include "core/objects.h"
#include "core/structs.h"

#include <stdio.h>

FILE* file_stream_file(object* obj);
index_t file_stream_position(object* obj);
int file_stream_last_read_char(object* obj);
object* string_stream_string(object* obj);
index_t string_stream_position(object* obj);

int file_stream_get_input(file_stream* obj);
void file_stream_unget_input(file_stream* obj);
int string_stream_get_input(string_stream* obj);
void string_stream_unget_input(string_stream* obj);
int get_input(object* obj);
void unget_input(object* obj);
int peek(object* obj);
long stream_position(object* obj);

#endif
