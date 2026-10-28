#include "assoc.h"

#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/init.h"
#include "object/size.h"
#include "syntax/common.h"
#include "util/ignore.h"

#include <stdlib.h>

static object* assoc_pair_normalise_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* pair = expression_value(expr);
    if (!is_sequence(pair) || sequence_length(pair) != 2) {
        return alloc_error(main, context->cont, alloc_string(main, "invalid assoc syntax"));
    }
    object* aux_expr = alloc_expression(main, syntax_aux, pair);
    object* syntax_call = alloc_cont_proc_call(main, traverse_make_syntax_obj(def), alloc_array_1(main, aux_expr), context->cont);
    return alloc_proc_call(main, traverse_sequence_obj(def), alloc_array_3(main, pair, env, table), syntax_call);
}

static object* assoc_normalise_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    object* pairs = expression_value(expr);
    if (!is_sequence(pairs)) {
        return alloc_error(main, context->cont, alloc_string(main, "invalid assoc syntax"));
    }
    object* syntax_call = alloc_cont_proc_call(main, traverse_make_syntax_obj(def), alloc_array_1(main, expr), context->cont);
    return alloc_proc_call(main, traverse_sequence_custom_obj(def), alloc_array_3(main, pairs, assoc_normalise_pair_obj(def), alloc_array_2(main, env, table)), syntax_call);
}

static object* assoc_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;

    object* pairs = expression_value(expr);
    index_t length = sequence_length(pairs);
    memory_size req = memory_req_default_stack(mem, 2 * array_size(length));
    if (memory_insufficient(mem, req)) {
        return alloc_memory_request(main, req, context->call);
    }
    object* keys = alloc_array_uninitialised(main, length);
    object* values = alloc_array_uninitialised(main, length);
    object** key_data = array_data(keys);
    object** value_data = array_data(values);
    for (index_t n = 0; n < length; n++) {
        sequence_split split = alloc_sequence_split(reserve, def, pairs);
        object* pair = expression_value(split.first);
        destructure_2(pair, key_data+n, value_data+n);
        pairs = split.rest;
    }
    object* make_call = alloc_cont_proc_call(main, call_obj(def), alloc_array_1(main, assoc_make_obj(def)), context->cont);
    object* key_expr = alloc_expression(main, syntax_array, keys);
    object* value_expr = alloc_expression(main, syntax_array, values);
    object* array_expr = alloc_expression(main, syntax_array, alloc_array_2(main, key_expr, value_expr));
    return alloc_proc_call(main, traverse_expression_obj(def), alloc_array_3(main, array_expr, env, table), make_call);
}

void init_assoc_objects(assoc_objects* result) {
    init_procedure(loc_static, "normalise-assoc-pair", &assoc_pair_normalise_proc, &result->normalise_pair);
}

void init_assoc_transforms(transform_struct* transforms) {
    init_procedure(loc_static, "normalise-assoc", &assoc_normalise_proc, &transforms[phase_normal].syntax[syntax_assoc]);
    init_procedure(loc_static, "eval-assoc", &assoc_eval_proc, &transforms[phase_eval].syntax[syntax_assoc]);
}
