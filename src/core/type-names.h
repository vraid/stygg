#ifndef GUARD_TYPE_NAMES_H
#define GUARD_TYPE_NAMES_H

#include "types.h"

char* type_name(object_type type);
char* syntax_name(syntax_type type);
char* phase_name(phase_type type);
char* typesystem_primitive_type_name(typesystem_primitive_type type);

void init_type_names();
void init_syntax_names();
void init_phase_names();
void init_typesystem_primitive_type_names();

#endif
