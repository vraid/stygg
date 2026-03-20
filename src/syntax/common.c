#include "common.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/syntax.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "util/ignore.h"

object* expression_identity_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, expr);
}

static object* expression_uninitialized_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);
    memory_space* stack = mem->stack;

    return alloc_error(stack, cont, alloc_string_4(stack, " uninitialized syntax: ", syntax_name(expression_syntax(expr)), ", ", phase_name(to_transform_table(table)->phase)));
}

void init_syntax_objects(primitive_syntax* syntax) {
    for (syntax_type type = 0; type < syntax_count; type++) {
        init_primitive_syntax(loc_static, type, &syntax[type]);
    }
}

void init_syntax_transforms(transform_struct* transforms) {
    for (phase_type phase = 0; phase < phase_count; phase++) {
        init_transform_table(loc_static, phase, &transforms[phase].table);
        for (syntax_type type = 0; type < syntax_count; type++) {
            transforms[phase].table.syntax[type] = (object*)&transforms[phase].syntax[type];
        }
    }
    for (syntax_type type = 0; type < syntax_count; type++) {
        for (phase_type phase = 0; phase < phase_count; phase++) {
            init_primitive_proc(loc_static, expression_uninitialized_proc, &transforms[phase].syntax[type]);
        }
    }
}
