#ifndef GUARD_TYPESYSTEM_CLOSURE
#define GUARD_TYPESYSTEM_CLOSURE

#include "core/transforms.h"

typedef struct closure_objects {
    primitive_proc closure;
    primitive_proc make;
    primitive_proc traverse;
} closure_objects;

void init_closure_objects(closure_objects* result);
void init_closure_transforms(syntax_transform* transforms);

#endif
