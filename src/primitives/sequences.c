#include "sequences.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "data/atomic.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "sequence/alloc.h"
#include "sequence/array.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "sequence/list.h"
#include "sequence/types.h"
#include "util/ignore.h"

#include <alloca.h>
#include <string.h>

static memory_size array_memory_req(memory* mem, def* def, index_t length) {
    bytecount req = array_internal_size(length);
    bytecount stack_req = default_stack_req(def);
    if (req + stack_req > mem->stack->size) {
        memory_size result = {stack_req, req, 0};
        return result;
    }
    else {
        memory_size result = {req + stack_req, 0, 0};
        return result;
    }
}

static memory_size array_memory_req_args(memory* mem, def* def, object* args) {
    capture_2(args, a, rest);
    return array_memory_req(mem, def, to_index(a)->value);
}

static object* is_empty_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, a);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, boolean_obj(def, is_sequence_end(a)));
}

static object* link_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_2(args, a, b);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, alloc_list(stack, a, b));
}

static object* sequence_length_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_1(args, seq);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, alloc_index(stack, sequence_length(seq)));
}

static object* sequence_length_recursive_shallow_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_1(args, seq);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, alloc_index(stack, sequence_length_recursive_shallow(seq)));
}

static object* sequence_length_recursive_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_1(args, seq);
    memory_space* stack = mem->stack;

    return alloc_continuation_call(stack, cont, alloc_index(stack, sequence_length_recursive(seq)));
}

static void copy_into(object** data, index_t* next, object* seq) {
    while (seq->type == type_list) {
        data[*next] = list_first(seq);
        seq = list_rest(seq);
        (*next)++;
    }
    if (seq->type == type_array_link) {
        index_t length = sequence_length(seq);
        memcpy(data+*next, array_link_data(seq), length * sizeof(object*));
        (*next) += length;
    }
}

static void copy_into_recursive(object** data, index_t* next, object* obj) {
    if (!is_sequence(obj)) {
        data[*next] = obj;
        (*next)++;
    }
    else {
        while (obj->type == type_list) {
            copy_into_recursive(data, next, list_first(obj));
            obj = list_rest(obj);
        }
        if (obj->type == type_array_link) {
            array_link* link = to_array_link(obj);
            object** link_data = array_link_data(obj);
            for (index_t n = 0; n < link->length; n++) {
                copy_into_recursive(data, next, link_data[n]);
            }
        }
    }
}

static object* perform_array_copy_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, length_obj, seq);
    memory_space* stack = mem->stack;

    index_t length = index_value(length_obj);
    if (length == 0) {
        return alloc_continuation_call(stack, cont, empty_list_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, def, length);
        char on_heap = is_heap_alloc(&req);
        memory_space* space = on_heap ? mem->heap : mem->stack;
        object* internal = alloc_array_internal_with_value(space, length, nothing_obj(def));
        object** data = array_internal_data(internal);

        index_t next = 0;
        copy_into(data, &next, seq);

        if (on_heap) {
            mem->heap_mutations = alloc_list(stack, internal, mem->heap_mutations);
        }
        object* link = alloc_array_link(stack, 0, length, internal);
        return alloc_continuation_call(stack, cont, link);
    }
}

static object* copy_to_array_proc(memory* mem, def* def, object* args, object* cont) {
    memory_space* stack = mem->stack;

    object* copy_call = alloc_proc_call(stack, perform_array_copy_obj(def), args, cont);
    object* copy_cont = alloc_continuation(stack, copy_call);
    return alloc_proc_call(stack, sequence_length_obj(def), args, copy_cont);
}

static object* to_array_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, seq);
    memory_space* stack = mem->stack;

    if (seq->type == type_array_link) {
        return alloc_continuation_call(stack, cont, seq);
    }
    else {
        return alloc_proc_call(stack, copy_to_array_obj(def), args, cont);
    }
}

static object* perform_join_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, length_obj, seq);
    memory_space* stack = mem->stack;

    index_t length = index_value(length_obj);
    if (length == 0) {
        return alloc_continuation_call(stack, cont, empty_list_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, def, length);
        char on_heap = is_heap_alloc(&req);
        memory_space* space = on_heap ? mem->heap : mem->stack;
        object* internal = alloc_array_internal_with_value(space, length, nothing_obj(def));
        object** data = array_internal_data(internal);

        index_t next = 0;
        while (seq->type == type_list) {
            copy_into(data, &next, list_first(seq));
            seq = list_rest(seq);
        }
        if (seq->type == type_array_link) {
            array_link* link = to_array_link(seq);
            object** link_data = array_link_data(seq);
            for (index_t n = 0; n < link->length; n++) {
                copy_into(data, &next, link_data[n]);
            }
        }

        if (on_heap) {
            mem->heap_mutations = alloc_list(stack, internal, mem->heap_mutations);
        }
        object* link = alloc_array_link(stack, 0, length, internal);
        return alloc_continuation_call(stack, cont, link);
    }
}

static object* join_proc(memory* mem, def* def, object* args, object* cont) {
    memory_space* stack = mem->stack;

