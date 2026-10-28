#ifndef GUARD_LOGIC_ORDERING
#define GUARD_LOGIC_ORDERING

#include "core/structs.h"
#include "core/types.h"

typedef struct ordering_objects {
    compare_func* comparison[logical_type_count];
    compare_func* type_comparison[typesystem_type_count];
} ordering_objects;

void init_ordering_objects(ordering_objects* result);
int compare(defs* def, object* a, object* b);

#endif
