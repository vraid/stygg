#include "list.h"

#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/index-array.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/type-names.h"
#include "core/types.h"
#include "logic/ordering.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"

#include <stdio.h>
#include <string.h>

object* list_first(object* a) {
    return to_list(a)->first;
}

object* list_rest(object* a) {
    return to_list(a)->rest;
}

object** array_link_data(object* obj) {
    array_link* arr = to_array_link(obj);
    return array_data(arr->array) + arr->start;
}

index_t array_link_start(object* obj) {
    return to_array_link(obj)->start;
}

index_t array_link_length(object* obj) {
    return to_array_link(obj)->length;
}

object* array_link_internal(object* obj) {
    return to_array_link(obj)->array;
}

object* sequence_nth(index_t n, object* seq) {
    while (seq->type == type_list && n > 0) {
        seq = to_list(seq)->rest;
        n--;
    }
    switch (seq->type) {
        case type_array:
            return array_nth(n, seq);
        case type_array_link:
            return array_link_data(seq)[n];
        default:
            return to_list(seq)->first;
    }
}

object* sequence_nth_recursive(object* index, object* seq) {
    index_t length = index_array_length(index);
    object* value = seq;
    for (index_t k = 0; k < length; k++) {
        value = sequence_nth(index_array_nth(k, index), value);
    }
    return value;
}

char is_sequence(object* seq) {
    switch (seq->type) {
        case type_empty_list:
        case type_list:
        case type_array:
        case type_array_link:
            return 1;
        default:
            return 0;
    }
}

char is_sequence_end(object* seq) {
    switch (seq->type) {
        case type_empty_list:
            return 1;
        case type_array:
            return array_length(seq) == 0;
        case type_array_link:
            return array_link_length(seq) == 0;
        default:
            return 0;
    }
}

index_t sequence_length(object* seq) {
    index_t result = 0;
    while (seq->type == type_list) {
        result++;
        seq = to_list(seq)->rest;
    }
    switch (seq->type) {
        case type_array:
            return result + array_length(seq);
        case type_array_link:
            return result + array_link_length(seq);
        default:
            return result;
    }
}

index_t sequence_length_recursive(object* seq) {
    index_t result = 0;
    while (seq->type == type_list) {
        list_type* list = to_list(seq);
        result += sequence_length_recursive(list->first);
        seq = list->rest;
    }
    switch (seq->type) {
        case type_empty_list:
            return result;
        case type_array_link: {
            array_link* link = to_array_link(seq);
            object** data = array_link_data(seq);
            for (index_t n = 0; n < link->length; n++) {
                result += sequence_length_recursive(data[n]);
            }
            return result;
        }
        case type_array: {
            array* arr = to_array(seq);
            object** data = array_data(seq);
            for (index_t n = 0; n < arr->length; n++) {
                result += sequence_length_recursive(data[n]);
            }
            return result;
        }
        default:
            return 1;
    }
}

index_t sequence_length_recursive_shallow(object* seq) {
    index_t result = 0;
    while (seq->type == type_list) {
        list_type* list = to_list(seq);
        result += sequence_length(list->first);
        seq = list->rest;
    }
    switch (seq->type) {
        case type_empty_list:
            return result;
        case type_array: {
            array* arr = to_array(seq);
            object** data = array_data(seq);
            for (index_t n = 0; n < arr->length; n++) {
                result += sequence_length(data[n]);
            }
            return result;
        }
        case type_array_link: {
            array_link* link = to_array_link(seq);
            object** data = array_link_data(seq);
            for (index_t n = 0; n < link->length; n++) {
                result += sequence_length(data[n]);
            }
            return result;
        }
        default:
            return 1;
    }
}

index_t copy_with_offset(object** target, index_t offset, object** data, index_t count) {
    memcpy(target+offset, data, count * sizeof(object*));
    return offset + count;
}

index_t copy_into(object** data, index_t offset, object* seq) {
    while (seq->type == type_list) {
        data[offset] = list_first(seq);
        seq = list_rest(seq);
        offset++;
    }
    if (seq->type == type_array) {
        index_t length = sequence_length(seq);
        offset = copy_with_offset(data, offset, array_data(seq), length);
    }
    else if (seq->type == type_array_link) {
        index_t length = sequence_length(seq);
        offset = copy_with_offset(data, offset, array_link_data(seq), length);
    }
    return offset;
}

