#include "boolean.h"

#include "collection/destructure.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"

static object* is_false_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, a);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, boolean_obj(def, is_false(a)));
}

static object* is_true_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, a);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, boolean_obj(def, is_true(a)));
}

void init_boolean_primitives(boolean_primitive_objects* result) {
    init_procedure(loc_static, "is-false", &is_false_proc, &result->is_false);
    init_procedure(loc_static, "is-true", &is_true_proc, &result->is_true);
}
