#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "src/includes.h"

static int test_nothing(memory_space* keep, memory* mem, def* def) {
    ignore_3(keep, mem, def);
    return 1;
}

static int test_boolean_comparison(memory_space* keep, memory* mem, def* def) {
    ignore_2(keep, mem);
    object* false = false_obj(def);
    object* true = true_obj(def);
    return
        (0 == compare(def, false, false) &&
        (0 == compare(def, true, true) &&
        (-1 == compare(def, false, true) &&
        (1 == compare(def, true, false)))));
}

static int test_sequence_comparison(memory_space* keep, memory* mem, def* def) {
    ignore_1(keep);
    memory_space* stack = mem->stack;
    object* false = false_obj(def);
    object* true = true_obj(def);
    object* a = alloc_seq_1(stack, def, true);
    object* b = alloc_seq_2(stack, def, false, false);
    object* c = alloc_seq_2(stack, def, false, empty_list_obj(def));
    object* d = alloc_seq_2(stack, def, true, b);
    object* e = alloc_seq_2(stack, def, true, alloc_seq_2(stack, def, false, false));
    return
        (0 == compare(def, a, alloc_seq_1(stack, def, true))) &&
        (1 == compare(def, a, empty_list_obj(def))) &&
        (1 == compare(def, b, a)) &&
        (-1 == compare(def, a, b)) &&
        (1 == compare(def, c, b)) &&
        (1 == compare(def, d, b)) &&
        (0 == compare(def, d, e));
}

static int test_string_comparison(memory_space* keep, memory* mem, def* def) {
    ignore_1(keep);
    memory_space* stack = mem->stack;
    object* a = alloc_string(stack, "");
    object* b = alloc_string(stack, "abc");
    object* c = alloc_string(stack, "b");
    object* d = alloc_string(stack, "b");
    return
        (-1 == compare(def, a, b)) &&
        (1 == compare(def, b, a)) &&
        (-1 == compare(def, a, c)) &&
        (-1 == compare(def, b, c)) &&
        (0 == compare(def, c, d));
}

static int test_sorting(memory_space* keep, memory* mem, def* def) {
    object* a = alloc_string(keep, "abc");
    object* x = alloc_string(keep, "xyz");
    object* sorted_values[5] = {false_obj(def), true_obj(def), a, x, empty_list_obj(def)};
    object* sorted = alloc_array_link(keep, 0, 5, alloc_array_internal(keep, 5, sorted_values));
    
    memory_space* stack = mem->stack;
    
    object* values[5] = {empty_list_obj(def), true_obj(def), a, false_obj(def), x};
    object* unsorted = alloc_array_link(stack, 0, 5, alloc_array_internal(stack, 5, values));
    object* return_call = alloc_proc_call(stack, return_obj(def), empty_list_obj(def), nothing_obj(def));
    object* return_cont = alloc_continuation(stack, return_call);
    object* eval_call = alloc_proc_call(stack, primitive_sort_obj(def), alloc_seq_1(stack, def, unsorted), return_cont);
    object* root = eval_call;
    main_loop(mem, def, &root);

    return (0 == compare(def, sorted, root));
}

typedef int (test_proc)(memory_space*, memory*, def*);

typedef struct test {
    test_proc* proc;
    char* name;
} test;

#define tests_max 1024

static test tests[tests_max];
static int results[tests_max];

static int test_count = 0;

static void add_test(test_proc* proc, char* name) {
    if (test_count >= tests_max) {
        printf("error: exceeded max number of tests (%i) at %s\n", tests_max, name);
    }
    else {
        test t = {proc, name};
        tests[test_count] = t;
        test_count++;
    }
}

void run_tests(memory_space* keep, memory* mem, def* def) {
    memory_space* stack = mem->stack;
    printf("running tests:\n");
    for (int n = 0; n < test_count; n++) {
        stack->used = 0;
        printf("  %s\n", tests[n].name);
        results[n] = (*tests[n].proc)(keep, mem, def);
    }
}

int main(int argc, char** argv) {
    ignore_2(&argc, argv);

    def def_objects;
    def* def = &def_objects;

    init_definitions(def);

    memory_space stack = empty_memory_space();
    memory_space heap = empty_memory_space();
    memory_space reserve = empty_memory_space();
    bytecount mb = 1024*1024;
    init_memory_space(&stack, loc_stack, mb);
    init_memory_space(&heap, loc_heap, 16 * mb);
    init_memory_space(&reserve, loc_heap, 16 * mb);
    memory_traverse* traverse_table[type_count];
    init_traversal_table(traverse_table);
    object* mutations = empty_list_obj(def);
    memory memory = {traverse_table, &stack, &heap, &reserve, mutations, 0};
    memory_space keep = empty_memory_space();
    init_memory_space(&keep, loc_static, 16 * mb);

    for (int n = 0; n < tests_max; n++) {
        test t = {test_nothing, ""};
        tests[n] = t;
        results[n] = -1;
    }

    add_test(&test_boolean_comparison, "boolean comparison");
    add_test(&test_sequence_comparison, "sequence comparison");
    add_test(&test_string_comparison, "string comparison");
    add_test(&test_sorting, "sorting");
    run_tests(&keep, &memory, def);

    int successful = 0;
    for (int n = 0; n < test_count; n++) {
        successful += (results[n] == 1);
    }
    if (successful < test_count) {
        printf("%i / %i tests successful\n", successful, test_count);
        printf("failed tests:\n");
        for (int n = 0; n < test_count; n++) {
            if (results[n] != 1) {
                printf("%i: %s\n", results[n], tests[n].name);
            }
        }
    }
    else {
        printf("all %i tests successful\n", test_count);
    }
    return 0;
}
