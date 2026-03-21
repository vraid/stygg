#include "environment.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "memory/types.h"
#include "object/alloc.h"
#include "sequence/array.h"

typedef struct binding_input {
    memory_space* space;
    object** data;
    index_t index;
} binding_input;

static void bind(binding_input* input, char* name, object* value) {
    memory_space* space = input->space;
    input->data[input->index] = alloc_binding(space, alloc_string(space, name), value);
    input->index++;
}

object* alloc_default_environment(memory_space* space, def* def) {
    syntax_type first_visible = syntax_value + 1;
    index_t non_syntax_bindings = 8;
    object* binding_internal = alloc_array_internal_with_value(space, syntax_count - first_visible + non_syntax_bindings, nothing_obj(def));
    object** binding_data = array_internal_data(binding_internal);
    for (syntax_type type = first_visible; type < syntax_count; type++) {
        binding_data[type-first_visible] = alloc_binding(space, alloc_string(space, syntax_name(type)), syntax_obj(def, type));
    }
    binding_input input_obj = {space, binding_data, syntax_count - first_visible};
    binding_input* input = &input_obj;
    bind(input, "false", false_obj(def));
    bind(input, "true", true_obj(def));
    bind(input, "identity", alloc_primitive_function(space, identity_obj(def)));
    bind(input, "join", alloc_primitive_function(space, join_obj(def)));
    bind(input, "flatten", alloc_primitive_function(space, flatten_obj(def)));
    bind(input, "reverse", alloc_primitive_function(space, reverse_to_array_obj(def)));
    bind(input, "sort", alloc_primitive_function(space, primitive_sort_obj(def)));
    bind(input, "unique-set", alloc_primitive_function(space, primitive_remove_duplicates_obj(def)));

    object* bindings = alloc_array_link(space, 0, array_internal_length(binding_internal), binding_internal);
    return alloc_environment(space, bindings);
}
