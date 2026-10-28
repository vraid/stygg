#include "unification.h"

#include "collection/destructure.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "core/type-names.h"
#include "core/types.h"
#include "collection/array.h"
#include "collection/assoc.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "logic/ordering.h"
#include "util/ignore.h"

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

    if (is_sequence_end(as)) {
        return alloc_cont_call(main, context->cont, subs);
    }
    else {
        sequence_split asplit = alloc_sequence_split(main, def, as);
        sequence_split bsplit = alloc_sequence_split(main, def, bs);
        object* a = asplit.first;
        object* b = bsplit.first;
        object* next = alloc_cont_proc_call(main, unify_arrays_obj(def), alloc_array_2(main, asplit.rest, bsplit.rest), context->cont);
        return alloc_proc_call(main, unify_obj(def), alloc_array_3(main, subs, assoc_get(def, subs, a, a), assoc_get(def, subs, b, b)), next);
    }
}

static object* extend_subsitution_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, key, value, substitutions);
    memory_space* main = mem->main;
    memory_space* reserve = mem->reserve;

    hash_table* table = to_hash_table(to_assoc(substitutions)->table);
    index_t element_count = 1 + to_hash_table(to_assoc(substitutions)->table)->element_count;
    memory_size req = hash_table_memory_size(2, element_count);
    req.reserve += 2 * array_size(element_count);
    if (memory_insufficient(mem, req)) {
        return alloc_memory_request(main, req, context->call);
    }
    object* keys = alloc_array_uninitialised(reserve, element_count);
    object** key_data = array_data(keys);
    object* values = alloc_array_uninitialised(reserve, element_count);
    object** value_data = array_data(values);
    key_data[0] = key;
    value_data[0] = value;
    object** targets[2] = {key_data, value_data};
    for (int n = 0; n < 2; n++) {
        copy_hash_table_data_into_array(targets[n], 1, array_nth(n, table->arrays));
    }
    for (index_t n = 1; n < element_count; n++) {
        object* a = value_data[n];
        // can probably check key == a once better tested
        value_data[n] = (0 == compare(def, key, a)) ? value : a;
    }
    object* new_table = hash_table_from_arrays(main, reserve, def, alloc_array_2(main, keys, values));
    return alloc_cont_call(main, context->cont, alloc_assoc(main, new_table));
}

static object* unify_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, substitutions, a, b);
    memory_space* main = mem->main;

    int comp = compare(def, a, b);
    if (comp == 0) {
        return alloc_cont_call(main, context->cont, substitutions);
    }
    if (b->type < a->type) {
        object* c = a;
        a = b;
        b = c;
    }
    object_type atype = a->type;
    if (atype == type_string) {
        return alloc_proc_call(main, unify_extend_substitutions_obj(def), alloc_array_3(main, a, b, substitutions), context->cont);
    }
    else if (atype == type_array) {
        capture_2(a, atag, avalues);
        capture_2(b, btag, bvalues);
        // length should always be equal, but let's make sure..
        if (0 == compare(def, atag, btag) && sequence_length(avalues) == sequence_length(bvalues)) {
            return alloc_proc_call(main, unify_arrays_obj(def), alloc_array_3(main, substitutions, avalues, bvalues), context->cont);
        }
    }
    return alloc_cont_call(main, context->cont, nothing_obj(def));
}

void init_unification_objects(unification_objects* result) {
    init_procedure(loc_static, "unify", &unify_proc, &result->unify);
    init_procedure(loc_static, "unify-arrays", &unify_arrays_proc, &result->unify_arrays);
    init_procedure(loc_static, "unify-extend-substitution", &extend_subsitution_proc, &result->extend_substitution);
    init_procedure(loc_static, "unify-make-tagged", &make_tagged_proc, &result->make_tagged);
}
