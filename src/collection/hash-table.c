#include "hash-table.h"

#include "algorithms/hash-joaat.h"
#include "algorithms/merge-sort.h"
#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/typedef.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/size.h"
#include "primitives/sorting.h"

#include <stdint.h>
#include <string.h>

hash_lookup_result hash_lookup(defs* def, hash_table* table, object* key) {
    if (table->element_count == 0) {
        hash_lookup_result result = {0, 0, 0};
        return result;
    }
    else {
        object* keys = array_nth(0, table->arrays);
        uint32_t hash = object_hash(def, key) >> table->shift;
        object* bucket = array_nth(hash, keys);
        index_t length = array_length(bucket);
        index_t index = (length == 0) ? 0 : array_element_index(def, bucket, key);
        char found = (index < length);
        hash_lookup_result result = {found, hash, found ? index : length};
        return result;
    }
}

object* hash_get(hash_table* table, hash_lookup_result lookup) {
    capture_2(table->arrays, keys, values);
    return array_nth(lookup.index, array_nth(lookup.bucket, values));
}

object* hash_get_fallback(hash_table* table, object* fallback, hash_lookup_result lookup) {
    capture_2(table->arrays, keys, values);
    return lookup.found ? array_nth(lookup.index, array_nth(lookup.bucket, values)) : fallback;
}

static uint infer_shift(index_t element_count) {
    uint max_shift = sizeof(uint32_t) * 8;
    uint steps = 0;
    while (element_count > 1) {
        element_count /= 2;
        steps += 1;
    }
    uint shift = steps > max_shift ? 0 : max_shift - steps;
    return shift < 2 ? 0 : shift - 2;
}

static index_t shift_to_hash_size(uint shift) {
    uint max_shift = sizeof(uint32_t) * 8;
    return 1 << (max_shift - shift);
}

memory_size hash_table_memory_size(index_t array_count, index_t element_count) {
    uint shift = infer_shift(element_count);
    index_t hash_size = shift_to_hash_size(shift);
    // we get at most element_count arrays, since most buckets are empty
    bytecount main = 2 * (
        hash_table_size() +
        array_size(array_count) +
        array_count * (array_size(hash_size) + element_count * sizeof(array) + element_count * sizeof(object*)));
    // heap
    // hash size array + objects for main
    // element count objects
    // times two
    // reserve
    // extra arrays for element count, offsets
    bytecount reserve = 0;
    memory_size result = {main, reserve};
    return result;
}

static index_t* alloc_raw_index_array(memory_space* space, index_t length) {
    index_t* result = (index_t*)(space->begin + space->used);
    bytecount size = length * sizeof(index_t); 
    space->used += size;
    memset(result, 0, size);
    return result;
}

index_t copy_hash_table_data_into_array(object** target, index_t offset, object* array) {
    index_t length = array_length(array);
    object** data = array_data(array);
    for (index_t n = 0; n < length; n++) {
        offset = copy_into(target, offset, data[n]);
    }
    return offset;
}

static object* uncompressed_hash_table_from_arrays(memory_space* main, memory_space* reserve, defs* def, object* arrays) {
    index_t array_count = array_length(arrays);
    
    object* keys = array_nth(0, arrays);
    index_t total_count = array_length(keys);

    uint shift = infer_shift(total_count);
    index_t hash_size = shift_to_hash_size(shift);

    index_t* element_count = alloc_raw_index_array(reserve, hash_size);
    index_t* hashes = alloc_raw_index_array(reserve, total_count);

    object** key_data = array_data(keys);
    for (index_t n = 0; n < total_count; n++) {
        uint32_t hash = object_hash(def, key_data[n]) >> shift;
        hashes[n] = hash;
        element_count[hash] += 1;
    }

    object* target_arrs = alloc_array_uninitialised(main, array_count);
    for (index_t k = 0; k < array_count; k++) {
        array_data(target_arrs)[k] = alloc_array_with_value(main, hash_size, empty_array_obj(def));
    }
    for (index_t k = 0; k < array_count; k++) {
        object** target = array_data(array_nth(k, target_arrs));
        for (index_t n = 0; n < hash_size; n++) {
            if (element_count[n] > 0) {
                target[n] = alloc_array_uninitialised(main, element_count[n]);
            }
        }
    }

    index_t* offsets = alloc_raw_index_array(reserve, hash_size);
    for (index_t k = 0; k < array_count; k++) {
        memset(offsets, 0, hash_size * sizeof(index_t));
        object** target = array_data(array_nth(k, target_arrs));
        object** source = array_data(array_nth(k, arrays));
        for (index_t n = 0; n < total_count; n++) {
            index_t hash = hashes[n];
            array_data(target[hash])[offsets[hash]] = source[n];
            offsets[hash]++;
        }
    }

    merge_sort_input sort_input[array_count];
    bytecount free_reserve = reserve->used;

    object* key_arr = array_nth(0, target_arrs);

    for (index_t n = 0; n < hash_size; n++) {
        index_t items = array_length(array_nth(n, key_arr));
        if (items > 1) {
            reserve->used = free_reserve;
            for (index_t k = 0; k < array_count; k++) {
                sort_input[k].initial = array_data(array_nth(n, array_nth(k, target_arrs)));
                sort_input[k].empty_space = (object**)(reserve->begin + reserve->used);
                reserve->used += items * sizeof(object*);
            }

            index_t* offsets = (index_t*)(reserve->begin + reserve->used);
            reserve->used += items * sizeof(index_t);
            merge_sort_multiple(def, items, array_count, sort_input, offsets);
            object* arrs[array_count];
            for (index_t k = 0; k < array_count; k++) {
                arrs[k] = array_nth(n, array_nth(k, target_arrs));
            } 
            remove_adjacent_duplicates_mutate(def, array_count, arrs);
        }
    }

    index_t unique_element_count = 0;
    for (index_t n = 0; n < hash_size; n++) {
        unique_element_count += array_length(array_nth(n, key_arr));
    }

    return alloc_hash_table(main, shift, unique_element_count, target_arrs);
}

static object* compressed_hash_table(memory_space* main, memory_space* reserve, defs* def, object* table) {
    index_t element_count = to_hash_table(table)->element_count;
    object* table_arrays = to_hash_table(table)->arrays;
    index_t width = array_length(table_arrays);
    object* flattened = alloc_array_uninitialised(reserve, width);
    object** data = array_data(flattened);
    for (index_t k = 0; k < width; k++) {
        object* arr = alloc_array_uninitialised(reserve, element_count);
        data[k] = arr;
        copy_hash_table_data_into_array(array_data(arr), 0, array_nth(k, table_arrays));
    }
    return uncompressed_hash_table_from_arrays(main, reserve, def, flattened);
}

object* hash_table_from_arrays(memory_space* main, memory_space* reserve, defs* def, object* arrays) {
    object* uncompressed = uncompressed_hash_table_from_arrays(main, reserve, def, arrays);
    uint shift = infer_shift(to_hash_table(uncompressed)->element_count);
    if (shift == to_hash_table(uncompressed)->shift) {
        return uncompressed;
    }
    else {
        reserve->used = 0;
        return compressed_hash_table(main, reserve, def, uncompressed);
    }
}
