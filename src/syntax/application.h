#ifndef GUARD_SYNTAX_APPLICATION
#define GUARD_SYNTAX_APPLICATION

#include "core/structs.h"
#include "core/transforms.h"

typedef struct application_objects {
    primitive_proc apply_call;
    primitive_proc typecheck_apply_unify;
} application_objects;

void init_application_objects(application_objects* result);
void init_application_syntax(syntax_transform_objects* transforms);

#endif
