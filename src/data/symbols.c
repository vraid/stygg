#include "symbols.h"

#include "core/objects.h"
#include "core/typedef.h"
#include "object/casting.h"

index_t symbol_length(object* obj) {
    return to_symbol(obj)->length;
}

char* symbol_value(object* obj) {
    return (char*)((char*)obj + sizeof(symbol_type));
}
