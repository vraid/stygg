#ifndef GUARD_EXPRESSIONS_TRANSFORM
#define GUARD_EXPRESSIONS_TRANSFORM

#include "core/structs.h"
#include "core/transforms.h"
#include "memory/types.h"

typedef struct transform_objects {
    primitive_proc expression;
    primitive_proc accept_any;
    primitive_proc reject_syntax;
    primitive_proc make_syntax;
    primitive_proc sequence;
} transform_objects;

object* expression_identity_proc(procmem* mem, defs* def, context* context);
void init_syntax_transforms(syntax_transform* transforms, char* name);
void init_transform_objects(transform_objects* result);

#endif
