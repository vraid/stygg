#ifndef GUARD_CORE_TRANSFORMS
#define GUARD_CORE_TRANSFORMS

#include "core/structs.h"
#include "core/types.h"

typedef struct syntax_transform {
    transform_table table;
    primitive_proc syntax[syntax_count];
} syntax_transform;

typedef struct syntax_transform_objects {
    syntax_transform normalise;
    syntax_transform eval;
    syntax_transform type_closure;
    syntax_transform type_substitute;
    syntax_transform type_infer;
} syntax_transform_objects;

#endif
