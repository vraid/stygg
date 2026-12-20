#ifndef GUARD_PRIMITIVES_REDUCE
#define GUARD_PRIMITIVES_REDUCE

#include "core/structs.h"

typedef struct reduce_primitive_objects {
    primitive_proc reduce;
} reduce_primitive_objects;

void init_reduce_primitives(reduce_primitive_objects* result);

#endif
