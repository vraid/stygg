#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "src/includes.h"

int main(int argc, char** argv) {
    ignore_2(&argc, argv);

    definitions definitions;
    init_definitions(&definitions);
    defs* def = (defs*)(&definitions);

    memory_space stackspace = empty_memory_space();
    memory_space* stack = &stackspace;
    memory_space heapspace = empty_memory_space();
    memory_space* heap = &heapspace;
    memory_space reservespace = empty_memory_space();
    memory_space* reserve = &reservespace;
    bytecount mb = 1024*1024;
    realloc_memory_space(stack, loc_stack, mb);
    stack->buffer = 128 * 1024;
    realloc_memory_space(heap, loc_heap, 16 * mb);
    realloc_memory_space(reserve, loc_heap, 16 * mb);
    memory_traverse* transform_table[type_count];
    init_traversal_table(transform_table);
    bytecount default_proc_req = 512;
    memory_resize resize = {0, 0};
    memory memory = {transform_table, stack, heap, reserve, default_proc_req, resize};

    printf("stack size: %llu\nheap size: %llu\n", stack->size, memory.heap->size);

    object* unreachable = nothing_obj(def);
    object* bindings = nothing_obj(def);
    {
        object* return_call = alloc_cont_proc_call(stack, terminate_obj(def), empty_array_obj(def), nothing_obj(def), unreachable);
        object* binding_call = alloc_default_bindings(stack, reserve, def, return_call, unreachable);
        object** root = &binding_call;
        main_loop(&memory, def, root);
        bindings = to_terminate(*root)->value;
    }
    object* env_values = empty_array_obj(def);
    object* env_shape = alloc_array_2(stack, alloc_index(stack, -1), alloc_index(stack, 0));

    object* read_table = alloc_default_read_table(stack, def);
    
    object* end_cont = alloc_cont_proc_call_discarding(stack, def, terminate_obj(def), alloc_array_1(stack, nothing_obj(def)), unreachable, unreachable);
    object* print_cont = alloc_cont_proc_call(stack, print_obj(def), alloc_array_1(stack, stdout_obj(def)), end_cont, end_cont);
    object* on_error = print_cont;

    object* eval_cont = alloc_cont_proc_call(stack, transform_expression_obj(def), alloc_array_2(stack, env_values, eval_transform_table_obj(def)), print_cont, on_error);
    object* typecheck_cont = alloc_cont_proc_call(stack, typecheck_return_expression_obj(def), alloc_array_1(stack, env_values), eval_cont, on_error);
    object* normalise_cont = alloc_cont_proc_call(stack, transform_expression_obj(def), alloc_array_2(stack, alloc_array_2(stack, bindings, env_shape), normalise_transform_table_obj(def)), typecheck_cont, on_error);
    object* read_call = alloc_proc_call(stack, read_obj(def), alloc_array_2(stack, stdin_obj(def), read_table), normalise_cont, on_error);
    object** root = &read_call;

    printf("used stack: %llu\n", stack->used);
    printf("start\n");

    object* result = main_loop(&memory, def, root);
    printf("\n");

   	fprintf(stdout, "\ndone: %i\n", to_terminate(result)->return_code);
    return 0;
}
