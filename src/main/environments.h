#ifndef GUARD_MAIN_ENVIRONMENTS
#define GUARD_MAIN_ENVIRONMENTS

#include "../core/definitions.h"
#include "../core/memory.h"
#include "../core/objects.h"

object* binding_name(object* obj);
object* binding_value(object* obj);
object* environment_bindings(object* env);
object* find_in_environment(definitions* def, object* env, object* name);

#endif
