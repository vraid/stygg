#include "closure.h"

#include "collection/destructure.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/transforms.h"
#include "core/types.h"
#include "collection/array.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "data/expressions.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "util/ignore.h"

#include "core/type-names.h"

static object* type_closure_variable_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, vars, first_table);
    capture_2(first_table, firstvar, table);
    memory_space* main = mem->main;

    capture_1(expression_value(expr), typevar);
    char is_free = (to_index(typevar)->value < to_index(firstvar)->value) || sequence_contains_unsorted(mem->reserve, def, vars, expr);
    return alloc_cont_call(main, context->cont, is_free ? vars : alloc_list(main, expr, vars));
}

static object* type_closure_tag_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, vars, first_table);
    return alloc_cont_call(mem->main, context->cont, vars);
}

static object* type_closure_default_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, vars, first_table);
    memory_space* main = mem->main;
    return alloc_proc_call(main, reduce_obj(def), alloc_array_4(main, vars, expression_value(expr), type_closure_traverse_obj(def), first_table), context->cont, context->on_error);
}

static object* type_closure_traverse_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, vars, expr, first_table);
    capture_2(first_table, firstvar, table);
    memory_space* main = mem->main;
    return alloc_proc_call(main, to_transform_table(table)->syntax[expression_syntax(expr)], alloc_array_3(main, expr, vars, first_table), context->cont, context->on_error);
}

static object* type_closure_make_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, vars, expr);
    memory_space* main = mem->main;

    object* quantifiers = sequence_reverse(main, mem->reserve, vars);
    return alloc_cont_call(main, context->cont, is_sequence_end(quantifiers) ? expr : alloc_type_scheme_expr(main, quantifiers, expr));
}

static object* type_closure_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr_subs_var, firstvar);
    capture_3(expr_subs_var, expr, subs, nextvar);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* link_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_2(main, subs, nextvar)), context->cont, on_error);
    object* make_cont = alloc_cont_proc_call(main, type_closure_make_obj(def), alloc_array_1(main, expr), link_cont, on_error);
    return alloc_proc_call(main, type_closure_traverse_obj(def), alloc_array_3(main, empty_list_obj(def), expr, alloc_array_2(main, firstvar, type_closure_transform_table_obj(def))), make_cont, context->on_error);
}

void init_closure_objects(closure_objects* result) {
    init_procedure(loc_static, "type-closure", &type_closure_proc, &result->closure);
    init_procedure(loc_static, "type-closure-make", &type_closure_make_proc, &result->make);
    init_procedure(loc_static, "type-closure-traverse", &type_closure_traverse_proc, &result->traverse);
}

void init_closure_transforms(syntax_transform* transforms) {
    for (syntax_type type = syntax_none; type < syntax_count; type++) {
        init_procedure(loc_static, "type-closure-default", &type_closure_default_proc, &transforms->syntax[type]);
    }
    init_procedure(loc_static, "type-closure-variable", &type_closure_variable_proc, &transforms->syntax[syntax_type_variable]);
    init_procedure(loc_static, "type-closure-tag", &type_closure_tag_proc, &transforms->syntax[syntax_type_tag]);
}
