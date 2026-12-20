#include "bindings.h"

#include "collection/destructure.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/types.h"
#include "core/type-names.h"
#include "memory/types.h"
#include "object/alloc.h"

static object* alloc_tag(memory_space* space, char* name) {
    return alloc_type_tag_expr(space, alloc_symbol(space, name));
}

typedef struct binding_input {
    memory_space* space;
    defs* def;
    object* seq;
} binding_input;

static void bind(binding_input* input, char* name, object* value) {
    memory_space* space = input->space;
    input->seq =
        alloc_list(space,
            alloc_array_2(space,
                alloc_expression(space, syntax_literal, alloc_symbol(space, name)),
                alloc_expression(space, syntax_literal, value)),
            input->seq);
}

static void bind_func(binding_input* input, char* name, object* value, object* type) {
    memory_space* space = input->space;
    bind(input, name, alloc_primitive_function(space, alloc_symbol_2(space, "proc:", name), value, type));
}

object* alloc_default_bindings(memory_space* main, memory_space* reserve, defs* def, object* cont, object* on_error) {
    binding_input input_obj = {main, def, empty_list_obj(def)};
    syntax_type first_visible = syntax_apply;
    binding_input* input = &input_obj;
    for (syntax_type type = first_visible; type < syntax_count; type++) {
        bind(input, syntax_name(type), syntax_obj(def, type));
    }
    bind(input, "false", false_obj(def));
    bind(input, "true", true_obj(def));

    object* q[3];
    char* names[3] = {"a", "b", "c"};
    for (int n = 0; n < 3; n++) {
        q[n] = alloc_type_variable_expr(main, alloc_symbol(main, names[n]));
    }
    object* quantifiers[4] = {empty_array_obj(def), alloc_array_1(main, q[0]), alloc_array_2(main, q[0], q[1]), alloc_array_3(main, q[0], q[1], q[2])};

    object* list_ctr = alloc_type_constructor_expr(main, alloc_tag(main, "list"), quantifiers[1]);
    object* set_ctr = alloc_type_constructor_expr(main, alloc_tag(main, "set"), quantifiers[1]);
    object* bool_ctr = alloc_type_constructor_expr(main, alloc_tag(main, "boolean"), empty_list_obj(def));
    object* fn_tag = alloc_tag(main, "lambda");

    object* list_to_list = alloc_type_scheme_expr(main, quantifiers[1], alloc_type_constructor_expr(main, fn_tag, alloc_array_2(main, list_ctr, list_ctr)));

    object* bool_func = alloc_type_scheme_expr(main, quantifiers[1], alloc_type_constructor_expr(main, fn_tag, alloc_list(main, alloc_type_constructor_expr(main, alloc_tag(main, "boolean"), empty_array_obj(def)), quantifiers[1])));

    bind_func(input, "false?", is_false_obj(def), bool_func);
    bind_func(input, "true?", is_true_obj(def), bool_func);
    bind_func(input, "identity", identity_obj(def), alloc_type_scheme_expr(main, quantifiers[1], alloc_type_constructor_expr(main, fn_tag, alloc_list(main, q[0], quantifiers[1]))));
    bind_func(input, "reverse", reverse_to_array_obj(def), list_to_list);
    bind_func(input, "sort", primitive_sort_obj(def), list_to_list);
    bind_func(input, "distinct", primitive_remove_duplicates_obj(def), list_to_list);
    bind_func(input, "to-set", set_make_obj(def), alloc_type_scheme_expr(main, quantifiers[1], alloc_type_constructor_expr(main, fn_tag, alloc_list(main, set_ctr, alloc_array_1(main, list_ctr)))));
    bind_func(input, "set-contains?", set_contains_obj(def), alloc_type_scheme_expr(main, quantifiers[1], alloc_type_constructor_expr (main, fn_tag, alloc_list(main, bool_ctr, alloc_array_2(main, set_ctr, q[0])))));

    object* transposed = sequence_transpose(main, reserve, def, sequence_length(input->seq), 2, input->seq);
    capture_2(transposed, keys, values);
    object* key_aux = alloc_expression(main, syntax_aux, keys);
    object* value_aux = alloc_expression(main, syntax_aux, values);
    object* assoc = alloc_expression(main, syntax_assoc, alloc_array_2(main, key_aux, value_aux));

    return alloc_proc_call(main, transform_expression_obj(def), alloc_array_3(main, assoc, empty_array_obj(def), eval_transform_table_obj(def)), cont, on_error);
}
