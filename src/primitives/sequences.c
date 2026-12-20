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
#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "collection/types.h"
#include "util/ignore.h"

#include "core/type-names.h"

static object* is_empty_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, a);

    return alloc_cont_call(mem->main, context->cont, boolean_obj(def, is_sequence_end(a)));
}

static object* link_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, a, b);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, alloc_list(main, a, b));
}

static object* sequence_length_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, seq);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, alloc_index(main, sequence_length(seq)));
}

static object* sequence_length_recursive_shallow_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, seq);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, alloc_index(main, sequence_length_recursive_shallow(seq)));
}

static object* sequence_length_recursive_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, seq);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, alloc_index(main, sequence_length_recursive(seq)));
}

static object* perform_array_copy_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, length_obj, seq);
    memory_space* main = mem->main;

    index_t length = index_value(length_obj);
    if (length == 0) {
        return alloc_cont_call(main, context->cont, empty_array_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, length);
        if (memory_insufficient(mem, req)) {
            return alloc_memory_request(main, req, context->call);
        }
        object* array = alloc_array_with_value(main, length, nothing_obj(def));
        object** data = array_data(array);

        copy_into(data, 0, seq);

        return alloc_cont_call(main, context->cont, array);
    }
}

static object* copy_to_array_proc(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* copy_call = alloc_cont_proc_call(main, perform_array_copy_obj(def), context->args, context->cont, on_error);
    return alloc_proc_call(main, sequence_length_obj(def), context->args, copy_call, on_error);
}

static object* to_array_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, seq);
    memory_space* main = mem->main;

    if (seq->type == type_array) {
        return alloc_cont_call(main, context->cont, seq);
    }
    else if (seq->type == type_array_link && to_array_link(seq)->start == 0) {
        return alloc_cont_call(main, context->cont, array_link_internal(seq));
    }
    else {
        return alloc_proc_call(main, copy_to_array_obj(def), context->args, context->cont, context->on_error);
    }
}

static object* perform_join_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, length_obj, seq);
    memory_space* main = mem->main;

    index_t length = index_value(length_obj);
    if (length == 0) {
        return alloc_cont_call(main, context->cont, empty_list_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, length);
        if (memory_insufficient(mem, req)) {
            return alloc_memory_request(main, req, context->call);
        }
        object* array = alloc_array_with_value(main, length, nothing_obj(def));
        object** data = array_data(array);

        index_t offset = 0;
        while (seq->type == type_list) {
            offset = copy_into(data, offset, list_first(seq));
            seq = list_rest(seq);
        }
        if (seq->type == type_array_link) {
            array_link* link = to_array_link(seq);
            object** link_data = array_link_data(seq);
            for (index_t n = 0; n < link->length; n++) {
                offset = copy_into(data, offset, link_data[n]);
            }
        }

        return alloc_cont_call(main, context->cont, array);
    }
}

static object* join_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, arr);
    memory_space* main = mem->main;

    index_t length = sequence_length_recursive_shallow(arr);
    object* length_obj = alloc_index(main, length);

    return alloc_proc_call(main, perform_join_obj(def), alloc_array_2(main, length_obj, arr), context->cont, context->on_error);
}

static object* concat_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, a, b);
    memory_space* main = mem->main;

    index_t acount = sequence_length(a);
    index_t bcount = sequence_length(b);

    printf("concat %lu and %lu\n", acount, bcount);

    object* arr = alloc_array_uninitialised(main, acount + bcount);
    object** data = array_data(arr);
    copy_into(data, 0, a);
    copy_into(data, acount, b);

    return alloc_cont_call(main, context->cont, arr);
}

static object* perform_flatten_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, length_obj, seq);
    memory_space* main = mem->main;

    index_t length = index_value(length_obj);
    if (length == 0) {
        return alloc_cont_call(main, context->cont, empty_list_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, length);
        if (memory_insufficient(mem, req)) {
            return alloc_memory_request(main, req, context->call);
        }
        object* array = alloc_array_with_value(main, length, nothing_obj(def));
        object** data = array_data(array);

        copy_into_recursive(data, 0, seq);

        return alloc_cont_call(main, context->cont, array);
    }
}

