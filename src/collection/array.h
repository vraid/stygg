#ifndef GUARD_COLLECTION_ARRAY
#define GUARD_COLLECTION_ARRAY

#include "collection/types.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"

object** array_data(object* obj);
index_t array_length(object* obj);
object* array_nth(index_t n, object* obj);
index_t array_element_index(defs* def, object* array, object* element);
memory_size array_memory_req(procmem* mem, index_t length);
void copy_array_data(object** target, object** data, index_t length);
void copy_from_array(object** target, object* arr, index_t length, index_t offset);
object* array_reverse(memory_space* space, object* array);
object* array_transpose(memory_space* space, object* array);
void array_sort_mutate(memory_space* space, defs* def, object* arr);
void remove_adjacent_duplicates_mutate(defs* def, uint array_count, object** arrays);
void remove_adjacent_duplicates_mutate_single(defs* def, object* array);

#endif
