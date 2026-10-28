#ifndef GUARD_SYNTAX_CONDITIONAL
#define GUARD_SYNTAX_CONDITIONAL

#include "core/structs.h"
#include "core/transform.h"

typedef struct conditional_objects {
    primitive_proc if_return;
} conditional_objects;

void init_conditional_objects(conditional_objects* result);
void init_conditional_transforms(transform_struct* transforms);

#endif
