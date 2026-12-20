#ifndef GUARD_PRIMITIVES_SORTING
#define GUARD_PRIMITIVES_SORTING

#include "core/structs.h"
#include "core/transforms.h"

typedef struct sorting_primitive_objects {
    primitive_proc sort_mutate;
    primitive_proc sort;
    primitive_proc remove_duplicates_mutate;
    primitive_proc remove_duplicates;
} sorting_primitive_objects;

void init_sorting_primitives(sorting_primitive_objects* result);

#endif