static object* flatten_proc(procmem* mem, defs* def, context* context) {
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* copy_call = alloc_cont_proc_call(main, perform_flatten_obj(def), context->args, context->cont, on_error);
    return alloc_proc_call(main, sequence_length_recursive_obj(def), context->args, copy_call, on_error);
}

static object* transpose_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, seq);
    memory_space* main = mem->main;

    if (is_sequence_end(seq)) {
        return alloc_cont_call(main, context->cont, empty_array_obj(def));
    }
    else {
        index_t width = sequence_length(seq);
        sequence_split split = alloc_sequence_split(main, def, seq);
        index_t length = sequence_length(split.first);
        bytecount byte_req = sizeof(object*) * (width * length) + width * sizeof(array);
        memory_size req = memory_req_default_stack(mem, byte_req);
        if (req.main > remaining_memory(main)) {
            return alloc_memory_request(main, req, context->call);
        }
        else {
            object* transposed = sequence_transpose(main, mem->reserve, def, width, length, seq);
            return alloc_cont_call(main, context->cont, transposed);
        }
    }
}

static object* perform_reverse_to_array_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, length_obj, seq);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;

    index_t length = to_index(length_obj)->value;
    if (length == 0) {
        return alloc_cont_call(main, context->cont, empty_list_obj(def));
    }
    else {
        memory_size req = array_memory_req(mem, length);
        if (memory_insufficient(mem, req)) {
            return alloc_memory_request(main, req, context->call);
        }
        object* array = alloc_array_with_value(main, length, nothing_obj(def));
        object** data = array_data(array);

        index_t n = length;
        while (!is_sequence_end(seq)) {
            reserve->used = 0;
            sequence_split split = alloc_sequence_split(reserve, def, seq);
            data[n-1] = split.first;
            seq = split.rest;
            n -= 1;
        }

        return alloc_cont_call(main, context->cont, array);
    }
}

static object* reverse_to_array_proc(procmem* mem, defs* def, context* context) {
    capture_1(context->args, seq);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    object* copy_call = alloc_cont_proc_call(main, perform_reverse_to_array_obj(def), context->args, context->cont, on_error);
    return alloc_proc_call(main, sequence_length_obj(def), context->args, copy_call, on_error);
}

void init_sequence_primitives(sequence_primitive_objects* result) {
    init_procedure(loc_static, "sequence-empty?", &is_empty_proc, &result->is_empty);
    init_procedure(loc_static, "sequence-link", &link_proc, &result->link);
    init_procedure(loc_static, "sequence-length", &sequence_length_proc, &result->length);
    init_procedure(loc_static, "sequence-length-recursive", &sequence_length_recursive_proc, &result->length_recursive);
    init_procedure(loc_static, "sequence-length-shallow-recursive", &sequence_length_recursive_shallow_proc, &result->length_recursive_shallow);
    init_procedure(loc_static, "sequence-copy-to-array", &copy_to_array_proc, &result->copy_to_array);
    init_procedure(loc_static, "sequence-join", &join_proc, &result->join);
    init_procedure(loc_static, "sequence-concat", &concat_proc, &result->concat);
    init_procedure(loc_static, "sequence-flatten", &flatten_proc, &result->flatten);
    init_procedure(loc_static, "sequence-to-array", &to_array_proc, &result->to_array);
    init_procedure(loc_static, "sequence-reverse-to-array", &reverse_to_array_proc, &result->reverse_to_array);
    init_procedure(loc_static, "sequence-transpose", &transpose_proc, &result->transpose);

    init_procedure(loc_static, "sequence-copy-to-array-perform", &perform_array_copy_proc, &result->perform_array_copy);
    init_procedure(loc_static, "sequence-join-perform", &perform_join_proc, &result->perform_join);
    init_procedure(loc_static, "sequence-flatten-perform", &perform_flatten_proc, &result->perform_flatten);
    init_procedure(loc_static, "sequence-reverse-to-array-perform", &perform_reverse_to_array_proc, &result->perform_reverse_to_array);
}
