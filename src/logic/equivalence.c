#include "equivalence.h"

#include <string.h>

#include "../core/definitions.h"
#include "../core/input.h"
#include "../core/objects.h"
#include "../data/atomic.h"
#include "../data/strings.h"
#include "../data/symbols.h"
#include "../object/alloc.h"
#include "../object/init.h"
#include "../sequence/array.h"
#include "../sequence/destructure.h"
#include "../sequence/generic.h"
#include "../sequence/list.h"
#include "../sequence/types.h"

static object* no_equivalence(proc_input* input) {
    return alloc_continuation_call(input->stack, input->cont, false_obj(input->def));
}

static object* boolean_equivalence(proc_input* input) {
    object* a;
    object* b;
    destructure_2(input->args, &a, &b);
    object* result = boolean_value(a) == boolean_value(b) ? true_obj(input->def) : false_obj(input->def);
    return alloc_continuation_call(input->stack, input->cont, result);
}

static object* string_equivalence(proc_input* input) {
    object* a;
    object* b;
    destructure_2(input->args, &a, &b);
    char eq = (string_length(a) == string_length(b)) && (strcmp(string_value(a), string_value(b)) == 0);
    return alloc_continuation_call(input->stack, input->cont, eq ? true_obj(input->def) : false_obj(input->def));
}

static object* symbol_equivalence(proc_input* input) {
    object* a;
    object* b;
    destructure_2(input->args, &a, &b);
    object* an = symbol_name(a);
    object* bn = symbol_name(b);
    return alloc_proc_call(input->stack, equivalence_by_type_obj(input->def, type_string), alloc_array_2(input->stack, an, bn), input->cont);
}

static object* list_equivalence(proc_input* input) {
    object* a;
    object* b;
    destructure_2(input->args, &a, &b);
    object* next_call = alloc_proc_call(input->stack, equivalence_obj(input->def), alloc_array_2(input->stack, list_rest(a), list_rest(b)), input->cont);
    object* next_cont = alloc_continuation(input->stack, next_call);
    return alloc_proc_call(input->stack, equivalence_obj(input->def), alloc_array_3(input->stack, true_obj(input->def), list_first(a), list_first(b)), next_cont);
}

static object* array_link_equivalence(proc_input* input) {
    object* a;
    object* b;
    destructure_2(input->args, &a, &b);

    if (array_link_length(a) != array_link_length(b)) {
        return alloc_continuation_call(input->stack, input->cont, false_obj(input->def));
    }
    else if (array_link_data(a) == array_link_data(b)) {
        return alloc_continuation_call(input->stack, input->cont, true_obj(input->def));
    }
    else {
        return alloc_proc_call(input->stack, array_element_equivalence_obj(input->def), alloc_array_3(input->stack, true_obj(input->def), a, b), input->cont);
    }
}

static object* array_element_equivalence(proc_input* input) {
    object* bool;
    object* a;
    object* b;
    destructure_3(input->args, &bool, &a, &b);

    if (is_false(bool)) {
        return alloc_continuation_call(input->stack, input->cont, bool);
    }
    else if (is_sequence_end(a)) {
        return alloc_continuation_call(input->stack, input->cont, true_obj(input->def));
    }
    else {
        sequence_split asplit = alloc_array_link_split(input->stack, input->def, a);
        sequence_split bsplit = alloc_array_link_split(input->stack, input->def, b);

        object* next_call = alloc_proc_call(input->stack, array_element_equivalence_obj(input->def), alloc_array_2(input->stack, asplit.rest, bsplit.rest), input->cont);
        object* next_cont = alloc_continuation(input->stack, next_call);
        return alloc_proc_call(input->stack, equivalence_obj(input->def), alloc_array_3(input->stack, true_obj(input->def), asplit.first, bsplit.first), next_cont);
    }
}

static object* equivalence(proc_input* input) {
    object* bool;
    object* a;
    object* b;
    destructure_3(input->args, &bool, &a, &b);
    if (is_false(bool) || (a->type != b->type)) {
        return alloc_continuation_call(input->stack, input->cont, false_obj(input->def));
    }
    else if (a == b) {
        return alloc_continuation_call(input->stack, input->cont, true_obj(input->def));
    }
    else {
        return alloc_proc_call(input->stack, equivalence_by_type_obj(input->def, a->type), alloc_array_2(input->stack, a, b), input->cont);
    }
}

static object* is_equivalent_proc(proc_input* input) {
    object* a;
    object* b;
    destructure_2(input->args, &a, &b);

    return alloc_proc_call(input->stack, equivalence_obj(input->def), alloc_array_3(input->stack, true_obj(input->def), a, b), input->cont);
}

static void init_equivalence_by_type(equivalence_objects* result) {
    for (object_type type = 0; type < type_count; type++) {
        init_primitive_procedure(location_static, no_equivalence, &result->by_type[type]);
    }
    init_primitive_procedure(location_static, boolean_equivalence, &result->by_type[type_boolean]);
    init_primitive_procedure(location_static, string_equivalence, &result->by_type[type_string]);
    init_primitive_procedure(location_static, symbol_equivalence, &result->by_type[type_symbol]);
    init_primitive_procedure(location_static, list_equivalence, &result->by_type[type_list]);
    init_primitive_procedure(location_static, array_link_equivalence, &result->by_type[type_array_link]);
}

void init_equivalence_objects(equivalence_objects* result) {
    init_primitive_function_and_procedure(location_static, is_equivalent_proc, &result->is_equivalent);
    init_primitive_procedure(location_static, equivalence, &result->equivalence);
    init_primitive_procedure(location_static, array_element_equivalence, &result->array_element);
    init_equivalence_by_type(result);
}
