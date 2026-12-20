#ifndef GUARD_CORE_DEFINITIONS
#define GUARD_CORE_DEFINITIONS

#include "core/structs.h"
#include "core/types.h"

object* nothing_obj(defs* def);

object* syntax_obj(defs* def, syntax_type type);
object* normalise_transform_table_obj(defs* def);
object* type_closure_transform_table_obj(defs* def);
object* type_inference_transform_table_obj(defs* def);
object* type_substitute_transform_table_obj(defs* def);
object* eval_transform_table_obj(defs* def);
object* typecheck_return_expression_obj(defs* def);
object* typecheck_return_type_obj(defs* def);
object* type_inference_map_obj(defs* def);
object* type_inference_map_element_obj(defs* def);
object* typecheck_uniform_obj(defs* def);
object* typecheck_unify_reduce_obj(defs* def);
object* typecheck_obj(defs* def);
object* typecheck_close_obj(defs* def);
object* typecheck_principal_obj(defs* def);
object* typecheck_with_substitution_obj(defs* def);
object* typecheck_merge_substitutions_obj(defs* def);

object* stdin_obj(defs* def);
object* stdout_obj(defs* def);
object* false_obj(defs* def);
object* true_obj(defs* def);
object* boolean_obj(defs* def, char value);
object* is_false_obj(defs* def);
object* is_true_obj(defs* def);
object* and_element_obj(defs* def);
object* or_element_obj(defs* def);

object* assoc_normalise_pair_obj(defs* def);
object* assoc_normalise_to_arrays_obj(defs* def);
object* assoc_typecheck_keys_obj(defs* def);
object* assoc_typecheck_values_obj(defs* def);
object* assoc_typecheck_make_obj(defs* def);

object* lambda_normalise_return_obj(defs* def);
object* lambda_typecheck_make_obj(defs* def);

object* let_normalise_return_obj(defs* def);
object* let_normalise_value_obj(defs* def);
object* let_typecheck_value_obj(defs* def);
object* let_eval_value_obj(defs* def);

object* if_return_obj(defs* def);
object* map_perform_obj(defs* def);
object* link_make_obj(defs* def);

object* empty_list_obj(defs* def);
object* empty_array_obj(defs* def);
object* empty_array_link_obj(defs* def);
object* is_empty_obj(defs* def);
object* link_obj(defs* def);
object* sequence_length_obj(defs* def);
object* sequence_length_recursive_obj(defs* def);
object* sequence_length_recursive_shallow_obj(defs* def);
object* perform_array_copy_obj(defs* def);
object* copy_to_array_obj(defs* def);
object* to_array_obj(defs* def);
object* perform_join_obj(defs* def);
object* join_obj(defs* def);
object* concat_obj(defs* def);
object* perform_flatten_obj(defs* def);
object* flatten_obj(defs* def);
object* perform_reverse_to_array_obj(defs* def);
object* reverse_to_array_obj(defs* def);
object* transpose_obj(defs* def);
object* primitive_join_obj(defs* def);

object* empty_hash_table_obj(defs* def, int size);

object* empty_assoc_obj(defs* def);
object* assoc_get_obj(defs* def);
object* assoc_make_obj(defs* def);
object* assoc_merge_obj(defs* def);

object* map_sequence_obj(defs* def);
object* map_element_obj(defs* def);

object* reduce_obj(defs* def);

object* empty_set_obj(defs* def);
object* set_make_obj(defs* def);
object* set_contains_obj(defs* def);

logical_type object_type_logical_type(defs* def, object_type type);
compare_func* comparison_func(defs* def, logical_type type);

object* apply_call_obj(defs* def);
object* apply_typecheck_unify_obj(defs* def);

object* make_syntax_obj(defs* def);
object* transform_expression_obj(defs* def);
object* transform_accept_any_obj(defs* def);
object* transform_reject_syntax_obj(defs* def);
object* transform_sequence_obj(defs* def);

object* normalise_by_type_obj(defs* def, object_type type);
object* normalise_list_by_bracket_type_obj(defs* def, bracket_type type);
object* normalise_list_initial_obj(defs* def);
object* normalise_uniform_obj(defs* def);

object* instantiate_type_scheme_obj(defs* def);
object* make_type_constructor_mono_obj(defs* def);
object* make_type_constructor_poly_obj(defs* def);

object* substitute_obj(defs* def);
object* substitute_instantiated_obj(defs* def);
object* substitute_perform_obj(defs* def);

object* type_closure_obj(defs* def);
object* type_closure_make_obj(defs* def);
object* type_closure_traverse_obj(defs* def);

object* unify_obj(defs* def);
object* unify_arrays_obj(defs* def);
object* unify_extend_substitutions_obj(defs* def);
object* unify_make_tagged_obj(defs* def);
object* unify_reduce_obj(defs* def);

object* identity_obj(defs* def);
object* call_obj(defs* def);
object* call_discarding_obj(defs* def);
object* return_nth_obj(defs* def);
object* reorder_values_obj(defs* def);

object* sort_mutate_obj(defs* def);
object* primitive_sort_obj(defs* def);
object* remove_duplicates_mutate_obj(defs* def);
object* primitive_remove_duplicates_obj(defs* def);

object* bracket_opening_obj(defs* def, bracket_type type);
object* bracket_closing_obj(defs* def, bracket_type type);
object* print_obj(defs* def);
object* print_by_syntax(defs* def, syntax_type syntax);
object* print_string_obj(defs* def);
object* print_by_type_obj(defs* def, object_type type);
object* print_expression_by_type_obj(defs* def, object_type type);
object* print_sequence_obj(defs* def);
object* print_sequence_element_obj(defs* def);
object* print_tuple_obj(defs* def);

object* read_obj(defs* def);
object* read_value_obj(defs* def);
object* read_string_obj(defs* def);
object* read_nonstring_obj(defs* def);
object* read_number_obj(defs* def);
object* read_list_obj(defs* def);
object* read_list_start_obj(defs* def);
object* read_hashed_obj(defs* def);
object* read_atom_type_obj(defs* def);
object* read_list_type_obj(defs* def);
object* make_expression_obj(defs* def);
object* assert_is_list_obj(defs* def);
object* read_false_obj(defs* def);
object* read_true_obj(defs* def);

object* repl_loop_obj(defs* def);
object* repl_read_obj(defs* def);
object* repl_eval_obj(defs* def);
object* repl_print_obj(defs* def);
object* terminate_obj(defs* def);
object* return_obj(defs* def);

#endif
