#ifndef GUARD_PRIMITIVES_BOOLEAN
#define GUARD_PRIMITIVES_BOOLEAN

#include "core/structs.h"

typedef struct boolean_primitive_objects {
    primitive_proc is_false;
    primitive_proc is_true;
} boolean_primitive_objects;

void init_boolean_primitives(boolean_primitive_objects* result);

#endif
