#include "primitives.h"

#include "core/objects.h"
#include "object/casting.h"

procedure_signature* primitive_proc_proc(object* obj) {
    return to_primitive_proc(obj)->proc;
}

object* primitive_function_procedure(object* obj) {
    return to_primitive_function(obj)->procedure;
}

object* primitive_syntax_procedure(object* table, object* obj) {
    return to_transform_table(table)->syntax[to_primitive_syntax(obj)->type];
}
