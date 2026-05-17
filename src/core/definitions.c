#include "definitions.h"

#include "core/objects.h"
#include "expressions/tag.h"
#include "expressions/traversal.h"
#include "io/print.h"
#include "io/read.h"
#include "main/repl.h"
#include "logic/ordering.h"
#include "object/init.h"
#include "primitives/common.h"
#include "primitives/sequences.h"
#include "primitives/sets.h"
#include "primitives/sorting.h"
#include "sequence/generic.h"
#include "syntax/application.h"
#include "syntax/boolean.h"
#include "syntax/common.h"
#include "syntax/conditional.h"
#include "syntax/literal.h"
#include "syntax/sequence.h"
#include "typesystem/common.h"
#include "typesystem/inference.h"
#include "typesystem/unification.h"

char* type_names[type_count];
char* syntax_names[syntax_count];
char* phase_names[phase_count];
char* typesystem_primitive_type_names[typesystem_primitive_type_count];

char* type_name(object_type type) { return type_names[type]; }
char* syntax_name(syntax_type type) { return syntax_names[type]; }
char* phase_name(phase_type type) { return phase_names[type]; }
char* typesystem_primitive_type_name(typesystem_primitive_type type) { return typesystem_primitive_type_names[type]; }

static char bracket_opening_chars[bracket_count] = {'\0', '(', '[', '{'};
static char bracket_closing_chars[bracket_count] = {'\0', ')', ']', '}'};

char bracket_opening_char(bracket_type type) { return bracket_opening_chars[type]; }
char bracket_closing_char(bracket_type type) { return bracket_closing_chars[type]; }

bytecount default_stack_req(def* def) { return def->default_stack_req; }
memory_size default_memory_req(def* def) { return def->default_memory_req; }

object* nothing_obj(def* def) { return &def->nothing; }

logical_type object_type_logical_type(def* def, object_type type) { return def->logical_types[type]; }
compare_func* comparison_func(def* def, logical_type type) { return def->ordering.comparison[type]; }
compare_func* type_comparison_func(def* def, typesystem_type type) { return def->ordering.type_comparison[type]; }

object* syntax_obj(def* def, syntax_type type) { return (object*)&def->syntax[type]; }
object* syntax_transform_obj(def* def, phase_type phase, syntax_type type) { return (object*)&def->transforms[phase].syntax[type]; }
object* transform_table_obj(def* def, phase_type phase) { return (object*)&def->transforms[phase].table; }

object* false_obj(def* def) { return (object*)&def->boolean.false; }
object* true_obj(def* def) { return (object*)&def->boolean.true; }
object* boolean_obj(def* def, char value) { return value ? true_obj(def) : false_obj(def); }
object* is_false_obj(def* def) { return (object*)&def->boolean.is_true; }
object* is_true_obj(def* def) { return (object*)&def->boolean.is_false; }
object* and_element_obj(def* def) { return (object*)&def->boolean.and_element; }
object* or_element_obj(def* def) { return (object*)&def->boolean.or_element; }

object* if_return_obj(def* def) { return (object*)&def->conditional.if_return; }

object* apply_call_obj(def* def) { return (object*)&def->application.apply_call; }

object* traverse_expression_obj(def* def) { return (object*)&def->traverse.expression; }
object* traverse_accept_any_obj(def* def) { return (object*)&def->traverse.accept_any; }
object* traverse_reject_syntax_obj(def* def) { return (object*)&def->traverse.reject_syntax; }
object* traverse_make_syntax_obj(def* def) { return (object*)&def->traverse.make_syntax; }
object* traverse_sequence_obj(def* def) { return (object*)&def->traverse.sequence; }
object* traverse_sequence_element_obj(def* def) { return (object*)&def->traverse.sequence_element; }

object* tag_by_type_obj(def* def, object_type type) { return (object*)&def->tag.by_type[type]; }
object* tag_list_by_bracket_type_obj(def* def, bracket_type type) { return (object*)&def->tag.list_by_bracket_type[type]; }
object* tag_list_initial_obj(def* def) { return (object*)&def->tag.list_initial; }

object* typesystem_none_obj(def* def) { return (object*)&def->typesystem.typesystem_none; }
object* typesystem_primitive_obj(def* def, typesystem_primitive_type type) { return (object*)&def->typesystem.typesystem_primitives[type]; }

