#include "array.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "util/ignore.h"

static object* validate_array_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;
    
    return alloc_continuation_call(stack, cont, expr);
}

static object* eval_array_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    return alloc_proc_call(stack, traverse_sequence_obj(def), alloc_seq_3(mem->stack, def, expression_value(expr), env, table), cont);
}

void init_array_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, &validate_array_proc, &transforms[phase_validate].syntax[syntax_array]);
    init_primitive_proc(loc_static, &eval_array_proc, &transforms[phase_eval].syntax[syntax_array]);
}
