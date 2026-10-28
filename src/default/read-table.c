#include "read-table.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "collection/array.h"

object* alloc_default_read_table(memory_space* space, defs* def) {
    object* entries = alloc_array_with_value(space, 2, nothing_obj(def));
    object** entry_data = array_data(entries);
    entry_data[0] = alloc_read_entry(space, 1, alloc_string(space, "f"), read_false_obj(def));
    entry_data[1] = alloc_read_entry(space, 1, alloc_string(space, "t"), read_true_obj(def));
    
    return alloc_read_table(space, entries);
}
