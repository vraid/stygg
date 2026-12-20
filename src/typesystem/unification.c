#include "unification.h"

#include "collection/destructure.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/types.h"
#include "collection/array.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "logic/ordering.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "typesystem/util.h"
#include "util/ignore.h"

#include "core/type-names.h"

static object* substitute(defs* def, object* subs, object* a) {
    return (expression_syntax(a) != syntax_type_variable) ? a : hash_get_fallback(to_hash_table(subs), a, hash_lookup(def, to_hash_table(subs), a));
}

static object* make_tagged_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, values, tag);
    memory_space* main = mem->main;

    object* tagged = alloc_array_2(main, tag, values);
    return alloc_cont_call(main, context->cont, tagged);
}

static object* unify_arrays_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, subs, as, bs);
    memory_space* main = mem->main;
    object* on_error = context->on_error;

    if (is_sequence_end(as)) {
        return alloc_cont_call(main, context->cont, subs);
    }
    else {
        sequence_split asplit = alloc_sequence_split(main, def, as);
        sequence_split bsplit = alloc_sequence_split(main, def, bs);
        object* a = asplit.first;
        object* b = bsplit.first;
        object* next = alloc_cont_proc_call(main, unify_arrays_obj(def), alloc_array_2(main, asplit.rest, bsplit.rest), context->cont, on_error);
        return alloc_proc_call(main, unify_obj(def), alloc_array_3(main, subs, substitute(def, subs, a), substitute(def, subs, b)), next, on_error);
    }
}

static object* extend_subsitution_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, key, value, substitutions);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;

    hash_table* table = to_hash_table(substitutions);
    index_t element_count = 1 + table->element_count;
    memory_size req = hash_table_memory_size(2, element_count);
    req.reserve += 2 * array_size(element_count);
    if (memory_insufficient(mem, req)) {
        return alloc_memory_request(main, req, context->call);
    }
    object* new_table = extend_subsitution(main, reserve, def, substitutions, key, value);
    return alloc_cont_call(main, context->cont, new_table);
}

static object* unify_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, subs, a, b);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;

    int comp = compare(def, a, b);
    if (comp == 0) {
        return alloc_cont_call(main, context->cont, subs);
    }
    if (expression_syntax(b) < expression_syntax(a)) {
        object* c = a;
        a = b;
        b = c;
    }
    syntax_type atype = expression_syntax(a);
    syntax_type btype = expression_syntax(a);
    if (atype == syntax_type_variable) {
        capture_1(expression_value(a), index);
        return alloc_proc_call(main, unify_extend_substitutions_obj(def), alloc_array_3(main, a, b, subs), cont, on_error);
    }
    else if (atype == syntax_type_constructor && btype == syntax_type_constructor) {
        capture_2(expression_value(a), atag, aaux);
        capture_2(expression_value(b), btag, baux);
        object* avalues = expression_value(aaux);
        object* bvalues = expression_value(baux);
        if ((compare(def, atag, btag) == 0) && sequence_length(avalues) == sequence_length(bvalues)) {
            return alloc_proc_call(main, unify_arrays_obj(def), alloc_array_3(main, subs, avalues, bvalues), cont, on_error);
        }
    }
    return alloc_cont_call(main, on_error, alloc_error(main, cont, alloc_array_3(main, alloc_string(main, "unification failed"), a, b)));
}

static object* unify_reduce_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, subs, type, seq);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;
    
    if (is_sequence_end(seq)) {
        return alloc_cont_call(main, cont, subs);
    }
    else {
        sequence_split split = alloc_sequence_split(main, def, seq);
        object* next_cont = alloc_cont_proc_call(main, unify_reduce_obj(def), alloc_array_2(main, split.first, split.rest), cont, on_error);
        return alloc_proc_call(main, unify_obj(def), alloc_array_3(main, subs, substitute(def, subs, type), substitute(def, subs, split.first)), next_cont, on_error);
    }
}

void init_unification_objects(unification_objects* result) {
    init_procedure(loc_static, "unify", &unify_proc, &result->unify);
    init_procedure(loc_static, "unify-arrays", &unify_arrays_proc, &result->unify_arrays);
    init_procedure(loc_static, "unify-extend-substitution", &extend_subsitution_proc, &result->extend_substitution);
    init_procedure(loc_static, "unify-make-tagged", &make_tagged_proc, &result->make_tagged);
    init_procedure(loc_static, "unify-reduce", &unify_reduce_proc, &result->reduce);
}
