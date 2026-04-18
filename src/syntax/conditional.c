#include "conditional.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "util/ignore.h"

static object* validate_if_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    if (sequence_length(expression_value(expr)) != 3) {
        return alloc_error(stack, cont, alloc_string(stack, "invalid if syntax"));
    }
    else {
        return alloc_continuation_call(stack, cont, expr);
    }
}

static object* eval_if_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* stack = mem->stack;

    object* eval_call = alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_2(mem->stack, def, env, table), cont);
    object* eval_cont = alloc_continuation(stack, eval_call);
    object* return_call = alloc_proc_call(stack, if_return_obj(def), alloc_seq_3(mem->stack, def, a, b, table), eval_cont);
    object* return_cont = alloc_continuation(stack, return_call);
    return alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_3(mem->stack, def, cond, env, table), return_cont);
}

static object* eval_if_return_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_4(args, res, a, b, table);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, is_false(res) ? b : a);
}

void init_conditional_objects(conditional_objects* result) {
    init_primitive_proc(loc_static, eval_if_return_proc, &result->if_return);
}

void init_conditional_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, validate_if_proc, &transforms[phase_validate].syntax[syntax_if]);
    init_primitive_proc(loc_static, eval_if_proc, &transforms[phase_eval].syntax[syntax_if]);
}