object* empty_list_obj(def* def) { return (object*)&def->sequence.empty_list; }
object* empty_array_link_obj(def* def) { return (object*)&def->sequence.empty_array_link; }
object* is_empty_obj(def* def) { return (object*)&def->sequence.primitives.is_empty; }
object* link_obj(def* def) { return (object*)&def->sequence.primitives.link; }
object* sequence_length_obj(def* def) { return (object*)&def->sequence.primitives.length; }
object* sequence_length_recursive_obj(def* def) { return (object*)&def->sequence.primitives.length_recursive; }
object* sequence_length_recursive_shallow_obj(def* def) { return (object*)&def->sequence.primitives.length_recursive_shallow; }
object* perform_array_copy_obj(def* def) { return (object*)&def->sequence.primitives.perform_array_copy; }
object* copy_to_array_obj(def* def) { return (object*)&def->sequence.primitives.copy_to_array; }
object* to_array_obj(def* def) { return (object*)&def->sequence.primitives.to_array; }
object* perform_join_obj(def* def) { return (object*)&def->sequence.primitives.perform_join; }
object* join_obj(def* def) { return (object*)&def->sequence.primitives.join; }
object* perform_flatten_obj(def* def) { return (object*)&def->sequence.primitives.perform_flatten; }
object* flatten_obj(def* def) { return (object*)&def->sequence.primitives.flatten; }
object* perform_reverse_to_array_obj(def* def) { return (object*)&def->sequence.primitives.perform_reverse_to_array; }
object* reverse_to_array_obj(def* def) { return (object*)&def->sequence.primitives.reverse_to_array; }
object* primitive_join_obj(def* def) { return (object*)&def->sequence.primitives.join; }

object* identity_obj(def* def) { return (object*)&def->primitives.common.identity; }
object* sort_mutate_obj(def* def) { return (object*)&def->primitives.sorting.sort_mutate; }
object* primitive_sort_obj(def* def) { return (object*)&def->primitives.sorting.sort; }
object* remove_duplicates_mutate_obj(def* def) { return (object*)&def->primitives.sorting.remove_duplicates_mutate; }
object* primitive_remove_duplicates_obj(def* def) { return (object*)&def->primitives.sorting.remove_duplicates; }

object* stdout_obj(def* def) { return (object*)&def->print.stdout; }
object* bracket_opening_obj(def* def, bracket_type type) { return (object*)&def->print.opening_bracket[type]; }
object* bracket_closing_obj(def* def, bracket_type type) { return (object*)&def->print.closing_bracket[type]; }
object* print_obj(def* def) { return (object*)&def->print.print; }
object* print_type_obj(def* def) { return (object*)&def->print.print_type; }
object* print_with_type_obj(def* def) { return (object*)&def->print.print_with_type; }
object* print_expression_with_type_obj(def* def) { return (object*)&def->print.print_expression_with_type; }
object* print_string_obj(def* def) { return (object*)&def->print.string; }
object* print_by_type_obj(def* def, object_type type) { return (object*)&def->print.by_type[type]; }
object* print_expression_by_type_obj(def* def, object_type type) { return (object*)&def->print.syntax_by_type[type]; }
object* print_sequence_obj(def* def) { return (object*)&def->print.sequence; }
object* print_sequence_element_obj(def* def) { return (object*)&def->print.sequence_element; }

object* stdin_obj(def* def) { return (object*)&def->read.stdin; }
object* read_obj(def* def) { return (object*)&def->read.read; }
object* read_value_obj(def* def) { return (object*)&def->read.value; }
object* read_string_obj(def* def) { return (object*)&def->read.string; }
object* read_nonstring_obj(def* def) { return (object*)&def->read.nonstring; }
object* read_number_obj(def* def) { return (object*)&def->read.number; }
object* read_list_obj(def* def) { return (object*)&def->read.list; }
object* read_list_start_obj(def* def) { return (object*)&def->read.list_start; }
object* read_hashed_obj(def* def) { return (object*)&def->read.hashed; }
object* read_atom_type_obj(def* def) { return (object*)&def->read.atom_type; }
object* read_list_type_obj(def* def) { return (object*)&def->read.list_type; }
object* make_expression_obj(def* def) { return (object*)&def->read.make_expression; }
object* assert_is_list_obj(def* def) { return (object*)&def->read.assert_is_list; }
object* read_false_obj(def* def) { return (object*)&def->read.read_false; }
object* read_true_obj(def* def) { return (object*)&def->read.read_true; }

object* repl_loop_obj(def* def) { return (object*)&def->repl.loop; }
object* repl_read_obj(def* def) { return (object*)&def->repl.read; }
object* repl_eval_obj(def* def) { return (object*)&def->repl.eval; }
object* repl_print_obj(def* def) { return (object*)&def->repl.print; }
object* terminate_obj(def* def) { return (object*)&def->repl.terminate; }
object* return_obj(def* def) { return (object*)&def->repl.ret; }

