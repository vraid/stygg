#ifndef GUARD_TYPESYSTEM_COMMON
#define GUARD_TYPESYSTEM_COMMON

#include "core/structs.h"

typedef struct typesystem_objects {
    primitive_proc instantiate_type_scheme;
    primitive_proc make_type_constructor_mono;
    primitive_proc make_type_constructor_poly;
} typesystem_objects;

void init_typesystem_objects(typesystem_objects* result);

#endif
