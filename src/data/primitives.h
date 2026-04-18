#ifndef GUARD_PRIMITIVES_H
#define GUARD_PRIMITIVES_H

#include "core/objects.h"
#include "core/structs.h"

procedure_signature* primitive_proc_proc(object* obj);
object* primitive_function_procedure(object* obj);
object* primitive_syntax_procedure(object* table, object* obj);

#endif
