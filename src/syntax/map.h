#ifndef GUARD_SYNTAX_MAP
#define GUARD_SYNTAX_MAP

#include "core/transforms.h"

typedef struct map_objects {
    primitive_proc perform;
} map_objects;

void init_map_objects(map_objects* result);
void init_map_syntax(syntax_transform_objects* transforms);

#endif
