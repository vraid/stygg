#include "definitions.h"

#include "core/structs.h"
#include "core/types.h"
#include "main/definitions.h"

object* nothing_obj(defs* def) { return &((definitions*)def)->constants.nothing; }

object* empty_environment_obj(defs* def) { return (object*)&((definitions*)def)->constants.empty_environment; }
object* environment_create_obj(defs* def) { return (object*)&((definitions*)def)->environment.create; }
object* environment_create_default_obj(defs* def) { return (object*)&((definitions*)def)->environment.create_default; }
object* environment_extend_obj(defs* def) { return (object*)&((definitions*)def)->environment.extend; }
object* environment_extend_bindings_obj(defs* def) { return (object*)&((definitions*)def)->environment.extend_bindings; }

logical_type object_type_logical_type(defs* def, object_type type) { return ((definitions*)def)->logical_types[type]; }
compare_func* comparison_func(defs* def, logical_type type) { return ((definitions*)def)->ordering.comparison[type]; }
compare_func* type_comparison_func(defs* def, typesystem_type type) { return ((definitions*)def)->ordering.type_comparison[type]; }

object* syntax_obj(defs* def, syntax_type type) { return (object*)&((definitions*)def)->syntax[type]; }
object* syntax_transform_obj(defs* def, phase_type phase, syntax_type type) { return (object*)&((definitions*)def)->transforms[phase].syntax[type]; }
object* transform_table_obj(defs* def, phase_type phase) { return (object*)&((definitions*)def)->transforms[phase].table; }

object* stdin_obj(defs* def) { return (object*)&((definitions*)def)->constants.stdin; }
object* stdout_obj(defs* def) { return (object*)&((definitions*)def)->constants.stdout; }
object* false_obj(defs* def) { return (object*)&((definitions*)def)->constants.false; }
object* true_obj(defs* def) { return (object*)&((definitions*)def)->constants.true; }
object* boolean_obj(defs* def, char value) { return value ? true_obj(def) : false_obj(def); }
object* is_false_obj(defs* def) { return (object*)&((definitions*)def)->primitives.boolean.is_false; }
object* is_true_obj(defs* def) { return (object*)&((definitions*)def)->primitives.boolean.is_true; }
object* and_element_obj(defs* def) { return (object*)&((definitions*)def)->boolean.and_element; }
object* or_element_obj(defs* def) { return (object*)&((definitions*)def)->boolean.or_element; }

object* assoc_normalise_pair_obj(defs* def) { return (object*)&((definitions*)def)->assoc.normalise_pair; }

object* if_return_obj(defs* def) { return (object*)&((definitions*)def)->conditional.if_return; }

object* apply_call_obj(defs* def) { return (object*)&((definitions*)def)->application.apply_call; }

object* traverse_expression_obj(defs* def) { return (object*)&((definitions*)def)->traverse.expression; }
object* traverse_accept_any_obj(defs* def) { return (object*)&((definitions*)def)->traverse.accept_any; }
object* traverse_reject_syntax_obj(defs* def) { return (object*)&((definitions*)def)->traverse.reject_syntax; }
object* traverse_make_syntax_obj(defs* def) { return (object*)&((definitions*)def)->traverse.make_syntax; }
object* traverse_sequence_obj(defs* def) { return (object*)&((definitions*)def)->traverse.sequence; }
object* traverse_sequence_custom_obj(defs* def) { return (object*)&((definitions*)def)->traverse.sequence_custom; }
object* traverse_sequence_element_obj(defs* def) { return (object*)&((definitions*)def)->traverse.sequence_element; }

object* normalise_by_type_obj(defs* def, object_type type) { return (object*)&((definitions*)def)->normalise.by_type[type]; }
object* normalise_list_by_bracket_type_obj(defs* def, bracket_type type) { return (object*)&((definitions*)def)->normalise.list_by_bracket_type[type]; }
object* normalise_list_initial_obj(defs* def) { return (object*)&((definitions*)def)->normalise.list_initial; }
object* normalise_uniform_obj(defs* def) { return (object*)&((definitions*)def)->normalise.uniform; }

object* unify_obj(defs* def) { return (object*)&((definitions*)def)->unification.unify; }
object* unify_arrays_obj(defs* def) { return (object*)&((definitions*)def)->unification.unify_arrays; }
object* unify_extend_substitutions_obj(defs* def) { return (object*)&((definitions*)def)->unification.extend_substitution; }
object* unify_make_tagged_obj(defs* def) { return (object*)&((definitions*)def)->unification.make_tagged; }