static void init_type_names() {
    for (object_type type = 0; type < type_count; type++) {
        type_names[type] = "unknown";
    }
    type_names[type_none] = "void";
    type_names[type_array_element] = "array-element";
    type_names[type_array_internal] = "array-internal";
    type_names[type_array_link] = "array-link";
    type_names[type_binding] = "binding";
    type_names[type_boolean] = "boolean";
    type_names[type_continuation] = "continuation";
    type_names[type_continuation_call] = "continuation-call";
    type_names[type_empty_list] = "empty-list";
    type_names[type_environment] = "environment";
    type_names[type_environment_position] = "environment-position";
    type_names[type_error] = "error";
    type_names[type_expression] = "expression";
    type_names[type_file_stream] = "file-stream";
    type_names[type_function] = "function";
    type_names[type_list] = "list";
    type_names[type_primitive_function] = "primitive-function";
    type_names[type_primitive_proc] = "primitive-procedure";
    type_names[type_primitive_syntax] = "primitive-syntax";
    type_names[type_proc_call] = "procedure-call";
    type_names[type_read_entry] = "read-entry";
    type_names[type_read_table] = "read-table";
    type_names[type_string] = "string";
    type_names[type_string_stream] = "string-stream";
    type_names[type_symbol] = "symbol";
    type_names[type_terminate] = "terminate";
    type_names[type_transform_table] = "transform-table";
    type_names[type_type_object] = "type-object";
}

static void init_logical_types(logical_type* types) {
    for (object_type type = 0; type < type_count; type++) {
        types[type] = logical_type_none;
    }
    types[type_boolean] = logical_type_boolean;
    types[type_string] = logical_type_string;
    types[type_symbol] = logical_type_symbol;
    types[type_empty_list] = logical_type_list;
    types[type_list] = logical_type_list;
    types[type_array_link] = logical_type_list;
    types[type_array_internal] = logical_type_array;
    types[type_set] = logical_type_set;
    types[type_type_object] = logical_type_type;
}

static void init_syntax_names() {
	for (syntax_type type = 0; type < syntax_count; type++) {
		syntax_names[type] = "";
	}
	syntax_names[syntax_and] = "and";
	syntax_names[syntax_apply] = "apply";
	syntax_names[syntax_array] = "array";
	syntax_names[syntax_if] = "if";
	syntax_names[syntax_lambda] = "lambda";
	syntax_names[syntax_let] = "let";
	syntax_names[syntax_list] = "list";
    syntax_names[syntax_literal] = "literal";
	syntax_names[syntax_or] = "or";
    syntax_names[syntax_symbol] = "symbol";
}

static void init_phase_names() {
	for (phase_type phase = 0; phase < phase_count; phase++) {
		phase_names[phase] = "";
	}
	phase_names[phase_eval] = "eval";
	phase_names[phase_none] = "none";
	phase_names[phase_tag] = "tag";
	phase_names[phase_typecheck] = "typecheck";
	phase_names[phase_validate] = "validate";
}

static void init_typesystem_primitive_type_names() {
    for (typesystem_primitive_type type = 0; type < typesystem_primitive_type_count; type++) {
        typesystem_primitive_type_names[type] = "";
    }
    char** names = typesystem_primitive_type_names;
    names[typesystem_primitive_none] = "type-primitive-undefined";
    names[typesystem_primitive_boolean] = "boolean";
    names[typesystem_primitive_string] = "string";
    names[typesystem_primitive_symbol] = "symbol";
}

void init_definitions(def* def) {
    def->default_stack_req = 512;
    memory_size memory_req = {def->default_stack_req, 0, 0};
    def->default_memory_req = memory_req;
    init_type_names();
    init_syntax_names();
    init_phase_names();
    init_typesystem_primitive_type_names();
    init_syntax_objects(def->syntax);
    init_syntax_transforms(def->transforms);
    init_logical_types(def->logical_types);

    init_object(loc_static, type_none, &def->nothing);
    init_boolean_objects(&def->boolean);
    init_conditional_objects(&def->conditional);
    init_sequence_objects(&def->sequence);
    init_ordering_objects(&def->ordering);
    init_application_objects(&def->application);
    init_traversal_objects(&def->traverse);
    init_tag_objects(&def->tag);
    init_tag_transforms(&def->transforms[phase_tag]);
    init_typesystem_objects(&def->typesystem);
    init_inference_objects(&def->typesystem.inference);
    init_unification_objects(&def->typesystem.unification);
    init_print_objects(&def->print);
    init_read_objects(&def->read);
    init_repl_objects(&def->repl);
    
    init_application_transforms(def->transforms);
    init_boolean_transforms(def->transforms);
    init_conditional_transforms(def->transforms);
    init_literal_transforms(def->transforms);
    init_sequence_transforms(def->transforms);

    init_common_primitives(&def->primitives.common);
    init_set_primitives(&def->primitives.set);
    init_sorting_primitives(&def->primitives.sorting);
}
