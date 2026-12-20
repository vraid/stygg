#ifndef GUARD_IO_PRINT
#define GUARD_IO_PRINT

#include "core/structs.h"

typedef struct string_pad2 {
    string_type str;
    char data[2];
} string_pad2;

typedef struct print_objects {
    string_pad2 opening_bracket[bracket_count];
    string_pad2 closing_bracket[bracket_count];
    primitive_proc print;
    primitive_proc string;
    primitive_proc by_type[type_count];
    primitive_proc syntax_by_type[type_count];
    primitive_proc by_syntax[syntax_count];
    primitive_proc sequence;
    primitive_proc sequence_element;
    primitive_proc tuple;
} print_objects;

void init_print_objects(print_objects* result);

#endif
