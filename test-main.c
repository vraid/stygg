#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

#include "src/includes.h"

static int test_nothing(memory_space* keep, memory* mem, defs* def) {
    ignore_3(keep, mem, def);
    return 1;
}

static int test_boolean_comparison(memory_space* keep, memory* mem, defs* def) {
    ignore_2(keep, mem);
    object* false = false_obj(def);
    object* true = true_obj(def);
    return
        (0 == compare(def, false, false) &&
        (0 == compare(def, true, true) &&
        (-1 == compare(def, false, true) &&
        (1 == compare(def, true, false)))));
}

static int test_sequence_comparison(memory_space* keep, memory* mem, defs* def) {
    ignore_1(keep);
    memory_space* stack = mem->stack;
    object* false = false_obj(def);
    object* true = true_obj(def);
    object* a = alloc_array_1(stack, true);
    object* b = alloc_array_2(stack, false, false);
    object* c = alloc_array_2(stack, false, empty_list_obj(def));
    object* d = alloc_array_2(stack, true, b);
    object* e = alloc_array_2(stack, true, alloc_array_2(stack, false, false));
    return
        (0 == compare(def, a, alloc_array_1(stack, true))) &&
        (1 == compare(def, a, empty_list_obj(def))) &&
        (1 == compare(def, b, a)) &&
        (-1 == compare(def, a, b)) &&
        (1 == compare(def, c, b)) &&
        (1 == compare(def, d, b)) &&
        (0 == compare(def, d, e));
}

