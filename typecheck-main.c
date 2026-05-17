#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "src/includes.h"

int main(int argc, char** argv) {
    ignore_2(&argc, argv);

    def def_objects;
    def* def = &def_objects;

    init_definitions(def);

    memory_space stackspace = empty_memory_space();
    memory_space* stack = &stackspace;
    memory_space heapspace = empty_memory_space();
    memory_space* heap = &heapspace;
    memory_space reservespace = empty_memory_space();
    memory_space* reserve = &reservespace;
    bytecount mb = 1024*1024;
    init_memory_space(stack, loc_stack, mb);
    init_memory_space(heap, loc_heap, 16 * mb);
    init_memory_space(reserve, loc_heap, 16 * mb);
    memory_traverse* traverse_table[type_count];
    init_traversal_table(traverse_table);
    object* mutations = empty_list_obj(def);
    memory memory = {traverse_table, stack, heap, reserve, mutations, 0};

    printf("stack size: %llu\nheap size: %llu\n", stack->size, memory.heap->size);

    object* env = alloc_default_environment(stack, def);
    object* read_table = alloc_default_read_table(stack, def);
    
    object* end_call = alloc_proc_call(stack, terminate_obj(def), alloc_seq_1(stack, def, nothing_obj(def)), nothing_obj(def));
    object* end_cont = alloc_discarding_continuation(stack, end_call);

    object* print_call = alloc_proc_call(stack, print_expression_with_type_obj(def), alloc_seq_1(stack, def, stdout_obj(def)), end_cont);
    object* print_cont = alloc_continuation(stack, print_call);

    object* phase_cont = print_cont;
    phase_type phases[3] = {phase_typecheck, phase_validate, phase_tag};
    for (int n = 0; n < 3; n++) {
        object* phase_call = alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_2(stack, def, env, transform_table_obj(def, phases[n])), phase_cont);
        phase_cont = alloc_continuation(stack, phase_call);
    }

    object* read_call = alloc_proc_call(stack, read_obj(def), alloc_seq_2(stack, def, stdin_obj(def), read_table), phase_cont);

    printf("used stack: %llu\n", stack->used);
    printf("start\n");

    return_code result = main_loop(&memory, def, &read_call);

   	fprintf(stdout, "\ndone: %i\n", result);
    return 0;
}
