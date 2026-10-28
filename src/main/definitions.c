#include "definitions.h"

#include "collection/list.h"
#include "core/objects.h"
#include "core/type-names.h"
#include "core/types.h"
#include "expressions/normalisation.h"
#include "expressions/traversal.h"
#include "io/print.h"
#include "io/read.h"
#include "logic/ordering.h"
#include "main/environments.h"
#include "main/repl.h"
#include "object/init.h"
#include "primitives/assoc.h"
#include "primitives/boolean.h"
#include "primitives/common.h"
#include "primitives/sequences.h"
#include "primitives/sets.h"
#include "primitives/sorting.h"
#include "syntax/application.h"
#include "syntax/assoc.h"
#include "syntax/boolean.h"
#include "syntax/common.h"
#include "syntax/conditional.h"
#include "syntax/literal.h"
#include "syntax/sequence.h"
#include "syntax/set.h"
#include "typesystem/common.h"
#include "typesystem/inference.h"
#include "typesystem/unification.h"

static void init_logical_types(logical_type* types) {
    for (object_type type = 0; type < type_count; type++) {
        types[type] = logical_type_none;
    }
    types[type_boolean] = logical_type_boolean;
    types[type_string] = logical_type_string;
    types[type_symbol] = logical_type_symbol;
    types[type_empty_list] = logical_type_list;
    types[type_array] = logical_type_array;
    types[type_list] = logical_type_list;
    types[type_array_link] = logical_type_list;
    types[type_hash_table] = logical_type_hash_table;
    types[type_set] = logical_type_set;
    types[type_assoc] = logical_type_assoc;
}

void init_definitions(definitions* def) {
    defs* defptr = (defs*)def;
    init_file_stream(loc_static, stdin, &def->constants.stdin);
    init_file_stream(loc_static, stdout, &def->constants.stdout);
    init_object(loc_static, type_none, &def->constants.nothing);
    init_boolean(loc_static, 0, &def->constants.false);
    init_boolean(loc_static, 1, &def->constants.true);
    init_object(loc_static, type_empty_list, (object*)&def->constants.empty_list);
    for (index_t n = 0; n < 3; n++) {
        array* arr = (array*)&def->constants.empty_array[n];
        init_array(loc_static, n, arr);
        init_array_data_uniform(n, empty_array_obj(defptr), arr);
    }
    init_array_link(loc_static, 0, empty_array_obj(defptr), &def->constants.empty_array_link);
    for (index_t n = 0; n < 3; n++) {
        init_hash_table(loc_static, 0, 0, (object*)&def->constants.empty_array[n], &def->constants.empty_hash_table[n]);
    }
    init_environment(loc_static, empty_array_obj(defptr), empty_hash_table_obj(defptr, 2), &def->constants.empty_environment);
    init_assoc(loc_static, empty_hash_table_obj(defptr, 2), &def->constants.empty_assoc);
    init_set(loc_static, empty_hash_table_obj(defptr, 1), &def->constants.empty_set);

    init_type_names();
    init_syntax_names();
    init_phase_names();
    init_typesystem_primitive_type_names();
    init_syntax_objects(def->syntax);
    init_syntax_transforms(def->transforms);
    init_logical_types(def->logical_types);

    init_assoc_objects(&def->assoc);
    init_boolean_objects(&def->boolean);
    init_conditional_objects(&def->conditional);
    init_ordering_objects(&def->ordering);
    init_application_objects(&def->application);
    init_traversal_objects(&def->traverse);
    init_normalisation_objects(&def->normalise);
    init_normalisation_transforms(&def->transforms[phase_normal]);
    init_environment_objects(&def->environment);
    init_typesystem_objects(&def->typesystem);
    init_inference_objects(&def->inference);
    init_unification_objects(&def->unification);
    init_print_objects(&def->print);
    init_read_objects(&def->read);
    init_repl_objects(&def->repl);
    
    init_application_transforms(def->transforms);
    init_assoc_transforms(def->transforms);
    init_set_transforms(def->transforms);
    init_boolean_transforms(def->transforms);
    init_conditional_transforms(def->transforms);
    init_literal_transforms(def->transforms);
    init_sequence_transforms(def->transforms);

    init_common_primitives(&def->primitives.common);
    init_boolean_primitives(&def->primitives.boolean);
    init_sequence_primitives(&def->primitives.sequence);
    init_assoc_primitives(&def->primitives.assoc);
    init_set_primitives(&def->primitives.set);
    init_sorting_primitives(&def->primitives.sorting);
}
