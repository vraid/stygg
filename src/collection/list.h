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
char is_sequence(object* seq);
char is_sequence_end(object* seq);
index_t sequence_length(object* seq);
index_t sequence_length_recursive(object* seq);
index_t sequence_length_recursive_shallow(object* seq);
index_t copy_with_offset(object** target, index_t offset, object** data, index_t count);
index_t copy_into(object** data, index_t offset, object* seq);
index_t copy_into_recursive(object** data, index_t offset, object* obj);
object* sequence_transpose(procmem* mem, defs* def, index_t width, index_t length, object* seq);
sequence_split alloc_sequence_split(memory_space* memory, defs* def, object* seq);

#endif
