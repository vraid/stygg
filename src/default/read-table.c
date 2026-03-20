#include "read-table.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "sequence/array.h"

object* alloc_default_read_table(memory_space* space, def* def) {
    object* entry_internal = alloc_array_internal_with_value(space, 2, nothing_obj(def));
    object* entry_link = alloc_array_link(space, 0, array_internal_length(entry_internal), entry_internal);
    object** entry_data = array_internal_data(entry_internal);
    entry_data[0] = alloc_read_entry(space, 1, alloc_string(space, "f"), read_false_obj(def));
    entry_data[1] = alloc_read_entry(space, 1, alloc_string(space, "t"), read_true_obj(def));
    
    return alloc_read_table(space, entry_link);
}
