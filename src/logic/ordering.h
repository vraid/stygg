#ifndef GUARD_LOGIC_ORDERING
#define GUARD_LOGIC_ORDERING

#include "core/definitions.h"
#include "core/objects.h"

void init_ordering_objects(ordering_objects* result);
int compare(def* def, object* a, object* b);

#endif
