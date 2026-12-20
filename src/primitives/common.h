#ifndef GUARD_PROCEDURES_COMMON
#define GUARD_PROCEDURES_COMMON

#include "core/structs.h"

typedef struct common_primitive_objects {
    primitive_proc identity;
    primitive_proc call;
    primitive_proc call_discarding;
    primitive_proc return_nth;
    primitive_proc reorder_values;
} common_primitive_objects;

void init_common_primitives(common_primitive_objects* result);

#endif
