#ifndef GUARD_TYPESYSTEM_UNIFICATION
#define GUARD_TYPESYSTEM_UNIFICATION

#include "core/structs.h"

typedef struct unification_objects {
    primitive_proc unify;
    primitive_proc unify_arrays;
    primitive_proc extend_substitution;
    primitive_proc make_tagged;
    primitive_proc reduce;
} unification_objects;

void init_unification_objects(unification_objects* result);

#endif
