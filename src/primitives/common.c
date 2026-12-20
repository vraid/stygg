#include "common.h"

#include "collection/array.h"
#include "collection/index-array.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "util/ignore.h"

#include "core/type-names.h"

static object* identity_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, a);

    return alloc_cont_call(mem->main, context->cont, a);
}

static object* primitive_apply_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, arrays, proc);
    
    return alloc_proc_call(mem->main, proc, arrays, context->cont, context->on_error);
}

static object* call_discarding_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, ignored, proc, args);
    ignore_2(ignored, def);
    memory_space* main = mem->main;

    return alloc_proc_call(main, proc, args, context->cont, context->on_error);
}

static object* return_nth_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, seq, index);
    memory_space* main = mem->main;
    return alloc_cont_call(main, context->cont, sequence_nth_recursive(index, seq));
}

static object* reorder_values_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, values, indices);
    memory_space* main = mem->main;

    index_t count = array_length(indices);
    object* target = alloc_array_uninitialised(main, count);
    object** data = array_data(target);
    for (index_t n = 0; n < count; n++) {
        data[n] = sequence_nth_recursive(array_nth(n, indices), values);
    }
    return alloc_cont_call(main, context->cont, target);
}

void init_common_primitives(common_primitive_objects* result) {
    init_procedure(loc_static, "identity", &identity_proc, &result->identity);
    init_procedure(loc_static, "apply-primitive", &primitive_apply_proc, &result->call);
    init_procedure(loc_static, "call-discarding", &call_discarding_proc, &result->call_discarding);
    init_procedure(loc_static, "return-nth", &return_nth_proc, &result->return_nth);
    init_procedure(loc_static, "reorder-values", &reorder_values_proc, &result->reorder_values);
}
