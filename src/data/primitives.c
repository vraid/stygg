#include "primitives.h"

#include "../core/objects.h"
#include "../object/casting.h"

procedure_signature* primitive_procedure_proc(object* obj) {
    return to_primitiv_procedure(obj)->proc;
}

procedure_signature* primitive_proc(object* obj) {
    switch (obj->type) {
        case type_primitive_procedure: {
            return primitive_procedure_proc(obj);
        }
        case type_primitive_function: {
            return primitive_procedure_proc(primitive_function_procedure(obj));
        }
        case type_primitive_syntax: {
            return primitive_procedure_proc(primitive_syntax_procedure(obj));
        }
        default: {
            return 0;
        }
    }
}

object* primitive_function_procedure(object* obj) {
    return to_primitive_function(obj)->procedure;
}

object* primitive_syntax_procedure(object* obj) {
    return to_primitive_syntax(obj)->procedure;
}
