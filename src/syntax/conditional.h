#ifndef GUARD_SYNTAX_CONDITIONAL
#define GUARD_SYNTAX_CONDITIONAL

#include "core/structs.h"
#include "core/transforms.h"

typedef struct conditional_objects {
    primitive_proc if_return;
} conditional_objects;

void init_conditional_objects(conditional_objects* result);
void init_conditional_syntax(syntax_transform_objects* transforms);

#endif
