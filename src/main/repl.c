#include "repl.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "object/alloc.h"
#include "object/init.h"
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "util/ignore.h"

static object* repl_loop(memory* mem, def* def, object* args, object* cont) {
    ignore_1(args);
    memory_space* stack = mem->stack;

//    printf("stack remaining: %llu\n", stack->size - stack->used);

    object* nothing = nothing_obj(def);
    object* loop_call = alloc_proc_call(stack, repl_loop_obj(def), nothing, cont);
    object* loop_cont = alloc_discarding_continuation(stack, loop_call);
    object* eval_call = alloc_proc_call(stack, repl_eval_obj(def), alloc_list(stack, nothing, nothing), loop_cont);
    object* eval_cont = alloc_discarding_continuation(stack, eval_call);
    return alloc_proc_call(stack, repl_print_obj(def), alloc_list(stack, nothing, nothing), eval_cont);
}

static object* repl_read(memory* mem, def* def, object* args, object* cont) {
    ignore_3(mem, args, cont);
    return nothing_obj(def);
}

static object* repl_eval(memory* mem, def* def, object* args, object* cont) {
    ignore_1(args);
    memory_space* stack = mem->stack;
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* repl_print(memory* mem, def* def, object* args, object* cont) {
    ignore_1(args);
    memory_space* stack = mem->stack;
    return alloc_continuation_call(stack, cont, nothing_obj(def));
}

static object* terminate_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_2(def, cont);
    capture_1(args, a);
    return alloc_terminate(mem->stack, return_code_terminate, a);
}

static object* return_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_2(def, cont);
    capture_1(args, a);
    return alloc_terminate(mem->stack, return_code_value, a);
}

void init_repl_objects(repl_objects* result) {
    init_primitive_proc(loc_static, &repl_loop, &result->loop);
    init_primitive_proc(loc_static, &repl_read, &result->read);
    init_primitive_proc(loc_static, &repl_eval, &result->eval);
    init_primitive_proc(loc_static, &repl_print, &result->print);
    init_primitive_proc(loc_static, &terminate_proc, &result->terminate);
    init_primitive_proc(loc_static, &return_proc, &result->ret);
}
