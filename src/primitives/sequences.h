#ifndef GUARD_PRIMITIVES_SEQUENCES
#define GUARD_PRIMITIVES_SEQUENCES

#include "core/structs.h"

typedef struct sequence_primitive_objects {
    primitive_proc is_empty;
    primitive_proc link;
    primitive_proc length;
    primitive_proc length_recursive;
    primitive_proc length_recursive_shallow;
    primitive_proc perform_array_copy;
    primitive_proc copy_to_array;
    primitive_proc to_array;
    primitive_proc perform_join;
    primitive_proc join;
    primitive_proc concat;
    primitive_proc perform_flatten;
    primitive_proc flatten;
    primitive_proc perform_reverse_to_array;
    primitive_proc reverse_to_array;
    primitive_proc transpose;
} sequence_primitive_objects;

void init_sequence_primitives(sequence_primitive_objects* result);

#endif
