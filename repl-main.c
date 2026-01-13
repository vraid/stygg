#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "src/includes.h"

int main(int argc, char** argv) {
    suppress_warning(&argc);
    suppress_warning(argv);

    memory_space stackspace = empty_memory_space();
    memory_space* stack = &stackspace;
    memory_space heapspace = empty_memory_space();
    memory_space* heap = &heapspace;
    memory_space reserve = empty_memory_space();
    init_memory_space(stack, location_stack, 8*1024);
    init_memory_space(heap, location_heap, 1024*1024);
    init_memory_space(&reserve, location_heap, 1024*1024);
    memory memory = {stack, heap, &reserve, 0};

    printf("stack size: %llu\nheap size: %llu\n", stack->size, memory.heap->size);

    definitions def_objects;
    definitions* def = &def_objects;
    init_nothing_object(&def->nothing);
    init_boolean_objects(&def->boolean);
    init_conditional_objects(&def->conditional);
    init_sequence_objects(&def->sequence);
    init_util_objects(&def->util);
    init_equivalence_objects(&def->equivalence);
    init_eval_objects(&def->eval);
    init_print_objects(&def->print);
    init_read_objects(&def->read);
    init_repl_objects(&def->repl);
    object* nothing = nothing_obj(def);

    object* binding_internal = alloc_array_internal_with_value(stack, 5, nothing);
    object** binding_data = array_internal_data(binding_internal);
    binding_data[0] = alloc_binding(stack, alloc_string(stack, "false"), false_obj(def));
    binding_data[1] = alloc_binding(stack, alloc_string(stack, "true"), true_obj(def));
    binding_data[2] = alloc_binding(stack, alloc_string(stack, "and"), syntax_and_obj(def));
    binding_data[3] = alloc_binding(stack, alloc_string(stack, "or"), syntax_or_obj(def));
    binding_data[4] = alloc_binding(stack, alloc_string(stack, "if"), syntax_if_obj(def));
    
    object* bindings = alloc_array_link(stack, 0, array_internal_length(binding_internal), binding_internal);
    object* env = alloc_environment(stack, bindings);
    
    object* whitespace = alloc_string(stack, " ,\n");
    object* brackets = alloc_array_2(
        stack,
        alloc_read_type(stack, 0, '(', ')', eval_syntax_list_obj(def)),
        alloc_read_type(stack, 0, '[', ']', eval_sequence_obj(def)));
    
    object* entry_internal = alloc_array_internal_with_value(stack, 2, nothing);
    object** entry_data = array_internal_data(entry_internal);
    entry_data[0] = alloc_read_entry(stack, 1, alloc_string(stack, "f"), read_false_obj(def));
    entry_data[1] = alloc_read_entry(stack, 1, alloc_string(stack, "t"), read_true_obj(def));
    
    object* table = alloc_read_table(
        stack,
        whitespace,
        brackets,
        '#',
        alloc_array_link(stack, 0, array_internal_length(entry_internal), entry_internal));
    
    object* end_call = alloc_proc_call(stack, terminate_obj(def), alloc_array_1(stack, alloc_terminate(stack, 0)), nothing);
    object* end_cont = alloc_discarding_continuation(stack, end_call);
    object* print_call = alloc_proc_call(stack, print_obj(def), alloc_array_1(stack, stdout_obj(def)), end_cont);
    object* print_cont = alloc_continuation(stack, print_call);
    object* eval_call = alloc_proc_call(stack, eval_obj(def), alloc_array_1(stack, env), print_cont);
    object* eval_cont = alloc_continuation(stack, eval_call);
    object* read_call = alloc_proc_call(stack, read_obj(def), alloc_array_2(stack, stdin_obj(def), table), eval_cont);

    printf("used stack: %llu\n", stack->used);
    printf("start\n");

    int result = main_loop(&memory, def, &read_call);

   	fprintf(stdout, "\ndone: %i\n", result);
    return 0;
}
