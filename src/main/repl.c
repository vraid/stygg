#include "repl.h"

#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/objects.h"
#include "../object/alloc.h"
#include "../object/init.h"
#include "../sequence/destructure.h"

static object* repl_loop(proc_input* input) {
    memory_space* stack = input->stack;
    object* cont = input->cont;

//    printf("stack remaining: %llu\n", stack->size - stack->used);

    object* nothing = nothing_obj(input->def);
    object* loop_call = alloc_proc_call(stack, repl_loop_obj(input->def), nothing, cont);
    object* loop_cont = alloc_discarding_continuation(stack, loop_call);
    object* eval_call = alloc_proc_call(stack, repl_eval_obj(input->def), alloc_list(stack, nothing, nothing), loop_cont);
    object* eval_cont = alloc_discarding_continuation(stack, eval_call);
    return alloc_proc_call(stack, repl_print_obj(input->def), alloc_list(stack, nothing, nothing), eval_cont);
}

static object* repl_read(proc_input* input) {
    return nothing_obj(input->def);
}

static object* repl_eval(proc_input* input) {
//    printf("eval\n");
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* repl_print(proc_input* input) {
//    printf("print\n");
    return alloc_continuation_call(input->stack, input->cont, nothing_obj(input->def));
}

static object* terminate_proc(proc_input* input) {
    object* a;
    destructure_1(input->args, &a);
    return a;
}

void init_repl_objects(repl_objects* result) {
    init_primitive_procedure(location_static, repl_loop, &result->loop);
    init_primitive_procedure(location_static, repl_read, &result->read);
    init_primitive_procedure(location_static, repl_eval, &result->eval);
    init_primitive_procedure(location_static, repl_print, &result->print);
    init_primitive_procedure(location_static, terminate_proc, &result->terminate);
}
