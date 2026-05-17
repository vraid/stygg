#include "alloc.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "util/ignore.h"

object* alloc_seq_1(memory_space* space, def* def, object* a) {
    return alloc_list(space, a, empty_list_obj(def));
}

object* alloc_seq_2(memory_space* space, def* def, object* a, object* b) {
    return alloc_list(space, a, alloc_list(space, b, empty_list_obj(def)));
}

object* alloc_seq_3(memory_space* space, def* def, object* a, object* b, object* c) {
    ignore_1(def);
    object* values[3] = {a, b, c};
    object* arr = alloc_array_internal(space, 3, values);
    return alloc_array_link(space, 0, 3, arr);
}

object* alloc_seq_4(memory_space* space, def* def, object* a, object* b, object* c, object* d) {
    ignore_1(def);
    object* values[4] = {a, b, c, d};
    object* arr = alloc_array_internal(space, 4, values);
    return alloc_array_link(space, 0, 4, arr);
}
