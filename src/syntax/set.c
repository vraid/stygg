#include "set.h"

#include "core/definitions.h"
#include "core/objects.h"
#include "core/structs.h"
#include "data/atomic.h"
#include "data/expressions.h"
#include "expressions/normalisation.h"
#include "memory/types.h"
#include "memory/util.h"
#include "object/alloc.h"
#include "object/init.h"
#include "object/size.h"
#include "collection/array.h"
#include "collection/destructure.h"
#include "collection/list.h"
#include "syntax/common.h"
#include "util/ignore.h"

#include <stdlib.h>

object* set_eval_proc(procmem* mem, defs* def, context* context) {
    capture_3(context->args, expr, env, table);
    memory_space* main = mem->main;

    object* make_call = alloc_cont_proc_call(main, set_make_obj(def), empty_list_obj(def), context->cont);
    return alloc_proc_call(main, traverse_sequence_obj(def), alloc_array_3(main, expression_value(expr), env, table), make_call);
}

void init_set_transforms(transform_struct* transforms) {
    init_procedure(loc_static, "normalise-set", &normalise_uniform_proc, &transforms[phase_normal].syntax[syntax_set]);
    init_procedure(loc_static, "eval-set", &set_eval_proc, &transforms[phase_eval].syntax[syntax_set]);
}
