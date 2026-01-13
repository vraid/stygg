#include "syntax.h"

#include "../core/objects.h"
#include "../object/casting.h"

object* syntax_read_type(object* obj) {
    return to_syntax(obj)->read_type;
}

object* syntax_value(object* obj) {
    return to_syntax(obj)->value;
}
