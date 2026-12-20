#include "strings.h"

#include "core/objects.h"
#include "core/typedef.h"
#include "object/casting.h"

index_t string_length(object* obj) {
    return to_string(obj)->length;
}

char* string_value(object* obj) {
    return (char*)((char*)obj + sizeof(string_type));
}
