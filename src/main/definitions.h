#ifndef GUARD_MAIN_DEFINITIONS
#define GUARD_MAIN_DEFINITIONS

#include "core/objects.h"
#include "core/structs.h"
#include "core/transforms.h"
#include "core/types.h"
#include "expressions/normalisation.h"
#include "expressions/transform.h"
#include "io/print.h"
#include "io/read.h"
#include "logic/ordering.h"
#include "main/repl.h"
#include "primitives/assoc.h"
#include "primitives/boolean.h"
#include "primitives/common.h"
#include "primitives/map.h"
#include "primitives/reduce.h"
#include "primitives/sequences.h"
#include "primitives/sets.h"
#include "primitives/sorting.h"
#include "syntax/application.h"
#include "syntax/assoc.h"
#include "syntax/boolean.h"
#include "syntax/conditional.h"
#include "syntax/lambda.h"
#include "syntax/let.h"
#include "syntax/list.h"
#include "syntax/map.h"
#include "typesystem/closure.h"
#include "typesystem/common.h"
#include "typesystem/unification.h"
#include "typesystem/substitution.h"
#include "typesystem/inference.h"

typedef struct empty_array {
    array obj;
    object data[2];
} empty_array;

typedef struct constants {
    file_stream stdin;
    file_stream stdout;
    object nothing;
    boolean false;
    boolean true;
    empty_list_type empty_list;
    empty_array empty_array[3];
    array_link empty_array_link;
    hash_table empty_hash_table[3];
    set_type empty_set;
    assoc_type empty_assoc;
} constants;

typedef struct primitive_objects {
    assoc_primitive_objects assoc;
    common_primitive_objects common;
    boolean_primitive_objects boolean;
    map_primitive_objects map;
    reduce_primitive_objects reduce;
    sequence_primitive_objects sequence;
    set_primitive_objects set;
    sorting_primitive_objects sorting;
} primitive_objects;

typedef struct definitions {
    constants constants;
    primitive_syntax syntax[syntax_count];
    logical_type logical_types[type_count];
    syntax_transform_objects transforms;
    assoc_objects assoc;
    boolean_objects boolean;
    conditional_objects conditional;
    ordering_objects ordering;
    application_objects application;
    lambda_objects lambda;
    let_objects let;
    list_objects list;
    map_objects map;
    transform_objects traverse;
    normalisation_objects normalise;
    typesystem_objects typesystem;
    closure_objects closure;
    substitution_objects substitution;
    unification_objects unification;
    inference_objects inference;
    primitive_objects primitives;
    print_objects print;
    read_objects read;
    repl_objects repl;
} definitions;

void init_definitions(definitions* def);

#endif
