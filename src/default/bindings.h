#ifndef GUARD_DEFAULT_BINDINGS
#define GUARD_DEFAULT_BINDINGS

#include "core/definitions.h"
#include "core/structs.h"
#include "memory/types.h"

object* alloc_default_bindings(memory_space* main, memory_space* reserev, defs* def, object* cont, object* on_error);

#endif
