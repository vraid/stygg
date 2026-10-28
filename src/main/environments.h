#ifndef GUARD_MAIN_ENVIRONMENTS
#define GUARD_MAIN_ENVIRONMENTS

#include "core/objects.h"
#include "core/structs.h"

typedef struct environment_objects {
    primitive_proc create;
    primitive_proc create_default;
    primitive_proc extend;
    primitive_proc extend_bindings;
} environment_objects;

object* environment_get(object* values, object* position);
void init_environment_objects(environment_objects* result);

#endif
