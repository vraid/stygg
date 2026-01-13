#ifndef GUARD_PRIMITIVES_H
#define GUARD_PRIMITIVES_H

#include "../core/objects.h"
#include "../core/types.h"

procedure_signature* primitive_procedure_proc(object* obj);
procedure_signature* primitive_proc(object* obj);
object* primitive_function_procedure(object* obj);
object* primitive_syntax_procedure(object* obj);

#endif
