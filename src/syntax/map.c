#include "map.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/list.h"

static object* normalise_map_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (sequence_length(expression_value(expr)) != 2) {
        return alloc_cont_call(main, on_error, alloc_error(main, context->cont, alloc_string(main, "invalid map syntax")));
    }
    else {
        return alloc_proc_call(main, normalise_uniform_obj(def), context->args, context->cont, on_error);
    }
}

static object* eval_map_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    capture_2(expression_value(expr), func, seq);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* perform_call = alloc_cont_proc_call(main, map_perform_obj(def), empty_list_obj(def), context->cont, on_error);
    object* array_expr = alloc_expression(main, syntax_array, alloc_array_2(main, func, seq));
    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, array_expr, env, table), perform_call, on_error);
}

static object* eval_map_perform_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, arrs);
    capture_2(arrs, func, seq);
    memory_space* main = mem->main;

    // needs to apply functions, not procedures
    return alloc_proc_call(main, map_sequence_obj(def), alloc_array_3(main, seq, func, empty_list_obj(def)), context->cont, context->on_error);
}

void init_map_objects(map_objects* result) {
    init_procedure(loc_static, "eval-map-perform", &eval_map_perform_proc, &result->perform);
}

void init_map_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "normalise-map", &normalise_map_proc, &transforms->normalise.syntax[syntax_map]);
    init_procedure(loc_static, "eval-map", &eval_map_proc, &transforms->eval.syntax[syntax_map]);
}