static int test_string_comparison(memory_space* keep, memory* mem, defs* def) {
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

static int test_sorting(memory_space* keep, memory* mem, defs* def) {
    object* a = alloc_string(keep, "abc");
    object* x = alloc_string(keep, "xyz");
    object* sorted_values[5] = {false_obj(def), true_obj(def), a, x, empty_list_obj(def)};
    object* sorted = alloc_array(keep, 5, sorted_values);
    
    memory_space* stack = mem->stack;
    
    object* values[5] = {empty_list_obj(def), true_obj(def), a, false_obj(def), x};
    object* unsorted = alloc_array_link(stack, 0, alloc_array(stack, 5, values));
    object* return_call = alloc_cont_proc_call(stack, return_obj(def), empty_list_obj(def), nothing_obj(def), nothing_obj(def));
    object* root = alloc_proc_call(stack, primitive_sort_obj(def), alloc_array_1(stack, unsorted), return_call, return_call);
    root = to_terminate(main_loop(mem, def, &root))->value;

    return (0 == compare(def, sorted, root));
}

static int test_array_index(memory_space* keep, memory* mem, defs* def) {
    ignore_1(keep);
    memory_space* stack = mem->stack;
    object* a = alloc_string(stack, "a");
    object* b = alloc_string(stack, "b");
    object* c = alloc_string(stack, "c");
    object* d = alloc_string(stack, "d");
    object* e = alloc_string(stack, "e");
    object* kv[4] = {true_obj(def), a, b, d};
    object* values = alloc_array(stack, 4, kv);

    return
        (0 == array_element_index(def, values, true_obj(def))) &&
        (1 == array_element_index(def, values, a)) &&
        (2 == array_element_index(def, values, b)) &&
        (3 == array_element_index(def, values, d)) &&
        (4 == array_element_index(def, values, false_obj(def))) &&
        (4 == array_element_index(def, values, c)) &&
        (4 == array_element_index(def, values, e));
}

static int test_hash_table(memory_space* keep, memory* mem, defs* def) {
    object* key_data[6] = {
        alloc_string(keep, "b"),
        alloc_string(keep, "c"),
        alloc_string(keep, "d"),
        alloc_string(keep, "a"),
        alloc_string(keep, "b"),
        alloc_string(keep, "d"),
    };
    object* keys = alloc_array(keep, 6, key_data);
    object* value_data[6] = {
        alloc_string(keep, "1"),
        alloc_string(keep, "2"),
        alloc_string(keep, "3"),
        alloc_string(keep, "4"),
        alloc_string(keep, "5"),
        alloc_string(keep, "6"),
    };
    object* values = alloc_array(keep, 6, value_data);
    object* arrays = alloc_array_2(keep, keys, values);
    object* table = hash_table_from_arrays(mem->stack, mem->reserve, def, arrays);

    object* expected = alloc_array_2(keep,
        alloc_array_with_value(keep, 16, empty_array_obj(def)),
        alloc_array_with_value(keep, 16, empty_array_obj(def)));
    uint hash_layout[4][2] = {{8, 1}, {10, 0}, {13, 3}, {14, 2}};
    for (uint n = 0; n < 4; n++) {
        for (uint k = 0; k < 2; k++) {
            array_data(array_nth(k, expected))[hash_layout[n][0]] = alloc_array_1(keep, array_nth(hash_layout[n][1], array_nth(k, arrays)));
        }
    }
    
    return 0 == compare(def, expected, to_hash_table(table)->arrays);
}

static int test_assoc(memory_space* keep, memory* mem, defs* def) {
    object* a = alloc_string(keep, "a");
    object* b = alloc_string(keep, "b");
    object* c = alloc_string(keep, "c");
    object* d = alloc_string(keep, "d");
    object* key_data[6] = {b, c, d, a, b, d};
    object* keys = alloc_array(keep, 6, key_data);
    object* value_data[6] = {
        alloc_string(keep, "1"),
        alloc_string(keep, "2"),
        alloc_string(keep, "3"),
        alloc_string(keep, "4"),
        alloc_string(keep, "5"),
        alloc_string(keep, "6"),
    };
    object* values = alloc_array(keep, 6, value_data);
    object* arrays = alloc_array_2(keep, keys, values);
    object* table = hash_table_from_arrays(mem->stack, mem->reserve, def, arrays);
    object* assoc = alloc_assoc(keep, table);
    
    return
        (0 == compare(def, value_data[0], assoc_get(def, assoc, b, nothing_obj(def)))) &&
        (0 == compare(def, value_data[1], assoc_get(def, assoc, c, nothing_obj(def)))) &&
        (0 == compare(def, value_data[2], assoc_get(def, assoc, d, nothing_obj(def)))) &&
        (0 == compare(def, value_data[3], assoc_get(def, assoc, a, nothing_obj(def)))) &&
        (0 == compare(def, value_data[3], assoc_get(def, assoc, a, nothing_obj(def)))) &&
        (0 == compare(def, nothing_obj(def), assoc_get(def, assoc, alloc_string(keep, "e"), nothing_obj(def)))) &&
        (0 == compare(def, nothing_obj(def), assoc_get(def, assoc, empty_list_obj(def), nothing_obj(def))));
}

static int test_set(memory_space* keep, memory* mem, defs* def) {
    object* a = alloc_string(keep, "a");
    object* b = alloc_string(keep, "b");
    object* c = alloc_string(keep, "c");
    object* d = alloc_string(keep, "d");
    object* key_data[6] = {b, c, d, a, b, d};
    object* keys = alloc_array(keep, 6, key_data);
    object* arrays = alloc_array_1(keep, keys);
    object* table = hash_table_from_arrays(mem->stack, mem->reserve, def, arrays);
    object* set = alloc_set(keep, table);
    
    return
        (1 == in_set(def, set, a)) &&
        (1 == in_set(def, set, b)) &&
        (1 == in_set(def, set, c)) &&
        (1 == in_set(def, set, d)) &&
        (0 == in_set(def, set, alloc_string(keep, "e"))) &&
        (0 == in_set(def, set, empty_list_obj(def)));
}

typedef int (test_proc)(memory_space*, memory*, defs*);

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

void run_tests(memory_space* keep, memory* mem, defs* def) {
    memory_space* stack = mem->stack;
    printf("running tests:\n");
    for (int n = 0; n < test_count; n++) {
        stack->used = 0;
        keep->used = 0;
        printf("  %s\n", tests[n].name);
        results[n] = (*tests[n].proc)(keep, mem, def);
    }
}

int main(int argc, char** argv) {
    ignore_2(&argc, argv);

    definitions definitions;
    init_definitions(&definitions);
    defs* def = (defs*)&definitions;

    memory_space stack = empty_memory_space();
    memory_space heap = empty_memory_space();
    memory_space reserve = empty_memory_space();
    bytecount mb = 1024*1024;
    realloc_memory_space(&stack, loc_stack, mb);
    realloc_memory_space(&heap, loc_heap, 16 * mb);
    realloc_memory_space(&reserve, loc_heap, 16 * mb);
    memory_traverse* transform_table[type_count];
    init_traversal_table(transform_table);
    bytecount default_proc_req = 512;
    memory_resize resize = {0, 0};
    memory memory = {transform_table, &stack, &heap, &reserve, default_proc_req, resize};
    memory_space keep = empty_memory_space();
    realloc_memory_space(&keep, loc_static, 16 * mb);

    for (int n = 0; n < tests_max; n++) {
        test t = {test_nothing, ""};
        tests[n] = t;
        results[n] = -1;
    }

    add_test(&test_boolean_comparison, "boolean comparison");
    add_test(&test_sequence_comparison, "sequence comparison");
    add_test(&test_string_comparison, "string comparison");
    add_test(&test_sorting, "sorting");
    add_test(&test_array_index, "array index");
    add_test(&test_hash_table, "hash table");
    add_test(&test_assoc, "assoc");
    add_test(&test_set, "set");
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
