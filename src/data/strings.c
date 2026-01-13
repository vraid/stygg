#include "strings.h"

#include "../core/memory.h"
#include "../core/objects.h"
#include "../object/casting.h"

bytecount string_length(object* obj) {
    string* str = to_string(obj);
    return str->length;
}

char* string_value(object* obj) {
    return (char*)((char*)obj + sizeof(string));
}
