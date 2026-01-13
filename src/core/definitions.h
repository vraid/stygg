#ifndef GUARD_CORE_DEFINITIONS
#define GUARD_CORE_DEFINITIONS

#include "objects.h"
#include "types.h"

typedef struct boolean_objects {
    boolean false;
    boolean true;
    function_struct is_false;
    function_struct is_true;
    syntax_struct and_syntax;
    syntax_struct or_syntax;
    primitive_procedure and_element;
    primitive_procedure or_element;
} boolean_objects;

typedef struct conditional_objects {
    syntax_struct if_syntax;
    primitive_procedure if_return;
} conditional_objects;

typedef struct sequence_objects {
    object empty;
    function_struct is_empty;
    function_struct link;
    primitive_procedure reverse_to_array;
} sequence_objects;

typedef struct util_objects {
    primitive_procedure identity;
} util_objects;

typedef struct equivalence_objects {
    function_struct is_equivalent;
    primitive_procedure equivalence;
    primitive_procedure by_type[type_count];
    primitive_procedure array_element;
} equivalence_objects;

typedef struct eval_objects {
    primitive_procedure eval;
    primitive_procedure eval_any;
    primitive_procedure reject_syntax;
    primitive_procedure syntax_atom;
    primitive_procedure syntax_list;
    primitive_procedure syntax_list_initial_dispatch;
    primitive_procedure sequence;
    primitive_procedure sequence_element;
    primitive_procedure by_type[type_count];
    primitive_procedure syntax_by_type[type_count];
    primitive_procedure syntax_list_initial_by_type[type_count];
} eval_objects;

typedef struct print_objects {
    file_stream stdout;
    primitive_procedure print;
    primitive_procedure string;
    primitive_procedure by_type[type_count];
    primitive_procedure syntax_by_type[type_count];
    primitive_procedure sequence;
    primitive_procedure sequence_element;
} print_objects;

typedef struct read_objects {
    file_stream stdin;
    string nullstr;
    read_type atomic_type;
    primitive_procedure no_eval;
    primitive_procedure read;
    primitive_procedure value;
    primitive_procedure string;
    primitive_procedure nonstring;
    primitive_procedure number;
    primitive_procedure list;
    primitive_procedure list_start;
    primitive_procedure hashed;
    primitive_procedure atom_type;
    primitive_procedure list_type;
    primitive_procedure make_syntax;
    primitive_procedure assert_is_list;
    primitive_procedure read_false;
    primitive_procedure read_true;
} read_objects;

typedef struct repl_objects {
    primitive_procedure loop;
    primitive_procedure read;
    primitive_procedure eval;
    primitive_procedure print;
    primitive_procedure terminate;
} repl_objects;

typedef struct definitions {
    object nothing;
    boolean_objects boolean;
    conditional_objects conditional;
    sequence_objects sequence;
    util_objects util;
    equivalence_objects equivalence;
    eval_objects eval;
    print_objects print;
    read_objects read;
    repl_objects repl;
} definitions;

char* type_name(object_type type);

object* nothing_obj(definitions* def);

object* false_obj(definitions* def);
object* true_obj(definitions* def);
object* boolean_obj(definitions* def, char value);
object* is_false_obj(definitions* def);
object* is_true_obj(definitions* def);
object* syntax_and_obj(definitions* def);
object* syntax_or_obj(definitions* def);
object* and_element_obj(definitions* def);
object* or_element_obj(definitions* def);

object* syntax_if_obj(definitions* def);
object* if_return_obj(definitions* def);

object* empty_obj(definitions* def);
object* is_empty_obj(definitions* def);
object* link_obj(definitions* def);
object* reverse_to_array_obj(definitions* def);

object* util_identity_obj(definitions* def);

object* is_equivalent_obj(definitions* def);
object* equivalence_obj(definitions* def);
object* equivalence_by_type_obj(definitions* def, object_type type);
object* array_element_equivalence_obj(definitions* def);

object* eval_obj(definitions* def);
object* eval_any_obj(definitions* def);
object* reject_syntax_obj(definitions* def);
object* eval_syntax_atom_obj(definitions* def);
object* eval_syntax_list_obj(definitions* def);
object* eval_syntax_list_initial_dispatch_obj(definitions* def);
object* eval_sequence_obj(definitions* def);
object* eval_sequence_element_obj(definitions* def);
object* eval_by_type_obj(definitions* def, object_type type);
object* eval_syntax_by_type_obj(definitions* def, object_type type);
object* eval_syntax_list_initial_by_type(definitions* def, object_type type);

object* stdout_obj(definitions* def);
object* print_obj(definitions* def);
object* print_string_obj(definitions* def);
object* print_by_type_obj(definitions* def, object_type type);
object* print_syntax_by_type_obj(definitions* def, object_type type);
object* print_sequence_obj(definitions* def);
object* print_sequence_element_obj(definitions* def);

object* stdin_obj(definitions* def);
object* read_atomic_type_obj(definitions* def);
object* read_obj(definitions* def);
object* read_value_obj(definitions* def);
object* read_string_obj(definitions* def);
object* read_nonstring_obj(definitions* def);
object* read_number_obj(definitions* def);
object* read_list_obj(definitions* def);
object* read_list_start_obj(definitions* def);
object* read_hashed_obj(definitions* def);
object* read_atom_type_obj(definitions* def);
object* read_list_type_obj(definitions* def);
object* make_syntax_obj(definitions* def);
object* assert_is_list_obj(definitions* def);
object* read_false_obj(definitions* def);
object* read_true_obj(definitions* def);

object* repl_loop_obj(definitions* def);
object* repl_read_obj(definitions* def);
object* repl_eval_obj(definitions* def);
object* repl_print_obj(definitions* def);
object* terminate_obj(definitions* def);

#endif
