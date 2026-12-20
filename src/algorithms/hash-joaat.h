#ifndef GUARD_ALGORITHMS_HASH_JOAAT
#define GUARD_ALGORITHMS_HASH_JOAAT

#include "core/definitions.h"
#include "core/structs.h"

#include <stdint.h>

uint32_t jenkins_one_at_a_time_hash(defs* def, object* obj);
uint32_t object_hash(defs* def, object* obj);

#endif
