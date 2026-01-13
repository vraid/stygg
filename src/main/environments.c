#include "environments.h"

#include <stdlib.h>
#include <string.h>

#include "../core/definitions.h"
#include "../core/objects.h"
#include "../core/types.h"
#include "../data/strings.h"
#include "../main/memory-handling.h"
#include "../object/alloc.h"
#include "../object/casting.h"
#include "../sequence/generic.h"

object* binding_name(object* obj) {
    return to_binding(obj)->name;
}

object* binding_value(object* obj) {
    return to_binding(obj)->value;
}

object* environment_bindings(object* env) {
    return to_environment(env)->bindings;
}

object* find_in_environment(definitions* def, object* env, object* name) {
    memory_space space = empty_memory_space();
    unsigned long max_size = sizeof(array_link);
    init_memory_space_manual(&space, location_none, max_size, alloca(max_size));
    char* value = string_value(name);
    bytecount length = string_length(name);
    object* bindings = environment_bindings(env);
    while (!is_sequence_end(bindings)) {
        space.used = 0;
        sequence_split split = alloc_sequence_split(&space, def, bindings);
        if (split.first->type != type_binding) {
            printf("non-binding found in environment: %s, of type: %s\n", value, type_name(split.first->type));
            return nothing_obj(def);
        }
        object* a = binding_name(split.first);
        if ((string_length(a) == length) && (0 == strcmp(value, string_value(a)))) {
            return binding_value(split.first);
        }
        bindings = split.rest;
    }
    return nothing_obj(def);
}
