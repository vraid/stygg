#include "repl.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "object/alloc.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "util/ignore.h"

static object* repl_loop(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* nothing = nothing_obj(def);
    object* loop_call = alloc_cont_proc_call_discarding(main, def, repl_loop_obj(def), nothing, context->cont, on_error);
    object* eval_call = alloc_cont_proc_call_discarding(main, def, repl_eval_obj(def), alloc_list(main, nothing, nothing), loop_call, on_error);
    return alloc_proc_call(main, repl_print_obj(def), alloc_list(main, nothing, nothing), eval_call, on_error);
}

static object* repl_read(procmem* mem, defs* def, context* context) {
    ignore_2(mem, context);
    return nothing_obj(def);
}

static object* repl_eval(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* repl_print(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

static object* terminate_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, a);
    return alloc_terminate(mem->main, return_code_terminate, a);
}

static object* return_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, a);
    return alloc_terminate(mem->main, return_code_value, a);
}

void init_repl_objects(repl_objects* result) {
    init_procedure(loc_static, "repl-loop", &repl_loop, &result->loop);
    init_procedure(loc_static, "repl-read", &repl_read, &result->read);
    init_procedure(loc_static, "repl-eval", &repl_eval, &result->eval);
    init_procedure(loc_static, "repl-print", &repl_print, &result->print);
    init_procedure(loc_static, "repl-terminate", &terminate_proc, &result->terminate);
    init_procedure(loc_static, "repl-return", &return_proc, &result->ret);
}
