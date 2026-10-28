#ifndef GUARD_COLLECTION_ASSOC
#define GUARD_COLLECTION_ASSOC

#include "core/definitions.h"
#include "core/objects.h"

object* assoc_get(defs* def, object* assoc, object* key, object* fallback);

#endif
