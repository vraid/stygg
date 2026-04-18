#include "atoms.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "data/expressions.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/destructure.h"
#include "util/ignore.h"

static typesystem_primitive_type logical_type_typesystem_type(logical_type type) {
    switch (type) {
        case logical_type_boolean: {
            return typesystem_primitive_boolean;
        }
        case logical_type_string: {
            return typesystem_primitive_string;
        }
        case logical_type_symbol: {
            return typesystem_primitive_symbol;
        }
        default: {
            return typesystem_primitive_none;
        }
    }
}

static object* validate_atom_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, expr);
}

static object* eval_atom_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, a, env, table);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, expression_value(a));
}

static object* typecheck_atom_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, expr);
    memory_space* stack = mem->stack;
    object* atom = expression_value(expr);
    logical_type logic_type = object_type_logical_type(def, atom->type);
    object* type_obj = typesystem_primitive_obj(def, logical_type_typesystem_type(logic_type));
    object* typed_expr = alloc_expression(stack, expression_brackets(expr), expression_syntax(expr), type_obj, atom);
    return alloc_continuation_call(stack, cont, typed_expr);
}

void init_atom_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, validate_atom_proc, &transforms[phase_validate].syntax[syntax_atom]);
    init_primitive_proc(loc_static, eval_atom_proc, &transforms[phase_eval].syntax[syntax_atom]);
    init_primitive_proc(loc_static, typecheck_atom_proc, &transforms[phase_typecheck].syntax[syntax_atom]);
}
