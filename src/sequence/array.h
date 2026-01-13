#ifndef GUARD_SEQUENCE_ARRAY
#define GUARD_SEQUENCE_ARRAY

#include "types.h"
#include "../core/definitions.h"
#include "../core/memory.h"
#include "../core/objects.h"

object** array_internal_data(object* obj);
bytecount array_internal_length(object* obj);
object** array_link_data(object* obj);
bytecount array_link_length(object* obj);
object* array_link_internal(object* obj);
object* array_nth(int n, object* obj);
void copy_from_array(object* arr, bytecount length, object** target);

sequence_split alloc_array_link_split(memory_space* memory, definitions* def, object* obj);

#endif
