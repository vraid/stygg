#include "index-array.h"

#include "core/structs.h"
#include "object/casting.h"

index_t* index_array_data(object* obj) {
    return (index_t*)((char*)obj + sizeof(index_array));
}

index_t index_array_length(object* obj) {
    return to_index_array(obj)->length;
}

index_t index_array_nth(index_t n, object* obj) {
    return index_array_data(obj)[n];
}
