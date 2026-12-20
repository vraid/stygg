#include "transform.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/transforms.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/primitives.h"
#include "data/expressions.h"
#include "main/environments.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "util/ignore.h"

object* expression_identity_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, expr);
}

static object* transform_expression_proc(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* reject_call = alloc_cont_proc_call(main, transform_reject_syntax_obj(def), empty_list_obj(def), context->cont, on_error);
    return alloc_proc_call(main, transform_accept_any_obj(def), context->args, reject_call, on_error);
}

static object* transform_accept_any_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);

    return alloc_proc_call(mem->main, to_transform_table(table)->syntax[expression_syntax(expr)], context->args, context->cont, context->on_error);
}

static object* transform_reject_syntax_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, a);

    memory_space* main = mem->main;
    if (a->type == type_expression && expression_value(a)->type == type_primitive_syntax) {
        return alloc_cont_call(main, context->on_error, alloc_error(main, context->cont, alloc_string(main, "syntax in non-initial position")));
    }
    return alloc_cont_call(main, context->cont, a);
}

static object* make_syntax_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, a, template);
    memory_space* main = mem->main;

    object* new_expr = alloc_expression(main, expression_syntax(template), a);
    return alloc_cont_call(main, context->cont, new_expr);
}

static object* transform_sequence_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, seq, env, table);
    memory_space* main = mem->main;

    return alloc_proc_call(main, map_sequence_obj(def), alloc_array_3(main, seq, transform_expression_obj(def), alloc_array_2(main, env, table)), context->cont, context->on_error);
}

static object* expression_uninitialised_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->on_error, alloc_error(main, context->cont, alloc_string_4(main, " uninitialised syntax: ", syntax_name(expression_syntax(expr)), ", ", to_transform_table(table)->name)));
}

void init_syntax_transforms(syntax_transform* transforms, char* name) {
    init_transform_table(loc_static, name, &transforms->table);
    for (syntax_type type = 0; type < syntax_count; type++) {
        transforms->table.syntax[type] = (object*)&transforms->syntax[type];
    }
    for (syntax_type type = 0; type < syntax_count; type++) {
        init_procedure(loc_static, "uninitialised", &expression_uninitialised_proc, &transforms->syntax[type]);
    }
}

void init_transform_objects(transform_objects* result) {
    init_procedure(loc_static, "transform-expression", &transform_expression_proc, &result->expression);
    init_procedure(loc_static, "transform-accept-any", &transform_accept_any_proc, &result->accept_any);
    init_procedure(loc_static, "transform-reject-syntax", &transform_reject_syntax_proc, &result->reject_syntax);
    init_procedure(loc_static, "make-syntax", &make_syntax_proc, &result->make_syntax);
    init_procedure(loc_static, "transform-sequence", &transform_sequence_proc, &result->sequence);
}
