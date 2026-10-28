#ifndef GUARD_ALGORITHMS_MERGE_SORT
#define GUARD_ALGORITHMS_MERGE_SORT

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"

typedef struct merge_sort_input {
    object** initial;
    object** empty_space;
} merge_sort_input;

void merge_sort_multiple(defs* def, index_t count, int input_count, merge_sort_input* input, index_t* offsets);
void merge_sort(defs* def, index_t count, merge_sort_input* input, index_t* offsets);

#endif
