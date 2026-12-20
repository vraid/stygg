#include "set.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "expressions/normalisation.h"
#include "main/environments.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/casting.h"
#include "object/init.h"
#include "object/size.h"
#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "collection/hash-table.h"
#include "util/ignore.h"

static object* variable_eval_proc(procmem* mem, defs* def, context* context) {
    ignore_1(def);
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    return alloc_cont_call(main, context->cont, environment_get(env, expression_value(expr)));
}

static object* variable_typecheck_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, nextvar, senv);
    capture_2(senv, env, env_subs);
    memory_space* main = mem->main;
    object* on_error = context->on_error;
    object* type = environment_get(env, expression_value(expr));
    object* order = alloc_array_3(main,
        alloc_indices_2(main, 0, 0),
        alloc_indices_1(main, 1),
        alloc_indices_2(main, 0, 1));
    object* reorder_cont = alloc_cont_proc_call(main, reorder_values_obj(def), alloc_array_1(main, order), context->cont, on_error);
    object* link_cont = alloc_cont_proc_call(main, link_obj(def), alloc_array_1(main, alloc_array_1(main, empty_hash_table_obj(def, 2))), reorder_cont, on_error);
    object* substitute_cont = alloc_cont_proc_call(main, substitute_instantiated_obj(def), alloc_array_1(main, env_subs), link_cont, on_error);
    return alloc_proc_call(main, instantiate_type_scheme_obj(def), alloc_array_2(main, type, nextvar), substitute_cont, on_error);
}

void init_variable_syntax(syntax_transform_objects* transforms) {
    init_procedure(loc_static, "eval-variable", &variable_eval_proc, &transforms->eval.syntax[syntax_variable]);
    init_procedure(loc_static, "typecheck-variable", &variable_typecheck_proc, &transforms->type_infer.syntax[syntax_variable]);
}
