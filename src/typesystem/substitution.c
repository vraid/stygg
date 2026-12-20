#include "substitution.h"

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

static object* substitute_type_variable_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, subs, table);
    memory_space* main = mem->main;
    object* cont = context->cont;

    hash_table* hash = to_hash_table(subs);
    hash_lookup_result lookup = hash_lookup(def, hash, expr);
    return lookup.found
        ? alloc_proc_call(main, substitute_perform_obj(def), alloc_array_2(main, subs, hash_get(hash, lookup)), cont, context->on_error)
        : alloc_cont_call(main, cont, expr);
}

static object* substitute_type_tag_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    return alloc_cont_call(mem->main, context->cont, expr);
}

static object* substitute_type_default_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* make_cont = alloc_cont_proc_call(main, make_syntax_obj(def), alloc_array_1(main, expr), context->cont, on_error);
    return alloc_proc_call(main, transform_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), make_cont, on_error);
}

static object* substitute_type_perform_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, subs, expr);
    memory_space* main = mem->main;
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, expr, subs, type_substitute_transform_table_obj(def)), context->cont, context->on_error);
}

static object* substitute_type_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, subs, expr);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* link_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_1(main, subs)), context->cont, on_error);
    return alloc_proc_call(main, substitute_perform_obj(def), alloc_array_2(main, subs, expr), link_cont, context->on_error);
}

static object* substitute_instantiated_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr_var, subs);
    capture_2(expr_var, expr, nextvar);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* link_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_1(main, nextvar)), context->cont, on_error);
    return alloc_proc_call(main, substitute_perform_obj(def), alloc_array_2(main, subs, expr), link_cont, context->on_error);
}

void init_substitution_objects(substitution_objects* result) {
    init_procedure(loc_static, "type-substitute", &substitute_type_proc, &result->substitute);
    init_procedure(loc_static, "type-substitute-instantiated", &substitute_instantiated_proc, &result->substitute_instantiated);
    init_procedure(loc_static, "type-substitute-perform", &substitute_type_perform_proc, &result->substitute_perform);
}

void init_substitution_transforms(syntax_transform* transforms) {
    for (syntax_type type = syntax_none; type < syntax_count; type++) {
        init_procedure(loc_static, "type-substitute-default", &substitute_type_default_proc, &transforms->syntax[type]);
    }
    init_procedure(loc_static, "type-substitute-variable", &substitute_type_variable_proc, &transforms->syntax[syntax_type_variable]);
    init_procedure(loc_static, "type-substitute-tag", &substitute_type_tag_proc, &transforms->syntax[syntax_type_tag]);
}
