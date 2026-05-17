#ifndef GUARD_SEQUENCE_GENERIC
#define GUARD_SEQUENCE_GENERIC

#include "core/definitions.h"
#include "core/objects.h"
#include "core/typedef.h"
#include "memory/types.h"
#include "sequence/types.h"

char is_sequence(object* seq);
char is_sequence_end(object* seq);
index_t sequence_length(object* seq);
index_t sequence_length_recursive(object* seq);
index_t sequence_length_recursive_shallow(object* seq);
void copy_from_sequence(object** target, index_t* offset, object* seq);
void copy_from_sequence_recursive(object** target, index_t* offset, object* seq);
object* sequence_transpose(memory_space* memory, def* def, object* seq);
sequence_split alloc_sequence_split(memory_space* memory, def* def, object* seq);

#endif
