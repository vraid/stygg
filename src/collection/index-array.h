#ifndef GUARD_COLLECTION_INDEX_ARRAY
#define GUARD_COLLECTION_INDEX_ARRAY

#include "core/objects.h"

index_t* index_array_data(object* obj);
index_t index_array_length(object* obj);
index_t index_array_nth(index_t n, object* obj);

#endif
