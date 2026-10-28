#include "common.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/syntax.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/expressions.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "util/ignore.h"

object* expression_identity_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, expr);
}

static object* expression_uninitialised_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    return alloc_error(main, context->cont, alloc_string_4(main, " uninitialised syntax: ", syntax_name(expression_syntax(expr)), ", ", phase_name(to_transform_table(table)->phase)));
}

void init_syntax_objects(primitive_syntax* syntax) {
    for (syntax_type type = 0; type < syntax_count; type++) {
        init_syntax(loc_static, type, &syntax[type]);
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
            init_procedure(loc_static, "uninitialised", &expression_uninitialised_proc, &transforms[phase].syntax[type]);
        }
    }
}
