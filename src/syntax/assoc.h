#ifndef GUARD_SYNTAX_ASSOC
#define GUARD_SYNTAX_ASSOC

#include "core/structs.h"
#include "core/transforms.h"

typedef struct assoc_objects {
    primitive_proc normalise_pair;
    primitive_proc normalise_to_arrays;
    primitive_proc typecheck_keys;
    primitive_proc typecheck_values;
    primitive_proc typecheck_make;
} assoc_objects;

void init_assoc_objects(assoc_objects* result);
void init_assoc_syntax(syntax_transform_objects* transforms);

#endif
