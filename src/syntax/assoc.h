#ifndef GUARD_SYNTAX_ASSOC
#define GUARD_SYNTAX_ASSOC

#include "core/structs.h"
#include "core/transform.h"

typedef struct assoc_objects {
    primitive_proc normalise_pair;
} assoc_objects;

void init_assoc_objects(assoc_objects* result);
void init_assoc_transforms(transform_struct* transforms);

#endif
