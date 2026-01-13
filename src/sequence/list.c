#include "list.h"

#include "../core/objects.h"
#include "../core/types.h"
#include "../object/casting.h"

object* list_first(object* a) {
    return to_list(a)->first;
}

object* list_rest(object* a) {
    return to_list(a)->rest;
}

