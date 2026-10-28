#ifndef GUARD_PRIMITIVES_SET
#define GUARD_PRIMITIVES_SET

#include "core/structs.h"

typedef struct set_primitive_objects {
    primitive_proc make;
    primitive_proc contains;
} set_primitive_objects;

void init_set_primitives(set_primitive_objects* result);

#endif
