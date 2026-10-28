#include "environments.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/strings.h"
#include "memory/handling.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/array.h"
#include "collection/list.h"
#include "collection/destructure.h"
#include "memory/util.h"
#include "object/size.h"
#include "util/ignore.h"

object* environment_get(object* values, object* position) {
    environment_position* pos = to_environment_position(position);
    object* scope = array_data(values)[pos->a];
    return array_data(scope)[pos->b];
}

static object* environment_create(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, bindings, values);
    memory_space* main = mem->main;
    return alloc_cont_call(main, context->cont, alloc_environment(main, values, bindings));
}

static object* environment_extend(procmem* mem, defs* def, context* context) {
    capture_3(context->args, current, names, values);

    memory_space* main = mem->main;

    environment* env = to_environment(current);
    index_t length = sequence_length(env->values);

    object* arr = alloc_array_with_value(main, length+1, nothing_obj(def));
    object** data = array_data(arr);
    copy_array_data(data, array_data(env->values), length);
    data[length] = values;

    object* create_call = alloc_cont_proc_call(main, environment_create_obj(def), alloc_array_1(main, arr), context->cont);
    return alloc_proc_call(main, environment_extend_bindings_obj(def), alloc_array_3(main, env->bindings, alloc_index(main, length), names), create_call);
}

static object* environment_extend_bindings(procmem* mem, defs* def, context* context) {
    capture_3(context->args, bindings, scope, names);

    memory_space* main = mem->main;

    index_t scope_index = to_index(scope)->value;
    index_t name_count = sequence_length(names);

    bytecount byte_req = array_size(name_count) + (name_count * environment_position_size());

    memory_size req = memory_req_default_stack(mem, byte_req);
    ignore_1(&req);
    memory_space* space = main;

    object* positions = alloc_array_uninitialised(space, name_count);
    object** pos_data = array_data(positions);
    for (index_t n = 0; n < name_count; n++) {
        pos_data[n] = alloc_environment_position(space, scope_index, n);
    }
    object* assoc = empty_hash_table_obj(def, 2); // alloc_list(main, alloc_assoc(main, names, positions), bindings);
    return alloc_proc_call(main, assoc_merge_obj(def), assoc, context->cont);
}

void init_environment_objects(environment_objects* result) {
    init_procedure(loc_static, "environment-create", &environment_create, &result->create);
    init_procedure(loc_static, "environment-extend", &environment_extend, &result->extend);
    init_procedure(loc_static, "environment-extend-bindings", &environment_extend_bindings, &result->extend_bindings);
}
