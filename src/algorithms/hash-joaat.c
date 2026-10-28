#include "hash-joaat.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "object/casting.h"
#include "collection/array.h"
#include "collection/list.h"
#include "collection/assoc.h"

#include <stddef.h>
#include <stdint.h>

static uint32_t hash_single(uint32_t hash, uint8_t value) {
    hash += value;
    hash += hash << 10;
    hash ^= hash >> 6;
    return hash;
}

static uint32_t hash_final(uint32_t hash) {
    hash += hash << 3;
    hash ^= hash >> 11;
    hash += hash << 15;
    return hash;
}

static uint32_t hash_iteration(uint32_t hash, uint8_t* values, index_t length) {
    for (index_t i = 0; i < length; i++) {
        hash = hash_single(hash, values[i]);
    }
    return hash;
}

static uint32_t hash_object(uint32_t hash, object* obj) {
    object_type type = obj->type;
    hash = hash_single(hash, type);
    switch (type) {
        case type_array: {
            for (index_t n = 0; n < array_length(obj); n++) {
                hash = hash_object(hash, array_nth(n, obj));
            }
            return hash;
        }
        case type_boolean: {
            return hash_single(hash, to_boolean(obj)->value);
        }
        case type_empty_list: {
            return hash;
        }
        case type_list: {
            while (obj->type == type_list) {
                hash = hash_object(hash, list_first(obj));
                obj = list_rest(obj);
            }
            return hash_object(hash, obj);
        }
        case type_string: {
            return hash_iteration(hash, (uint8_t*)string_value(obj), string_length(obj));
        }
        case type_symbol: {
            return hash_object(hash, symbol_name(obj));
        }
        case type_set: {
            return hash_object(hash, to_set(obj)->table);
        }
        case type_assoc: {
            return hash_object(hash, to_assoc(obj)->table);
        }
        case type_primitive_function: {
            hash = hash_object(hash, to_primitive_function(obj)->name);
            return hash_iteration(hash, (uint8_t*)to_primitive_function(obj)->procedure, sizeof(object*));
        }
        default: {
            printf("hashing not supported for type %s\n", type_name(type));
            return hash;
        }
    }
}

uint32_t jenkins_one_at_a_time_hash(object* obj) {
    return hash_final(hash_object(0, obj));
}

uint32_t object_hash(object* obj) {
    return jenkins_one_at_a_time_hash(obj);
}
