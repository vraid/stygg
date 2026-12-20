#ifndef GUARD_SYNTAX_LAMBDA
#define GUARD_SYNTAX_LAMBDA

#include "core/structs.h"
#include "core/transforms.h"

typedef struct lambda_objects {
    primitive_proc normalise_return;
    primitive_proc typecheck_make;
} lambda_objects;

void init_lambda_objects(lambda_objects* result);
void init_lambda_syntax(syntax_transform_objects* transforms);

#endif
