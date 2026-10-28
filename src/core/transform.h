#ifndef GUARD_CORE_TRANSFORM
#define GUARD_CORE_TRANSFORM

#include "core/structs.h"
#include "core/syntax.h"

typedef struct transform_struct {
    transform_table table;
    primitive_proc syntax[syntax_count];
} transform_struct;

#endif
