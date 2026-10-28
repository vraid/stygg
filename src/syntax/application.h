#ifndef GUARD_SYNTAX_APPLICATION
#define GUARD_SYNTAX_APPLICATION

#include "core/structs.h"
#include "core/transform.h"

typedef struct application_objects {
    primitive_proc apply_call;
} application_objects;

void init_application_objects(application_objects* result);
void init_application_transforms(transform_struct* transforms);

#endif
