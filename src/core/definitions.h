#ifndef GUARD_CORE_DEFINITIONS
#define GUARD_CORE_DEFINITIONS

#include "core/objects.h"
#include "core/syntax.h"
#include "core/structs.h"
#include "logic/types.h"
#include "memory/types.h"

struct definitions;

typedef int (compare_func)(struct def*, object*, object*);

typedef struct string_pad2 {
    string_type str;
    char data[2];
} string_pad2;

typedef struct transform_struct {
    transform_table table;
    primitive_proc syntax[syntax_count];
} transform_struct;

typedef struct boolean_objects {
    boolean false;
    boolean true;
    primitive_proc is_false;
    primitive_proc is_true;
    primitive_proc and_element;
    primitive_proc or_element;
} boolean_objects;

typedef struct conditional_objects {
    primitive_proc if_return;
} conditional_objects;

typedef struct ordering_objects {
    compare_func* comparison[logical_type_count];
    compare_func* type_comparison[typesystem_type_count];
} ordering_objects;

typedef struct application_objects {
    primitive_proc apply_call;
} application_objects;

typedef struct equivalence_objects {
    primitive_proc is_equivalent;
    primitive_proc equivalence;
    primitive_proc by_type[type_count];
    primitive_proc array_element;
} equivalence_objects;

typedef struct traversal_objects {
    primitive_proc expression;
    primitive_proc accept_any;
    primitive_proc reject_syntax;
    primitive_proc make_syntax;
    primitive_proc sequence;
    primitive_proc sequence_element;
} traversal_objects;

typedef struct tag_objects {
    primitive_proc by_type[type_count];
    primitive_proc list_by_bracket_type[bracket_count];
    primitive_proc list_initial;
} tag_objects;

typedef struct inference_objects {
    int b;
} inference_objects;

typedef struct unification_objects {
    int b;
} unification_objects;

typedef struct typesystem_objects {
    type_object typesystem_none;
    type_object typesystem_primitives[typesystem_primitive_type_count];
    inference_objects inference;
    unification_objects unification;
} typesystem_objects;

typedef struct common_primitive_objects {
    primitive_proc identity;
} common_primitive_objects;

typedef struct sequence_primitive_objects {
    primitive_proc is_empty;
    primitive_proc link;
    primitive_proc length;
    primitive_proc length_recursive;
    primitive_proc length_recursive_shallow;
    primitive_proc perform_array_copy;
    primitive_proc copy_to_array;
    primitive_proc to_array;
    primitive_proc perform_join;
    primitive_proc join;
    primitive_proc perform_flatten;
    primitive_proc flatten;
    primitive_proc perform_reverse_to_array;
    primitive_proc reverse_to_array;
} sequence_primitive_objects;

typedef struct sequence_objects {
    empty_list_type empty_list;
    array_internal empty_array_internal;
    array_link empty_array_link;
    sequence_primitive_objects primitives;
} sequence_objects;

typedef struct sorting_primitive_objects {
    primitive_proc sort_mutate;
    primitive_proc sort;
    primitive_proc remove_duplicates_mutate;
    primitive_proc remove_duplicates;
} sorting_primitive_objects;

typedef struct set_primitive_objects {
    primitive_proc to_set;
    primitive_proc sort;
} set_primitive_objects;

typedef struct primitive_objects {
    common_primitive_objects common;
    set_primitive_objects set;
    sorting_primitive_objects sorting;
} primitive_objects;

typedef struct print_objects {
    file_stream stdout;
    string_pad2 opening_bracket[bracket_count];
    string_pad2 closing_bracket[bracket_count];
    primitive_proc print;
    primitive_proc print_type;
    primitive_proc print_with_type;
    primitive_proc print_expression_with_type;
    primitive_proc string;
    primitive_proc by_type[type_count];
    primitive_proc syntax_by_type[type_count];
    primitive_proc sequence;
    primitive_proc sequence_element;
} print_objects;

typedef struct read_objects {
    file_stream stdin;
    primitive_proc no_eval;
    primitive_proc read;
    primitive_proc value;
    primitive_proc string;
    primitive_proc nonstring;
    primitive_proc number;
    primitive_proc list;
    primitive_proc list_start;
    primitive_proc hashed;
    primitive_proc atom_type;
    primitive_proc list_type;
    primitive_proc make_expression;
    primitive_proc assert_is_list;
    primitive_proc read_false;
    primitive_proc read_true;
} read_objects;

typedef struct repl_objects {
    primitive_proc loop;
    primitive_proc read;
    primitive_proc eval;
    primitive_proc print;
    primitive_proc terminate;
    primitive_proc ret;
} repl_objects;

