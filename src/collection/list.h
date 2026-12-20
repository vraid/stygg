#ifndef GUARD_COLLECTION_GENERIC
#define GUARD_COLLECTION_GENERIC

#include "collection/types.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/typedef.h"
#include "memory/types.h"

object* list_first(object* a);
object* list_rest(object* a);
object** array_link_data(object* obj);
index_t array_link_start(object* obj);
index_t array_link_length(object* obj);
object* array_link_internal(object* obj);
object* sequence_nth(index_t n, object* seq);
object* sequence_nth_recursive(object* index, object* seq);
char is_sequence(object* seq);
char is_sequence_end(object* seq);
index_t sequence_length(object* seq);
index_t sequence_length_recursive(object* seq);
index_t sequence_length_recursive_shallow(object* seq);
index_t copy_with_offset(object** target, index_t offset, object** data, index_t count);
index_t copy_into(object** data, index_t offset, object* seq);
index_t copy_into_recursive(object** data, index_t offset, object* obj);
object* sequence_reverse(memory_space* main, memory_space* reserve, object* seq);
object* sequence_transpose(memory_space* main, memory_space* reserve, defs* def, index_t width, index_t length, object* seq);
char sequence_contains_unsorted(memory_space* reserve, defs* def, object* seq, object* a);
sequence_split alloc_sequence_split(memory_space* memory, defs* def, object* seq);

#endif
