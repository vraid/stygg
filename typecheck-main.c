#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "src/includes.h"

int main(int argc, char** argv) {
    ignore_2(&argc, argv);

    definitions definitions;
    init_definitions(&definitions);

    /*

    memory_space stackspace = empty_memory_space();
    memory_space* stack = &stackspace;
    memory_space heapspace = empty_memory_space();
    memory_space* heap = &heapspace;
    memory_space reservespace = empty_memory_space();
    memory_space* reserve = &reservespace;
    bytecount mb = 1024*1024;
    realloc_memory_space(stack, loc_stack, mb);
    realloc_memory_space(heap, loc_heap, 16 * mb);
    realloc_memory_space(reserve, loc_heap, 16 * mb);
    memory_traverse* traverse_table[type_count];
    init_traversal_table(traverse_table);
    object* mutations = empty_list_obj(def);
    bytecount default_stack_req = 512;
    memory_size default_memory_req = {default_stack_req, 0, 0};
    memory_resize resize = {0, 0};
    memory memory = {traverse_table, stack, heap, reserve, mutations, default_stack_req, default_memory_req, resize};

    printf("stack size: %llu\nheap size: %llu\n", stack->size, memory.heap->size);

    object* env = alloc_default_environment(stack, def);
    object* read_table = alloc_default_read_table(stack, def);
    
    object* end_call = alloc_proc_call(stack, call_discarding_obj(def), alloc_array_2(stack, terminate_obj(def), alloc_array_1(stack, nothing_obj(def))), nothing_obj(def));
    object* end_cont = alloc_cont(stack, end_call);

    object* print_call = alloc_proc_call(stack, print_obj(def), alloc_array_1(stack, stdout_obj(def)), end_cont);
    object* print_cont = alloc_cont(stack, print_call);

    object* phase_cont = print_cont;
    phase_type phases[2] = {phase_typecheck, phase_normal};
    for (int n = 0; n < 2; n++) {
        object* phase_call = alloc_proc_call(stack, traverse_expression_obj(def), alloc_array_2(stack, env, transform_table_obj(def, phases[n])), phase_cont);
        phase_cont = alloc_cont(stack, phase_call);
    }

    object* read_call = alloc_proc_call(stack, read_obj(def), alloc_array_2(stack, stdin_obj(def), read_table), phase_cont);

    printf("used stack: %llu\n", stack->used);
    printf("start\n");

    return_code result = main_loop(&memory, def, &read_call);

   	fprintf(stdout, "\ndone: %i\n", result);
    */
    return 0;
}
