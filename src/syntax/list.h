#ifndef GUARD_SYNTAX_LIST
#define GUARD_SYNTAX_LIST

#include "core/transforms.h"

typedef struct list_objects {
    primitive_proc make;
} list_objects;

void init_list_objects(list_objects* result);
void init_list_syntax(syntax_transform_objects* transforms);

#endif
