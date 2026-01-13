#ifndef GUARD_SEQUENCE_TYPES
#define GUARD_SEQUENCE_TYPES

#include "../core/objects.h"

typedef struct sequence_split {
    object* first;
    object* rest;
} sequence_split;

#endif
