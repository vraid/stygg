#ifndef GUARD_SYNTAX_LET
#define GUARD_SYNTAX_LET

#include "core/structs.h"
#include "core/transforms.h"

typedef struct let_objects {
    primitive_proc normalise_return;
    primitive_proc normalise_value;
    primitive_proc typecheck_value;
    primitive_proc eval_value;
} let_objects;

void init_let_objects(let_objects* result);
void init_let_syntax(syntax_transform_objects* transforms);

#endif
