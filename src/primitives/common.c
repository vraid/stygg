#include "common.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "util/ignore.h"

static object* identity_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_1(args, a);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, a);
}

void init_common_primitives(common_primitive_objects* result) {
    init_primitive_proc(loc_static, &identity_proc, &result->identity);
}
