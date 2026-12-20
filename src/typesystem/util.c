#include "util.h"

#include "collection/destructure.h"
#include "core/objects.h"
#include "core/structs.h"
#include "collection/array.h"
#include "collection/hash-table.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/size.h"
#include "logic/ordering.h"

object* extend_subsitution(memory_space* main, memory_space* reserve, defs* def, object* substitutions, object* key, object* value) {
    hash_table* table = to_hash_table(substitutions);
    index_t element_count = 1 + table->element_count;
    object* keys = alloc_array_uninitialised(reserve, element_count);
    object** key_data = array_data(keys);
    object* values = alloc_array_uninitialised(reserve, element_count);
    object** value_data = array_data(values);
    key_data[0] = key;
    value_data[0] = value;
    object** targets[2] = {key_data, value_data};
    for (int n = 0; n < 2; n++) {
        copy_hash_table_data_into_array(targets[n], 1, array_nth(n, table->arrays));
    }
    for (index_t n = 1; n < element_count; n++) {
        object* a = value_data[n];
        // can probably check key == a once better tested
        value_data[n] = (0 == compare(def, key, a)) ? value : a;
    }
    return hash_table_from_arrays(main, reserve, def, alloc_array_2(main, keys, values));
}

object* merge_substitutions(memory_space* main, memory_space* reserve, defs* def, object* substitutions) {
    index_t count = array_length(substitutions);
    hash_table* tables[count];
    index_t offsets[count+1];
    index_t element_count = 0;
    for (index_t n = 0; n < count; n++) {
        tables[n] = to_hash_table(array_nth(n, substitutions));
        offsets[n] = element_count;
        element_count += tables[n]->element_count;
    }
    offsets[count] = element_count;
    object* keys = alloc_array_uninitialised(reserve, element_count);
    object** key_data = array_data(keys);
    object* values = alloc_array_uninitialised(reserve, element_count);
    object** value_data = array_data(values);
    object** targets[2] = {key_data, value_data};
    for (index_t n = 0; n < count; n++) {
        for (int k = 0; k < 2; k++) {
            copy_hash_table_data_into_array(targets[k], offsets[n], array_nth(k, tables[n]->arrays));
        }
    }
    for (index_t n = 0; n < count; n++) {
        for (index_t k = offsets[n]; k < offsets[n+1]; k++) {
            object* value = value_data[k];
            for (index_t tb = 0; tb < n; tb++) {
                hash_lookup_result lookup = hash_lookup(def, tables[tb], value);
                value = hash_get_fallback(tables[tb], value, lookup);
            }
            value_data[k] = value;
        }
    }
    return hash_table_from_arrays(main, reserve, def, alloc_array_2(main, keys, values));
}
