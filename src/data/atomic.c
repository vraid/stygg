#include "atomic.h"

#include "../core/objects.h"
#include "../object/casting.h"
#include "../object/init.h"

char is_nothing(object* obj) {
    return obj->type == type_none;
}

char boolean_value(object* obj) {
    return to_boolean(obj)->value;
}

char is_false(object* obj) {
    return (obj->type == type_boolean) && !boolean_value(obj);
}

char is_true(object* obj) {
    return (obj->type == type_boolean) && boolean_value(obj);
}

void init_nothing_object(object* obj) {
    init_object(location_static, type_none, obj);
}
