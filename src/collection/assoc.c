#include "assoc.h"

#include "algorithms/hash-joaat.h"
#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "logic/ordering.h"
#include "object/alloc.h"
#include "object/casting.h"

object* assoc_get(defs* def, object* assoc, object* key, object* fallback) {
    assoc_type* cast = to_assoc(assoc);
    hash_table* table = to_hash_table(cast->table);
    if (table->element_count == 0) {
        return fallback;
    }
    hash_lookup_result lookup = hash_lookup(def, table, key);
    if (lookup.found) {
        capture_2(table->arrays, keys, values);
        return array_nth(lookup.index, array_nth(lookup.bucket, values));
    }
    else {
        return fallback;
    }
}
