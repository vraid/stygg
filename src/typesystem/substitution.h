#ifndef GUARD_TYPESYSTEM_SUBSTITUTION
#define GUARD_TYPESYSTEM_SUBSTITUTION

#include "core/structs.h"
#include "core/transforms.h"

typedef struct substitution_objects {
    primitive_proc substitute;
    primitive_proc substitute_instantiated;
    primitive_proc substitute_perform;
} substitution_objects;

void init_substitution_objects(substitution_objects* result);
void init_substitution_transforms(syntax_transform* transforms);

#endif
