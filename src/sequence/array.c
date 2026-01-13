#include "array.h"

#include <string.h>

#include "types.h"
#include "../core/definitions.h"
#include "../core/memory.h"
#include "../core/objects.h"
#include "../object/alloc.h"
#include "../object/casting.h"

object** array_internal_data(object* obj) {
    return (object**)((char*)obj + sizeof(array_internal));
}

bytecount array_internal_length(object* obj) {
    return to_array_internal(obj)->length;
}

object** array_link_data(object* obj) {
    array_link* arr = to_array_link(obj);
    return array_internal_data(arr->array) + arr->start;
}

bytecount array_link_length(object* obj) {
    return to_array_link(obj)->length;
}

object* array_link_internal(object* obj) {
    return to_array_link(obj)->array;
}

object* array_nth(int n, object* obj) {
    return array_link_data(obj)[n];
}

void copy_from_array(object* arr, bytecount length, object** target) {
    if (array_link_length(arr) != length) {

    }
    memcpy(target, array_link_data(arr), length * sizeof(object*));
}

sequence_split alloc_array_link_split(memory_space* memory, definitions* def, object* obj) {
    array_link* subarr = to_array_link(obj);
    object** data = array_link_data(obj);
    bytecount length = subarr->length;
    if (length == 1) {
        sequence_split result = {data[0], empty_obj(def)};
        return result;
    }
    else {
        sequence_split result = {data[0], alloc_offset_array_link(memory, subarr->start+1, subarr->array)};
        return result;
    }
}
