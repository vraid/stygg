#include "procedures.h"

#include "../core/input.h"
#include "../core/objects.h"
#include "../core/types.h"
#include "../object/alloc.h"
#include "../object/init.h"
#include "../sequence/destructure.h"

static object* identity_proc(proc_input* input) {
    object* a;
    destructure_1(input->args, &a);

    return alloc_continuation_call(input->stack, input->cont, a);
}

void init_util_objects(util_objects* result) {
    init_primitive_procedure(location_static, identity_proc, &result->identity);
}
