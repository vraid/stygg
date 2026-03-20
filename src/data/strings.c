#include "strings.h"

#include "core/objects.h"
#include "object/casting.h"

unsigned long string_length(object* obj) {
    string_type* str = to_string(obj);
    return str->length;
}

char* string_value(object* obj) {
    return (char*)((char*)obj + sizeof(string_type));
}
