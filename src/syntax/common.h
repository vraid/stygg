#ifndef GUARD_SYNTAX_COMMON
#define GUARD_SYNTAX_COMMON

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"

object* expression_identity_proc(memory* mem, def* def, object* args, object* cont);

void init_syntax_objects(primitive_syntax* syntax);
void init_syntax_transforms(transform_struct* transforms);

#endif
