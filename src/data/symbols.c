#include "symbols.h"

#include "../core/objects.h"
#include "../object/casting.h"

object* symbol_name(object* obj) {
    return to_symbol(obj)->name;
}
