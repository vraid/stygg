#include "conditional.h"

#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/objects.h"
#include "../core/types.h"
#include "../data/atomic.h"
#include "../object/alloc.h"
#include "../object/init.h"
#include "../sequence/destructure.h"

static object* if_proc(proc_input* input) {
    object* stx;
    object* env;
    destructure_2(input->args, &stx, &env);
    object* cond;
    object* a;
    object* b;
    destructure_3(stx, &cond, &a, &b);

    object* eval_call = alloc_proc_call(input->stack, eval_obj(input->def), alloc_array_1(input->stack, env), input->cont);
    object* eval_cont = alloc_continuation(input->stack, eval_call);
    object* return_call = alloc_proc_call(input->stack, if_return_obj(input->def), alloc_array_2(input->stack, a, b), eval_cont);
    object* return_cont = alloc_continuation(input->stack, return_call);
    return alloc_proc_call(input->stack, eval_obj(input->def), alloc_array_2(input->stack, cond, env), return_cont);
}

static object* if_return_proc(proc_input* input) {
    object* res;
    object* a;
    object* b;
    destructure_3(input->args, &res, &a, &b);

    return alloc_continuation_call(input->stack, input->cont, is_false(res) ? b : a);
}

void init_conditional_objects(conditional_objects* result) {
    init_primitive_syntax_and_procedure(location_static, if_proc, &result->if_syntax);
    init_primitive_procedure(location_static, if_return_proc, &result->if_return);
}