index_t copy_into_recursive(object** data, index_t offset, object* obj) {
    if (!is_sequence(obj)) {
        data[offset] = obj;
        offset++;
    }
    else {
        while (obj->type == type_list) {
            offset = copy_into_recursive(data, offset, list_first(obj));
            obj = list_rest(obj);
        }
        if (obj->type == type_array) {
            array* array = to_array(obj);
            object** arr_data = array_data(obj);
            for (index_t n = 0; n < array->length; n++) {
                offset = copy_into_recursive(data, offset, arr_data[n]);
            }
        }
        else if (obj->type == type_array_link) {
            array_link* link = to_array_link(obj);
            object** link_data = array_link_data(obj);
            for (index_t n = 0; n < link->length; n++) {
                offset = copy_into_recursive(data, offset, link_data[n]);
            }
        }
    }
    return offset;
}

object* sequence_reverse(memory_space* main, memory_space* reserve, object* seq) {
    index_t length = sequence_length(seq);
    object* arr = alloc_array_uninitialised(reserve, length);
    copy_into(array_data(arr), 0, seq);
    return array_reverse(main, arr);
}

object* sequence_transpose(memory_space* main, memory_space* reserve, defs* def, index_t width, index_t length, object* seq) {
    if (width == 0) {
        return seq;
    }
    else {
        memory_space split_space = empty_memory_space();
        sequence_split split = alloc_sequence_split(reserve, def, seq);
        object* target = alloc_array_with_value(main, length, nothing_obj(def));
        object** target_data = array_data(target);
        for (index_t k = 0; k < length; k++) {
            target_data[k] = alloc_array_with_value(main, width, nothing_obj(def));
        }

        bytecount reserve_used = reserve->used;
        for (index_t n = 0; n < width; n++) {
            reserve->used = reserve_used;
            sequence_split inner = alloc_sequence_split(reserve, def, split.first);
            for (index_t k = 0; k < length; k++) {
                array_data(target_data[k])[n] = inner.first;
                reserve->used = reserve_used;
                inner = (k < length-1) ? alloc_sequence_split(reserve, def, inner.rest) : inner;
            }
            split_space.used = 0;
            split = (n < width-1) ? alloc_sequence_split(&split_space, def, split.rest) : split;
        }
        
        return target;
    }
}

char sequence_contains_unsorted(memory_space* reserve, defs* def, object* seq, object* a) {
    while (!is_sequence_end(seq)) {
        sequence_split split = alloc_sequence_split(reserve, def, seq);
        if (!compare(def, a, split.first)) {
            return 1;
        }
        seq = split.rest;
    }
    return 0;
}

static sequence_split alloc_array_split(memory_space* memory, defs* def, object* obj) {
    array* arr = to_array(obj);
    object** data = array_data(obj);
    if (arr->length == 0) {
        printf("error: we shouldn't get here\n");
    }
    if (arr->length == 1) {
        sequence_split result = {data[0], empty_array_obj(def)};
        return result;
    }
    else {
        sequence_split result = {data[0], alloc_array_link(memory, 1, obj)};
        return result;
    }
}

static sequence_split alloc_array_link_split(memory_space* memory, defs* def, object* obj) {
    array_link* subarr = to_array_link(obj);
    object** data = array_link_data(obj);
    index_t length = subarr->length;
    if (length == 1) {
        sequence_split result = {data[0], empty_array_link_obj(def)};
        return result;
    }
    else {
        sequence_split result = {data[0], alloc_array_link(memory, subarr->start+1, subarr->array)};
        return result;
    }
}

sequence_split alloc_sequence_split(memory_space* memory, defs* def, object* seq) {
    switch (seq->type) {
        case type_list: {
            list_type* ls = to_list(seq);
            sequence_split result = {ls->first, ls->rest};
            return result;
        }
        case type_array: {
            return alloc_array_split(memory, def, seq);
        }
        case type_array_link: {
            return alloc_array_link_split(memory, def, seq);
        }
        default: {
            fprintf(stdout, "error: sequence split on non-sequence of type: %s\n", type_name(seq->type));
            sequence_split result = {nothing_obj(def), nothing_obj(def)};
            return result;
        }
    }
}
