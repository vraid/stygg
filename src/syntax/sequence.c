#include "sequence.h"

#include "core/definitions.h"
#include "data/expressions.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "util/ignore.h"

static object* validate_sequence_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;
    return alloc_continuation_call(stack, cont, expr);
}

static object* eval_array_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* stack = mem->stack;

    object* array_call = alloc_proc_call(stack, to_array_obj(def), empty_list_obj(def), cont);
    object* array_cont = alloc_continuation(stack, array_call);
    return alloc_proc_call(stack, traverse_sequence_obj(def), alloc_seq_3(mem->stack, def, expression_value(expr), env, table), array_cont);
}

static object* eval_list_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    capture_3(expression_value(expr), cond, a, b);
    memory_space* stack = mem->stack;

    return alloc_proc_call(stack, traverse_sequence_obj(def), alloc_seq_3(mem->stack, def, expression_value(expr), env, table), cont);
}

void init_sequence_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, &validate_sequence_proc, &transforms[phase_validate].syntax[syntax_array]);
    init_primitive_proc(loc_static, &eval_array_proc, &transforms[phase_eval].syntax[syntax_array]);

    init_primitive_proc(loc_static, &validate_sequence_proc, &transforms[phase_validate].syntax[syntax_list]);
    init_primitive_proc(loc_static, &eval_list_proc, &transforms[phase_eval].syntax[syntax_list]);
}
