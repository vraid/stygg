#include "common.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "util/ignore.h"

static object* identity_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, a);

    return alloc_cont_call(mem->main, context->cont, a);
}

static object* primitive_apply_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, arrays, proc);
    
    return alloc_proc_call(mem->main, proc, arrays, context->cont);
}

static object* call_discarding_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, ignored, proc, args);
    ignore_2(ignored, def);
    memory_space* main = mem->main;

    return alloc_proc_call(main, proc, args, context->cont);

}

void init_common_primitives(common_primitive_objects* result) {
    init_procedure(loc_static, "identity", &identity_proc, &result->identity);
    init_procedure(loc_static, "apply-primitive", &primitive_apply_proc, &result->call);
    init_procedure(loc_static, "call-discarding", &call_discarding_proc, &result->call_discarding);
}
