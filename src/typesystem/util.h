#ifndef GUARD_TYPESYSTEM_UTIL
#define GUARD_TYPESYSTEM_UTIL

#include "core/objects.h"
#include "core/structs.h"
#include "memory/types.h"

object* extend_subsitution(memory_space* main, memory_space* reserve, defs* def, object* substitutions, object* key, object* value);
object* merge_substitutions(memory_space* main, memory_space* reserve, defs* def, object* substitutions);

#endif
