#ifndef GUARD_MAIN_ENVIRONMENTS
#define GUARD_MAIN_ENVIRONMENTS

#include "core/objects.h"
#include "memory/types.h"

object* environment_get(object* values, object* position);
object* extend_environment_scope(memory_space* main, object* env, object* scope);
object* extend_environment_value(memory_space* main, object* env, object* value);

#endif
