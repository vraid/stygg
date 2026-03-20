#ifndef GUARD_SEQUENCE_ALLOC
#define GUARD_SEQUENCE_ALLOC

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"

object* alloc_seq_1(memory_space* space, def* def, object* a);
object* alloc_seq_2(memory_space* space, def* def, object* a, object* b);
object* alloc_seq_3(memory_space* space, def* def, object* a, object* b, object* c);
object* alloc_seq_4(memory_space* space, def* def, object* a, object* b, object* c, object* d);

#endif
