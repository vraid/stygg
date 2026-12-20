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
    return hash_get_fallback(table, fallback, hash_lookup(def, table, key));
}
