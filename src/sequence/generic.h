#ifndef GUARD_SEQUENCE_GENERIC
#define GUARD_SEQUENCE_GENERIC

#include "types.h"
#include "../core/definitions.h"
#include "../core/memory.h"
#include "../core/objects.h"

char is_sequence(object* seq);
char is_sequence_end(object* seq);
bytecount sequence_length(object* seq);
sequence_split alloc_sequence_split(memory_space* memory, definitions* def, object* seq);

void init_sequence_objects(sequence_objects* result);

#endif
