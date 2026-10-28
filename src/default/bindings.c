#include "bindings.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/types.h"
#include "core/type-names.h"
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

typedef struct binding_input {
    memory_space* space;
    defs* def;
    object* seq;
} binding_input;

static void bind(binding_input* input, char* name, object* value) {
    memory_space* space = input->space;
    input->seq =
        alloc_list(space,
            alloc_expression(space, syntax_aux,
                alloc_array_2(space,
                    alloc_expression(space, syntax_literal, alloc_string(space, name)),
                    alloc_expression(space, syntax_literal, value))),
            input->seq);
}

static void bind_func(binding_input* input, char* name, object* value) {
    memory_space* space = input->space;
    bind(input, name, alloc_primitive_function(space, alloc_string_2(space, "proc:", name), value, nothing_obj(input->def)));
}

object* alloc_default_bindings(memory_space* space, defs* def, object* cont) {
    binding_input input_obj = {space, def, empty_list_obj(def)};
    syntax_type first_visible = syntax_symbol + 1;
    binding_input* input = &input_obj;
    for (syntax_type type = first_visible; type < syntax_count; type++) {
        bind(input, syntax_name(type), syntax_obj(def, type));
    }
    bind(input, "false", false_obj(def));
    bind(input, "true", true_obj(def));
    bind_func(input, "false?", is_false_obj(def));
    bind_func(input, "true?", is_true_obj(def));
    bind_func(input, "identity", identity_obj(def));
    bind_func(input, "join", join_obj(def));
    bind_func(input, "flatten", flatten_obj(def));
    bind_func(input, "reverse", reverse_to_array_obj(def));
    bind_func(input, "sort", primitive_sort_obj(def));
    bind_func(input, "distinct", primitive_remove_duplicates_obj(def));
    bind_func(input, "to-set", set_make_obj(def));
    bind_func(input, "set-contains?", set_contains_obj(def));

    return alloc_proc_call(space, traverse_expression_obj(def), alloc_array_3(space, alloc_expression(space, syntax_assoc, input->seq), empty_environment_obj(def), transform_table_obj(def, phase_eval)), cont);
}
