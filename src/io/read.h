#ifndef GUARD_IO_READ
#define GUARD_IO_READ

#include "core/structs.h"

typedef struct read_objects {
    primitive_proc no_eval;
    primitive_proc read;
    primitive_proc value;
    primitive_proc string;
    primitive_proc nonstring;
    primitive_proc number;
    primitive_proc list;
    primitive_proc list_start;
    primitive_proc hashed;
    primitive_proc atom_type;
    primitive_proc list_type;
    primitive_proc make_expression;
    primitive_proc assert_is_list;
    primitive_proc read_false;
    primitive_proc read_true;
} read_objects;

void init_read_objects(read_objects* result);

#endif
