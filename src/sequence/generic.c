#include "generic.h"

#include <stdlib.h>
#include <stdio.h>

#include "array.h"
#include "destructure.h"
#include "../core/input.h"
#include "../core/memory.h"
#include "../core/objects.h"
#include "../main/memory-handling.h"
#include "../object/alloc.h"
#include "../object/casting.h"
#include "../object/init.h"

char is_sequence(object* seq) {
    switch (seq->type) {
        case type_empty:
        case type_list:
        case type_array_link:
            return 1;
        default:
            return 0;
    }
}

char is_sequence_end(object* seq) {
    switch (seq->type) {
        case type_empty:
            return 1;
        default:
            return 0;
    }
}

bytecount sequence_length(object* seq) {
    bytecount result = 0;
    while (seq->type == type_list) {
        result++;
        seq = to_list(seq)->rest;
    }
    switch (seq->type) {
        case type_array_link:
            return result + array_link_length(seq);
        default:
            return result;
    }
}

sequence_split alloc_sequence_split(memory_space* memory, definitions* def, object* seq) {
    switch (seq->type) {
        case type_list: {
            list* ls = to_list(seq);
            sequence_split result = {ls->first, ls->rest};
            return result;
        }
        case type_array_link: {
            return alloc_array_link_split(memory, def, seq);
        }
        default: {
            fprintf(stdout, "error: sequence split on non-sequence of type: %u\n", seq->type);
            sequence_split result = {nothing_obj(def), nothing_obj(def)};
            return result;
        }
    }
}

static object* is_empty_proc(proc_input* input) {
    object* a;
    destructure_1(input->args, &a);

    return alloc_continuation_call(input->stack, input->cont, boolean_obj(input->def, is_sequence_end(a)));
}

static object* link_proc(proc_input* input) {
    object* a;
    object* b;
    destructure_2(input->args, &a, &b);

    return alloc_continuation_call(input->stack, input->cont, alloc_list(input->stack, a, b));
}

static object* reverse_to_array_proc(proc_input* input) {
    object* seq;
    destructure_1(input->args, &seq);

    bytecount length = sequence_length(seq);
    if (length == 0) {
        return alloc_continuation_call(input->stack, input->cont, empty_obj(input->def));
    }
    else {
        object* internal = alloc_array_internal_with_value(input->stack, length, nothing_obj(input->def));
        object** data = array_internal_data(internal);

        memory_space space = empty_memory_space();
        unsigned long max_size = sizeof(array_link);
        init_memory_space_manual(&space, location_none, max_size, alloca(max_size));

        bytecount n = length;
        while (!is_sequence_end(seq)) {
            space.used = 0;
            sequence_split split = alloc_sequence_split(&space, input->def, seq);
            data[n-1] = split.first;
            seq = split.rest;
            n -= 1;
        }

        object* link = alloc_array_link(input->stack, 0, length, internal);
        return alloc_continuation_call(input->stack, input->cont, link);
    }
}

void init_sequence_objects(sequence_objects* result) {
    init_object(location_static, type_empty, &result->empty);
    init_primitive_function_and_procedure(location_static, is_empty_proc, &result->is_empty);
    init_primitive_function_and_procedure(location_static, link_proc, &result->link);
    init_primitive_procedure(location_static, reverse_to_array_proc, &result->reverse_to_array);
}
