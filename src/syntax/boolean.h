#ifndef GUARD_SYNTAX_BOOLEAN
#define GUARD_SYNTAX_BOOLEAN

#include "core/structs.h"
#include "core/transform.h"
#include "expressions/normalisation.h"

typedef struct boolean_objects {
    primitive_proc and_element;
    primitive_proc or_element;
} boolean_objects;

void init_boolean_objects(boolean_objects* result);
void init_boolean_transforms(transform_struct* transforms);

#endif
