#include "common.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "object/init.h"
#include "sequence/destructure.h"
#include "util/ignore.h"

void init_typesystem_objects(typesystem_objects* result) {
    init_type_object(loc_static, &result->typesystem_none);
    result->typesystem_none.type = typesystem_none;

    for (typesystem_primitive_type type = 0; type < typesystem_primitive_type_count; type++) {
        init_typesystem_primitive(loc_static, type, &result->typesystem_primitives[type]);
    }
}
