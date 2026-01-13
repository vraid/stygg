#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "src/includes.h"

typedef struct test_result {
    char* name;
    int value;
} test_result;

#define tests_max 1024

test_result results[tests_max];

int test_booleans(memory* memory) {
    suppress_warning(memory);
    /*
    object* a = alloc_boolean(memory->stack, 0);
    object* b = alloc_boolean(memory->stack, 0);
    object* c = alloc_boolean(memory->stack, 1);
    object* d = alloc_boolean(memory->stack, 1);
    object* expect_values[3] = {true_obj(), true_obj(), false_obj()};
    object* expect = alloc_array_internal(memory->stack, 3, expect_values);
    */

    // object** expr_values = {(eq a b), (eq c d), (eq a c) };
    // object* expr = alloc_array_internal(memory->stack, 3, expr_values);
    return 1;
}

typedef int (test_proc)(memory* memory);

int current_test;

void run_test(memory* memory, test_proc* proc, char* name) {
    if (current_test >= tests_max) {

    }
    memory->stack->used = 0;
    memory->heap->used = 0;
    results[current_test].name = name;
    results[current_test].value = (*proc)(memory);
    current_test++;
}

int main(int argc, char** argv) {
    memory_space stack = empty_memory_space();
    memory_space heap = empty_memory_space();
    memory_space reserve = empty_memory_space();
    init_memory_space(&stack, location_stack, 1024);
    init_memory_space(&heap, location_heap, 1024*1024);
    init_memory_space(&reserve, location_heap, 1024*1024);
    memory memory = {&stack, &heap, &reserve, 0};


    current_test = 0;
    suppress_warning(&argc);
    suppress_warning(argv);
    run_test(&memory, &test_booleans, "booleans");
    int successful = 0;
    for (int n = 0; n < current_test; n++) {
        successful += (results[n].value == 0);
    }
    if (successful < current_test) {
        printf("%i / %i tests successful\n", successful, current_test);
        printf("failed tests:\n");
        for (int n = 0; n < current_test; n++) {
            if (results[n].value != 0) {
                printf("%i ", n);
                printf(results[n].name);
                printf("\n");
            }
        }
    }
    else {
        printf("all %i tests successful\n", current_test);
    }
    return 0;
}
