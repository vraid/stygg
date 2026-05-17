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
#include "sequence/alloc.h"
#include "sequence/destructure.h"
#include "sequence/generic.h"
#include "sequence/types.h"
#include "util/ignore.h"

static object* traverse_expression_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, expr, env, table);

    memory_space* stack = mem->stack;

    object* reject_call = alloc_proc_call(stack, traverse_reject_syntax_obj(def), empty_list_obj(def), cont);
    object* reject_cont = alloc_continuation(stack, reject_call);
    return alloc_proc_call(stack, traverse_accept_any_obj(def), args, reject_cont);
}

static object* traverse_accept_any_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_3(args, expr, env, table);

    return alloc_proc_call(mem->stack, to_transform_table(table)->syntax[expression_syntax(expr)], args, cont);
}

static object* traverse_reject_syntax_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_1(args, a);

    memory_space* stack = mem->stack;
    if (a->type == type_expression && expression_value(a)->type == type_primitive_syntax) {
        return alloc_error(stack, cont, alloc_string(stack, "syntax in non-initial position"));
    }
    return alloc_continuation_call(stack, cont, a);
}

static object* traverse_make_syntax_proc(memory* mem, def* def, object* args, object* cont) {
    ignore_1(def);
    capture_2(args, a, template);

    memory_space* stack = mem->stack;

    object* new_expr = alloc_expression(stack, expression_brackets(template), expression_syntax(template), expression_type(template), a);
    return alloc_continuation_call(stack, cont, new_expr);
}

static object* traverse_sequence_proc(memory* mem, def* def, object* args, object* cont) {
    capture_3(args, seq, env, table);

    memory_space* stack = mem->stack;

    object* array_call = alloc_proc_call(stack, reverse_to_array_obj(def), empty_list_obj(def), cont);
    object* array_cont = alloc_continuation(stack, array_call);
    return alloc_proc_call(stack, traverse_sequence_element_obj(def), alloc_seq_4(mem->stack, def, empty_list_obj(def), seq, env, table), array_cont);
}

static object* traverse_sequence_element_proc(memory* mem, def* def, object* args, object* cont) {
    capture_4(args, accum, source, env, table);

    memory_space* stack = mem->stack;

    if (is_sequence_end(source)) {
        return alloc_continuation_call(stack, cont, accum);
    }
    else {
        sequence_split split = alloc_sequence_split(stack, def, source);
        object* next_call = alloc_proc_call(stack, traverse_sequence_element_obj(def), alloc_seq_3(mem->stack, def, split.rest, env, table), cont);
        object* next_cont = alloc_continuation(stack, next_call);
        object* link_call = alloc_proc_call(stack, link_obj(def), alloc_seq_1(mem->stack, def, accum), next_cont);
        object* link_cont = alloc_continuation(stack, link_call);
        return alloc_proc_call(stack, traverse_expression_obj(def), alloc_seq_3(mem->stack, def, split.first, env, table), link_cont);
    }
}

void init_traversal_objects(traversal_objects* result) {
    init_primitive_proc(loc_static, &traverse_expression_proc, &result->expression);
    init_primitive_proc(loc_static, &traverse_accept_any_proc, &result->accept_any);
    init_primitive_proc(loc_static, &traverse_reject_syntax_proc, &result->reject_syntax);
    init_primitive_proc(loc_static, &traverse_make_syntax_proc, &result->make_syntax);
    init_primitive_proc(loc_static, &traverse_sequence_proc, &result->sequence);
    init_primitive_proc(loc_static, &traverse_sequence_element_proc, &result->sequence_element);
}
