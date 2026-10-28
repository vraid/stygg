#ifndef GUARD_PRIMITIVES_ASSOC
#define GUARD_PRIMITIVES_ASSOC

#include "core/structs.h"

typedef struct assoc_primitive_objects {
    primitive_proc get;
    primitive_proc make;
    primitive_proc merge;
} assoc_primitive_objects;

void init_assoc_primitives(assoc_primitive_objects* result);

#endif
