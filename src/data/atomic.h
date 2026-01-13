#ifndef GUARD_DATA_ATOMIC
#define GUARD_DATA_ATOMIC

#include "../core/objects.h"

char is_nothing(object* obj);

char boolean_value(object* obj);

char is_false(object* obj);
char is_true(object* obj);

void init_nothing_object(object* obj);

#endif
