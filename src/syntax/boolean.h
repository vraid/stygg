#ifndef GUARD_SYNTAX_BOOLEAN
#define GUARD_SYNTAX_BOOLEAN

#include "core/structs.h"
#include "core/transforms.h"
#include "expressions/normalisation.h"

typedef struct boolean_objects {
    primitive_proc and_element;
    primitive_proc or_element;
} boolean_objects;

void init_boolean_objects(boolean_objects* result);
void init_boolean_syntax(syntax_transform_objects* transforms);

#endif
