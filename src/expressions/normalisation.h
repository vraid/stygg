#ifndef GUARD_EXPRESSIONSS_TAG
#define GUARD_EXPRESSIONSS_TAG

#include "core/structs.h"
#include "core/transforms.h"
#include "memory/types.h"

typedef struct normalisation_objects {
    primitive_proc by_type[type_count];
    primitive_proc list_by_bracket_type[bracket_count];
    primitive_proc list_initial;
    primitive_proc uniform;
} normalisation_objects;

object* normalise_uniform_proc(procmem* mem, defs* def, context* context);
void init_normalisation_objects(normalisation_objects* result);
void init_normalisation_transforms(syntax_transform* transforms);

#endif
