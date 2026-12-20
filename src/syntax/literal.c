#include "literal.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/expressions.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "util/ignore.h"

static object* literal_normalise_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, expr);
}

static object* literal_type(memory_space* space, defs* def, object* obj) {
    ignore_1(def);
    if (obj->type == type_primitive_function) {
        return to_primitive_function(obj)->type;
    }
    typesystem_primitive_type type = typesystem_primitive_none;
    switch (obj->type) {
        case type_boolean: {
            type = typesystem_primitive_boolean;
            break;
        }
        case type_string: {
            type = typesystem_primitive_string;
            break;
        }
        default: {
        }
    }
    return alloc_type_constructor_expr(space, alloc_type_tag_expr(space, alloc_symbol(space, typesystem_primitive_type_name(type))), empty_array_obj(def));
}

static object* literal_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* literal = expression_value(expr);
    object* type = literal_type(main, def, literal);
    object* order = alloc_array_3(main,
        alloc_indices_2(main, 0, 0),
        alloc_indices_1(main, 1),
        alloc_indices_2(main, 0, 1));
    object* reorder_cont = alloc_cont_proc_call(main, reorder_values_obj(def), alloc_array_1(main, order), context->cont, on_error);
    object* link_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_1(main, empty_hash_table_obj(def, 2))), reorder_cont, on_error);
    return alloc_proc_call(main, instantiate_type_scheme_obj(def), alloc_array_2(main, type, nextvar), link_cont, context->on_error);
}

static object* literal_eval_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, a, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, expression_value(a));
}

void init_literal_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-literal", &literal_normalise_proc, &transforms->normalise.syntax[syntax_literal]);
    init_procedure(loc_static, "typecheck-literal", &literal_typecheck_proc, &transforms->type_infer.syntax[syntax_literal]);
    init_procedure(loc_static, "eval-literal", &literal_eval_proc, &transforms->eval.syntax[syntax_literal]);
}
