#include "traversal.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "data/primitives.h"
#include "data/read.h"
#include "data/strings.h"
#include "data/symbols.h"
#include "data/expressions.h"
#include "main/environments.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "collection/types.h"
#include "util/ignore.h"

static object* traverse_expression_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);

    memory_space* main = mem->main;

    object* reject_call = alloc_cont_proc_call(main, traverse_reject_syntax_obj(def), empty_list_obj(def), context->cont);
    return alloc_proc_call(main, traverse_accept_any_obj(def), context->args, reject_call);
}

static object* traverse_accept_any_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);

    return alloc_proc_call(mem->main, to_transform_table(table)->syntax[expression_syntax(expr)], context->args, context->cont);
}

static object* traverse_reject_syntax_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_1(context->args, a);

    memory_space* main = mem->main;
    if (a->type == type_expression && expression_value(a)->type == type_primitive_syntax) {
        return alloc_error(main, context->cont, alloc_string(main, "syntax in non-initial position"));
    }
    return alloc_cont_call(main, context->cont, a);
}

static object* traverse_make_syntax_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, a, template);
    memory_space* main = mem->main;

    object* new_expr = alloc_expression(main, expression_syntax(template), a);
    return alloc_cont_call(main, context->cont, new_expr);
}

static object* traverse_sequence_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, seq, env, table);
    memory_space* main = mem->main;

    object* array_call = alloc_cont_proc_call(main, reverse_to_array_obj(def), empty_list_obj(def), context->cont);
    return alloc_proc_call(main, traverse_sequence_element_obj(def), alloc_array_4(main, empty_list_obj(def), seq, traverse_expression_obj(def), alloc_array_2(main, env, table)), array_call);
}

static object* traverse_sequence_custom_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, seq, proc, args);
    memory_space* main = mem->main;

    object* array_call = alloc_cont_proc_call(main, reverse_to_array_obj(def), empty_list_obj(def), context->cont);
    return alloc_proc_call(main, traverse_sequence_element_obj(def), alloc_array_4(main, empty_list_obj(def), seq, proc, args), array_call);
}

static object* traverse_sequence_element_proc(procmem* mem, defs* def, context* context) {
    capture_4(context->args, accum, source, proc, args);
    memory_space* main = mem->main;

    if (is_sequence_end(source)) {
        return alloc_cont_call(main, context->cont, accum);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, source);
        object* next_call = alloc_cont_proc_call(main, traverse_sequence_element_obj(def), alloc_array_3(main, split.rest, proc, args), context->cont);
        object* link_call = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, accum), next_call);
        return alloc_proc_call(main, proc, alloc_list(main, split.first, args), link_call);
    }
}

void init_traversal_objects(traversal_objects* result) {
    init_procedure(loc_static, "traverse-expression", &traverse_expression_proc, &result->expression);
    init_procedure(loc_static, "traverse-accept-any", &traverse_accept_any_proc, &result->accept_any);
    init_procedure(loc_static, "traverse-reject-syntax", &traverse_reject_syntax_proc, &result->reject_syntax);
    init_procedure(loc_static, "traverse-make-syntax", &traverse_make_syntax_proc, &result->make_syntax);
    init_procedure(loc_static, "traverse-sequence", &traverse_sequence_proc, &result->sequence);
    init_procedure(loc_static, "traverse-sequence-custom", &traverse_sequence_custom_proc, &result->sequence_custom);
    init_procedure(loc_static, "traverse-sequence-element", &traverse_sequence_element_proc, &result->sequence_element);
}