typedef struct def {
    char* type_names[type_count];
    bytecount default_stack_req;
    memory_size default_memory_req;
    object nothing;
    primitive_syntax syntax[syntax_count];
    transform_struct transforms[phase_count];
    logical_type logical_types[type_count];
    boolean_objects boolean;
    conditional_objects conditional;
    sequence_objects sequence;
    ordering_objects ordering;
    application_objects application;
    traversal_objects traverse;
    tag_objects tag;
    typesystem_objects typesystem;
    primitive_objects primitives;
    print_objects print;
    read_objects read;
    repl_objects repl;
} def;

char* type_name(object_type type);
char* syntax_name(syntax_type type);
char* phase_name(phase_type type);
char* typesystem_primitive_type_name(typesystem_primitive_type type);

char bracket_opening_char(bracket_type type);
char bracket_closing_char(bracket_type type);

bytecount default_stack_req(def* def);
memory_size default_memory_req(def* def);

object* nothing_obj(def* def);

object* syntax_obj(def* def, syntax_type type);
object* syntax_transform_obj(def* def, phase_type phase, syntax_type type);
object* transform_table_obj(def* def, phase_type phase);

object* false_obj(def* def);
object* true_obj(def* def);
object* boolean_obj(def* def, char value);
object* is_false_obj(def* def);
object* is_true_obj(def* def);
object* and_element_obj(def* def);
object* or_element_obj(def* def);

object* if_return_obj(def* def);

object* empty_list_obj(def* def);
object* empty_array_link_obj(def* def);
object* is_empty_obj(def* def);
object* link_obj(def* def);
object* sequence_length_obj(def* def);
object* sequence_length_recursive_obj(def* def);
object* sequence_length_recursive_shallow_obj(def* def);
object* perform_array_copy_obj(def* def);
object* copy_to_array_obj(def* def);
object* to_array_obj(def* def);
object* perform_join_obj(def* def);
object* join_obj(def* def);
object* perform_flatten_obj(def* def);
object* flatten_obj(def* def);
object* perform_reverse_to_array_obj(def* def);
object* reverse_to_array_obj(def* def);
object* primitive_join_obj(def* def);

logical_type object_type_logical_type(def* def, object_type type);
compare_func* comparison_func(def* def, logical_type type);
compare_func* type_comparison_func(def* def, typesystem_type type);

object* apply_call_obj(def* def);

object* traverse_expression_obj(def* def);
object* traverse_accept_any_obj(def* def);
object* traverse_reject_syntax_obj(def* def);
object* traverse_make_syntax_obj(def* def);
object* traverse_sequence_obj(def* def);
object* traverse_sequence_element_obj(def* def);

object* tag_by_type_obj(def* def, object_type type);
object* tag_list_by_bracket_type_obj(def* def, bracket_type type);
object* tag_list_initial_obj(def* def);

object* typesystem_none_obj(def* def);
object* typesystem_primitive_obj(def* def, typesystem_primitive_type type);

object* identity_obj(def* def);
object* sort_mutate_obj(def* def);
object* primitive_sort_obj(def* def);
object* remove_duplicates_mutate_obj(def* def);
object* primitive_remove_duplicates_obj(def* def);

object* stdout_obj(def* def);
object* bracket_opening_obj(def* def, bracket_type type);
object* bracket_closing_obj(def* def, bracket_type type);
object* print_obj(def* def);
object* print_type_obj(def* def);
object* print_with_type_obj(def* def);
object* print_expression_with_type_obj(def* def);
object* print_string_obj(def* def);
object* print_by_type_obj(def* def, object_type type);
object* print_expression_by_type_obj(def* def, object_type type);
object* print_sequence_obj(def* def);
object* print_sequence_element_obj(def* def);

object* stdin_obj(def* def);
object* read_obj(def* def);
object* read_value_obj(def* def);
object* read_string_obj(def* def);
object* read_nonstring_obj(def* def);
object* read_number_obj(def* def);
object* read_list_obj(def* def);
object* read_list_start_obj(def* def);
object* read_hashed_obj(def* def);
object* read_atom_type_obj(def* def);
object* read_list_type_obj(def* def);
object* make_expression_obj(def* def);
object* assert_is_list_obj(def* def);
object* read_false_obj(def* def);
object* read_true_obj(def* def);

object* repl_loop_obj(def* def);
object* repl_read_obj(def* def);
object* repl_eval_obj(def* def);
object* repl_print_obj(def* def);
object* terminate_obj(def* def);
object* return_obj(def* def);

void init_definitions(def* def);

#endif
