#include "literal.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "data/expressions.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "util/ignore.h"

static object* normalise_literal_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, expr);
}

static object* eval_literal_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, a, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, expression_value(a));
}

static object* typecheck_literal_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, expr);
    memory_space* main = mem->main;
    object* literal = expression_value(expr);
    ignore_2(literal, main);
    return nothing_obj(def);
    // switch on.. types
    // atomic vs primitive funcs
    // lookup table
    // logical_type logic_type = object_type_logical_type(def, literal->type);
    // object* type_obj = typesystem_primitive_obj(def, logical_type_typesystem_type(logic_type));
    // return alloc_cont_call(main, context->cont, type_obj);
}

void init_literal_transforms(transform_struct* transforms) {
    init_procedure(loc_static, "normalise-literal", &normalise_literal_proc, &transforms[phase_normal].syntax[syntax_literal]);
    init_procedure(loc_static, "eval-literal", &eval_literal_proc, &transforms[phase_eval].syntax[syntax_literal]);
    init_procedure(loc_static, "typecheck-literal", typecheck_literal_proc, &transforms[phase_typecheck].syntax[syntax_literal]);
}
