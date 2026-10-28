#ifndef GUARD_MAIN_DEFINITIONS
#define GUARD_MAIN_DEFINITIONS

#include "core/objects.h"
#include "core/syntax.h"
#include "core/structs.h"
#include "core/transform.h"
#include "core/types.h"
#include "expressions/normalisation.h"
#include "expressions/traversal.h"
#include "io/print.h"
#include "io/read.h"
#include "logic/ordering.h"
#include "main/environments.h"
#include "main/repl.h"
#include "primitives/assoc.h"
#include "primitives/boolean.h"
#include "primitives/common.h"
#include "primitives/sequences.h"
#include "primitives/sets.h"
#include "primitives/sorting.h"
#include "syntax/application.h"
#include "syntax/assoc.h"
#include "syntax/boolean.h"
#include "syntax/conditional.h"
#include "typesystem/common.h"
#include "typesystem/inference.h"
#include "typesystem/unification.h"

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
    environment empty_environment;
} constants;

typedef struct primitive_objects {
    common_primitive_objects common;
    boolean_primitive_objects boolean;
    sequence_primitive_objects sequence;
    set_primitive_objects set;
    assoc_primitive_objects assoc;
    sorting_primitive_objects sorting;
} primitive_objects;

typedef struct definitions {
    constants constants;
    primitive_syntax syntax[syntax_count];
    transform_struct transforms[phase_count];
    logical_type logical_types[type_count];
    assoc_objects assoc;
    boolean_objects boolean;
    conditional_objects conditional;
    ordering_objects ordering;
    application_objects application;
    traversal_objects traverse;
    normalisation_objects normalise;
    environment_objects environment;
    typesystem_objects typesystem;
    inference_objects inference;
    unification_objects unification;
    primitive_objects primitives;
    print_objects print;
    read_objects read;
    repl_objects repl;
} definitions;

void init_definitions(definitions* def);

#endif
