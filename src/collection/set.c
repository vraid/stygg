#include "set.h"

#include "collection/hash-table.h"
#include "core/definitions.h"
#include "object/casting.h"

char in_set(defs* def, object* set, object* key) {
    hash_table* table = to_hash_table(to_set(set)->table);
    if (table->element_count == 0) {
        return 0;
    }
    hash_lookup_result lookup = hash_lookup(def, table, key);
    return lookup.found;
}
