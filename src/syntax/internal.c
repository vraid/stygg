#include "internal.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "syntax/common.h"
#include "util/ignore.h"

static object* validate_atom_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, expr);
}

static object* eval_atom_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, a, env, table);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, expression_value(a));
}

void init_internal_syntax_transforms(transform_struct* transforms) {
    init_primitive_proc(loc_static, validate_atom_proc, &transforms[phase_validate].syntax[syntax_value]);
    init_primitive_proc(loc_static, eval_atom_proc, &transforms[phase_eval].syntax[syntax_value]);
    init_primitive_proc(loc_static, expression_identity_proc, &transforms[phase_validate].syntax[syntax_array]);
}