object* empty_list_obj(defs* def) { return (object*)&((definitions*)def)->constants.empty_list; }
object* empty_array_obj(defs* def) { return (object*)&((definitions*)def)->constants.empty_array[0]; }
object* empty_array_link_obj(defs* def) { return (object*)&((definitions*)def)->constants.empty_array_link; }
object* is_empty_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.is_empty; }
object* link_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.link; }
object* sequence_length_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.length; }
object* sequence_length_recursive_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.length_recursive; }
object* sequence_length_recursive_shallow_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.length_recursive_shallow; }
object* perform_array_copy_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.perform_array_copy; }
object* copy_to_array_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.copy_to_array; }
object* to_array_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.to_array; }
object* perform_join_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.perform_join; }
object* join_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.join; }
object* perform_flatten_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.perform_flatten; }
object* flatten_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.flatten; }
object* perform_reverse_to_array_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.perform_reverse_to_array; }
object* reverse_to_array_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.reverse_to_array; }
object* transpose_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.transpose; }
object* primitive_join_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sequence.join; }

object* empty_hash_table_obj(defs* def, int size) { return (object*)&((definitions*)def)->constants.empty_hash_table[size]; }

object* empty_assoc_obj(defs* def) { return (object*)&((definitions*)def)->constants.empty_assoc; }
object* assoc_get_obj(defs* def) { return (object*)&((definitions*)def)->primitives.assoc.get; }
object* assoc_make_obj(defs* def) { return (object*)&((definitions*)def)->primitives.assoc.make; }
object* assoc_merge_obj(defs* def) { return (object*)&((definitions*)def)->primitives.assoc.merge; }

object* empty_set_obj(defs* def) { return (object*)&((definitions*)def)->constants.empty_set; }
object* set_make_obj(defs* def) { return (object*)&((definitions*)def)->primitives.set.make; }
object* set_contains_obj(defs* def) { return (object*)&((definitions*)def)->primitives.set.contains; }

object* identity_obj(defs* def) { return (object*)&((definitions*)def)->primitives.common.identity; }
object* call_obj(defs* def) { return (object*)&((definitions*)def)->primitives.common.call; }
object* call_discarding_obj(defs* def) { return (object*)&((definitions*)def)->primitives.common.call_discarding; }

object* sort_mutate_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sorting.sort_mutate; }
object* primitive_sort_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sorting.sort; }
object* remove_duplicates_mutate_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sorting.remove_duplicates_mutate; }
object* primitive_remove_duplicates_obj(defs* def) { return (object*)&((definitions*)def)->primitives.sorting.remove_duplicates; }

object* bracket_opening_obj(defs* def, bracket_type type) { return (object*)&((definitions*)def)->print.opening_bracket[type]; }
object* bracket_closing_obj(defs* def, bracket_type type) { return (object*)&((definitions*)def)->print.closing_bracket[type]; }
object* print_obj(defs* def) { return (object*)&((definitions*)def)->print.print; }
object* print_string_obj(defs* def) { return (object*)&((definitions*)def)->print.string; }
object* print_by_type_obj(defs* def, object_type type) { return (object*)&((definitions*)def)->print.by_type[type]; }
object* print_expression_by_type_obj(defs* def, object_type type) { return (object*)&((definitions*)def)->print.syntax_by_type[type]; }
object* print_sequence_obj(defs* def) { return (object*)&((definitions*)def)->print.sequence; }
object* print_sequence_element_obj(defs* def) { return (object*)&((definitions*)def)->print.sequence_element; }
object* print_tuple_obj(defs* def) { return (object*)&((definitions*)def)->print.tuple; }

object* read_obj(defs* def) { return (object*)&((definitions*)def)->read.read; }
object* read_value_obj(defs* def) { return (object*)&((definitions*)def)->read.value; }
object* read_string_obj(defs* def) { return (object*)&((definitions*)def)->read.string; }
object* read_nonstring_obj(defs* def) { return (object*)&((definitions*)def)->read.nonstring; }
object* read_number_obj(defs* def) { return (object*)&((definitions*)def)->read.number; }
object* read_list_obj(defs* def) { return (object*)&((definitions*)def)->read.list; }
object* read_list_start_obj(defs* def) { return (object*)&((definitions*)def)->read.list_start; }
object* read_hashed_obj(defs* def) { return (object*)&((definitions*)def)->read.hashed; }
object* read_atom_type_obj(defs* def) { return (object*)&((definitions*)def)->read.atom_type; }
object* read_list_type_obj(defs* def) { return (object*)&((definitions*)def)->read.list_type; }
object* make_expression_obj(defs* def) { return (object*)&((definitions*)def)->read.make_expression; }
object* assert_is_list_obj(defs* def) { return (object*)&((definitions*)def)->read.assert_is_list; }
object* read_false_obj(defs* def) { return (object*)&((definitions*)def)->read.read_false; }
object* read_true_obj(defs* def) { return (object*)&((definitions*)def)->read.read_true; }

object* repl_loop_obj(defs* def) { return (object*)&((definitions*)def)->repl.loop; }
object* repl_read_obj(defs* def) { return (object*)&((definitions*)def)->repl.read; }
object* repl_eval_obj(defs* def) { return (object*)&((definitions*)def)->repl.eval; }
object* repl_print_obj(defs* def) { return (object*)&((definitions*)def)->repl.print; }
object* terminate_obj(defs* def) { return (object*)&((definitions*)def)->repl.terminate; }
object* return_obj(defs* def) { return (object*)&((definitions*)def)->repl.ret; }
