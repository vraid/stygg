#include "generic.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/casting.h"
#include "sequence/alloc.h"
#include "sequence/array.h"
#include "sequence/destructure.h"
#include "sequence/list.h"

#include <stdio.h>
#include <string.h>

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

index_t sequence_length(object* seq) {
    index_t result = 0;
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

index_t sequence_length_recursive(object* seq) {
    index_t result = 0;
    while (seq->type == type_list) {
        list_type* list = to_list(seq);
        result += sequence_length_recursive(list->first);
        seq = list->rest;
    }
    switch (seq->type) {
        case type_empty:
            return result;
        case type_array_link: {
            array_link* link = to_array_link(seq);
            object** data = array_link_data(seq);
            for (index_t n = 0; n < link->length; n++) {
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
        case type_empty:
            return result;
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

static void copy_with_offset(object** target, index_t* offset, object** data, index_t count) {
    memcpy(target+(*offset), data, count * sizeof(object*));
    (*offset) += count;
}

void copy_from_sequence(object** target, index_t* offset, object* seq) {
    while (seq->type == type_list) {
        list_type* list = to_list(seq);
        copy_from_sequence(target, offset, list->first);
        seq = list->rest;
    }
    if (seq->type == type_array_link) {
        array_link* link = to_array_link(seq);
        object** data = array_link_data(seq);
        copy_with_offset(target, offset, data, link->length);
    }
    return;
}

void copy_from_sequence_recursive(object** target, index_t* offset, object* seq) {
    while (seq->type == type_list) {
        list_type* list = to_list(seq);
        copy_from_sequence_recursive(target, offset, list->first);
        seq = list->rest;
    }
    switch (seq->type) {
        case type_empty:
            return;
        case type_array_link: {
            array_link* link = to_array_link(seq);
            object** data = array_link_data(seq);
            index_t first = 0;
            index_t current = 0;
            while (current < link->length) {
                if (is_sequence(data[current])) {
                    if (current > 0) {
                        copy_with_offset(target, offset, data+first, current - first - 1);
                    }
                    copy_from_sequence_recursive(target, offset, data[current]);
                    first = current + 1;
                }
                current++;
            }
            if (current > first) {
                copy_with_offset(target, offset, data+first, current - first);
            }
            return;
        }
        default: {
            copy_with_offset(target, offset, &seq, 1);
            return;
        }
    }
}

sequence_split alloc_sequence_split(memory_space* memory, def* def, object* seq) {
    switch (seq->type) {
        case type_list: {
            list_type* ls = to_list(seq);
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
