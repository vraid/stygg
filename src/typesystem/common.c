#include "common.h"

#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/hash-table.h"
#include "collection/list.h"
#include "core/definitions.h"
#include "core/objects.h"
#include "core/types.h"
#include "data/expressions.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "util/ignore.h"

#include "core/type-names.h"

static object* make_type_constructor_poly_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, types_subs_var, tag);
    capture_3(types_subs_var, types, subs, nextvar);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, alloc_array_3(main, alloc_type_constructor_expr(main, tag, types), subs, nextvar));
}

static object* make_type_constructor_mono_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_2(context->args, type_subs_var, tag);
    capture_3(type_subs_var, type, subs, nextvar);
    memory_space* main = mem->main;

    return alloc_proc_call(main, make_type_constructor_poly_obj(def), alloc_array_2(main, alloc_array_3(main, alloc_array_1(main, type), subs, nextvar), tag), context->cont, context->on_error);
}

static object* instantiate_type_scheme_proc(procmem* mem, defs* def, context* context) {
    capture_2(context->args, expr, nextvar);
    memory_space* main = mem->main;
    object* cont = context->cont;
    object* on_error = context->on_error;
    if (expression_syntax(expr) != syntax_type_scheme) {
        return alloc_cont_call(main, cont, alloc_array_2(main, expr, nextvar));
    }
    else {
        object* values = expression_value(expr);
        capture_2(values, quant_aux, type);
        object* quantifiers = expression_value(quant_aux);
        index_t length = array_length(quantifiers);
        object* vars = alloc_array_uninitialised(main, length);
        object** data = array_data(vars);
        for (index_t n = 0; n < length; n++) {
            data[n] = alloc_type_variable_expr(main, nextvar);
            nextvar = alloc_index(main, to_index(nextvar)->value+1);
        }
        
        object* hash = hash_table_from_arrays(main, mem->reserve, def, alloc_array_2(main, quantifiers, vars));
        object* return_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_1(main, nextvar)), cont, on_error);
        return alloc_proc_call(main, substitute_perform_obj(def), alloc_array_2(main, hash, type), return_cont, on_error);
    }
}

void init_typesystem_objects(typesystem_objects* result) {
    init_procedure(loc_static, "type-scheme-instantiate", &instantiate_type_scheme_proc, &result->instantiate_type_scheme);
    init_procedure(loc_static, "type-constructor-mono", &make_type_constructor_mono_proc, &result->make_type_constructor_mono);
    init_procedure(loc_static, "type-constructor-poly", &make_type_constructor_poly_proc, &result->make_type_constructor_poly);
}
