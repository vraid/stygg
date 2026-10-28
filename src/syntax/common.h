#ifndef GUARD_SYNTAX_COMMON
#define GUARD_SYNTAX_COMMON

#include "core/definitions.h"
#include "core/objects.h"
#include "core/transform.h"
#include "memory/types.h"

object* expression_identity_proc(procmem* mem, defs* def, context* context);

void init_syntax_objects(primitive_syntax* syntax);
void init_syntax_transforms(transform_struct* transforms);

#endif
