#include "array.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "sequence/types.h"

#include <string.h>

object** array_internal_data(object* obj) {
    return (object**)((char*)obj + sizeof(array_internal));
}

index_t array_internal_length(object* obj) {
    return to_array_internal(obj)->length;
}

object** array_link_data(object* obj) {
    array_link* arr = to_array_link(obj);
    return array_internal_data(arr->array) + arr->start;
}

index_t array_link_start(object* obj) {
    return to_array_link(obj)->start;
}

index_t array_link_length(object* obj) {
    return to_array_link(obj)->length;
}

object* array_link_internal(object* obj) {
    return to_array_link(obj)->array;
}

object* array_nth(int n, object* obj) {
    return array_link_data(obj)[n];
}

void copy_from_array(object** target, object* arr, index_t length) {
    if (array_link_length(arr) != length) {

    }
    memcpy(target, array_link_data(arr), length * sizeof(object*));
}

sequence_split alloc_array_link_split(memory_space* memory, def* def, object* obj) {
    array_link* subarr = to_array_link(obj);
    object** data = array_link_data(obj);
    index_t length = subarr->length;
    if (length == 1) {
        sequence_split result = {data[0], empty_array_link_obj(def)};
        return result;
    }
    else {
        sequence_split result = {data[0], alloc_offset_array_link(memory, subarr->start+1, subarr->array)};
        return result;
    }
}
