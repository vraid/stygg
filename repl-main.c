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
    object* mutations = empty_obj(def);
    memory memory = {traverse_table, stack, heap, reserve, mutations, 0};

    printf("stack size: %llu\nheap size: %llu\n", stack->size, memory.heap->size);

    object* env = alloc_default_environment(stack, def);
    object* read_table = alloc_default_read_table(stack, def);
    
    object* end_call = alloc_proc_call(stack, terminate_obj(def), alloc_seq_1(stack, def, nothing_obj(def)), nothing_obj(def));
    object* end_cont = alloc_discarding_continuation(stack, end_call);

    object* print_call = alloc_proc_call(stack, print_with_type_obj(def), alloc_seq_1(stack, def, stdout_obj(def)), end_cont);
    object* print_cont = alloc_continuation(stack, print_call);

    object* eval_call = alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_2(stack, def, env, transform_table_obj(def, phase_eval)), print_cont);
    object* eval_cont = alloc_continuation(stack, eval_call);

    object* validate_call = alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_2(stack, def, env, transform_table_obj(def, phase_validate)), eval_cont);
    object* validate_cont = alloc_continuation(stack, validate_call);

    object* tag_call = alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_2(stack, def, env, transform_table_obj(def, phase_tag)), validate_cont);
    object* tag_cont = alloc_continuation(stack, tag_call);
    
    object* read_call = alloc_proc_call(stack, read_obj(def), alloc_seq_2(stack, def, stdin_obj(def), read_table), tag_cont);

    printf("used stack: %llu\n", stack->used);
    printf("start\n");

    return_code result = main_loop(&memory, def, &read_call);

   	fprintf(stdout, "\ndone: %i\n", result);
    return 0;
}
