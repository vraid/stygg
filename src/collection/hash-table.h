#ifndef GUARD_COLLECTION_HASH_TABLE
#define GUARD_COLLECTION_HASH_TABLE

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"

typedef struct hash_lookup_result {
    char found;
    index_t bucket;
    index_t index;
} hash_lookup_result;


hash_lookup_result hash_lookup(defs* def, hash_table* table, object* key);
memory_size hash_table_memory_size(index_t array_count, index_t element_count);
index_t copy_hash_table_data_into_array(object** target, index_t offset, object* arrays);
object* hash_table_from_arrays(memory_space* main, memory_space* reserve, defs* def, object* arrays);

#endif
