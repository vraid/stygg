#ifndef GUARD_ALGORITHMS_MERGE_SORT
#define GUARD_ALGORITHMS_MERGE_SORT

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"

void merge_sort(def* def, index_t count, object** arr, object** space, index_t* offsets);

#endif
