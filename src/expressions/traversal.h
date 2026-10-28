#ifndef GUARD_EXPRESSIONS_TRAVERSAL
#define GUARD_EXPRESSIONS_TRAVERSAL

#include "core/structs.h"

typedef struct traversal_objects {
    primitive_proc expression;
    primitive_proc accept_any;
    primitive_proc reject_syntax;
    primitive_proc make_syntax;
    primitive_proc sequence;
    primitive_proc sequence_custom;
    primitive_proc sequence_element;
} traversal_objects;

void init_traversal_objects(traversal_objects* result);

#endif
