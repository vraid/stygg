#ifndef GUARD_SEQUENCE_ARRAY
#define GUARD_SEQUENCE_ARRAY

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "sequence/types.h"

object** array_internal_data(object* obj);
index_t array_internal_length(object* obj);
object** array_link_data(object* obj);
index_t array_link_start(object* obj);
index_t array_link_length(object* obj);
object* array_link_internal(object* obj);
object* array_nth(int n, object* obj);
void copy_from_array(object** target, object* arr, index_t length);

sequence_split alloc_array_link_split(memory_space* memory, def* def, object* obj);

#endif
