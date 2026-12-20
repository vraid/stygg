#include "array.h"

#include "algorithms/merge-sort.h"
#include "collection/types.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "logic/ordering.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/size.h"

#include <string.h>

object** array_data(object* obj) {
    return (object**)((char*)obj + sizeof(array));
}

index_t array_length(object* obj) {
    return to_array(obj)->length;
}

object* array_nth(index_t n, object* obj) {
    return array_data(obj)[n];
}

index_t array_element_index(defs* def, object* array, object* element) {
    index_t length = array_length(array);
    if (length == 0) {
        return 0;
    }
    object** values = array_data(array);
    index_t lower = 0;
    int lower_comp = compare(def, element, values[lower]);
    if (length == 1 || lower_comp <= 0) {
        return lower_comp ? length : lower;
    }
    index_t upper = length-1;
    int upper_comp = compare(def, element, values[upper]);
    if (upper_comp >= 0) {
        return upper_comp ? length : upper;
    }
    while (lower + 1 < upper) {
        index_t middle = lower + (upper - lower) / 2;
        int comp = compare(def, element, values[middle]);
        if (comp == 0) {
            return middle;
        }
        else if (comp < 0) {
            upper = middle;
        }
        else {
            lower = middle;
        }
    }
    return length;
}

memory_size array_memory_req(procmem* mem, index_t length) {
    return memory_req_default_stack(mem, array_size(length));
}

void copy_array_data(object** target, object** data, index_t length) {
    memcpy(target, data, length * sizeof(object*));
}

void copy_from_array(object** target, object* arr, index_t length, index_t offset) {
    if (array_length(arr) - offset != length) {

    }
    copy_array_data(target, array_data(arr)+offset, length);
}

object* array_reverse(memory_space* space, object* array) {
    index_t length = array_length(array);
    object** data = array_data(array);
    object* reversed = alloc_array_uninitialised(space, length);
    object** reversed_data = array_data(reversed);
    for (index_t n = 0; n < length; n++) {
        reversed_data[n] = data[length-n-1];
    }
    return reversed;
}

object* array_transpose(memory_space* space, object* array) {
    index_t length = array_length(array);
    object** sources = array_data(array);
    index_t width = array_length(sources[0]);
    object* transposed = alloc_array_uninitialised(space, width);
    object** transposed_data = array_data(transposed);
    for (index_t k = 0; k < width; k++) {
        object* arr = alloc_array_uninitialised(space, length);
        object** target = array_data(arr);
        transposed_data[k] = arr;
        for (index_t n = 0; n < length; n++) {
            target[n] = array_nth(k, sources[n]);
        }
    }
    return transposed;
}

void array_sort_mutate(memory_space* space, defs* def, object* arr) {
    index_t length = array_length(arr);

    if (length > 1) {
        char* begin = space->begin;
        char* offsets = begin + (length * sizeof(object*));

        merge_sort_input input = {array_data(arr), (object**)begin};
        merge_sort(def, length, &input, (index_t*)offsets);
    }
}

void remove_adjacent_duplicates_mutate(defs* def, uint array_count, object** arrays) {
    object* first = arrays[0];
    index_t length = array_length(first);
    object** data = array_data(first);
    if (length > 1) {
        index_t new_length = length;
        index_t prev = 0;
        for (index_t next = prev+1; next < length; next++) {
            if (compare(def, data[prev], data[next])) {
                if (next > prev+1) {
                    for (uint n = 0; n < array_count; n++) {
                        object** d = array_data(arrays[n]);
                        for (index_t k = 0; k < next-prev-1; k++) {
                            d[prev+k+1] = d[next+k];
                        }
                    }
                }
                prev++;
            }
            else {
                new_length--;
            }
        }
        for (uint n = 0; n < array_count; n++) {
            to_array(arrays[n])->length = new_length;
        }
    }
}

void remove_adjacent_duplicates_mutate_single(defs* def, object* array) {
    object* arrays[1] = {array};
    remove_adjacent_duplicates_mutate(def, 1, arrays);
}
