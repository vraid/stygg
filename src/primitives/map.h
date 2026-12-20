#ifndef GUARD_PRIMITIVES_MAP
#define GUARD_PRIMITIVES_MAP

#include "core/structs.h"

typedef struct map_primitive_objects {
    primitive_proc element;
    primitive_proc sequence;
} map_primitive_objects;

void init_map_primitives(map_primitive_objects* result);

#endif