    object* copy_call = alloc_proc_call(stack, perform_join_obj(def), args, cont);
    object* copy_cont = alloc_continuation(stack, copy_call);
    return alloc_proc_call(stack, sequence_length_recursive_shallow_obj(def), args, copy_cont);
}

static object* perform_flatten_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, length_obj, seq);
    memory_space* stack = mem->stack;

    index_t length = index_value(length_obj);
    if (length == 0) {
        return alloc_continuation_call(stack, cont, empty_list_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, def, length);
        char on_heap = is_heap_alloc(&req);
        memory_space* space = on_heap ? mem->heap : mem->stack;
        object* internal = alloc_array_internal_with_value(space, length, nothing_obj(def));
        object** data = array_internal_data(internal);

        index_t next = 0;
        copy_into_recursive(data, &next, seq);

        if (on_heap) {
            mem->heap_mutations = alloc_list(stack, internal, mem->heap_mutations);
        }
        object* link = alloc_array_link(stack, 0, length, internal);
        return alloc_continuation_call(stack, cont, link);
    }
}

static object* flatten_proc(memory* mem, def* def, object* args, object* cont) {
    memory_space* stack = mem->stack;

    object* copy_call = alloc_proc_call(stack, perform_flatten_obj(def), args, cont);
    object* copy_cont = alloc_continuation(stack, copy_call);
    return alloc_proc_call(stack, sequence_length_recursive_obj(def), args, copy_cont);
}

static object* perform_reverse_to_array_proc(memory* mem, def* def, object* args, object* cont) {
    capture_2(args, length_obj, seq);
    memory_space* stack = mem->stack;

    index_t length = to_index(length_obj)->value;
    if (length == 0) {
        return alloc_continuation_call(stack, cont, empty_list_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, def, length);
        char on_heap = is_heap_alloc(&req);
        memory_space* space = on_heap ? mem->heap : mem->stack;
        object* internal = alloc_array_internal_with_value(space, length, nothing_obj(def));
        object** data = array_internal_data(internal);

        memory_space iter_space = empty_memory_space();
        bytecount max_size = sizeof(array_link);
        init_memory_space_manual(&iter_space, loc_none, max_size, alloca(max_size));

        index_t n = length;
        while (!is_sequence_end(seq)) {
            iter_space.used = 0;
            sequence_split split = alloc_sequence_split(&iter_space, def, seq);
            data[n-1] = split.first;
            seq = split.rest;
            n -= 1;
        }

        if (on_heap) {
            mem->heap_mutations = alloc_list(stack, internal, mem->heap_mutations);
        }
        object* link = alloc_array_link(stack, 0, length, internal);
        return alloc_continuation_call(stack, cont, link);
    }
}

static object* reverse_to_array_proc(memory* mem, def* def, object* args, object* cont) {
    capture_1(args, seq);
    memory_space* stack = mem->stack;

    object* copy_call = alloc_proc_call(stack, perform_reverse_to_array_obj(def), args, cont);
    object* copy_cont = alloc_continuation(stack, copy_call);
    return alloc_proc_call(stack, sequence_length_obj(def), args, copy_cont);
}

static void init_sequence_primitives(sequence_primitive_objects* result) {
    init_primitive_proc(loc_static, &is_empty_proc, &result->is_empty);
    init_primitive_proc(loc_static, &link_proc, &result->link);
    init_primitive_proc(loc_static, &sequence_length_proc, &result->length);
    init_primitive_proc(loc_static, &sequence_length_recursive_proc, &result->length_recursive);
    init_primitive_proc(loc_static, &sequence_length_recursive_shallow_proc, &result->length_recursive_shallow);
    init_primitive_proc(loc_static, &copy_to_array_proc, &result->copy_to_array);
    init_primitive_proc(loc_static, &join_proc, &result->join);
    init_primitive_proc(loc_static, &flatten_proc, &result->flatten);
    init_primitive_proc(loc_static, &to_array_proc, &result->to_array);
    init_primitive_proc(loc_static, &reverse_to_array_proc, &result->reverse_to_array);

    init_primitive_proc_with_memory_req(loc_static, &perform_array_copy_proc, &array_memory_req_args, &result->perform_array_copy);
    init_primitive_proc_with_memory_req(loc_static, &perform_join_proc, &array_memory_req_args, &result->perform_join);
    init_primitive_proc_with_memory_req(loc_static, &perform_flatten_proc, &array_memory_req_args, &result->perform_flatten);
    init_primitive_proc_with_memory_req(loc_static, &perform_reverse_to_array_proc, &array_memory_req_args, &result->perform_reverse_to_array);
}

void init_sequence_objects(sequence_objects* result) {
    init_empty_list(loc_static, &result->empty_list);
    object** values = NULL;
    init_array_internal(loc_static, 0, values, &result->empty_array_internal);
    init_array_link(loc_static, 0, 0, (object*)&result->empty_array_internal, &result->empty_array_link);
    init_sequence_primitives(&result->primitives);
}
