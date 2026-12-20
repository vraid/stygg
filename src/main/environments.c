#include "environments.h"

#include "collection/array.h"
#include "collection/list.h"
#include "core/objects.h"
#include "core/structs.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"

object* environment_get(object* values, object* position) {
    environment_position* pos = to_environment_position(position);
    if (values->type != type_array) {
        printf("malformed environment\n");
    }
    object* scope = array_data(values)[pos->a];
    if (scope->type != type_array) {
        printf("malformed environment\n");
    }
    return array_data(scope)[pos->b];
}

static object* array_copy_resize(memory_space* main, object* arr, index_t inc) {
    object* new_arr = alloc_array_uninitialised(main, array_length(arr)+inc);
    object** data = array_data(new_arr);
    copy_into(data, 0, arr);
    return new_arr;
}

static object* array_copy(memory_space* main, object* arr) {
    return array_copy_resize(main, arr, 0);
}

object* extend_environment_scope(memory_space* main, object* env, object* scope) {
    object* new_env = array_copy_resize(main, env, 1);
    index_t height = sequence_length(env);
    array_data(new_env)[height] = scope;
    return new_env;
}

object* extend_environment_value(memory_space* main, object* env, object* value) {
    object* new_env = array_copy(main, env);
    object** new_env_data = array_data(new_env);
    index_t height = sequence_length(env);
    object* highest = new_env_data[height-1];
    index_t width = sequence_length(highest);
    object* scope = array_copy_resize(main, highest, 1);
    object** scope_data = array_data(scope);
    scope_data[width] = value;
    new_env_data[height-1] = scope;
    return new_env;
}
